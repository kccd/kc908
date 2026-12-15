#ifndef FILE_PLAY_H_
#define FILE_PLAY_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    char path[100];
    float start;
    float stop;
}file_load;

typedef void(*set_tx_bytes)(uint32_t bytes);

struct play_func_str {
    uint8_t (*open)(file_load* load_par, 
                    uint8_t* play_buf, 
                    set_tx_bytes handle);
    void (*separate_handle)(void);
    uint32_t (*send_rate)(void);
    int8_t (*progress)(void);
    uint32_t (*send_size)(void);
    void (*stop)(void);
    uint8_t (*status)(void);
    void (*start)(void);
    int8_t (*tx_progress)(void);
    void (*send_buffer_prepare)(bool prepare);
    bool (*is_load_finished)(void);
    void (*clear_flag)(void);
    bool (*use_interpolator)(void);
};

extern struct play_func_str file_play;

extern void file_play_str_init(void);

#endif // FILE_PLAY_H_