#include "console.h"
#include "geography.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    const char* command;
    void (*handler)(DispatcherConsole*, const char*);
    const char* description;
} Command;

static const Command commands[] = {
    {"help", cmd_help, "Display help information"},
    {"list", cmd_list_vehicles, "List all vehicles in fleet"},
    {"info", cmd_vehicle_info, "Show detailed vehicle information"},
    {"add", cmd_add_vehicle, "Add a new vehicle to the fleet"},
    {"remove", cmd_remove_vehicle, "Remove a vehicle from the fleet"},
    {"dispatch", cmd_dispatch, "Dispatch a vehicle to a location"},
    {"route", cmd_route, "Assign a route to a vehicle"},
    {"nearest", cmd_find_nearest, "Find nearest vehicle to a location"},
    {"cities", cmd_list_cities, "List all available cities"},
    {"highways", cmd_list_highways, "List all major highways"},
    {"stats", cmd_fleet_stats, "Show fleet statistics"},
    {"update", cmd_update_status, "Update vehicle status from API"},
    {"command", cmd_send_command, "Send command to vehicle"},
    {"diag", cmd_diagnostics, "Get vehicle diagnostics"},
    {"distance", cmd_calculate_distance, "Calculate distance between cities"},
    {"quit", cmd_quit, "Exit the dispatcher console"},
    {"exit", cmd_quit, "Exit the dispatcher console"},
    {NULL, NULL, NULL}
};

DispatcherConsole* console_create(void) {
    DispatcherConsole* console = malloc(sizeof(DispatcherConsole));
    if(!console) return NULL;

    console->fleet = fleet_create(20);
    console->api_client = api_client_create("demo-api-key");
    console->running = false;

    if(!console->fleet || !console->api_client) {
        console_destroy(console);
        return NULL;
    }

    // Connect to API
    api_client_connect(console->api_client);

    // Add some demo vehicles
    Vehicle demo1, demo2, demo3, demo4;

    init_vehicle(&demo1, "TRK-001", "John Smith");
    demo1.current_location = get_city_location("New York");
    demo1.status = IDLE;
    demo1.fuel_percent = 85.0;
    demo1.odometer_km = 45000;

    init_vehicle(&demo2, "TRK-002", "Jane Doe");
    demo2.current_location = get_city_location("Los Angeles");
    demo2.status = DRIVING;
    demo2.speed_kmh = 95.0;
    demo2.fuel_percent = 65.0;
    demo2.odometer_km = 32000;
    strcpy(demo2.destination, "San Diego");

    init_vehicle(&demo3, "TRK-003", "Bob Johnson");
    demo3.current_location = get_city_location("Chicago");
    demo3.status = IDLE;
    demo3.fuel_percent = 92.0;
    demo3.odometer_km = 28000;

    init_vehicle(&demo4, "TRK-004", "Alice Williams");
    demo4.current_location = get_city_location("Houston");
    demo4.status = MAINTENANCE;
    demo4.fuel_percent = 45.0;
    demo4.odometer_km = 67000;

    fleet_add_vehicle(console->fleet, &demo1);
    fleet_add_vehicle(console->fleet, &demo2);
    fleet_add_vehicle(console->fleet, &demo3);
    fleet_add_vehicle(console->fleet, &demo4);

    return console;
}

void console_destroy(DispatcherConsole* console) {
    if(console) {
        if(console->fleet) fleet_destroy(console->fleet);
        if(console->api_client) api_client_destroy(console->api_client);
        free(console);
    }
}

