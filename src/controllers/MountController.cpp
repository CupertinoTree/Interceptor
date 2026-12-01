#include "MountController.h"
#include "LocationManager.h"
#include <iostream>

MountController::MountController(QObject* parent): mount(new WaveMount()), mountState(MountState::idle) {

}

MountController::~MountController() {
    //disconnect the mount and emit disconnected
}

void MountController::connectMount(std::string port) {
    if (mount->connect(port, 115200)) {
        emit mountConnected();
        // store the connection information, the worker shouldn't (compare with cameraWorker)
    } else {
        //emit mountConnectionError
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
    emit locationSet(lat, lon, alt);
}

void MountController::setDefaultLocation() {
    if (!LocationManager::populateAutoLocation()) {
            LocationManager::setLocationDefault();
            emit errorMessage("setDefaultLocation:: diddn't get access to CoreLocation. Check the permissions in the system settings."); 
    }

    GeoLocation loc = LocationManager::getLocation();
    emit locationSet(loc.latitudeDeg, loc.longitudeDeg, loc.altitudeM);
}

void MountController::slewMount(SlewDirection direction) {
    //Check Mount status, is it doing a GOTO ?
    //Are we doing tracking?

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