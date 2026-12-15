#include "file_play.h"

#include <stdio.h>
#include <complex.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>

#include <sndfile.h>
#include <liquid/liquid.h>

#include "../debug.h"

#if __SIZEOF_POINTER__ == 8
#define log_debug   printf
#define log_error   printf
#endif

#define LIMIT_FILE_SIZE (160U * 1024 * 1024)
#define TEMP_BUF_SIZE   (100)
#define RSP_OUT_BUF_SIZE (10 * 1024)
#define TX_MODU_LEV_MAX     (2047)
#define TX_LIMIT_SAMPRATE_MIN   (2600000)
#define TX_LIMIT_SAMPRATE_MAX   (40000000)
#define TX_SAMPRATE_STEP        (100000)
#define TX_INTER                (4)
#define TX_INTER_LIMIT_FREQ     (TX_LIMIT_SAMPRATE_MIN)

#define STATUS_NOT_WAV_FILE     (3)
#define STATUS_FORMAT_ERROR     (2)
#define STATUS_FILE_OOM         (1)
#define STATUS_OPEN_SUCCEEDED   (0)

struct play_func_str file_play;

static struct {
    msresamp_crcf rsp;
    SNDFILE *fp;
    int file_format;
    uint32_t pair_cnt;
    float rsp_ratio;
    uint64_t dma_sendsize;
    float iq_maximum;
    float    rsp_maximum;
    uint32_t send_samp;
    uint32_t send_size;
    liquid_float_complex rsp_in_buf[TEMP_BUF_SIZE];
    liquid_float_complex rsp_out_buf[RSP_OUT_BUF_SIZE];
    int32_t gen_out_buf[RSP_OUT_BUF_SIZE];
    float load_progress;
    float load_step;
    uint8_t* play_buf;
    pthread_t handle;
    pthread_mutex_t data_mtx;
    bool is_running;
    bool is_exit;
    int status;
    set_tx_bytes tx_handle;
    struct timeval begin;
    struct timeval end;
    uint64_t total_send_time;
    bool is_send_buf_prepare;
    bool is_loaded;
    bool use_interpolator;
    char path_buf[100];
    float total_play_time;
    uint32_t start_offset;
    uint32_t stop_offset;
}play_data;

static void init(void) {
    log_debug("file play init\n");
    if (pthread_mutex_init(&play_data.data_mtx, NULL) != 0) {
       log_error("Can't init mutex!\n");
    }

    play_data.send_samp = TX_LIMIT_SAMPRATE_MAX;
}

static void lock(bool get) {
    if (get) {
        if (pthread_mutex_lock(&play_data.data_mtx)) {
            log_error("Can't get lock!\n");
        }
    } else {
        if (pthread_mutex_unlock(&play_data.data_mtx)) {
            log_error("Can't release lock!\n");
        }        
    }
}
static bool play_is_exit(void) {
    lock(true);
    bool ret = play_data.is_exit;
    lock(false);

    return ret;
}
static float play_samp_ratio(const SF_INFO* info) {
    play_data.send_samp = TX_LIMIT_SAMPRATE_MIN;

/*
    while (info->samplerate > play_data.send_samp) {
        play_data.send_samp += 100000;
        if (play_data.send_samp >= TX_LIMIT_SAMPRATE_MAX) {
            play_data.send_samp = TX_LIMIT_SAMPRATE_MAX;

            break;
        }
    }
*/
    if (info->samplerate > play_data.send_samp) {
        int remain = info->samplerate % TX_SAMPRATE_STEP;

        play_data.send_samp = (info->samplerate / TX_SAMPRATE_STEP) * TX_SAMPRATE_STEP;

        if (remain) {
            play_data.send_samp += TX_SAMPRATE_STEP;
        }

        if (play_data.send_samp >= TX_LIMIT_SAMPRATE_MAX) {
            play_data.send_samp = TX_LIMIT_SAMPRATE_MAX;
        }        
    }

    uint32_t gen_samp = play_data.send_samp;
    if (gen_samp <= TX_INTER_LIMIT_FREQ) {
        gen_samp /= TX_INTER;
        play_data.use_interpolator = true;
    } else {
        play_data.use_interpolator = false;
    }

    float ratio = gen_samp / (float)info->samplerate;

    log_debug("send samp = %u, ratio = %f, samplerate = %d, interpolator = %d\n", 
    play_data.send_samp, ratio, info->samplerate, play_data.use_interpolator);

    return ratio;
}