void print_banner(void) {
    printf("\n");
    printf("╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║                                                               ║\n");
    printf("║         FLEET TELEMATICS DISPATCHER CONSOLE v1.0              ║\n");
    printf("║                                                               ║\n");
    printf("║              Open Telematics API Integration                  ║\n");
    printf("║                                                               ║\n");
    printf("╚═══════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("Type 'help' for available commands or 'quit' to exit.\n\n");
}

void print_prompt(void) {
    printf("dispatcher> ");
    fflush(stdout);
}

void console_run(DispatcherConsole* console) {
    if(!console) return;

    print_banner();
    console->running = true;

    char input[512];

    while(console->running) {
        print_prompt();

        if(!fgets(input, sizeof(input), stdin)) {
            break;
        }

        // Remove newline
        input[strcspn(input, "\n")] = 0;

        // Skip empty lines
        if(strlen(input) == 0) continue;

        // Parse command and arguments
        char* command = strtok(input, " ");
        char* args = strtok(NULL, "");

        if(!command) continue;

        // Find and execute command
        bool found = false;
        for(int i = 0; commands[i].command != NULL; i++) {
            if(strcasecmp(command, commands[i].command) == 0) {
                commands[i].handler(console, args);
                found = true;
                break;
            }
        }

        if(!found) {
            printf("Unknown command: %s\n", command);
            printf("Type 'help' for available commands.\n");
        }

        printf("\n");
    }

    printf("\nShutting down dispatcher console...\n");
}

void cmd_help(DispatcherConsole* console, const char* args) {
    if(args && strlen(args) > 0) {
        // Detailed help for specific command
        if(strcasecmp(args, "list") == 0) {
            printf("\n=== HELP: LIST COMMAND ===\n");
            printf("Usage: list [status]\n\n");
            printf("Description:\n");
            printf("  Lists all vehicles in the fleet with their current status, location,\n");
            printf("  speed, and fuel levels. This is the primary command for monitoring\n");
            printf("  fleet operations at a glance.\n\n");
            printf("Options:\n");
            printf("  status - Optional filter by status (IDLE, DRIVING, STOPPED, etc.)\n\n");
            printf("Examples:\n");
            printf("  list              - Show all vehicles\n");
            printf("  list DRIVING      - Show only vehicles currently driving\n\n");
        }
        else if(strcasecmp(args, "info") == 0) {
            printf("\n=== HELP: INFO COMMAND ===\n");
            printf("Usage: info <vehicle_id>\n\n");
            printf("Description:\n");
            printf("  Displays comprehensive information about a specific vehicle including\n");
            printf("  driver details, precise GPS coordinates, operational status, fuel\n");
            printf("  levels, odometer reading, cargo weight, and current destination.\n\n");
            printf("Parameters:\n");
            printf("  vehicle_id - The unique identifier of the vehicle (e.g., TRK-001)\n\n");
            printf("Examples:\n");
            printf("  info TRK-001\n\n");
        }
        else if(strcasecmp(args, "dispatch") == 0) {
            printf("\n=== HELP: DISPATCH COMMAND ===\n");
            printf("Usage: dispatch <vehicle_id> <city>\n\n");
            printf("Description:\n");
            printf("  Dispatches a vehicle to a specified city. The system calculates the\n");
            printf("  distance and estimated time of arrival based on average highway speeds.\n");
            printf("  The vehicle status is automatically updated to DRIVING.\n\n");
            printf("Parameters:\n");
            printf("  vehicle_id - Vehicle to dispatch\n");
            printf("  city - Destination city name\n\n");
            printf("Examples:\n");
            printf("  dispatch TRK-001 Chicago\n");
            printf("  dispatch TRK-002 Los Angeles\n\n");
        }
        else if(strcasecmp(args, "route") == 0) {
            printf("\n=== HELP: ROUTE COMMAND ===\n");
            printf("Usage: route <vehicle_id> <from_city> <to_city>\n\n");
            printf("Description:\n");
            printf("  Creates a complete route plan for a vehicle from one city to another.\n");
            printf("  Includes waypoints, distances, and ETAs for each segment. This is used\n");
            printf("  for long-haul coordination and ensures drivers have clear navigation.\n\n");
            printf("Parameters:\n");
            printf("  vehicle_id - Vehicle to assign route to\n");
            printf("  from_city - Starting city\n");
            printf("  to_city - Destination city\n\n");
            printf("Examples:\n");
            printf("  route TRK-001 New York Los Angeles\n");
            printf("  route TRK-003 Chicago Miami\n\n");
        }
        else if(strcasecmp(args, "nearest") == 0) {
            printf("\n=== HELP: NEAREST COMMAND ===\n");
            printf("Usage: nearest <city>\n\n");
            printf("Description:\n");
            printf("  Finds the closest available vehicle to a specified location. This is\n");
            printf("  critical for efficient fleet coordination, allowing dispatchers to\n");
            printf("  assign the nearest vehicle to urgent deliveries or pickups.\n\n");
            printf("Parameters:\n");
            printf("  city - Target city name\n\n");
            printf("Examples:\n");
            printf("  nearest Boston\n");
            printf("  nearest Seattle\n\n");
        }
        else if(strcasecmp(args, "add") == 0) {
            printf("\n=== HELP: ADD COMMAND ===\n");
            printf("Usage: add <vehicle_id> <driver_name>\n\n");
            printf("Description:\n");
            printf("  Registers a new vehicle in the fleet management system. The vehicle\n");
            printf("  is initialized with default values and IDLE status. Location and other\n");
            printf("  parameters can be updated after adding.\n\n");
            printf("Parameters:\n");
            printf("  vehicle_id - Unique ID for the vehicle\n");
            printf("  driver_name - Full name of assigned driver\n\n");
            printf("Examples:\n");
            printf("  add TRK-005 Mike Davis\n\n");
        }
        else if(strcasecmp(args, "stats") == 0) {
            printf("\n=== HELP: STATS COMMAND ===\n");
            printf("Usage: stats\n\n");
            printf("Description:\n");
            printf("  Displays comprehensive fleet statistics including total vehicle count,\n");
            printf("  status breakdown (how many vehicles are idle, driving, in maintenance,\n");
            printf("  etc.), average fuel levels across the fleet, and total cumulative\n");
            printf("  mileage. Essential for fleet management oversight.\n\n");
            printf("Examples:\n");
            printf("  stats\n\n");
        }
        else if(strcasecmp(args, "update") == 0) {
            printf("\n=== HELP: UPDATE COMMAND ===\n");
            printf("Usage: update [vehicle_id]\n\n");
            printf("Description:\n");
            printf("  Synchronizes vehicle data with the Open Telematics API. Fetches the\n");
            printf("  latest GPS coordinates, status, speed, fuel levels, and other telemetry\n");
            printf("  data. Can update a single vehicle or the entire fleet.\n\n");
            printf("Parameters:\n");
            printf("  vehicle_id - Optional. Specific vehicle to update, or all if omitted\n\n");
            printf("Examples:\n");
            printf("  update           - Update entire fleet\n");
            printf("  update TRK-001   - Update only TRK-001\n\n");
        }
        else {
            printf("No detailed help available for: %s\n", args);
            printf("Type 'help' for list of all commands.\n");
        }
    } else {
        // General help
        printf("\n=== DISPATCHER CONSOLE COMMANDS ===\n\n");

        printf("FLEET MONITORING:\n");
        printf("  list [status]              - List all vehicles or filter by status\n");
        printf("  info <vehicle_id>          - Show detailed vehicle information\n");
        printf("  stats                      - Display fleet statistics\n");
        printf("  update [vehicle_id]        - Update vehicle status from API\n\n");

        printf("VEHICLE MANAGEMENT:\n");
        printf("  add <id> <driver>          - Add new vehicle to fleet\n");
        printf("  remove <vehicle_id>        - Remove vehicle from fleet\n");
        printf("  command <id> <cmd>         - Send command to vehicle\n");
        printf("  diag <vehicle_id>          - Get vehicle diagnostics\n\n");

        printf("FLEET COORDINATION:\n");
        printf("  dispatch <id> <city>       - Dispatch vehicle to city\n");
        printf("  route <id> <from> <to>     - Assign route between cities\n");
        printf("  nearest <city>             - Find nearest available vehicle\n\n");

        printf("GEOGRAPHIC DATA:\n");
        printf("  cities                     - List all available cities\n");
        printf("  highways                   - List major highways\n");
        printf("  distance <city1> <city2>   - Calculate distance between cities\n\n");

        printf("SYSTEM:\n");
        printf("  help [command]             - Show this help or detailed command help\n");
        printf("  quit / exit                - Exit dispatcher console\n\n");

        printf("TIP: Type 'help <command>' for detailed information about a command.\n");
        printf("     Example: help route\n");
    }
}

void cmd_list_vehicles(DispatcherConsole* console, const char* args) {
    if(args && strlen(args) > 0) {
        // Parse status filter
        VehicleStatus status;
        if(strcasecmp(args, "IDLE") == 0) status = IDLE;
        else if(strcasecmp(args, "DRIVING") == 0) status = DRIVING;
        else if(strcasecmp(args, "STOPPED") == 0) status = STOPPED;
        else if(strcasecmp(args, "MAINTENANCE") == 0) status = MAINTENANCE;
        else if(strcasecmp(args, "OFFLINE") == 0) status = OFFLINE;
        else if(strcasecmp(args, "EMERGENCY") == 0) status = EMERGENCY;
        else {
            printf("Unknown status: %s\n", args);
            return;
        }
        fleet_list_by_status(console->fleet, status);
    } else {
        fleet_list_all(console->fleet);
    }
}

void cmd_vehicle_info(DispatcherConsole* console, const char* args) {
    if(!args || strlen(args) == 0) {
        printf("Usage: info <vehicle_id>\n");
        return;
    }

    Vehicle* v = fleet_find_vehicle(console->fleet, args);
    if(!v) {
        printf("Vehicle not found: %s\n", args);
        return;
    }

    char coord[64];
    format_coordinate(&v->current_location, coord, sizeof(coord));

    char time_str[64];
    struct tm* tm_info = localtime(&v->last_update);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);

    printf("\n=== VEHICLE INFORMATION ===\n");
    printf("Vehicle ID:     %s\n", v->vehicle_id);
    printf("Driver:         %s\n", v->driver_name);
    printf("Status:         %s\n", vehicle_status_string(v->status));
    printf("Location:       %s\n", coord);
    printf("Speed:          %.1f km/h\n", v->speed_kmh);
    printf("Fuel:           %.1f%%\n", v->fuel_percent);
    printf("Odometer:       %.1f km\n", v->odometer_km);
    printf("Engine:         %s\n", v->engine_on ? "ON" : "OFF");
    printf("Cargo Weight:   %d kg\n", v->cargo_weight_kg);
    printf("Destination:    %s\n", strlen(v->destination) > 0 ? v->destination : "None");
    printf("Last Update:    %s\n", time_str);
}

