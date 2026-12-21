#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include "model/Enums.h"
#include "model/Vision.h"
#include "model/CelestialModel.h"

class QLabel;
class QSlider;
class QComboBox;
class QPushButton;
class QTabWidget;
class CameraTab;
class MountTab;

class MainWindow : public QWidget {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

    void setFrame(const QPixmap& frame);
    void setAutodetect(bool autodetect);
    void updateVisionResult(VisionResult vr);
    void setFPS(int fps);
    void setUpperLeft(QString coords);
    void setLowerRight(QString coords);
    void setROI();
    //void setTabsEnabled(bool cameraEnabled, bool mountEnabled, bool trackingEnabled);
    void showErrorDialog(const QString& message);

    void setGainApplied(int value);
    void setExposureTimeApplied(int value, QString unit);
    void setCameraConnected();
    void setCameraDisconnected();
    void setCameraListEmpty();
    void setCameraList(QStringList list);

    void setMountConnected();
    void setLocation(double latitude, double longitude, double altitude);
    void updateStarsList(const std::vector<Star>& stars);
    void syncStarAdded(int sampleSize);
    void samplesCollected();
    void alignmentModelSolved();
    void setSlewSpeed(int siderealSpeed, bool min, bool max);

signals:
    // CameraTab to AppController
    void cameraConnectRequested(int cameraIndex);
    void exposureChangeRequested(int value);
    void gainChangeRequested(int value);
    void exposureUnitChangeRequested(ExposureUnit unit);
    void defineULRequested();
    void defineLRRequested();
    void roiResetRequested();
    void autodetectTargetRequested();

    //MountTab to AppController
    void mountConnectRequested(std::string port);
    void locationSetRequested(QString latitude, QString longitude, QString altitude);
    void syncToStarRequested(QString selectedStar);
    void resetAlignmentRequested();
    void solveAlignmentRequested();
    void gotoTargetRequested(QString raH, QString raM, QString raS, QString deD, QString deM, QString deS);
    void gotoHomeRequested();
    void slewBtnPressed(SlewDirection direction);
    void slewBtnReleased();
    void slewFasterRequested();
    void slewSlowerRequested();

private:
    void setupUI();
    void setupConnections();

    QLabel* videoLabel;
    QTabWidget* tabWidget;

    QDialog *errorDialog = nullptr;
    QLabel *errorLabel = nullptr;

    CameraTab* cameraTab;
    MountTab* mountTab;
};

#endif // MAINWINDOW_H
