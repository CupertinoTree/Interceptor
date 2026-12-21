#ifndef MOUNTCONTROLLER_H
#define MOUNTCONTROLLER_H

#include <QObject>
#include "WaveMount.h"
#include "Enums.h"
#include "CelestialModel.h"

class MountController : public ::QObject {
    Q_OBJECT
public:
    explicit MountController(QObject* parent = nullptr);
    ~MountController();

    void connectMount(std::string port);
    void setLocation(QString latitude, QString longitude, QString altitude);
    void setDefaultLocation();
    void updateStarsList(GeoLocation loc);
    void syncToStar(QString selectedStar);
    void solveAlignmentModel();
    void resetAlignment();
    void gotoTarget(QString raH, QString raM, QString raS, QString deD, QString deM, QString deS);
    void gotoHome();
    void slewMount(SlewDirection direction);
    void stopSlew();
    void slewFaster();
    void slewSlower();

signals:
    void errorMessage(const QString& message);
    void mountConnected();
    void locationSet(double latitude, double longitude, double altitude);
    void starsListUpdated(const std::vector<Star>& stars);
    void syncStarAdded(int sampleSize);
    void samplesCollected();
    void alignmentModelSolved();
    void slewSpeedChanged(int siderealSpeed, bool min, bool max);

private:
    WaveMount* mount;
    MountState mountState;
    CelestialModel celestialModel;
    int slewSpeedsSidereal[6] = {25, 50, 100, 200, 400, 800};
    int slewSpeedIndex = 5;

};

#endif // MOUNTCONTROLLER_H