void cmd_add_vehicle(DispatcherConsole* console, const char* args) {
    if(!args || strlen(args) == 0) {
        printf("Usage: add <vehicle_id> <driver_name>\n");
        return;
    }

    char vehicle_id[32];
    char driver_name[64];

    if(sscanf(args, "%31s %63[^\n]", vehicle_id, driver_name) != 2) {
        printf("Usage: add <vehicle_id> <driver_name>\n");
        return;
    }

    Vehicle new_vehicle;
    init_vehicle(&new_vehicle, vehicle_id, driver_name);

    if(fleet_add_vehicle(console->fleet, &new_vehicle)) {
        printf("Vehicle %s added successfully.\n", vehicle_id);
    } else {
        printf("Failed to add vehicle (may already exist).\n");
    }
}

void cmd_remove_vehicle(DispatcherConsole* console, const char* args) {
    if(!args || strlen(args) == 0) {
        printf("Usage: remove <vehicle_id>\n");
        return;
    }

    fleet_remove_vehicle(console->fleet, args);
    printf("Vehicle %s removed.\n", args);
}

void cmd_dispatch(DispatcherConsole* console, const char* args) {
    if(!args || strlen(args) == 0) {
        printf("Usage: dispatch <vehicle_id> <city>\n");
        return;
    }

    char vehicle_id[32];
    char city[64];

    if(sscanf(args, "%31s %63[^\n]", vehicle_id, city) != 2) {
        printf("Usage: dispatch <vehicle_id> <city>\n");
        return;
    }

    GeoCoordinate dest = get_city_location(city);
    if(dest.latitude == 0.0 && dest.longitude == 0.0) {
        printf("Unknown city: %s\n", city);
        printf("Type 'cities' for available cities.\n");
        return;
    }

    fleet_dispatch_to_location(console->fleet, vehicle_id, &dest);
}

