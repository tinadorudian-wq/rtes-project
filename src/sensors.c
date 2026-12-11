#include "sensors.h"

static volatile bool pedestrian_event = false;
static volatile bool emergency_event = false;
static volatile bool night_mode_enabled = false;

void sensors_init(void)
{
    pedestrian_event = false;
    emergency_event = false;
    night_mode_enabled = false;
}

SensorData sensors_read(void)
{
    SensorData data;

    data.pedestrian_request = pedestrian_event;
    data.emergency_detected = emergency_event;
    data.night_mode = night_mode_enabled;

    pedestrian_event = false;
    emergency_event = false;

    return data;
}

void pedestrian_isr(void)
{
    pedestrian_event = true;
}

void emergency_isr(void)
{
    emergency_event = true;
}

void night_mode_isr(bool enabled)
{
    night_mode_enabled = enabled;
}
