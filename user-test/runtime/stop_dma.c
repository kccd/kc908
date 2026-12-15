/* Stop both capture streams before the runtime FPGA switch. */
#include <fcntl.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

struct dma_set {
    unsigned int command;
    unsigned int value;
};

typedef char check_stop_abi[sizeof(struct dma_set) == 8 &&
    _IOW(0, 0, unsigned long) == 0x40040000UL ? 1 : -1];

int main(void)
{
    const char *paths[] = {"/dev/dma_fft_get", "/dev/dma_demodu_get"};
    for (unsigned int i = 0; i < sizeof(paths) / sizeof(paths[0]); ++i) {
        struct dma_set stop = {1, 0};
        int fd = open(paths[i], O_RDWR);
        if (fd < 0) {
            perror(paths[i]);
            return 1;
        }
        if (ioctl(fd, _IOW(0, 0, unsigned long), &stop) != 0) {
            perror(paths[i]);
            close(fd);
            return 1;
        }
        close(fd);
        puts(paths[i]);
    }
    return 0;
}
