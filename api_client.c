#include "api_client.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

ApiClient* api_client_create(const char* api_key) {
    ApiClient* client = malloc(sizeof(ApiClient));
    if(!client) return NULL;

    strncpy(client->api_key, api_key ? api_key : "", sizeof(client->api_key) - 1);
    strncpy(client->base_url, API_BASE_URL, sizeof(client->base_url) - 1);
    client->timeout = API_TIMEOUT;
    client->connected = false;

    return client;
}

void api_client_destroy(ApiClient* client) {
    if(client) {
        free(client);
    }
}

ApiResult api_client_connect(ApiClient* client) {
    if(!client) return API_ERROR_NETWORK;

    // In a real implementation, this would test the connection to the API
    // For now, we'll mark as connected if we have a valid client
    client->connected = true;

    printf("[API] Connecting to %s...\n", client->base_url);
    printf("[API] Connection established (simulated mode)\n");

    return API_SUCCESS;
}

const char* api_result_string(ApiResult result) {
    switch(result) {
        case API_SUCCESS: return "Success";
        case API_ERROR_NETWORK: return "Network Error";
        case API_ERROR_AUTH: return "Authentication Error";
        case API_ERROR_NOT_FOUND: return "Not Found";
        case API_ERROR_SERVER: return "Server Error";
        case API_ERROR_PARSE: return "Parse Error";
        default: return "Unknown Error";
    }
}

// Real API implementations would use libcurl here
// For demonstration, we provide simulation functions

ApiResult simulate_get_vehicle_location(const char* vehicle_id, GeoCoordinate* location) {
    // Simulate some vehicles at different locations
    unsigned int hash = 0;
    for(const char* p = vehicle_id; *p; p++) {
        hash = hash * 31 + *p;
    }

    // Use hash to generate pseudo-random but consistent locations
    location->latitude = 30.0 + (hash % 20);
    location->longitude = -120.0 + (hash % 40);
    location->altitude = hash % 500;

    return API_SUCCESS;
}

ApiResult simulate_get_vehicle_status(const char* vehicle_id, Vehicle* vehicle) {
    init_vehicle(vehicle, vehicle_id, "Driver");

    // Generate pseudo-random status based on vehicle_id
    simulate_get_vehicle_location(vehicle_id, &vehicle->current_location);

    unsigned int hash = 0;
    for(const char* p = vehicle_id; *p; p++) {
        hash = hash * 31 + *p;
    }

    vehicle->status = (hash % 2 == 0) ? DRIVING : IDLE;
    vehicle->speed_kmh = (hash % 2 == 0) ? (60.0 + hash % 40) : 0.0;
    vehicle->fuel_percent = 50.0 + (hash % 50);
    vehicle->odometer_km = 10000 + (hash % 50000);
    vehicle->engine_on = (hash % 2 == 0);
    vehicle->cargo_weight_kg = hash % 10000;

    return API_SUCCESS;
}

ApiResult api_get_vehicle_location(ApiClient* client, const char* vehicle_id, GeoCoordinate* location) {
    if(!client || !client->connected) {
        return API_ERROR_NETWORK;
    }

    // In real implementation, would make HTTP GET request:
    // GET /vehicles/{vehicle_id}/location

    return simulate_get_vehicle_location(vehicle_id, location);
}

ApiResult api_get_vehicle_status(ApiClient* client, const char* vehicle_id, Vehicle* vehicle) {
    if(!client || !client->connected) {
        return API_ERROR_NETWORK;
    }

    // In real implementation:
    // GET /vehicles/{vehicle_id}/status

    return simulate_get_vehicle_status(vehicle_id, vehicle);
}

ApiResult api_update_vehicle_destination(ApiClient* client, const char* vehicle_id, const char* destination) {
    if(!client || !client->connected) {
        return API_ERROR_NETWORK;
    }

    // In real implementation:
    // POST /vehicles/{vehicle_id}/destination
    // Body: {"destination": "..."}

    printf("[API] Updated destination for %s to %s\n", vehicle_id, destination);
    return API_SUCCESS;
}

ApiResult api_get_fleet_vehicles(ApiClient* client, Vehicle** vehicles, int* count) {
    if(!client || !client->connected) {
        return API_ERROR_NETWORK;
    }

    // In real implementation:
    // GET /fleet/vehicles

    // For simulation, return empty for now - will be populated by fleet manager
    *count = 0;
    *vehicles = NULL;

    return API_SUCCESS;
}

ApiResult api_send_command(ApiClient* client, const char* vehicle_id, const char* command) {
    if(!client || !client->connected) {
        return API_ERROR_NETWORK;
    }

    // In real implementation:
    // POST /vehicles/{vehicle_id}/commands
    // Body: {"command": "..."}

    printf("[API] Sent command '%s' to vehicle %s\n", command, vehicle_id);
    return API_SUCCESS;
}

ApiResult api_get_vehicle_diagnostics(ApiClient* client, const char* vehicle_id) {
    if(!client || !client->connected) {
        return API_ERROR_NETWORK;
    }

    // In real implementation:
    // GET /vehicles/{vehicle_id}/diagnostics

    printf("[API] Retrieving diagnostics for %s...\n", vehicle_id);
    printf("      Engine: OK, Battery: 12.6V, Oil Pressure: Normal\n");

    return API_SUCCESS;
}
