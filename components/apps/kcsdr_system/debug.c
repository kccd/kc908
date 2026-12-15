#include <errno.h>
#include <stdbool.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "debug.h"
#include <unistd.h>
#include <execinfo.h>
#include <assert.h>
#include <pthread.h>

const char *errorTable[] =
{
"no error ^_^",
"Operation not permitted",
"No such file or directory",
"No such process",
"Interrupted system call",
"I/O error",
"No such device or address",
"Argument list too long",
"Exec format error",
"Bad file number",
"No child processes",
"Try again",
"Out of memory",
"Permission denied",
"Bad address",
"Block device required",
"Device or resource busy",
"File exists",
"Cross-device link",
"No such device",
"Not a directory",
"Is a directory",
"Invalid argument",
"File table overflow",
"Too many open files",
"Not a typewriter",
"Text file busy",
"File too large",
"No space left on device",
"Illegal seek",
"Read-only file system",
"Too many links",
"Broken pipe",
"Math argument out of domain of func",
"Math result not representable",
"Invalid system call number ",
"Directory not empty ",
"Too many symbolic links encountered ",
"Operation would block ",
"No message of desired type ",
"Identifier removed ",
"Channel number out of range ",
"Level 2 not synchronized ",
"Level 3 halted ",
"Level 3 reset ",
"Link number out of range ",
"Protocol driver not attached ",
"No CSI structure available ",
"Level 2 halted ",
"Invalid exchange ",
"Invalid request descriptor ",
"Exchange full ",
"No anode ",
"Invalid request code ",
"Invalid slot ",
"Bad font file format ",
"Device not a stream ",
"No data available ",
"Timer expired ",
"Out of streams resources ",
"Machine is not on the network ",
"Package not installed ",
"Object is remote ",
"Link has been severed ",
"Advertise error ",
"Srmount error ",
"Communication error on send ",
"Protocol error ",
"Multihop attempted ",
"RFS specific error ",
"Not a data message ",
"Value too large for defined data type ",
"Name not unique on network ",
"File descriptor in bad state ",
"Remote address changed ",
"Can not access a needed shared library ",
"Accessing a corrupted shared library ",
".lib section in a.out corrupted ",
"Attempting to link in too many shared libraries ",
"Cannot exec a shared library directly ",
"Illegal byte sequence ",
"Interrupted system call should be restarted ",
"Streams pipe error ",
"Too many users ",
"Socket operation on non-socket ",
"Destination address required ",
"Message too long ",
"Protocol wrong type for socket ",
"Protocol not available ",
"Protocol not supported ",
"Socket type not supported ",
"Operation not supported on transport endpoint ",
"Protocol family not supported ",
"Address family not supported by protocol ",
"Address already in use ",
"Cannot assign requested address ",
"Network is down ",
"Network is unreachable ",
"Network dropped connection because of reset ",
"Software caused connection abort ",
"Connection reset by peer ",
"No buffer space available ",
"Transport endpoint is already connected ",
"Transport endpoint is not connected ",
"Cannot send after transport endpoint shutdown ",
"Too many references: cannot splice ",
"Connection timed out ",
"Connection refused ",
"Host is down ",
"No route to host ",
"Operation already in progress ",
"Operation now in progress ",
"Stale file handle ",
"Structure needs cleaning ",
"Not a XENIX named type file ",
"No XENIX semaphores available ",
"Is a named type file ",
"Remote I/O error ",
"Quota exceeded ",
"No medium found ",
"Wrong medium type ",
"Operation Canceled ",
"Required key not available ",
"Key has expired ",
"Key has been revoked ",
"Key was rejected by service ",
"Owner died ",
"State not recoverable ",
"Operation not possible due to RF-kill ",
"Memory page has hardware error ",
};
const char * errorGet(int error)
{
    return errorTable[error];
}
static int fd;
void kernel_buf_init(void)
{
    if((fd = open("/dev/kmsg", O_WRONLY)) < 0)
    {
        perror("can not open kernel message:");
    }
}
#define BUF_SIZE  (500)
char buf[BUF_SIZE];
void kernel_print(const char *fmt, ...)
{
    va_list ap;
    int n;

    va_start(ap, fmt);
    n = vsnprintf(buf, BUF_SIZE, fmt, ap);
    va_end(ap);
    write(fd, buf, n);
}
void print_stack(void)
{
    int j,nptrs;
    void *buffer[BUF_SIZE];
    char **strings;

    nptrs = backtrace(buffer, BUF_SIZE);
    // printf("\n***** %d addressed ******\n", nptrs);
    strings = backtrace_symbols(buffer, nptrs);
    if(strings == NULL)
    {
        perror("backstrace_symbols:");
        return;
    }
    for(j = 0; j < nptrs; j++)
    {
        printf("%s\n", strings[j]);
    }
    free(strings);
    // printf("******************************\n");
}

static pthread_mutexattr_t attr;
pthread_mutexattr_t mutex_robust(void)
{
    pthread_mutexattr_init(&attr);
    pthread_mutexattr_setrobust(&attr, PTHREAD_MUTEX_ROBUST);

    return attr;
}
void mutex_get(pthread_mutex_t *mtx)
{
    if(pthread_mutex_lock(mtx) == EOWNERDEAD){
        log_warn("another thread exit before mutex release!\n");
        if(pthread_mutex_consistent(mtx)){
            log_error("pthread_mutex_consistent failed!\n");
        }
    }
}

#define MAX_CALLBACKS       32
#define POS_FILE_NAME_LEN   (50)

typedef struct {
    log_LogFn fn;
    void *udata;
    int level;
    char *pos_path;
} Callback;

