#ifndef SENSORS_H
#define SENSORS_H

#include <stdbool.h>

typedef struct {
    bool pedestrian_request;
    bool emergency_detected;
    bool night_mode;
} SensorData;

void sensors_init(void);
SensorData sensors_read(void);

void pedestrian_isr(void);
void emergency_isr(void);
void night_mode_isr(bool enabled);

#endif
