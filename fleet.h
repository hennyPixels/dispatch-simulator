#ifndef FLEET_H
#define FLEET_H

#include "telematics.h"
#include "api_client.h"
#include <stdbool.h>

// Fleet management functions
Fleet* fleet_create(int initial_capacity);
void fleet_destroy(Fleet* fleet);

bool fleet_add_vehicle(Fleet* fleet, Vehicle* vehicle);
Vehicle* fleet_find_vehicle(Fleet* fleet, const char* vehicle_id);
void fleet_remove_vehicle(Fleet* fleet, const char* vehicle_id);

void fleet_list_all(Fleet* fleet);
void fleet_list_by_status(Fleet* fleet, VehicleStatus status);
void fleet_update_from_api(Fleet* fleet, ApiClient* client);

// Fleet coordination
typedef struct {
    char vehicle_id[32];
    double distance_km;
    time_t eta;
} VehicleAssignment;

Vehicle* fleet_find_nearest(Fleet* fleet, GeoCoordinate* location);
void fleet_assign_route(Fleet* fleet, const char* vehicle_id, const char* from_city, const char* to_city);
void fleet_dispatch_to_location(Fleet* fleet, const char* vehicle_id, GeoCoordinate* location);

// Fleet statistics
void fleet_print_statistics(Fleet* fleet);
int fleet_count_by_status(Fleet* fleet, VehicleStatus status);
double fleet_total_distance_today(Fleet* fleet);

#endif // FLEET_H