void cmd_route(DispatcherConsole* console, const char* args) {
    if(!args || strlen(args) == 0) {
        printf("Usage: route <vehicle_id> <from_city> <to_city>\n");
        return;
    }

    char vehicle_id[32];
    char from_city[64];
    char to_city[64];

    if(sscanf(args, "%31s %63s %63s", vehicle_id, from_city, to_city) != 3) {
        printf("Usage: route <vehicle_id> <from_city> <to_city>\n");
        return;
    }

    fleet_assign_route(console->fleet, vehicle_id, from_city, to_city);
}

void cmd_find_nearest(DispatcherConsole* console, const char* args) {
    if(!args || strlen(args) == 0) {
        printf("Usage: nearest <city>\n");
        return;
    }

    GeoCoordinate location = get_city_location(args);
    if(location.latitude == 0.0 && location.longitude == 0.0) {
        printf("Unknown city: %s\n", args);
        return;
    }

    Vehicle* nearest = fleet_find_nearest(console->fleet, &location);
    if(!nearest) {
        printf("No available vehicles found.\n");
        return;
    }

    double distance = calculate_distance(&nearest->current_location, &location);

    printf("\n=== NEAREST VEHICLE TO %s ===\n", args);
    printf("Vehicle ID: %s\n", nearest->vehicle_id);
    printf("Driver:     %s\n", nearest->driver_name);
    printf("Status:     %s\n", vehicle_status_string(nearest->status));
    printf("Distance:   %.1f km\n", distance);
}

