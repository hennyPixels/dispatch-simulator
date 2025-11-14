#include "geography.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

// Major US Cities database
const City MAJOR_CITIES[] = {
    {"New York", "NY", {40.7128, -74.0060, 10}, 8336817},
    {"Los Angeles", "CA", {34.0522, -118.2437, 71}, 3979576},
    {"Chicago", "IL", {41.8781, -87.6298, 181}, 2693976},
    {"Houston", "TX", {29.7604, -95.3698, 32}, 2320268},
    {"Phoenix", "AZ", {33.4484, -112.0740, 331}, 1680992},
    {"Philadelphia", "PA", {39.9526, -75.1652, 12}, 1584064},
    {"San Antonio", "TX", {29.4241, -98.4936, 198}, 1547253},
    {"San Diego", "CA", {32.7157, -117.1611, 19}, 1423851},
    {"Dallas", "TX", {32.7767, -96.7970, 131}, 1343573},
    {"San Jose", "CA", {37.3382, -121.8863, 26}, 1021795},
    {"Austin", "TX", {30.2672, -97.7431, 149}, 978908},
    {"Jacksonville", "FL", {30.3322, -81.6557, 5}, 911507},
    {"Fort Worth", "TX", {32.7555, -97.3308, 196}, 909585},
    {"Columbus", "OH", {39.9612, -82.9988, 232}, 898553},
    {"Indianapolis", "IN", {39.7684, -86.1581, 220}, 876384},
    {"Charlotte", "NC", {35.2271, -80.8431, 229}, 885708},
    {"Seattle", "WA", {47.6062, -122.3321, 52}, 753675},
    {"Denver", "CO", {39.7392, -104.9903, 1609}, 727211},
    {"Boston", "MA", {42.3601, -71.0589, 5}, 692600},
    {"Nashville", "TN", {36.1627, -86.7816, 182}, 689447},
    {"Detroit", "MI", {42.3314, -83.0458, 189}, 670031},
    {"Portland", "OR", {45.5152, -122.6784, 15}, 652503},
    {"Las Vegas", "NV", {36.1699, -115.1398, 610}, 641903},
    {"Memphis", "TN", {35.1495, -90.0490, 98}, 651073},
    {"Atlanta", "GA", {33.7490, -84.3880, 320}, 498715},
    {"Miami", "FL", {25.7617, -80.1918, 2}, 442241},
    {"Kansas City", "MO", {39.0997, -94.5786, 277}, 508090},
    {"Salt Lake City", "UT", {40.7608, -111.8910, 1288}, 200567},
    {"Minneapolis", "MN", {44.9778, -93.2650, 254}, 429954},
    {"St. Louis", "MO", {38.6270, -90.1994, 149}, 301578}
};

const int NUM_CITIES = sizeof(MAJOR_CITIES) / sizeof(MAJOR_CITIES[0]);

// Major Interstate Highways
const Highway MAJOR_HIGHWAYS[] = {
    {"I-5", {32.7157, -117.1611, 0}, {48.9936, -122.4380, 0}, 2218},    // San Diego to Canadian border
    {"I-10", {34.0522, -118.2437, 0}, {30.3322, -81.6557, 0}, 3959},    // LA to Jacksonville
    {"I-15", {32.7157, -117.1611, 0}, {48.7128, -116.5547, 0}, 2293},   // San Diego to Canadian border
    {"I-20", {32.7555, -97.3308, 0}, {33.8490, -78.8880, 0}, 2460},     // Fort Worth to Florence, SC
    {"I-25", {31.7587, -106.4869, 0}, {41.1400, -104.8202, 0}, 1062},   // El Paso to Cheyenne
    {"I-35", {35.4676, -97.5164, 0}, {46.7867, -92.1005, 0}, 2467},     // Oklahoma City to Duluth
    {"I-40", {34.0522, -118.2437, 0}, {34.9930, -78.9058, 0}, 4112},    // Barstow to Wilmington
    {"I-55", {29.9511, -90.0715, 0}, {41.8781, -87.6298, 0}, 964},      // New Orleans to Chicago
    {"I-70", {38.8339, -104.8214, 0}, {39.2904, -76.6122, 0}, 3462},    // Denver to Baltimore
    {"I-75", {25.7617, -80.1918, 0}, {46.5063, -84.3476, 0}, 2744},     // Miami to Sault Ste. Marie
    {"I-80", {37.8044, -122.2712, 0}, {40.7128, -74.0060, 0}, 4666},    // San Francisco to NYC
    {"I-90", {47.6062, -122.3321, 0}, {42.3601, -71.0589, 0}, 4861},    // Seattle to Boston
    {"I-95", {25.7617, -80.1918, 0}, {44.3106, -69.7795, 0}, 3073}      // Miami to Houlton, ME
};

