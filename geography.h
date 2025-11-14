#ifndef GEOGRAPHY_H
#define GEOGRAPHY_H

#include "telematics.h"

// Major US cities and highways database
extern const City MAJOR_CITIES[];
extern const int NUM_CITIES;

extern const Highway MAJOR_HIGHWAYS[];
extern const int NUM_HIGHWAYS;

// Functions
const City* find_city(const char* name);
const Highway* find_highway(const char* name);
void list_cities(void);
void list_highways(void);
GeoCoordinate get_city_location(const char* city_name);
double calculate_route_distance(const char* from_city, const char* to_city);
void generate_route(const char* from_city, const char* to_city, RoutePoint* route, int* num_points);

#endif // GEOGRAPHY_H
