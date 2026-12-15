#ifndef KC908_PICKER_RESUME_H
#define KC908_PICKER_RESUME_H
#include <unistd.h>

#define KC908_RESUME_PATH "/run/key-live/resume-spectrum"

static int picker_resumed;

static int initial_work_mode(int saved)
{
    picker_resumed = unlink(KC908_RESUME_PATH) == 0;
    return picker_resumed ? SPECTRUM : saved;
}

static int shutdown_work_mode(int current, int previous, int saved)
{
    const int active = current == CONFIG ? previous : current;
    return picker_resumed && active == SPECTRUM ? saved : active;
}
#endif
