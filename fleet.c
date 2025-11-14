#include "fleet.h"
#include "geography.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <float.h>

Fleet* fleet_create(int initial_capacity) {
    Fleet* fleet = malloc(sizeof(Fleet));
    if(!fleet) return NULL;

    fleet->vehicles = malloc(sizeof(Vehicle) * initial_capacity);
    if(!fleet->vehicles) {
        free(fleet);
        return NULL;
    }

    fleet->vehicle_count = 0;
    fleet->capacity = initial_capacity;

    return fleet;
}

void fleet_destroy(Fleet* fleet) {
    if(fleet) {
        free(fleet->vehicles);
        free(fleet);
    }
}

bool fleet_add_vehicle(Fleet* fleet, Vehicle* vehicle) {
    if(!fleet || !vehicle) return false;

    // Check if vehicle already exists
    if(fleet_find_vehicle(fleet, vehicle->vehicle_id)) {
        return false; // Already exists
    }

    // Expand capacity if needed
    if(fleet->vehicle_count >= fleet->capacity) {
        int new_capacity = fleet->capacity * 2;
        Vehicle* new_vehicles = realloc(fleet->vehicles, sizeof(Vehicle) * new_capacity);
        if(!new_vehicles) return false;

        fleet->vehicles = new_vehicles;
        fleet->capacity = new_capacity;
    }

    // Add vehicle
    fleet->vehicles[fleet->vehicle_count] = *vehicle;
    fleet->vehicle_count++;

    return true;
}

Vehicle* fleet_find_vehicle(Fleet* fleet, const char* vehicle_id) {
    if(!fleet || !vehicle_id) return NULL;

    for(int i = 0; i < fleet->vehicle_count; i++) {
        if(strcmp(fleet->vehicles[i].vehicle_id, vehicle_id) == 0) {
            return &fleet->vehicles[i];
        }
    }

    return NULL;
}

void fleet_remove_vehicle(Fleet* fleet, const char* vehicle_id) {
    if(!fleet || !vehicle_id) return;

    for(int i = 0; i < fleet->vehicle_count; i++) {
        if(strcmp(fleet->vehicles[i].vehicle_id, vehicle_id) == 0) {
            // Move last vehicle to this position
            if(i < fleet->vehicle_count - 1) {
                fleet->vehicles[i] = fleet->vehicles[fleet->vehicle_count - 1];
            }
            fleet->vehicle_count--;
            return;
        }
    }
}

void fleet_list_all(Fleet* fleet) {
    if(!fleet) return;

    printf("\n=== FLEET ROSTER ===\n");
    printf("Total Vehicles: %d\n\n", fleet->vehicle_count);

    if(fleet->vehicle_count == 0) {
        printf("No vehicles in fleet.\n\n");
        return;
    }

    printf("%-15s %-20s %-12s %-15s %-15s %-10s\n",
           "Vehicle ID", "Driver", "Status", "Location", "Speed", "Fuel");
    printf("%.100s\n", "----------------------------------------------------------------------------------------------------");

    for(int i = 0; i < fleet->vehicle_count; i++) {
        Vehicle* v = &fleet->vehicles[i];
        char loc[32];
        snprintf(loc, sizeof(loc), "%.4f,%.4f",
                 v->current_location.latitude, v->current_location.longitude);

        printf("%-15s %-20s %-12s %-15s %-15.1f %-10.1f%%\n",
               v->vehicle_id,
               v->driver_name,
               vehicle_status_string(v->status),
               loc,
               v->speed_kmh,
               v->fuel_percent);
    }
    printf("\n");
}

void fleet_list_by_status(Fleet* fleet, VehicleStatus status) {
    if(!fleet) return;

    printf("\n=== VEHICLES WITH STATUS: %s ===\n", vehicle_status_string(status));

    int count = 0;
    for(int i = 0; i < fleet->vehicle_count; i++) {
        if(fleet->vehicles[i].status == status) {
            Vehicle* v = &fleet->vehicles[i];
            printf("  %s - %s (%.4f, %.4f)\n",
                   v->vehicle_id, v->driver_name,
                   v->current_location.latitude,
                   v->current_location.longitude);
            count++;
        }
    }

    if(count == 0) {
        printf("  No vehicles with this status.\n");
    }
    printf("\n");
}

void fleet_update_from_api(Fleet* fleet, ApiClient* client) {
    if(!fleet || !client) return;

    printf("Updating fleet from API...\n");

    for(int i = 0; i < fleet->vehicle_count; i++) {
        Vehicle updated;
        ApiResult result = api_get_vehicle_status(client, fleet->vehicles[i].vehicle_id, &updated);

        if(result == API_SUCCESS) {
            // Preserve some local data
            strncpy(updated.driver_name, fleet->vehicles[i].driver_name, sizeof(updated.driver_name) - 1);
            fleet->vehicles[i] = updated;
        }
    }

    printf("Fleet update complete.\n");
}

