/* One-shot, local FPGA Test acceptance worker. */
#define _GNU_SOURCE
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/un.h>
#include <unistd.h>
#include "panel_switch_ipc.h"

static void expire(int sig) { (void)sig; }

int main(int argc, char **argv)
{
    struct sockaddr_un addr = { .sun_family = AF_UNIX, .sun_path = KC908_SWITCH_SOCKET };
    struct sigaction sa = { .sa_handler = expire };
    struct timeval t = { 3, 0 };
    struct ucred peer;
    socklen_t len = sizeof(peer);
    const char ack[] = "ACK 0 -115 0 0\n"; /* accepted, not yet configured */
    char request[64], *end;
    int listener, fd;
    long allowed, window = 180;

    if (argc != 2 && argc != 3) return 2;
    allowed = strtol(argv[1], &end, 10);
    if (*end || allowed <= 1) return 2;
    if (argc == 3) {
        window = strtol(argv[2], &end, 10);
        if (*end || window < 0 || window > 1200) return 2;
    }
    umask(077);
    setbuf(stdout, NULL);
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGALRM, &sa, NULL)) return 1;
    listener = socket(AF_UNIX, SOCK_SEQPACKET | SOCK_CLOEXEC, 0);
    if (listener < 0 || bind(listener, (struct sockaddr *)&addr, sizeof(addr))) return 1;
    if (listen(listener, 1)) { unlink(addr.sun_path); return 1; }
    printf("KEY-LIVE READY window=%ld seconds\n", window);
    alarm((unsigned int)window);
    fd = accept(listener, NULL, NULL);
    int accept_error = errno;
    alarm(0);
    close(listener);
    unlink(addr.sun_path);
    if (fd < 0) {
        if (accept_error == EINTR) puts("KEY-LIVE EXPIRED before request");
        else { errno = accept_error; perror("KEY-LIVE accept"); }
        return 1;
    }
    if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof(t)) ||
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &t, sizeof(t)) ||
        getsockopt(fd, SOL_SOCKET, SO_PEERCRED, &peer, &len) || peer.uid != 0 ||
        peer.pid != allowed ||
        recv(fd, request, sizeof(request), MSG_TRUNC) != sizeof(KC908_SWITCH_REQUEST) - 1 ||
        memcmp(request, KC908_SWITCH_REQUEST, sizeof(KC908_SWITCH_REQUEST) - 1) ||
        send(fd, ack, sizeof(ack) - 1, MSG_NOSIGNAL) != sizeof(ack) - 1) {
        close(fd);
        puts("KEY-LIVE request rejected");
        return 1;
    }
    close(fd);
    printf("KEY-LIVE accepted pid=%ld\n", allowed);
    execl("/bin/sh", "sh", "/run/key-live/switch.sh", argv[1], (char *)NULL);
    perror("KEY-LIVE exec");
    return 1;
}
