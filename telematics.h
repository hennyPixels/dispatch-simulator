#ifndef TELEMATICS_H
#define TELEMATICS_H

#include <time.h>
#include <stdbool.h>

// Data structures for telematics system

typedef struct {
    double latitude;
    double longitude;
    double altitude;
} GeoCoordinate;

typedef struct {
    char city_name[64];
    char state[3];
    GeoCoordinate location;
    int population;
} City;

typedef struct {
    char highway_name[32];
    GeoCoordinate start;
    GeoCoordinate end;
    double length_km;
} Highway;

typedef enum {
    IDLE,
    DRIVING,
    STOPPED,
    MAINTENANCE,
    OFFLINE,
    EMERGENCY
} VehicleStatus;

typedef struct {
    char vehicle_id[32];
    char driver_name[64];
    GeoCoordinate current_location;
    VehicleStatus status;
    double speed_kmh;
    double fuel_percent;
    double odometer_km;
    time_t last_update;
    char destination[64];
    bool engine_on;
    int cargo_weight_kg;
} Vehicle;

typedef struct {
    GeoCoordinate waypoint;
    char description[128];
    double distance_km;
    time_t eta;
} RoutePoint;

typedef struct {
    Vehicle* vehicles;
    int vehicle_count;
    int capacity;
} Fleet;

// Function prototypes
void init_vehicle(Vehicle* v, const char* id, const char* driver);
void update_vehicle_location(Vehicle* v, double lat, double lon);
const char* vehicle_status_string(VehicleStatus status);
double calculate_distance(GeoCoordinate* a, GeoCoordinate* b);
void format_coordinate(GeoCoordinate* coord, char* buffer, size_t size);

#endif // TELEMATICS_H