static uint32_t play_send_rate(void) {
    return play_data.send_samp;
}

static uint8_t play_open(file_load* load_par, 
                    uint8_t* play_buf, 
                    set_tx_bytes handle) {
    play_data.status = STATUS_OPEN_SUCCEEDED;

    static float history_start = 0;
    static float history_stop = 0;

    if (!strcmp(play_data.path_buf, load_par->path) && 
    (history_start == load_par->start && history_stop == load_par->stop) &&
    play_data.is_loaded) {
        play_data.load_progress = 100;

        goto quick_exit;
    }
    history_start = load_par->start;
    history_stop = load_par->stop;
    play_data.is_loaded = false;

    strncpy(play_data.path_buf, load_par->path, sizeof(play_data.path_buf));

    SF_INFO info = {0};

    play_data.fp = sf_open(load_par->path, SFM_READ, &info);

    if ((play_data.fp == NULL) || !(info.format & SF_FORMAT_WAV)) {
        log_warn("This isn't wav file!\n");

        play_data.status = STATUS_NOT_WAV_FILE;

        goto quick_exit;
    }

    play_data.file_format = info.format & 0xff;

    if ((info.channels != 2) 
    || !(play_data.file_format == SF_FORMAT_PCM_32 ||
         play_data.file_format == SF_FORMAT_FLOAT)) {
        log_warn("File format isn't supported!\n");

        sf_close(play_data.fp);

        play_data.status = STATUS_FORMAT_ERROR;

        goto quick_exit;
    }

    play_data.pair_cnt = sf_seek(play_data.fp, 0, SEEK_END);
    sf_seek(play_data.fp, 0, SEEK_SET);

    play_data.total_play_time = play_data.pair_cnt / (float)info.samplerate;
    play_data.start_offset = info.samplerate * load_par->start;
    play_data.stop_offset = info.samplerate * load_par->stop;

    uint32_t load_pair_cnt = (play_data.stop_offset - play_data.start_offset);
    // uint32_t file_size = play_data.pair_cnt * 4 * 2;
    uint32_t file_size = load_pair_cnt * 4 * 2;
    log_debug("file size = %d, total play time is %f\n", file_size, play_data.total_play_time);
    log_debug("start time = %f, stop time = %f, start offset = %d, stop offset = %d\n",
    load_par->start, load_par->stop, 
    play_data.start_offset, play_data.stop_offset);
    if (play_data.stop_offset > play_data.pair_cnt) {
        log_warn("offset is too large\n");

        sf_close(play_data.fp);

        play_data.status = STATUS_FILE_OOM;

        goto quick_exit;        
    }

    play_data.rsp_ratio = play_samp_ratio(&info);

    file_size *= play_data.rsp_ratio;
    play_data.dma_sendsize = file_size / 2;
    play_data.load_step = TEMP_BUF_SIZE / (float)load_pair_cnt / 3 * 100;

    log_debug("resample size = %d, dma send size = %llu, load step = %f\n", file_size, play_data.dma_sendsize, play_data.load_step);

    if (play_data.dma_sendsize > LIMIT_FILE_SIZE) {
        log_warn("File is too large\n");

        sf_close(play_data.fp);

        play_data.status = STATUS_FILE_OOM;

        goto quick_exit;
    }

    play_data.play_buf = play_buf;
    play_data.tx_handle = handle;

    play_data.total_send_time = play_data.dma_sendsize / 4 * 1000000 / play_data.send_samp;
    if (play_data.use_interpolator) {
        play_data.total_send_time *= TX_INTER;
    }
    play_data.load_progress = 0;

    log_debug("send total time(us) = %llu\n", play_data.total_send_time);

quick_exit:
    return play_data.status;
}
static float play_maximum_input(void) {
    sf_count_t ret = 0;
    float maximum = 0;
    
    sf_seek(play_data.fp, play_data.start_offset, SEEK_SET);

    uint32_t read_int_cnt = play_data.stop_offset - play_data.start_offset;
    uint32_t read_sum_cnt = read_int_cnt / TEMP_BUF_SIZE;
    if (read_int_cnt % TEMP_BUF_SIZE) {
        read_sum_cnt += 1;
    }
    uint32_t read_cnt = 0;

    if (play_data.file_format == SF_FORMAT_PCM_32) {
        int32_t buf[TEMP_BUF_SIZE * 2];
        int val = 0;
        while ((ret = sf_read_int(play_data.fp, buf, TEMP_BUF_SIZE * 2)) > 0) {
            maximum = buf[0];
            for (int i = 1; i < ret; ++i) {

                val = abs(buf[i]);
                if (maximum < val) {
                    maximum = val;
                }
            }
            if (play_is_exit()) {
                break;
            }

            lock(true);
            play_data.load_progress += play_data.load_step;
            lock(false);        

            if (++read_cnt >= read_sum_cnt) {
                break;
            }
        }
    } else {
        float buf[TEMP_BUF_SIZE * 2];
        float val = 0;
        while ((ret = sf_read_float(play_data.fp, buf, TEMP_BUF_SIZE * 2)) > 0) {
            maximum = buf[0];
            for (int i = 1; i < ret; ++i) {

                val = fabs(buf[i]);
                if (maximum < val) {
                    maximum = val;
                }
            }
            if (play_is_exit()) {
                break;
            }

            lock(true);
            play_data.load_progress += play_data.load_step;
            lock(false);        

            if (++read_cnt >= read_sum_cnt) {
                break;
            }
        }
    }

    return maximum;
}
static uint32_t play_resample(uint8_t* play_buf, float* maximum) {
    sf_seek(play_data.fp, play_data.start_offset, SEEK_SET);

    if (play_data.rsp) {
        msresamp_crcf_destroy(play_data.rsp);
    }

    play_data.rsp = msresamp_crcf_create(play_data.rsp_ratio, 90.0f);

    sf_count_t ret = 0;
    unsigned int num_written = 0;
    uint32_t cp_idx = 0;
    
    uint32_t read_int_cnt = play_data.stop_offset - play_data.start_offset;
    uint32_t read_sum_cnt = read_int_cnt / TEMP_BUF_SIZE;
    if (read_int_cnt % TEMP_BUF_SIZE) {
        read_sum_cnt += 1;
    }
    uint32_t read_cnt = 0;    
    while (1) {
        if (play_data.file_format == SF_FORMAT_PCM_32) {
            int32_t buf[TEMP_BUF_SIZE * 2];
            if ((ret = sf_read_int(play_data.fp, buf, TEMP_BUF_SIZE * 2)) <= 0) {
                break;
            }
            for (int i = 0; i < ret / 2; ++i) {
                play_data.rsp_in_buf[i] = buf[2 * i] / (float)play_data.iq_maximum +
                buf[2 * i + 1] / (float)play_data.iq_maximum * I;
            }            
        } else {
            float buf[TEMP_BUF_SIZE * 2];
            if ((ret = sf_read_float(play_data.fp, buf, TEMP_BUF_SIZE * 2)) <= 0) {
                break;
            }
            for (int i = 0; i < ret / 2; ++i) {
                play_data.rsp_in_buf[i] = buf[2 * i] / (float)play_data.iq_maximum +
                buf[2 * i + 1] / (float)play_data.iq_maximum * I;
            }            
        }

        if (play_is_exit()) {
            break;
        }

        msresamp_crcf_execute(play_data.rsp, 
                            play_data.rsp_in_buf, ret / 2, 
                            play_data.rsp_out_buf, &num_written);

        if (maximum) {
            for (int i = 0; i < num_written; ++i) {
                float real = fabs(crealf(play_data.rsp_out_buf[i]));
                float image = fabs(cimagf(play_data.rsp_out_buf[i]));

                if (*maximum < real) {
                    *maximum = real;
                }

                if (*maximum < image) {
                    *maximum = image;
                }
            }
        } else if (play_buf) {
            for (int i = 0; i < num_written; ++i) {
                float real = crealf(play_data.rsp_out_buf[i]);
                float image = cimagf(play_data.rsp_out_buf[i]);

                real /= play_data.rsp_maximum;
                image /= play_data.rsp_maximum;
#if __SIZEOF_POINTER__ == 8
                play_data.rsp_out_buf[i] = real + image * I;
#else
                int32_t i_val = real * TX_MODU_LEV_MAX;
                int32_t q_val = image * TX_MODU_LEV_MAX;
                play_data.gen_out_buf[i] =  (q_val << 20) | ((i_val << 4) & 0xffff);
#endif                                
            }
#if __SIZEOF_POINTER__ == 8            
            uint32_t cp_size = num_written * sizeof(liquid_float_complex);

            memcpy(play_buf + cp_idx, play_data.rsp_out_buf, cp_size);
#else
            uint32_t cp_size = num_written * sizeof(int32_t);

            memcpy(play_buf + cp_idx, play_data.gen_out_buf, cp_size);
#endif            
            cp_idx += cp_size;
        }

        lock(true);
        play_data.load_progress += play_data.load_step;
        if (play_data.load_progress > 99) {
            play_data.load_progress = 99;
        }
        lock(false);

        if (++read_cnt >= read_sum_cnt) {
            break;
        }        
    }

    lock(true);
    play_data.send_size = cp_idx;
    lock(false);

    return cp_idx;
}

