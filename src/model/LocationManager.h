#ifndef LOCATIONMANAGER_H
#define LOCATIONMANAGER_H

#include "Location.h"
#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>

class LocationManager {
public:
    static bool populateAutoLocation() {

        GeoLocation loc;

        try
        {
            loc = getCurrentLocation();

            if (!loc.valid)
            {
                printf("Failed to get location from CoreLocation\n");
                
                return false;
            }

        }    catch (const std::exception &ex) {
            std::cerr << "ERROR: " << ex.what() << "\n";
            return false;
        }

        LocationManager::location = loc;

        return true;
    }

    static void setLocationDefault() {
        std::ifstream file("data/defaultLocation.json");

        if (file.is_open()) {
            nlohmann::json j;
            file >> j;
            LocationManager::location.latitudeDeg = j["latitude"];
            LocationManager::location.longitudeDeg = j["longitude"];
            LocationManager::location.altitudeM = j["altitude"];
            LocationManager::location.valid = true;
        } else {
            LocationManager::location.latitudeDeg = 0.0;
            LocationManager::location.longitudeDeg = 0.0;
            LocationManager::location.altitudeM = 0.0;
            LocationManager::location.valid = true;
        }
    }

    static void setLocation(double lat, double lon, double alt) {
        LocationManager::location.latitudeDeg = lat;
        LocationManager::location.longitudeDeg = lon;
        LocationManager::location.altitudeM = alt;
        LocationManager::location.valid = true;
    }

    static GeoLocation getLocation() {
        return LocationManager::location;
    }

private:
    inline static GeoLocation location = [] {
        GeoLocation loc;
        loc.latitudeDeg = 0.0;
        loc.longitudeDeg = 0.0;
        loc.altitudeM = 0.0;
        loc.valid = false;
        return loc;
    }();
};

#endif // LOCATIONMANAGER_H