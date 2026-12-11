#include <stdio.h>
#include "src/sensors.h"
#include "src/traffic_light.h"
#include "src/scheduler.h"

#define TICK_INTERVAL_MS 10U
#define SIMULATION_DURATION_MS 30000U

static void sensor_task(void)
{
    /* Sensor events are collected by the sensor module. */
}

static void control_task(void)
{
    SensorData sensors = sensors_read();

    traffic_light_update(
        100U,
        sensors.pedestrian_request,
        sensors.emergency_detected,
        sensors.night_mode
    );

    printf("Current state: %s\n",
           traffic_light_state_name(traffic_light_get_state()));
}

static void monitor_task(void)
{
    TrafficOutputs output = traffic_light_get_outputs();

    if (output.ns_green && output.ew_green) {
        printf("SAFETY ERROR: Both roads are green!\n");
    }
}

int main(void)
{
    sensors_init();
    traffic_light_init();
    scheduler_init();

    scheduler_add_task(sensor_task, 50U);
    scheduler_add_task(control_task, 100U);
    scheduler_add_task(monitor_task, 500U);

    for (unsigned int time = 0;
         time < SIMULATION_DURATION_MS;
         time += TICK_INTERVAL_MS) {

        if (time == 5000U) {
            pedestrian_isr();
        }

        if (time == 15000U) {
            emergency_isr();
        }

        if (time == 25000U) {
            night_mode_isr(true);
        }

        scheduler_tick(TICK_INTERVAL_MS);
        scheduler_run();
    }

    printf("Simulation completed.\n");
    return 0;
}