static void play_normalization(void) {
    play_data.iq_maximum = play_maximum_input();

    log_debug("get iq maximum = %f\n", play_data.iq_maximum);

    // get resample maximum first
    play_data.rsp_maximum = 0;

    play_resample(NULL, &play_data.rsp_maximum);

    log_debug("get rsp maximum = %f\n", play_data.rsp_maximum);
}

static uint32_t play_resample_out(uint8_t* play_buf) {
    uint32_t size = play_resample(play_buf, NULL);
    sf_close(play_data.fp);

    if (play_is_exit()) {
        return 0;
    }

    lock(true);
    play_data.load_progress = 100;
    play_data.is_loaded = true;
    lock(false);

    return size;
}

static int8_t play_progress(void) {

    lock(true);
    int8_t ret = play_data.load_progress;
    log_debug("return progress: %d\n", ret);
    lock(false);

    return ret;
}

static bool play_is_load_finished(void) {
    lock(true);
    bool ret = play_data.is_loaded;
    lock(false);

    return ret;
}

static void* thread_handle(void *parameter) {

    lock(true);
    play_data.is_loaded = false;
    play_data.is_running = true;
    play_data.is_exit = false;
    lock(false);

    play_normalization();
    play_resample_out(play_data.play_buf);

    lock(true);
    play_data.is_running = false;
    play_data.is_exit = true;    
    lock(false);

    log_debug("end of thread!\n");

    if (play_data.tx_handle) {
        play_data.tx_handle(file_play.send_size());
    }

    return 0;
}

