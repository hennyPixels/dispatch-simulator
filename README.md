# Fleet Telematics Dispatcher Console

A comprehensive fleet management dispatcher console written in C23 that integrates with the Open Telematics API for real-time vehicle tracking and coordination.

## Features

### Core Functionality
- **Real-time Fleet Monitoring**: Track all vehicles with live status updates
- **Vehicle Management**: Add, remove, and monitor individual vehicles
- **Route Planning**: Create optimized routes between major US cities
- **Proximity Search**: Find nearest available vehicles to any location
- **Fleet Coordination**: Dispatch vehicles and assign routes efficiently
- **API Integration**: Modular API client ready for Open Telematics API

### Geographic Database
- 30 major US cities with GPS coordinates
- 13 major interstate highways (I-5, I-10, I-15, etc.)
- Distance calculation using Haversine formula
- Route generation with waypoints and ETAs

### Fleet Operations
- Vehicle status tracking (IDLE, DRIVING, STOPPED, MAINTENANCE, OFFLINE, EMERGENCY)
- Real-time location monitoring
- Fuel level monitoring
- Odometer tracking
- Cargo weight management
- Driver assignment

## Building and Running

### Prerequisites
- GCC 13.3.0 or later (with C23 support via -std=c2x)
- Make
- Linux/Unix environment

### Compilation

```bash
# Build the program
make

# Clean build artifacts
make clean

# Build and run
make run
```

### Running Manually

```bash
./dispatcher
```

## Usage

### Command Reference

#### Fleet Monitoring
- `list` - List all vehicles in the fleet
- `list <STATUS>` - Filter vehicles by status (IDLE, DRIVING, etc.)
- `info <vehicle_id>` - Show detailed information for a vehicle
- `stats` - Display comprehensive fleet statistics
- `update [vehicle_id]` - Sync with API (all vehicles or specific one)

#### Vehicle Management
- `add <vehicle_id> <driver_name>` - Register a new vehicle
- `remove <vehicle_id>` - Remove a vehicle from the fleet
- `command <vehicle_id> <command>` - Send command to vehicle
- `diag <vehicle_id>` - Get vehicle diagnostics from API

#### Fleet Coordination
- `dispatch <vehicle_id> <city>` - Dispatch vehicle to a city
- `route <vehicle_id> <from_city> <to_city>` - Assign complete route
- `nearest <city>` - Find nearest available vehicle to location

#### Geographic Data
- `cities` - List all available cities in database
- `highways` - List major interstate highways
- `distance <city1> <city2>` - Calculate distance between cities

#### System Commands
- `help` - Show all available commands
- `help <command>` - Show detailed help for specific command
- `quit` or `exit` - Exit the console

### Example Session

```
dispatcher> list
Shows all vehicles with status, location, speed, fuel

dispatcher> dispatch TRK-001 Chicago
Dispatches vehicle TRK-001 to Chicago with ETA

dispatcher> route TRK-002 New York Los Angeles
Creates complete route plan with waypoints

dispatcher> nearest Boston
Finds closest available vehicle to Boston

dispatcher> stats
Shows fleet statistics and status breakdown
```

## Architecture

### Modular Design

```
main.c           - Program entry point
console.c/h      - Interactive dispatcher console interface
fleet.c/h        - Fleet management and coordination logic
telematics.c/h   - Core data structures and calculations
geography.c/h    - Geographic database and routing
api_client.c/h   - Open Telematics API integration (modular)
```

### API Client Module

The API client is designed for easy integration with the actual Open Telematics API:

- **Simulated Mode**: Works standalone with simulated data
- **Production Ready**: Structured for libcurl HTTP requests
- **Modular**: Easy to extend with additional endpoints
- **Error Handling**: Comprehensive error codes and reporting

To integrate with real API:
1. Implement HTTP requests using libcurl in `api_client.c`
2. Add JSON parsing (e.g., using cJSON or similar)
3. Update API_BASE_URL to actual endpoint
4. Add authentication token handling

## System Procedures

### Fleet Monitoring Workflow
1. Use `list` to view all vehicle status
2. Use `info <vehicle_id>` for detailed vehicle data
3. Monitor fuel levels and maintenance needs
4. Track vehicle locations in real-time

### Dispatch Procedures
1. Identify available vehicles with `list IDLE`
2. Find nearest vehicle with `nearest <city>`
3. Dispatch vehicle with `dispatch <vehicle_id> <city>`
4. Monitor progress with periodic `info` and `update`

### Route Assignment
1. Plan route with geographic data (`cities`, `distance`)
2. Assign route with `route <vehicle_id> <from> <to>`
3. Review waypoints and ETAs
4. Update vehicle status with `update`

### Emergency Response
1. Monitor for EMERGENCY status vehicles
2. Use `nearest` to find closest assistance
3. Dispatch emergency support
4. Use `command` to send instructions

## Technical Details

### Data Structures
- **Vehicle**: Complete vehicle state with GPS, status, fuel, etc.
- **Fleet**: Dynamic array of vehicles with capacity management
- **GeoCoordinate**: GPS coordinates with altitude
- **RoutePoint**: Waypoint with description, distance, and ETA

### Distance Calculation
Uses Haversine formula for accurate great-circle distances between GPS coordinates.

### C23 Features
- Uses `-std=c2x` for latest C standard features
- Modern string handling and safety features
- Improved struct initialization

## Future Enhancements

- Real-time API integration with libcurl
- JSON parsing for API responses
- Persistent storage (SQLite)
- Map visualization
- Traffic data integration
- Fuel optimization algorithms
- Historical route tracking
- Multi-dispatcher support

## License

Educational/Demonstration Project

## Author

Created as a comprehensive telematics dispatcher console demonstration.
