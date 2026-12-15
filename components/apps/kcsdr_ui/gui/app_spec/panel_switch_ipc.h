#ifndef KC908_PANEL_SWITCH_IPC_H
#define KC908_PANEL_SWITCH_IPC_H

/* One fixed request and one result per connected local socket. */
#define KC908_SWITCH_SOCKET "/run/kc908-switch.sock"
#define KC908_SWITCH_REQUEST "HX9508-PLAIN\n"

#include "panel_switch_flow.h"

int kc908_switch_exchange(const char *path, struct kc908_switch_result *reply);
int kc908_switch_serve_peer(int fd, void *ctx, kc908_switch_callback worker);

#endif
