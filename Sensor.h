#ifndef SENSOR_H
#define SENSOR_H

#include "VitalGenerator.h"

#include <QObject>

#include <atomic>
#include <mutex>
#include <thread>

class Sensor : public QObject
{
    Q_OBJECT

public:
    explicit Sensor(QObject *parent = nullptr);
    ~Sensor() override;

    void start();
    void stop();
    VitalSigns snapshot() const;

signals:
    void heartRateUpdated(int value, bool abnormal);
    void spO2Updated(int value, bool abnormal);
    void temperatureUpdated(double value, bool abnormal);
    void bloodPressureUpdated(int systolic, int diastolic, bool abnormal);
    void respirationUpdated(int value, bool abnormal);

private:
    void heartRateLoop();
    void spO2Loop();
    void temperatureLoop();
    void bloodPressureLoop();
    void respirationLoop();

    void updateSharedHeartRate(int value, bool abnormal);
    void updateSharedSpO2(int value, bool abnormal);
    void updateSharedTemperature(double value, bool abnormal);
    void updateSharedBloodPressure(int systolic, int diastolic, bool abnormal);
    void updateSharedRespiration(int value, bool abnormal);

    void dispatchHeartRateUpdate(int value, bool abnormal);
    void dispatchSpO2Update(int value, bool abnormal);
    void dispatchTemperatureUpdate(double value, bool abnormal);
    void dispatchBloodPressureUpdate(int systolic, int diastolic, bool abnormal);
    void dispatchRespirationUpdate(int value, bool abnormal);

    mutable std::mutex m_mutex;
    VitalSigns m_readings;
    std::atomic<bool> m_running{false};

    std::thread m_heartRateThread;
    std::thread m_spO2Thread;
    std::thread m_temperatureThread;
    std::thread m_bloodPressureThread;
    std::thread m_respirationThread;
};

#endif // SENSOR_H
