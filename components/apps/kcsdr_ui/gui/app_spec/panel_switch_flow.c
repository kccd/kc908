#include <errno.h>
#include "panel_switch_flow.h"

struct kc908_switch_result kc908_run_switch(void *ctx, kc908_switch_callback act)
{
    static const enum kc908_switch_step order[] = {
        KC908_SWITCH_PREFLIGHT, KC908_SWITCH_STOP_CAPTURE, KC908_SWITCH_STOP_DISPLAY,
        KC908_SWITCH_PAUSE_IRQS, KC908_SWITCH_CONFIRM_NO_PL_ACCESS,
        KC908_SWITCH_CONFIGURE, KC908_SWITCH_VERIFY_TARGET, KC908_SWITCH_RESUME_TARGET,
        KC908_SWITCH_WAIT_FRESH_FRAME
    };
    struct kc908_switch_result r = { KC908_SWITCH_PREFLIGHT, -EINVAL, 0, 0 };
    unsigned i;

    if (!act)
        return r;
    for (i = 0; i < sizeof(order) / sizeof(order[0]); ++i) {
        r.step = order[i];
        if (r.step == KC908_SWITCH_CONFIGURE)
            r.configuration_attempted = 1;
        r.error = act(ctx, r.step);
        if (r.error) {
            if (r.configuration_attempted)
                r.recovery_error = act(ctx, KC908_SWITCH_KEEP_ISOLATED);
            else if (r.step != KC908_SWITCH_PREFLIGHT)
                r.recovery_error = act(ctx, KC908_SWITCH_RESUME_ORIGINAL);
            return r;
        }
    }
    r.step = KC908_SWITCH_FINISHED;
    return r;
}