Vehicle* fleet_find_nearest(Fleet* fleet, GeoCoordinate* location) {
    if(!fleet || !location || fleet->vehicle_count == 0) return NULL;

    Vehicle* nearest = NULL;
    double min_distance = DBL_MAX;

    for(int i = 0; i < fleet->vehicle_count; i++) {
        Vehicle* v = &fleet->vehicles[i];

        // Only consider vehicles that are available
        if(v->status == IDLE || v->status == DRIVING) {
            double distance = calculate_distance(&v->current_location, location);

            if(distance < min_distance) {
                min_distance = distance;
                nearest = v;
            }
        }
    }

    return nearest;
}

void fleet_assign_route(Fleet* fleet, const char* vehicle_id, const char* from_city, const char* to_city) {
    if(!fleet || !vehicle_id || !from_city || !to_city) return;

    Vehicle* vehicle = fleet_find_vehicle(fleet, vehicle_id);
    if(!vehicle) {
        printf("Error: Vehicle %s not found.\n", vehicle_id);
        return;
    }

    RoutePoint route[10];
    int num_points = 0;
    generate_route(from_city, to_city, route, &num_points);

    if(num_points == 0) {
        printf("Error: Could not generate route.\n");
        return;
    }

    printf("\n=== ROUTE ASSIGNED TO %s ===\n", vehicle_id);
    printf("Driver: %s\n", vehicle->driver_name);
    printf("Route: %s -> %s\n\n", from_city, to_city);

    for(int i = 0; i < num_points; i++) {
        char coord[64];
        format_coordinate(&route[i].waypoint, coord, sizeof(coord));

        char time_str[64];
        struct tm* tm_info = localtime(&route[i].eta);
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M", tm_info);

        printf("  %d. %s\n", i + 1, route[i].description);
        printf("     Location: %s\n", coord);
        printf("     Distance: %.1f km\n", route[i].distance_km);
        printf("     ETA: %s\n\n", time_str);
    }

    // Update vehicle
    strncpy(vehicle->destination, to_city, sizeof(vehicle->destination) - 1);
    vehicle->status = DRIVING;
    vehicle->current_location = route[0].waypoint;
}

void fleet_dispatch_to_location(Fleet* fleet, const char* vehicle_id, GeoCoordinate* location) {
    if(!fleet || !vehicle_id || !location) return;

    Vehicle* vehicle = fleet_find_vehicle(fleet, vehicle_id);
    if(!vehicle) {
        printf("Error: Vehicle %s not found.\n", vehicle_id);
        return;
    }

    double distance = calculate_distance(&vehicle->current_location, location);
    time_t eta = time(NULL) + (time_t)(distance / 80.0 * 3600); // Assume 80 km/h

    char loc_str[64];
    format_coordinate(location, loc_str, sizeof(loc_str));

    printf("\n=== DISPATCH ORDER ===\n");
    printf("Vehicle: %s\n", vehicle_id);
    printf("Driver: %s\n", vehicle->driver_name);
    printf("Destination: %s\n", loc_str);
    printf("Distance: %.1f km\n", distance);

    char time_str[64];
    struct tm* tm_info = localtime(&eta);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M", tm_info);
    printf("ETA: %s\n\n", time_str);

    vehicle->status = DRIVING;
}

void fleet_print_statistics(Fleet* fleet) {
    if(!fleet) return;

    printf("\n=== FLEET STATISTICS ===\n");
    printf("Total Vehicles: %d\n\n", fleet->vehicle_count);

    printf("Status Breakdown:\n");
    printf("  IDLE:        %d\n", fleet_count_by_status(fleet, IDLE));
    printf("  DRIVING:     %d\n", fleet_count_by_status(fleet, DRIVING));
    printf("  STOPPED:     %d\n", fleet_count_by_status(fleet, STOPPED));
    printf("  MAINTENANCE: %d\n", fleet_count_by_status(fleet, MAINTENANCE));
    printf("  OFFLINE:     %d\n", fleet_count_by_status(fleet, OFFLINE));
    printf("  EMERGENCY:   %d\n", fleet_count_by_status(fleet, EMERGENCY));

    double avg_fuel = 0.0;
    double total_odometer = 0.0;

    for(int i = 0; i < fleet->vehicle_count; i++) {
        avg_fuel += fleet->vehicles[i].fuel_percent;
        total_odometer += fleet->vehicles[i].odometer_km;
    }

    if(fleet->vehicle_count > 0) {
        avg_fuel /= fleet->vehicle_count;
    }

    printf("\nAverage Fuel Level: %.1f%%\n", avg_fuel);
    printf("Total Fleet Mileage: %.1f km\n\n", total_odometer);
}

int fleet_count_by_status(Fleet* fleet, VehicleStatus status) {
    if(!fleet) return 0;

    int count = 0;
    for(int i = 0; i < fleet->vehicle_count; i++) {
        if(fleet->vehicles[i].status == status) {
            count++;
        }
    }
    return count;
}

double fleet_total_distance_today(Fleet* fleet) {
    // Simplified - in real system would track actual movement
    if(!fleet) return 0.0;

    double total = 0.0;
    for(int i = 0; i < fleet->vehicle_count; i++) {
        if(fleet->vehicles[i].status == DRIVING) {
            total += fleet->vehicles[i].speed_kmh * 8.0; // Assume 8 hour day
        }
    }
    return total;
}