static void play_separate_handle(void) {
    if (play_data.is_send_buf_prepare && !play_data.is_loaded) {
        if (pthread_create(&play_data.handle, NULL, thread_handle, NULL) != 0) {
            log_error("Can't create thread!\n");
        }

        if (pthread_detach(play_data.handle) != 0) {
            log_error("Can't detech thread!\n");
        
        }
    } else {
        if (!play_data.is_send_buf_prepare) {
            log_error("Send buffer isn't prepared!\n");
        } else {
            log_warn("This file has been loaded!\n");
        }
    }
}

static bool play_is_running(void) {

    lock(true);
    bool ret = play_data.is_running;
    lock(false);

    return ret;
}

static void play_stop(void) {
    if (play_is_running()) {
        lock(true);
        play_data.is_exit = true;   
        lock(false);

        while (play_is_running()) {
            usleep(10000);
        }
    }
}

static void play_clear_flag(void) {
    play_data.is_loaded = false;
}

static uint32_t play_send_size(void) {

    lock(true);
    uint32_t ret = play_data.send_size;
    lock(false);

    return ret;
}

static uint8_t play_status(void) {
    lock(true);
    uint8_t ret = play_data.status;
    lock(false);

    return ret;
}

static bool play_use_interpolator(void) {
    return play_data.use_interpolator;
}

static void play_start(void) {
    gettimeofday(&play_data.begin, NULL);
}
static int8_t play_tx_progress(void) {
    gettimeofday(&play_data.end, NULL);

    uint64_t elaspe = (1000000 * (play_data.end.tv_sec - play_data.begin.tv_sec) 
    + play_data.end.tv_usec - play_data.begin.tv_usec);

    uint64_t remain = elaspe % play_data.total_send_time;

    return (remain * 100 / play_data.total_send_time);
}

static void file_play_send_buffer_prepare(bool prepare) {
    play_data.is_send_buf_prepare = prepare;
    play_data.is_loaded = false;
}

void file_play_str_init(void) {
    init();

    file_play.open = play_open;
    file_play.send_rate = play_send_rate;
    file_play.progress = play_progress;
    file_play.separate_handle = play_separate_handle;
    file_play.send_size = play_send_size;
    file_play.stop = play_stop;
    file_play.status = play_status;
    file_play.start = play_start;
    file_play.tx_progress = play_tx_progress;
    file_play.send_buffer_prepare = file_play_send_buffer_prepare;
    file_play.is_load_finished = play_is_load_finished;
    file_play.clear_flag = play_clear_flag;
    file_play.use_interpolator = play_use_interpolator;
}