const int NUM_HIGHWAYS = sizeof(MAJOR_HIGHWAYS) / sizeof(MAJOR_HIGHWAYS[0]);

const City* find_city(const char* name) {
    for(int i = 0; i < NUM_CITIES; i++) {
        if(strcasecmp(MAJOR_CITIES[i].city_name, name) == 0) {
            return &MAJOR_CITIES[i];
        }
    }
    return NULL;
}

const Highway* find_highway(const char* name) {
    for(int i = 0; i < NUM_HIGHWAYS; i++) {
        if(strcasecmp(MAJOR_HIGHWAYS[i].highway_name, name) == 0) {
            return &MAJOR_HIGHWAYS[i];
        }
    }
    return NULL;
}

void list_cities(void) {
    printf("\n=== MAJOR CITIES DATABASE ===\n");
    printf("%-20s %-5s %-25s %s\n", "City", "State", "Coordinates", "Population");
    printf("%.80s\n", "--------------------------------------------------------------------------------");

    for(int i = 0; i < NUM_CITIES; i++) {
        char coord_str[64];
        format_coordinate((GeoCoordinate*)&MAJOR_CITIES[i].location, coord_str, sizeof(coord_str));
        printf("%-20s %-5s %-25s %d\n",
               MAJOR_CITIES[i].city_name,
               MAJOR_CITIES[i].state,
               coord_str,
               MAJOR_CITIES[i].population);
    }
    printf("\n");
}

void list_highways(void) {
    printf("\n=== MAJOR HIGHWAYS DATABASE ===\n");
    printf("%-10s %s\n", "Highway", "Length (km)");
    printf("%.40s\n", "----------------------------------------");

    for(int i = 0; i < NUM_HIGHWAYS; i++) {
        printf("%-10s %.1f km\n",
               MAJOR_HIGHWAYS[i].highway_name,
               MAJOR_HIGHWAYS[i].length_km);
    }
    printf("\n");
}

GeoCoordinate get_city_location(const char* city_name) {
    const City* city = find_city(city_name);
    if(city) {
        return city->location;
    }
    GeoCoordinate empty = {0, 0, 0};
    return empty;
}

double calculate_route_distance(const char* from_city, const char* to_city) {
    const City* from = find_city(from_city);
    const City* to = find_city(to_city);

    if(!from || !to) {
        return -1.0;
    }

    return calculate_distance((GeoCoordinate*)&from->location, (GeoCoordinate*)&to->location);
}

void generate_route(const char* from_city, const char* to_city, RoutePoint* route, int* num_points) {
    const City* from = find_city(from_city);
    const City* to = find_city(to_city);

    if(!from || !to) {
        *num_points = 0;
        return;
    }

    // Simple route: start, midpoint, end
    *num_points = 3;

    // Start point
    route[0].waypoint = from->location;
    snprintf(route[0].description, sizeof(route[0].description),
             "Start: %s, %s", from->city_name, from->state);
    route[0].distance_km = 0.0;
    route[0].eta = time(NULL);

    // Midpoint (interpolated)
    route[1].waypoint.latitude = (from->location.latitude + to->location.latitude) / 2.0;
    route[1].waypoint.longitude = (from->location.longitude + to->location.longitude) / 2.0;
    route[1].waypoint.altitude = 0;
    snprintf(route[1].description, sizeof(route[1].description), "Waypoint");
    route[1].distance_km = calculate_distance((GeoCoordinate*)&from->location, &route[1].waypoint);
    route[1].eta = time(NULL) + (time_t)(route[1].distance_km / 80.0 * 3600); // Assume 80 km/h

    // End point
    route[2].waypoint = to->location;
    snprintf(route[2].description, sizeof(route[2].description),
             "Destination: %s, %s", to->city_name, to->state);
    route[2].distance_km = calculate_distance((GeoCoordinate*)&from->location, (GeoCoordinate*)&to->location);
    route[2].eta = time(NULL) + (time_t)(route[2].distance_km / 80.0 * 3600);
}
