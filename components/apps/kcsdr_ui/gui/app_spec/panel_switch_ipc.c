#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/un.h>
#include <unistd.h>
#include "panel_switch_ipc.h"

static int set_limits(int fd, int seconds)
{
    struct timeval limit = { seconds, 0 };
    if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &limit, sizeof(limit)) ||
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &limit, sizeof(limit)))
        return -errno;
    return 0;
}

int kc908_switch_exchange(const char *path, struct kc908_switch_result *reply)
{
    struct sockaddr_un address = { .sun_family = AF_UNIX };
    int fd, rc, step, attempted, used;
    char buf[96];
    ssize_t n;

    if (!path || !reply || strlen(path) >= sizeof(address.sun_path))
        return -EINVAL;
    strcpy(address.sun_path, path);
    fd = socket(AF_UNIX, SOCK_SEQPACKET | SOCK_CLOEXEC, 0);
    if (fd < 0) return -errno;
    rc = set_limits(fd, 20);
    if (rc) goto out;
    if (connect(fd, (struct sockaddr *)&address, sizeof(address))) {
        rc = -errno;
        goto out;
    }
    n = send(fd, KC908_SWITCH_REQUEST, sizeof(KC908_SWITCH_REQUEST) - 1, MSG_NOSIGNAL);
    if (n != (ssize_t)(sizeof(KC908_SWITCH_REQUEST) - 1)) {
        rc = n < 0 ? -errno : -EIO;
        goto out;
    }
    n = recv(fd, buf, sizeof(buf) - 1, MSG_TRUNC);
    if (n <= 0 || n >= (ssize_t)sizeof(buf)) {
        rc = n < 0 ? -errno : -EPROTO;
        goto out;
    }
    buf[n] = 0;
    used = 0;
    if (sscanf(buf, "ACK %d %d %d %d\n%n", &step, &reply->error,
               &reply->recovery_error, &attempted, &used) != 4 || used != n ||
        step < KC908_SWITCH_PREFLIGHT || step > KC908_SWITCH_FINISHED ||
        (attempted != 0 && attempted != 1)) {
        rc = -EPROTO;
        goto out;
    }
    reply->step = (enum kc908_switch_step)step;
    reply->configuration_attempted = attempted;
    rc = 0;
out:
    close(fd);
    return rc;
}

int kc908_switch_serve_peer(int fd, void *ctx, kc908_switch_callback worker)
{
    struct ucred peer;
    socklen_t size = sizeof(peer);
    struct kc908_switch_result reply = { KC908_SWITCH_PREFLIGHT, -EPERM, 0, 0 };
    char request[sizeof(KC908_SWITCH_REQUEST)], response[96];
    ssize_t n;
    int len, rc = set_limits(fd, 2);

    if (rc) return rc;
    /* Drain the one request before replying, including on rejection. */
    n = recv(fd, request, sizeof(request), MSG_TRUNC);
    if (n <= 0) return n < 0 ? -errno : -EPROTO;
    if (!getsockopt(fd, SOL_SOCKET, SO_PEERCRED, &peer, &size) &&
        size == sizeof(peer) && peer.uid == 0) {
        if (n != (ssize_t)(sizeof(KC908_SWITCH_REQUEST) - 1) ||
            memcmp(request, KC908_SWITCH_REQUEST, sizeof(KC908_SWITCH_REQUEST) - 1))
            reply.error = -EPROTO;
        else if (!worker)
            reply.error = -EOPNOTSUPP;
        else
            reply = kc908_run_switch(ctx, worker);
    }
    len = snprintf(response, sizeof(response), "ACK %d %d %d %d\n", reply.step,
                   reply.error, reply.recovery_error, reply.configuration_attempted);
    n = send(fd, response, len, MSG_NOSIGNAL);
    return n == len ? 0 : n < 0 ? -errno : -EIO;
}
