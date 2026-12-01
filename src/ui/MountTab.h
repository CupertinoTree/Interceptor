#ifndef MOUNTTAB_H
#define MOUNTTAB_H

#include <QWidget>
#include "Enums.h"

class QLabel;
class QPushButton;
class QLineEdit;
class QComboBox;

class MountTab : public QWidget {
    Q_OBJECT
public:
    explicit MountTab(QWidget* parent = nullptr);

    void setMountConnected();
    void setLocation(double latitude, double longitude, double altitude);
    void setSlewSpeed(int siderealSpeed, bool min, bool max);

signals:
    void mountConnectRequested(std::string port);
    void locationSetRequested(QString latitude, QString longitude, QString altitude);
    void slewFasterRequested();
    void slewSlowerRequested();
    void stopSlewRequested();
    void slewBtnPressed(SlewDirection direction);
    void slewBtnReleased();

private:
    void setupConnections();
    void setupUI();

    QLabel* slewSpeedLabel;
    QLabel* latitudeLabel;
    QLabel* longitudeLabel;
    QLabel* altitudeLabel;
    QLabel* starSelected;
    QLabel* alignResult;

    QPushButton* connectButton;
    QPushButton* setLocationButton;
    QPushButton* syncToStar;
    QPushButton* solveAlignment;
    QPushButton* resetAlignment;
    QPushButton* gotoTarget;
    QPushButton* gotoHome;
    QPushButton* slewFasterButton;
    QPushButton* slewSlowerButton;
    QPushButton* slewUpButton;
    QPushButton* slewLeftButton;
    QPushButton* slewRightButton;
    QPushButton* slewDownButton;
    QPushButton* stopButton;

    QLineEdit* portPathLine;
    QLineEdit* latitudeLine;
    QLineEdit* longitudeLine;
    QLineEdit* altitudeLine;
    QLineEdit* raHour;
    QLineEdit* raMin;
    QLineEdit* raSec;
    QLineEdit* deDeg;
    QLineEdit* deMin;
    QLineEdit* deSec;

    QComboBox* starSelectCombo;
};

#endif