void cmd_list_cities(DispatcherConsole* console, const char* args) {
    (void)console;
    (void)args;
    list_cities();
}

void cmd_list_highways(DispatcherConsole* console, const char* args) {
    (void)console;
    (void)args;
    list_highways();
}

void cmd_fleet_stats(DispatcherConsole* console, const char* args) {
    (void)args;
    fleet_print_statistics(console->fleet);
}

void cmd_update_status(DispatcherConsole* console, const char* args) {
    if(args && strlen(args) > 0) {
        Vehicle updated;
        ApiResult result = api_get_vehicle_status(console->api_client, args, &updated);

        if(result == API_SUCCESS) {
            Vehicle* existing = fleet_find_vehicle(console->fleet, args);
            if(existing) {
                *existing = updated;
                printf("Vehicle %s updated successfully.\n", args);
            } else {
                printf("Vehicle %s not in fleet.\n", args);
            }
        } else {
            printf("Failed to update: %s\n", api_result_string(result));
        }
    } else {
        fleet_update_from_api(console->fleet, console->api_client);
    }
}

void cmd_send_command(DispatcherConsole* console, const char* args) {
    if(!args || strlen(args) == 0) {
        printf("Usage: command <vehicle_id> <command>\n");
        return;
    }

    char vehicle_id[32];
    char command[128];

    if(sscanf(args, "%31s %127[^\n]", vehicle_id, command) != 2) {
        printf("Usage: command <vehicle_id> <command>\n");
        return;
    }

    ApiResult result = api_send_command(console->api_client, vehicle_id, command);
    if(result != API_SUCCESS) {
        printf("Failed to send command: %s\n", api_result_string(result));
    }
}

void cmd_diagnostics(DispatcherConsole* console, const char* args) {
    if(!args || strlen(args) == 0) {
        printf("Usage: diag <vehicle_id>\n");
        return;
    }

    api_get_vehicle_diagnostics(console->api_client, args);
}

void cmd_calculate_distance(DispatcherConsole* console, const char* args) {
    (void)console;

    if(!args || strlen(args) == 0) {
        printf("Usage: distance <city1> <city2>\n");
        return;
    }

    char city1[64], city2[64];
    if(sscanf(args, "%63s %63s", city1, city2) != 2) {
        printf("Usage: distance <city1> <city2>\n");
        return;
    }

    double dist = calculate_route_distance(city1, city2);
    if(dist < 0) {
        printf("Error: One or both cities not found.\n");
        return;
    }

    printf("\n=== DISTANCE CALCULATION ===\n");
    printf("From: %s\n", city1);
    printf("To:   %s\n", city2);
    printf("Distance: %.1f km (%.1f miles)\n", dist, dist * 0.621371);
}

void cmd_quit(DispatcherConsole* console, const char* args) {
    (void)args;
    console->running = false;
}
