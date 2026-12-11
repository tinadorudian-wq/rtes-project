#include "traffic_light.h"

#define GREEN_DURATION       10000U
#define YELLOW_DURATION       3000U
#define PEDESTRIAN_DURATION   5000U
#define EMERGENCY_DURATION   10000U

static TrafficState current_state = NS_GREEN;
static TrafficOutputs outputs;
static unsigned int state_elapsed = 0;
static bool pedestrian_pending = false;
static bool emergency_active = false;

static void set_all_red(void)
{
    outputs.ns_red = true;
    outputs.ns_yellow = false;
    outputs.ns_green = false;

    outputs.ew_red = true;
    outputs.ew_yellow = false;
    outputs.ew_green = false;

    outputs.pedestrian_walk = false;
    outputs.warning = false;
}

static void enter_state(TrafficState state)
{
    current_state = state;
    state_elapsed = 0;
    set_all_red();

    switch (state) {
        case NS_GREEN:
            outputs.ns_red = false;
            outputs.ns_green = true;
            break;

        case NS_YELLOW:
            outputs.ns_red = false;
            outputs.ns_yellow = true;
            break;

        case EW_GREEN:
            outputs.ew_red = false;
            outputs.ew_green = true;
            break;

        case EW_YELLOW:
            outputs.ew_red = false;
            outputs.ew_yellow = true;
            break;

        case PEDESTRIAN:
            outputs.pedestrian_walk = true;
            break;

        case EMERGENCY:
            outputs.warning = true;
            break;

        case NIGHT:
            outputs.ns_yellow = true;
            outputs.ew_yellow = true;
            break;
    }
}

void traffic_light_init(void)
{
    pedestrian_pending = false;
    emergency_active = false;
    enter_state(NS_GREEN);
}

void traffic_light_update(unsigned int elapsed_ms,
                          bool pedestrian_request,
                          bool emergency_detected,
                          bool night_mode)
{
    state_elapsed += elapsed_ms;

    if (pedestrian_request) {
        pedestrian_pending = true;
    }

    if (emergency_detected) {
        emergency_active = true;
        enter_state(EMERGENCY);
        return;
    }

    if (current_state == EMERGENCY) {
        if (state_elapsed >= EMERGENCY_DURATION) {
            emergency_active = false;
            enter_state(NS_GREEN);
        }
        return;
    }

    if (night_mode) {
        if (current_state != NIGHT) {
            enter_state(NIGHT);
        }
        return;
    }

    if (current_state == NIGHT) {
        enter_state(NS_GREEN);
        return;
    }

    if (emergency_active) {
        enter_state(EMERGENCY);
        return;
    }

    switch (current_state) {
        case NS_GREEN:
            if (state_elapsed >= GREEN_DURATION) {
                enter_state(NS_YELLOW);
            }
            break;

        case NS_YELLOW:
            if (state_elapsed >= YELLOW_DURATION) {
                if (pedestrian_pending) {
                    enter_state(PEDESTRIAN);
                } else {
                    enter_state(EW_GREEN);
                }
            }
            break;

        case EW_GREEN:
            if (state_elapsed >= GREEN_DURATION) {
                enter_state(EW_YELLOW);
            }
            break;

        case EW_YELLOW:
            if (state_elapsed >= YELLOW_DURATION) {
                if (pedestrian_pending) {
                    enter_state(PEDESTRIAN);
                } else {
                    enter_state(NS_GREEN);
                }
            }
            break;

        case PEDESTRIAN:
            if (state_elapsed >= PEDESTRIAN_DURATION) {
                pedestrian_pending = false;
                enter_state(NS_GREEN);
            }
            break;

        case EMERGENCY:
        case NIGHT:
            break;
    }
}

TrafficState traffic_light_get_state(void)
{
    return current_state;
}

TrafficOutputs traffic_light_get_outputs(void)
{
    return outputs;
}

const char *traffic_light_state_name(TrafficState state)
{
    switch (state) {
        case NS_GREEN: return "NS_GREEN";
        case NS_YELLOW: return "NS_YELLOW";
        case EW_GREEN: return "EW_GREEN";
        case EW_YELLOW: return "EW_YELLOW";
        case PEDESTRIAN: return "PEDESTRIAN";
        case EMERGENCY: return "EMERGENCY";
        case NIGHT: return "NIGHT";
        default: return "UNKNOWN";
    }
}
