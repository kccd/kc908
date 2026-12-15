/* Test helper: replay the KC908 U-Boot reset GPIO init after a full PL load.
 * Run only after new PCAP DONE and before binding any PL clients. */
#define _DEFAULT_SOURCE
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

static int property(const char *path, const unsigned char *expected, size_t size)
{
    unsigned char buf[32];
    size_t i;
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    size_t n = fread(buf, 1, sizeof(buf), f);
    int err = ferror(f);
    if (fclose(f)) err = 1;
    if (err || n != size) return -1;
    for (i = 0; i < size; ++i)
        if (buf[i] != expected[i]) return -1;
    return 0;
}

int main(void)
{
    static const unsigned char reg[] = {0x41, 0x20, 0, 0, 0, 1, 0, 0};
    static const unsigned char compatible[] = "xlnx,pl-rst";
    static const unsigned char done[] = "1\n";
    const char *node = "/sys/firmware/devicetree/base/amba_pl/gpio@41200000/";
    char path[128];

    setbuf(stdout, NULL);
    snprintf(path, sizeof(path), "%sreg", node);
    if (property(path, reg, sizeof(reg))) return 2;
    snprintf(path, sizeof(path), "%scompatible", node);
    if (property(path, compatible, sizeof(compatible)) ||
        property("/sys/bus/platform/devices/f8007000.devcfg/prog_done", done, sizeof(done) - 1))
        return 2;
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (fd < 0) { perror("reset GPIO open"); return 1; }
    void *mapped = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x41200000);
    close(fd);
    if (mapped == MAP_FAILED) { perror("reset GPIO mmap"); return 1; }
    volatile uint32_t *gpio = mapped;
    puts("HX-RESET-GPIO direction and assert");
    gpio[1] = 0;
    gpio[0] = 0;
    __sync_synchronize();
    usleep(1000);
    gpio[0] = UINT32_MAX;
    __sync_synchronize();
    uint32_t data = gpio[0], direction = gpio[1];
    munmap(mapped, 4096);
    printf("HX-RESET-GPIO released data=%08x direction=%08x\n", data, direction);
    /* Only report sampled state; peripheral probe is the actual confirmation. */
    return direction != 0;
}
