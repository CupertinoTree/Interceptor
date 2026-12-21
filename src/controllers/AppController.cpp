#include "AppController.h"
#include "CameraController.h"
#include "MountController.h"
#include "ui/MainWindow.h"
#include <iostream>

AppController::AppController(MainWindow* mw, QObject* parent)
    : QObject(parent),
      mainWindow(mw),
      cameraController(new CameraController(this)),
      mountController(new MountController(this))
{
        setupConnections();
        mountController->setDefaultLocation();
}

AppController::~AppController() { 
    std::cout << "destroying AppController" << std::endl;
 }

void AppController::setupConnections()
{
        //
        // UI → Controller
        //
        connect(mainWindow, &MainWindow::cameraConnectRequested,
                this, &AppController::onCameraConnectRequested);

        connect(mainWindow, &MainWindow::exposureChangeRequested,
                this, &AppController::onExposureChangeRequested);

        connect(mainWindow, &MainWindow::gainChangeRequested,
                this, &AppController::onGainChangeRequested);

        connect(mainWindow, &MainWindow::exposureUnitChangeRequested,
                this, &AppController::onExposureUnitChangeRequested);

        connect(mainWindow, &MainWindow::defineULRequested,
                this, &AppController::onDefineULRequested);

        connect(mainWindow, &MainWindow::defineLRRequested,
                this, &AppController::onDefineLRRequested);

        connect(mainWindow, &MainWindow::roiResetRequested,
                this, &AppController::onROIResetRequested);

        connect(mainWindow, &MainWindow::autodetectTargetRequested,
                this, &AppController::onAutodetectTargetRequested);

        connect(mainWindow, &MainWindow::mountConnectRequested,
                this, &AppController::onMountConnectRequested);
        
        connect(mainWindow, &MainWindow::locationSetRequested,
                this, &AppController::onLocationSetRequested);

        connect(mainWindow, &MainWindow::syncToStarRequested,
                this, &AppController::onSyncToStarRequested);

        connect(mainWindow, &MainWindow::solveAlignmentRequested,
                this, &AppController::onSolveAlignmentRequested);

        connect(mainWindow, &MainWindow::gotoTargetRequested,
                this, &AppController::onGotoTargetRequested);

        connect(mainWindow, &MainWindow::gotoHomeRequested,
                this, &AppController::onGotoHomeRequested);
        
        connect(mainWindow, &MainWindow::resetAlignmentRequested,
                this, &AppController::onResetAlignmentRequested);

        connect(mainWindow, &MainWindow::slewBtnPressed,
                this, &AppController::onSlewBtnPressed);

        connect(mainWindow, &MainWindow::slewBtnReleased,
                this, &AppController::onSlewBtnReleased);

        connect(mainWindow, &MainWindow::slewFasterRequested,
                this, &AppController::onSlewFasterRequested);

        connect(mainWindow, &MainWindow::slewSlowerRequested,
                this, &AppController::onSlewSlowerRequested);

        //
        // Controller → UI
        //
        connect(cameraController, &CameraController::cameraConnected,
                this, &AppController::onCameraConnected);

        connect(cameraController, &CameraController::cameraDisconnected,
                this, &AppController::onCameraDisconnected);

        connect(cameraController, &CameraController::errorMessage,
                mainWindow, &MainWindow::showErrorDialog);
        
        connect(cameraController, &CameraController::frameReadyForUI,
                mainWindow, &MainWindow::setFrame);

        connect(cameraController, &CameraController::setCameraListEmpty,
                mainWindow, &MainWindow::setCameraListEmpty);

        connect(cameraController, &CameraController::setCameraList,
                mainWindow, &MainWindow::setCameraList);

        connect(cameraController, &CameraController::newVisionResult, 
                this, &AppController::onNewVisionResult);

        connect(cameraController, &CameraController::autodetectSet,
                mainWindow, &MainWindow::setAutodetect);

        connect(cameraController, &CameraController::upperLeftSet,
                mainWindow, &MainWindow::setUpperLeft);

        connect(cameraController, &CameraController::lowerRightSet,
                mainWindow, &MainWindow::setLowerRight);

        connect(cameraController, &CameraController::ROISet,
                mainWindow, &MainWindow::setROI);

        connect(cameraController, &CameraController::fpsUpdated,
                mainWindow, &MainWindow::setFPS);

        connect(cameraController, &CameraController::gainApplied,
                mainWindow, &MainWindow::setGainApplied);

        connect(cameraController, &CameraController::exposureTimeApplied,
                mainWindow, &MainWindow::setExposureTimeApplied);

        // Mount controller
        connect(mountController, &MountController::mountConnected,
                mainWindow, &MainWindow::setMountConnected);

        connect(mountController, &MountController::errorMessage,
                mainWindow, &MainWindow::showErrorDialog);

        connect(mountController, &MountController::locationSet,
                this, &AppController::onLocationSet);

        connect(mountController, &MountController::starsListUpdated,
                mainWindow, &MainWindow::updateStarsList);

        connect(mountController, &MountController::syncStarAdded,
                mainWindow, &MainWindow::syncStarAdded);

        connect(mountController, &MountController::samplesCollected,
                mainWindow, &MainWindow::samplesCollected);

        connect(mountController, &MountController::alignmentModelSolved,
                mainWindow, &MainWindow::alignmentModelSolved);

        connect(mountController, &MountController::slewSpeedChanged,
                mainWindow, &MainWindow::setSlewSpeed);

}