static struct {
    bool isOpen;
    void *udata;
    log_LockFn lock;
    int level;
    bool quiet;
    Callback callbacks[MAX_CALLBACKS];
    uint32_t file_limit;
} L;


static const char *level_strings[] = 
{
    "TRACE", "DEBUG", "INFO", "WARN", "ERROR", "FATAL"
};

#ifdef LOG_USE_COLOR
static const char *level_colors[] = 
{
    "\x1b[94m", "\x1b[36m", "\x1b[32m", "\x1b[33m", "\x1b[31m", "\x1b[35m"
};
#endif


static void stdout_callback(log_Event *ev) 
{
    char buf[50];
    buf[strftime(buf, sizeof(buf), "%H:%M:%S", ev->time)] = '\0';
#ifdef LOG_USE_COLOR
    fprintf(
    ev->udata, "%s %s%-5s\x1b[0m \x1b[90m%s:%d:\x1b[0m ",
    buf, level_colors[ev->level], level_strings[ev->level],
    ev->file, ev->line);
#else
    fprintf(
    ev->udata, "%s %-5s %s:%d: ",
    buf, level_strings[ev->level], ev->file, ev->line);
#endif
    vfprintf(ev->udata, ev->fmt, ev->ap);
    fprintf(ev->udata, "\n");
    fflush(ev->udata);
}


static void file_callback(log_Event *ev) 
{
    char buf[120];

    if((ev->limit) && (ftell(ev->udata) > ev->limit))
    {
        rewind(ev->udata);
    }

  buf[strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", ev->time)] = '\0';
  fprintf(
    ev->udata, "%s %-5s %s:%d: ",
    buf, level_strings[ev->level], ev->file, ev->line);
    vfprintf(ev->udata, ev->fmt, ev->ap);
    fprintf(ev->udata, "\n");
    fflush(ev->udata);
}


static void lock(void)   
{
    if (L.lock) { L.lock(true, L.udata); }
}


static void unlock(void) 
{
    if (L.lock) { L.lock(false, L.udata); }
}


void log_set_lock(log_LockFn fn, void *udata) 
{
    L.lock = fn;
    L.udata = udata;
}


void log_set_level(int level) 
{
    L.level = level;
}


void log_set_quiet(bool enable) 
{
    L.quiet = enable;
}


int log_add_callback(log_LogFn fn, void *udata, int level, char *pos) 
{
    for (int i = 0; i < MAX_CALLBACKS; i++) {
        if (!L.callbacks[i].fn) {
            L.callbacks[i] = (Callback) { fn, udata, level , pos};
            return 0;
        }
    }
    return -1;
}


int log_add_fp(const char *path, int level) 
{

    FILE *fp = fopen(path, "r+");
    if(!fp)
    {
        fp = fopen(path, "w");
        if(!fp)
        {
            printf("can't open file: %s\n", path);
            return -1;
        }
    }
    //get the position of log which it was saved last time
    long off = 0;
    char *pos_buf = (char *)malloc(POS_FILE_NAME_LEN);
    assert(pos_buf);

    snprintf(pos_buf, POS_FILE_NAME_LEN, "%s.pos", path);
    FILE *fpos = fopen(pos_buf, "r");
    if(fpos)
    {
        fread(&off, sizeof(off), 1, fpos);
        fclose(fpos);

    }

    fseek(fp, off, SEEK_CUR);

    return log_add_callback(file_callback, fp, level, pos_buf);
}


static void init_event(log_Event *ev, void *udata) 
{
    if (!ev->time) {
        time_t t = time(NULL);
        ev->time = localtime(&t);
    }
    ev->udata = udata;
}


void log_log(int level, const char *file, int line, const char *fmt, ...) 
{
#ifdef LOG_ENABLE    
    log_Event ev = {
        .fmt   = fmt,
        .file  = file,
        .line  = line,
        .level = level,
    };

    lock();
    if(L.isOpen)
    {
        if (!L.quiet && level >= L.level) {
            init_event(&ev, stderr);
            va_start(ev.ap, fmt);
            stdout_callback(&ev);
            va_end(ev.ap);
        }

        for (int i = 0; i < MAX_CALLBACKS && L.callbacks[i].fn; i++) {
            Callback *cb = &L.callbacks[i];
            if (level >= cb->level) {
                init_event(&ev, cb->udata);
                va_start(ev.ap, fmt);
                ev.limit = L.file_limit;
                cb->fn(&ev);
                va_end(ev.ap);
            }
        }
    }

    unlock();
#endif    
}

void log_set_file_limit(uint32_t limit)
{
    L.file_limit = limit;
}

void log_close(void)
{
    lock();

    for (int i = 0; i < MAX_CALLBACKS && L.callbacks[i].fn; i++) {
        Callback *cb = &L.callbacks[i];
        FILE *fp = (FILE *)cb->udata;
        long off = ftell(fp);
        fclose(fp);

        fp = fopen(cb->pos_path, "w");
        if(fp)
        {
        fwrite(&off, sizeof(off), 1, fp);
        fclose(fp);
        }
        else
        {
            printf("error: Can't open file: %s\n", cb->pos_path);
        }
        if(cb->pos_path)
        {
            free(cb->pos_path);
        }
        L.callbacks[i].fn = NULL;
    }
    L.isOpen = false;

    unlock();
}
void log_open(void)
{
    L.isOpen = true;
}

void reopen_log_file(void) {
    log_open();
#ifdef CONFIG_ENABLE_DEBUG
    bool is_quiet = false;
    int log_lev = LOG_TRACE;
#else
    bool is_quiet = true;
    int log_lev = LOG_ERROR;
#endif

    log_set_file_limit(1024 * 102400);
    log_add_fp(LOG_FILE_PATH, log_lev);
    log_set_quiet(is_quiet);
    log_set_level(log_lev);
}