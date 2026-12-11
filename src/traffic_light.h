#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

#include <stdbool.h>

typedef enum {
    NS_GREEN,
    NS_YELLOW,
    EW_GREEN,
    EW_YELLOW,
    PEDESTRIAN,
    EMERGENCY,
    NIGHT
} TrafficState;

typedef struct {
    bool ns_red;
    bool ns_yellow;
    bool ns_green;
    bool ew_red;
    bool ew_yellow;
    bool ew_green;
    bool pedestrian_walk;
    bool warning;
} TrafficOutputs;

void traffic_light_init(void);
void traffic_light_update(unsigned int elapsed_ms,
                          bool pedestrian_request,
                          bool emergency_detected,
                          bool night_mode);
TrafficState traffic_light_get_state(void);
TrafficOutputs traffic_light_get_outputs(void);
const char *traffic_light_state_name(TrafficState state);

#endif