//
// UI → Controller
//
void AppController::onCameraConnectRequested(int cameraIndex)
{
    cameraController->selectCamera(cameraIndex);
}

void AppController::onAutodetectTargetRequested() {
    cameraController->setAutodetect();
}

void AppController::onGainChangeRequested(int value)
{
    cameraController->setGain(value);
}

void AppController::onExposureChangeRequested(int value)
{
    cameraController->setExposure(value);
}

void AppController::onExposureUnitChangeRequested(ExposureUnit unit)
{
    cameraController->setExposureUnit(unit);
}

void AppController::onDefineULRequested() {
    cameraController->defineROIUpperLeft(latestVisionResult.x, latestVisionResult.y);
}

void AppController::onDefineLRRequested() {
    cameraController->defineROILowerRight(latestVisionResult.x, latestVisionResult.y);
}

void AppController::onROIResetRequested() {
    cameraController->resetROI();
}

// Mount Controller
void AppController::onMountConnectRequested(std::string port) {
    mountController->connectMount(port);
}

void AppController::onLocationSetRequested(QString latitude, QString longitude, QString altitude) {
    mountController->setLocation(latitude, longitude, altitude);
}

void AppController::onSyncToStarRequested(QString selectedStar) {
        mountController->syncToStar(selectedStar);
}

void AppController::onSolveAlignmentRequested() {
        mountController->solveAlignmentModel();
}

void AppController::onResetAlignmentRequested() {
    //Updating the stars lists and resetting the alignment model is the same thing
    mountController->updateStarsList(location);
}

void AppController::onGotoTargetRequested(QString raH, QString raM, QString raS, QString deD, QString deM, QString deS) {
        mountController->gotoTarget(raH, raM, raS, deD, deM, deS);
}

void AppController::onGotoHomeRequested() {
        mountController->gotoHome();
}

void AppController::onSlewBtnPressed(SlewDirection direction) {
        mountController->slewMount(direction);
}

void AppController::onSlewBtnReleased() {
        mountController->stopSlew();
}

void AppController::onSlewFasterRequested() {
        mountController->slewFaster();
}

void AppController::onSlewSlowerRequested() {
        mountController->slewSlower();
}

//
// Controller → UI
//
void AppController::onNewVisionResult(VisionResult vr) {
    if (vr.found) {
        latestVisionResult = vr;
    }

    mainWindow->updateVisionResult(vr);
}

void AppController::onCameraConnected()
{
    mainWindow->setCameraConnected();
    //mainWindow->setTabsEnabled(true, true, true);
}

void AppController::onCameraDisconnected()
{
    // latestVisionResult.found can never be false except here after reset
    latestVisionResult = VisionResult();
    mainWindow->setCameraDisconnected();
    /////////////////////////////////////// Stop the tracking loop
    //mainWindow->setTabsEnabled(false, false, false);
}

void AppController::onLocationSet(double latitude, double longitude, double altitude) {
    
        location = GeoLocation{latitude, longitude, altitude, true};

        mainWindow->setLocation(latitude, longitude, altitude);
}