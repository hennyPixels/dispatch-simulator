#ifndef CONSOLE_H
#define CONSOLE_H

#include "fleet.h"
#include "api_client.h"

typedef struct {
    Fleet* fleet;
    ApiClient* api_client;
    bool running;
} DispatcherConsole;

// Console management
DispatcherConsole* console_create(void);
void console_destroy(DispatcherConsole* console);
void console_run(DispatcherConsole* console);

// Command handlers
void cmd_help(DispatcherConsole* console, const char* args);
void cmd_list_vehicles(DispatcherConsole* console, const char* args);
void cmd_vehicle_info(DispatcherConsole* console, const char* args);
void cmd_add_vehicle(DispatcherConsole* console, const char* args);
void cmd_remove_vehicle(DispatcherConsole* console, const char* args);
void cmd_dispatch(DispatcherConsole* console, const char* args);
void cmd_route(DispatcherConsole* console, const char* args);
void cmd_find_nearest(DispatcherConsole* console, const char* args);
void cmd_list_cities(DispatcherConsole* console, const char* args);
void cmd_list_highways(DispatcherConsole* console, const char* args);
void cmd_fleet_stats(DispatcherConsole* console, const char* args);
void cmd_update_status(DispatcherConsole* console, const char* args);
void cmd_send_command(DispatcherConsole* console, const char* args);
void cmd_diagnostics(DispatcherConsole* console, const char* args);
void cmd_calculate_distance(DispatcherConsole* console, const char* args);
void cmd_quit(DispatcherConsole* console, const char* args);

// Helper functions
void print_banner(void);
void print_prompt(void);

#endif // CONSOLE_H
