#ifndef API_CLIENT_H
#define API_CLIENT_H

#include "telematics.h"
#include <stdbool.h>

// API Configuration
#define API_BASE_URL "https://api.opentelematicsapi.org/v1"
#define API_TIMEOUT 30

typedef enum {
    API_SUCCESS = 0,
    API_ERROR_NETWORK = -1,
    API_ERROR_AUTH = -2,
    API_ERROR_NOT_FOUND = -3,
    API_ERROR_SERVER = -4,
    API_ERROR_PARSE = -5
} ApiResult;

typedef struct {
    char api_key[128];
    char base_url[256];
    int timeout;
    bool connected;
} ApiClient;

// API Client functions
ApiClient* api_client_create(const char* api_key);
void api_client_destroy(ApiClient* client);
ApiResult api_client_connect(ApiClient* client);

// Vehicle API endpoints
ApiResult api_get_vehicle_location(ApiClient* client, const char* vehicle_id, GeoCoordinate* location);
ApiResult api_get_vehicle_status(ApiClient* client, const char* vehicle_id, Vehicle* vehicle);
ApiResult api_update_vehicle_destination(ApiClient* client, const char* vehicle_id, const char* destination);
ApiResult api_get_fleet_vehicles(ApiClient* client, Vehicle** vehicles, int* count);

// Telemetry endpoints
ApiResult api_send_command(ApiClient* client, const char* vehicle_id, const char* command);
ApiResult api_get_vehicle_diagnostics(ApiClient* client, const char* vehicle_id);

// Simulated API responses (for demonstration when API is not available)
ApiResult simulate_get_vehicle_location(const char* vehicle_id, GeoCoordinate* location);
ApiResult simulate_get_vehicle_status(const char* vehicle_id, Vehicle* vehicle);

const char* api_result_string(ApiResult result);

#endif // API_CLIENT_H
