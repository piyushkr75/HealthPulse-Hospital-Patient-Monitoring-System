#include "Sensor.h"

#include <QMetaObject>

#include <chrono>
#include <thread>

namespace {

constexpr auto kSampleInterval = std::chrono::seconds(1);

} // namespace

Sensor::Sensor(QObject *parent)
    : QObject(parent)
{
    m_readings.heartRate = 72;
    m_readings.spO2 = 98;
    m_readings.temperature = 36.8;
    m_readings.systolic = 120;
    m_readings.diastolic = 80;
    m_readings.respiration = 16;
}

Sensor::~Sensor()
{
    stop();
}

void Sensor::start()
{
    if (m_running.exchange(true)) {
        return;
    }

    m_heartRateThread = std::thread(&Sensor::heartRateLoop, this);
    m_spO2Thread = std::thread(&Sensor::spO2Loop, this);
    m_temperatureThread = std::thread(&Sensor::temperatureLoop, this);
    m_bloodPressureThread = std::thread(&Sensor::bloodPressureLoop, this);
    m_respirationThread = std::thread(&Sensor::respirationLoop, this);
}

void Sensor::stop()
{
    if (!m_running.exchange(false)) {
        return;
    }

    if (m_heartRateThread.joinable()) {
        m_heartRateThread.join();
    }
    if (m_spO2Thread.joinable()) {
        m_spO2Thread.join();
    }
    if (m_temperatureThread.joinable()) {
        m_temperatureThread.join();
    }
    if (m_bloodPressureThread.joinable()) {
        m_bloodPressureThread.join();
    }
    if (m_respirationThread.joinable()) {
        m_respirationThread.join();
    }
}

VitalSigns Sensor::snapshot() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_readings;
}

void Sensor::heartRateLoop()
{
    HeartRateGenerator generator;

    while (m_running.load()) {
        bool abnormal = false;
        const int value = generator.generateNext(&abnormal);

        updateSharedHeartRate(value, abnormal);
        dispatchHeartRateUpdate(value, abnormal);

        std::this_thread::sleep_for(kSampleInterval);
    }
}

void Sensor::spO2Loop()
{
    SpO2Generator generator;

    while (m_running.load()) {
        bool abnormal = false;
        const int value = generator.generateNext(&abnormal);

        updateSharedSpO2(value, abnormal);
        dispatchSpO2Update(value, abnormal);

        std::this_thread::sleep_for(kSampleInterval);
    }
}

void Sensor::temperatureLoop()
{
    TemperatureGenerator generator;

    while (m_running.load()) {
        bool abnormal = false;
        const double value = generator.generateNext(&abnormal);

        updateSharedTemperature(value, abnormal);
        dispatchTemperatureUpdate(value, abnormal);

        std::this_thread::sleep_for(kSampleInterval);
    }
}

void Sensor::bloodPressureLoop()
{
    BloodPressureGenerator generator;

    while (m_running.load()) {
        const BloodPressureReading reading = generator.generateNext();

        updateSharedBloodPressure(reading.systolic, reading.diastolic, reading.abnormal);
        dispatchBloodPressureUpdate(reading.systolic, reading.diastolic, reading.abnormal);

        std::this_thread::sleep_for(kSampleInterval);
    }
}

void Sensor::respirationLoop()
{
    RespirationGenerator generator;

    while (m_running.load()) {
        bool abnormal = false;
        const int value = generator.generateNext(&abnormal);

        updateSharedRespiration(value, abnormal);
        dispatchRespirationUpdate(value, abnormal);

        std::this_thread::sleep_for(kSampleInterval);
    }
}

void Sensor::updateSharedHeartRate(int value, bool abnormal)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_readings.heartRate = value;
    m_readings.heartRateAbnormal = abnormal;
}

void Sensor::updateSharedSpO2(int value, bool abnormal)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_readings.spO2 = value;
    m_readings.spO2Abnormal = abnormal;
}

void Sensor::updateSharedTemperature(double value, bool abnormal)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_readings.temperature = value;
    m_readings.temperatureAbnormal = abnormal;
}

void Sensor::updateSharedBloodPressure(int systolic, int diastolic, bool abnormal)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_readings.systolic = systolic;
    m_readings.diastolic = diastolic;
    m_readings.bloodPressureAbnormal = abnormal;
}

void Sensor::updateSharedRespiration(int value, bool abnormal)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_readings.respiration = value;
    m_readings.respirationAbnormal = abnormal;
}

void Sensor::dispatchHeartRateUpdate(int value, bool abnormal)
{
    QMetaObject::invokeMethod(
        this,
        [this, value, abnormal]() {
            emit heartRateUpdated(value, abnormal);
        },
        Qt::QueuedConnection);
}

void Sensor::dispatchSpO2Update(int value, bool abnormal)
{
    QMetaObject::invokeMethod(
        this,
        [this, value, abnormal]() {
            emit spO2Updated(value, abnormal);
        },
        Qt::QueuedConnection);
}

void Sensor::dispatchTemperatureUpdate(double value, bool abnormal)
{
    QMetaObject::invokeMethod(
        this,
        [this, value, abnormal]() {
            emit temperatureUpdated(value, abnormal);
        },
        Qt::QueuedConnection);
}

void Sensor::dispatchBloodPressureUpdate(int systolic, int diastolic, bool abnormal)
{
    QMetaObject::invokeMethod(
        this,
        [this, systolic, diastolic, abnormal]() {
            emit bloodPressureUpdated(systolic, diastolic, abnormal);
        },
        Qt::QueuedConnection);
}

void Sensor::dispatchRespirationUpdate(int value, bool abnormal)
{
    QMetaObject::invokeMethod(
        this,
        [this, value, abnormal]() {
            emit respirationUpdated(value, abnormal);
        },
        Qt::QueuedConnection);
}
