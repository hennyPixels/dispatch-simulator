#include "telematics.h"
#include <string.h>
#include <stdio.h>
#include <math.h>

void init_vehicle(Vehicle* v, const char* id, const char* driver) {
    strncpy(v->vehicle_id, id, sizeof(v->vehicle_id) - 1);
    strncpy(v->driver_name, driver, sizeof(v->driver_name) - 1);
    v->current_location.latitude = 0.0;
    v->current_location.longitude = 0.0;
    v->current_location.altitude = 0.0;
    v->status = IDLE;
    v->speed_kmh = 0.0;
    v->fuel_percent = 100.0;
    v->odometer_km = 0.0;
    v->last_update = time(NULL);
    v->destination[0] = '\0';
    v->engine_on = false;
    v->cargo_weight_kg = 0;
}

void update_vehicle_location(Vehicle* v, double lat, double lon) {
    v->current_location.latitude = lat;
    v->current_location.longitude = lon;
    v->last_update = time(NULL);
}

const char* vehicle_status_string(VehicleStatus status) {
    switch(status) {
        case IDLE: return "IDLE";
        case DRIVING: return "DRIVING";
        case STOPPED: return "STOPPED";
        case MAINTENANCE: return "MAINTENANCE";
        case OFFLINE: return "OFFLINE";
        case EMERGENCY: return "EMERGENCY";
        default: return "UNKNOWN";
    }
}

// Haversine formula for calculating distance between two coordinates
double calculate_distance(GeoCoordinate* a, GeoCoordinate* b) {
    const double R = 6371.0; // Earth radius in kilometers
    double lat1 = a->latitude * M_PI / 180.0;
    double lat2 = b->latitude * M_PI / 180.0;
    double dlat = (b->latitude - a->latitude) * M_PI / 180.0;
    double dlon = (b->longitude - a->longitude) * M_PI / 180.0;

    double a_val = sin(dlat/2) * sin(dlat/2) +
                   cos(lat1) * cos(lat2) *
                   sin(dlon/2) * sin(dlon/2);
    double c = 2 * atan2(sqrt(a_val), sqrt(1-a_val));

    return R * c;
}

void format_coordinate(GeoCoordinate* coord, char* buffer, size_t size) {
    snprintf(buffer, size, "%.6f°%c, %.6f°%c",
             fabs(coord->latitude), coord->latitude >= 0 ? 'N' : 'S',
             fabs(coord->longitude), coord->longitude >= 0 ? 'E' : 'W');
}
