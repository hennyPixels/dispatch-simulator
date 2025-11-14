# Fleet Dispatcher Console - Quick Start Guide

## Build and Run

```bash
# Build the program
make

# Run the dispatcher console
./dispatcher
```

## Quick Command Examples

### View Fleet Status
```
dispatcher> list
```
Shows all vehicles with their current status, location, speed, and fuel levels.

### Get Detailed Vehicle Info
```
dispatcher> info TRK-001
```
Displays comprehensive information about vehicle TRK-001.

### View Available Cities
```
dispatcher> cities
```
Lists all 30 major US cities available for routing.

### Dispatch a Vehicle
```
dispatcher> dispatch TRK-001 Chicago
```
Sends TRK-001 to Chicago with calculated distance and ETA.

### Find Nearest Vehicle
```
dispatcher> nearest Boston
```
Finds which vehicle is closest to Boston.

### Calculate Distance
```
dispatcher> distance Chicago Miami
```
Calculates the distance between two cities.

### Fleet Statistics
```
dispatcher> stats
```
Shows comprehensive fleet statistics including status breakdown and fuel levels.

### Update from API
```
dispatcher> update
```
Syncs all vehicle data with the telematics API (simulated mode).

### Get Help
```
dispatcher> help
dispatcher> help route
dispatcher> help dispatch
```
Shows general help or detailed help for specific commands.

## Sample Interactive Session

```
dispatcher> list
=== FLEET ROSTER ===
Total Vehicles: 4

TRK-001  John Smith    IDLE       New York      0.0 km/h    85.0%
TRK-002  Jane Doe      DRIVING    Los Angeles   95.0 km/h   65.0%
TRK-003  Bob Johnson   IDLE       Chicago       0.0 km/h    92.0%
TRK-004  Alice W.      MAINT.     Houston       0.0 km/h    45.0%

dispatcher> nearest Seattle
=== NEAREST VEHICLE TO Seattle ===
Vehicle ID: TRK-002
Driver:     Jane Doe
Distance:   1545.3 km

dispatcher> dispatch TRK-003 Miami
=== DISPATCH ORDER ===
Vehicle: TRK-003
Driver: Bob Johnson
Destination: 25.761700°N, 80.191800°W
Distance: 1917.3 km
ETA: 2025-11-15 11:54

dispatcher> stats
=== FLEET STATISTICS ===
Total Vehicles: 4
Status Breakdown:
  IDLE:        2
  DRIVING:     1
  MAINTENANCE: 1
Average Fuel Level: 71.8%

dispatcher> quit
```

## Key Features

### Fleet Monitoring
- Real-time vehicle tracking
- Status monitoring (IDLE, DRIVING, STOPPED, MAINTENANCE, OFFLINE, EMERGENCY)
- Fuel level tracking
- Odometer readings

### Geographic Data
- 30 major US cities
- 13 major interstate highways (I-5, I-10, I-15, I-20, I-25, I-35, I-40, I-55, I-70, I-75, I-80, I-90, I-95)
- Accurate distance calculations using Haversine formula
- Route planning with waypoints and ETAs

### Fleet Coordination
- Dispatch vehicles to cities
- Find nearest available vehicles
- Assign multi-city routes
- Send commands to vehicles
- Monitor diagnostics

## API Integration

The system is built with a modular API client ready for integration with the Open Telematics API:

- **Current Mode**: Simulated (works standalone)
- **Production Ready**: Structured for real HTTP/JSON integration
- **Easy Extension**: Add endpoints in `api_client.c`

To integrate with real API:
1. Install libcurl: `sudo apt-get install libcurl4-openssl-dev`
2. Implement HTTP calls in `api_client.c`
3. Add JSON parsing (cJSON, jsmn, or similar)
4. Update `Makefile` with `-lcurl` flag

## Troubleshooting

### Build Issues
- Ensure GCC 13.3.0 or later is installed
- Use `-std=c2x` or `-std=c23` for C23 support
- Install build-essential: `sudo apt-get install build-essential`

### City Names
- Use single-word city names or check available cities with `cities` command
- Examples: Chicago, Boston, Miami (not "New York" - use "New" or check exact name)

### Commands Not Working
- Type `help` for command list
- Type `help <command>` for detailed usage
- Check command syntax examples in help output

## Advanced Usage

### Adding Vehicles
```
dispatcher> add TRK-005 Mike Davis
```

### Removing Vehicles
```
dispatcher> remove TRK-005
```

### Sending Commands
```
dispatcher> command TRK-001 START_ENGINE
```

### Vehicle Diagnostics
```
dispatcher> diag TRK-001
```

### Status Filtering
```
dispatcher> list DRIVING
dispatcher> list IDLE
dispatcher> list MAINTENANCE
```

## Next Steps

1. Explore all commands with `help`
2. Test fleet coordination features
3. Review geographic database
4. Integrate with real API for production use

Enjoy using the Fleet Telematics Dispatcher Console!
