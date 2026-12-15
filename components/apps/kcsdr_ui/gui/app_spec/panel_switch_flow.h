#ifndef KC908_PANEL_SWITCH_FLOW_H
#define KC908_PANEL_SWITCH_FLOW_H

/* Run from the backend worker, while holding its exclusive hardware lease.
 * Each callback must finish the named operation or return a negative error.
 * The test frontend must never call the configuration device itself. */
enum kc908_switch_step {
    KC908_SWITCH_PREFLIGHT,
    KC908_SWITCH_STOP_CAPTURE,
    KC908_SWITCH_STOP_DISPLAY,
    KC908_SWITCH_PAUSE_IRQS,
    KC908_SWITCH_CONFIRM_NO_PL_ACCESS,
    KC908_SWITCH_CONFIGURE,
    KC908_SWITCH_VERIFY_TARGET,
    KC908_SWITCH_RESUME_TARGET,
    KC908_SWITCH_WAIT_FRESH_FRAME,
    KC908_SWITCH_RESUME_ORIGINAL,
    KC908_SWITCH_KEEP_ISOLATED,
    KC908_SWITCH_FINISHED
};

struct kc908_switch_result {
    enum kc908_switch_step step;
    int error;
    int recovery_error;
    int configuration_attempted;
};

typedef int (*kc908_switch_callback)(void *, enum kc908_switch_step);

struct kc908_switch_result kc908_run_switch(void *ctx, kc908_switch_callback act);

#endif
