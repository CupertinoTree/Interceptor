#include "CelestialModel.h"
#include <fstream>

CelestialModel::CelestialModel() {
    parseStarsRaDecCoords();
}

AltAzCoords CelestialModel::getAltAzFromRaDec(double raDeg, double decDeg, GeoLocation loc, const libsgp4::DateTime& dt) {

    // 1. Convert RA/DEC (deg) → libnova equatorial struct
    ln_equ_posn object;
    object.ra  = raDeg;
    object.dec = decDeg;

    // 2. Observer position (you must fill these with your real values)
    ln_lnlat_posn observer;
    observer.lng = loc.longitudeDeg;
    observer.lat = loc.latitudeDeg;

	double JD = dt.ToJulian();

    // 4. Compute horizontal coordinates
    ln_hrz_posn hrz;
    ln_get_hrz_from_equ(&object, &observer, JD, &hrz);

    AltAzCoords out;
    out.alt = hrz.alt;
    out.az = std::fmod(hrz.az + 180.0, 360.0);

    return out;
}

void CelestialModel::parseStarsRaDecCoords() {
    std::ifstream file("src/model/stars.json");
    nlohmann::json j;
    file >> j;

    std::vector<Star> stars = j.get<std::vector<Star>>();
    this->stars = stars;
}

void CelestialModel::updateStarsLocation(GeoLocation loc) {
    
    libsgp4::DateTime dt = libsgp4::DateTime::Now(false);

    for (auto& star : stars) {
        double raDeg = star.ra.toDegrees();
        double decDeg = star.dec.toDegrees();
        star.altAz = getAltAzFromRaDec(raDeg, decDeg, loc, dt);
    }
}