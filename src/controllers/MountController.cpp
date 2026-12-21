#include "MountController.h"
#include "LocationManager.h"
#include <iostream>

MountController::MountController(QObject* parent): mount(new WaveMount()), mountState(MountState::idle), celestialModel() {
    //connect signals and slots

}

MountController::~MountController() {
    //disconnect the mount and emit disconnected
}

void MountController::connectMount(std::string port) {
    if (mount->connect(port, 115200)) {
        emit mountConnected();
        // store the connection information, the worker shouldn't (compare with cameraWorker)
    } else {
        emit errorMessage("connectMount:: Failed to connect to mount on port: " + QString::fromStdString(port));
    }
}

void MountController::setLocation(QString latitude, QString longitude, QString altitude) {
    bool latOk, lonOk, altOk;
    double lat = latitude.toDouble(&latOk);
    double lon = longitude.toDouble(&lonOk);
    double alt = altitude.toDouble(&altOk);

    if (!latOk || !lonOk || !altOk) {
        emit errorMessage("setLocation:: The lat, long and alt values must be valid numbers."); 
        return;
    }

    if (lat < -90.0 || lat > 90.0) {
        emit errorMessage("setLocation:: Latitude must be in the range [-90, 90]"); 
        return;
    }

    if (lon < -180.0 || lon > 180.0) {
        emit errorMessage("setLocation:: Longitude must be in the range [-180, 180]"); 
        return;
    }

    if (alt < 0) {
        emit errorMessage("setLocation:: Altitude must be a positive number."); 
        return;
    }

    LocationManager::setLocation(lat, lon, alt);
    updateStarsList(GeoLocation{lat, lon, alt, true});
    emit locationSet(lat, lon, alt);
}

void MountController::setDefaultLocation() {
    if (!LocationManager::populateAutoLocation()) {
            LocationManager::setLocationDefault();
            emit errorMessage("setDefaultLocation:: diddn't get access to CoreLocation. Check the permissions in the system settings."); 
    }

    GeoLocation loc = LocationManager::getLocation();
    updateStarsList(loc);
    emit locationSet(loc.latitudeDeg, loc.longitudeDeg, loc.altitudeM);
}

void MountController::updateStarsList(GeoLocation loc) {
    celestialModel.updateStarsLocation(loc);

    std::vector<Star> visibleStars = celestialModel.stars;

    //Erase stars that are not visible (alt < 10°)
    for (auto it = visibleStars.begin(); it != visibleStars.end(); ) {
        if (it->altAz.alt < 10.0) {
            it = visibleStars.erase(it);
        } else {
            ++it;
        }
    }

    //Sort the stars by altitude (highest first)
    std::sort(visibleStars.begin(), visibleStars.end(), [](const Star& a, const Star& b) {
        return a.altAz.alt > b.altAz.alt;
    });

    emit starsListUpdated(visibleStars);

    // We need to reset the alignment model and samples
    resetAlignment();
}

void MountController::syncToStar(QString selectedStar) {

    //Find the star in the celestialModel.stars vector
    auto it = std::find_if(celestialModel.stars.begin(), celestialModel.stars.end(), [&](const Star& star) {
        return QString::fromStdString(star.name) == selectedStar;
    });

    if (it != celestialModel.stars.end()) {
        //We found the star, now we can sync the mount to its current Alt/Az
        AltAzCoords altAz = celestialModel.getAltAzFromRaDec(it->ra.toDegrees(), it->dec.toDegrees(), LocationManager::getLocation(), libsgp4::DateTime::Now(false));
        
        try {
            mount->syncToAltAz(altAz.alt, altAz.az);
            emit syncStarAdded(mount->getAlignmentSampleSize());

            if (mount->getAlignmentSampleSize() == 3) {
                emit samplesCollected();
            }
        } catch (const std::exception& e) {
            emit errorMessage("syncToStar:: " + QString::fromStdString(e.what()));
        }
    } else {
        emit errorMessage("syncToStar:: Selected star not found in the stars list.");
    }
}

void MountController::solveAlignmentModel() {
    if (mount->getAlignmentSampleSize() != 3) {
        emit errorMessage("solveAlignmentModel:: You need 3 samples to solve the alignment model.");
        return;
    } 

    if (mount->solveAlignmentModel()) {
        emit alignmentModelSolved();
    } else {
        emit errorMessage("solveAlignmentModel:: Failed to solve the alignment model. Please ensure you have enough samples and they are accurate.");
    }
}

void MountController::resetAlignment() {
    //Reset the alignment model and clear the samples
    mount->clearAlignmentModel();
}

void MountController::gotoTarget(QString raH, QString raM, QString raS, QString deD, QString deM, QString deS) {
    //if (mountState != MountState::idle) { return; }
    //Incorporate mount state logic

    //Convert RA/DEC to degrees
    HMSCoords ra{raH.toInt(), raM.toInt(), raS.toDouble()};
    DMSCoords dec{deD.toInt(), deM.toInt(), deS.toDouble()};

    double raDeg = ra.toDegrees();
    double decDeg = dec.toDegrees();

    GeoLocation loc = LocationManager::getLocation();
    libsgp4::DateTime dt = libsgp4::DateTime::Now(false);

    AltAzCoords altAz = celestialModel.getAltAzFromRaDec(raDeg, decDeg, loc, dt);

    try {
        mount->gotoAltAzDeg(altAz.alt, altAz.az);
        //mountState = MountState::gotoInProgress;
    } catch (const std::exception& e) {
        emit errorMessage("gotoTarget:: " + QString::fromStdString(e.what()));
    }
}

void MountController::gotoHome() {
    try {
        mount->gotoHome();
        //mountState = MountState::gotoInProgress;
    } catch (const std::exception& e) {
        emit errorMessage("gotoHome:: " + QString::fromStdString(e.what()));
    }
}

void MountController::slewMount(SlewDirection direction) {
    //Check Mount status, is it doing a GOTO ?
    //Are we tracking?

    //Are we connected to the mount?

    if (mountState != MountState::idle) { return; }
    mountState = MountState::slewInProgress;

    double raRate = 0;
    double deRate = 0;

    switch (direction)
    {
    case SlewDirection::left:
        raRate = -slewSpeedsSidereal[slewSpeedIndex];
        break;
    case SlewDirection::right:
        raRate = slewSpeedsSidereal[slewSpeedIndex];
        break;
    case SlewDirection::up:
        deRate = slewSpeedsSidereal[slewSpeedIndex];
        break;
    case SlewDirection::down:
        deRate = -slewSpeedsSidereal[slewSpeedIndex];
        break;
    default:
        break;
    }

    mount->slewAtRates(raRate, deRate);
}

void MountController::stopSlew() {
    //check if GOTO etc

    if (mountState == MountState::gotoInProgress) { return; }

    if (mount->stopAll()) {
        mountState = MountState::idle;
    }

    //Add error management
}

void MountController::slewFaster() {
    if (mountState != MountState::idle) { return; }

    if (slewSpeedIndex >= 5) { return; }

    slewSpeedIndex++;

    emit slewSpeedChanged(slewSpeedsSidereal[slewSpeedIndex], false, (slewSpeedIndex >= 5));
}

void MountController::slewSlower() {
    if (mountState != MountState::idle) { return; }

    if (slewSpeedIndex <= 0) { return; }

    slewSpeedIndex--;

    emit slewSpeedChanged(slewSpeedsSidereal[slewSpeedIndex], (slewSpeedIndex <= 0), false);
}