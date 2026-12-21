#ifndef CELESTIALMODEL_H
#define CELESTIALMODEL_H

#include <libnova/transform.h>
#include <libnova/julian_day.h>
#include <libnova/utility.h>
#include <libnova/sidereal_time.h>
#include <stdio.h>

#include "sgp4/DateTime.h"
#include "Location.h"
#include "AlignmentModel.h"
#include <string>

#include <nlohmann/json.hpp>

struct HMSCoords {
    int hours;
    int minutes;
    double seconds;

    double toDegrees() const {
        double hours = this->hours + this->minutes / 60.0 + this->seconds / 3600.0;
        return hours * 15.0;
    }
};

//Overload for json parsing
inline void from_json(const nlohmann::json& j, HMSCoords& hms)
    {
        j.at("h").get_to(hms.hours);
        j.at("m").get_to(hms.minutes);
        j.at("s").get_to(hms.seconds);
    }

struct DMSCoords {
    int degrees;     // can be negative
    int minutes;
    double seconds;

    double toDegrees() const {
        double sign = (this->degrees < 0) ? -1.0 : 1.0;
        double absDeg = std::abs(this->degrees) + this->minutes / 60.0 + this->seconds / 3600.0;
        return sign * absDeg;
    }
};

inline void from_json(const nlohmann::json& j, DMSCoords& dms)
    {
        j.at("d").get_to(dms.degrees);
        j.at("m").get_to(dms.minutes);
        j.at("s").get_to(dms.seconds);
    }

struct Star {
    std::string name;
    HMSCoords ra;
    DMSCoords dec;
    AltAzCoords altAz = {-1.0, -1.0};
};

inline void from_json(const nlohmann::json& j, Star& star)
    {
        j.at("name").get_to(star.name);
        j.at("ra").get_to(star.ra);
        j.at("dec").get_to(star.dec);
    }

class CelestialModel {

    public:
        CelestialModel();
        void updateStarsLocation(GeoLocation loc);
        AltAzCoords getAltAzFromRaDec(double raDeg, double decDeg, GeoLocation loc, const libsgp4::DateTime& dt);

        std::vector<Star> stars;

    private:
        void parseStarsRaDecCoords();
        

};

#endif