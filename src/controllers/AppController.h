#ifndef APPCONTROLLER_H
#define APPCONTROLLER_H

#include <QObject>
#include "model/Enums.h"
#include "Vision.h"
#include "Location.h"

class CameraController;
class MountController;
class MainWindow;

class AppController : public QObject {
    Q_OBJECT
public:
    explicit AppController(MainWindow* mainWindow, QObject* parent = nullptr);
    ~AppController();

private:
    CameraController* cameraController;
    MountController* mountController;
    MainWindow* mainWindow;

    void setupConnections();
    void updateTabAvailability();

    VisionResult latestVisionResult;
    GeoLocation location;

private slots:
    // UI → Controller
    void onCameraConnectRequested(int cameraIndex);
    void onExposureChangeRequested(int value);
    void onGainChangeRequested(int value);
    void onExposureUnitChangeRequested(ExposureUnit unit);
    void onDefineULRequested();
    void onDefineLRRequested();
    void onROIResetRequested();
    void onAutodetectTargetRequested();

    void onMountConnectRequested(std::string port);
    void onLocationSetRequested(QString latitude, QString longitude, QString altitude);
    void onSyncToStarRequested(QString selectedStar);
    void onSolveAlignmentRequested();
    void onGotoTargetRequested(QString raH, QString raM, QString raS, QString deD, QString deM, QString deS);
    void onGotoHomeRequested(); 
    void onResetAlignmentRequested();
    void onSlewBtnPressed(SlewDirection direction);
    void onSlewBtnReleased();
    void onSlewFasterRequested();
    void onSlewSlowerRequested();

    // Controller → UI
    void onNewVisionResult(VisionResult vr);
    void onCameraConnected();
    void onCameraDisconnected();
    void onLocationSet(double latitude, double longitude, double altitude);
};

#endif // APPCONTROLLER_H
