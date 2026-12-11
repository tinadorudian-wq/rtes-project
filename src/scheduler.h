#ifndef SCHEDULER_H
#define SCHEDULER_H

typedef void (*TaskFunction)(void);

typedef struct {
    TaskFunction function;
    unsigned int period_ms;
    unsigned int elapsed_ms;
} SchedulerTask;

void scheduler_init(void);
int scheduler_add_task(TaskFunction function, unsigned int period_ms);
void scheduler_tick(unsigned int elapsed_ms);
void scheduler_run(void);

#endif
