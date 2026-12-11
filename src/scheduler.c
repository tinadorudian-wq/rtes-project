#include "scheduler.h"

#define MAX_TASKS 8

static SchedulerTask tasks[MAX_TASKS];
static unsigned int task_count = 0;

void scheduler_init(void)
{
    task_count = 0;
}

int scheduler_add_task(TaskFunction function, unsigned int period_ms)
{
    if (function == 0 || period_ms == 0 || task_count >= MAX_TASKS) {
        return -1;
    }

    tasks[task_count].function = function;
    tasks[task_count].period_ms = period_ms;
    tasks[task_count].elapsed_ms = 0;
    task_count++;

    return 0;
}

void scheduler_tick(unsigned int elapsed_ms)
{
    for (unsigned int i = 0; i < task_count; i++) {
        tasks[i].elapsed_ms += elapsed_ms;
    }
}

void scheduler_run(void)
{
    for (unsigned int i = 0; i < task_count; i++) {
        if (tasks[i].elapsed_ms >= tasks[i].period_ms) {
            tasks[i].elapsed_ms %= tasks[i].period_ms;
            tasks[i].function();
        }
    }
}
