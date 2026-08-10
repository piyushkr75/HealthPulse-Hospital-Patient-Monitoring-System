#include "AppController.h"

#include <QMetaObject>

AppController::AppController(QObject *parent)
    : QObject(parent)
    , m_patientManager(std::make_unique<PatientManager>())
    , m_alertManager(std::make_unique<AlertManager>(this))
    , m_logger(std::make_unique<Logger>())
    , m_database(std::make_unique<Database>())
    , m_sensor(std::make_unique<Sensor>(this))
{
    connect(m_sensor.get(), &Sensor::heartRateUpdated, this, &AppController::onHeartRateUpdated, Qt::QueuedConnection);
    connect(m_sensor.get(), &Sensor::spO2Updated, this, &AppController::onSpO2Updated, Qt::QueuedConnection);
    connect(m_sensor.get(), &Sensor::temperatureUpdated, this, &AppController::onTemperatureUpdated, Qt::QueuedConnection);
    connect(m_sensor.get(), &Sensor::bloodPressureUpdated, this, &AppController::onBloodPressureUpdated, Qt::QueuedConnection);
    connect(m_sensor.get(), &Sensor::respirationUpdated, this, &AppController::onRespirationUpdated, Qt::QueuedConnection);
    connect(m_alertManager.get(), &AlertManager::alertRaised, this, &AppController::alertRaised, Qt::QueuedConnection);
}

AppController::~AppController() = default;

void AppController::initialize()
{
    loadData();
    m_sensor->start();
}

void AppController::shutdown()
{
    m_sensor->stop();
    saveData();
}

void AppController::reloadData()
{
    loadData();
}

bool AppController::addPatient(const Patient &patient, QString *errorMessage)
{
    const bool result = m_patientManager->addPatient(patient, errorMessage);
    if (result) {
        saveData();
    }
    return result;
}

bool AppController::editPatient(const Patient &patient, QString *errorMessage)
{
    const bool result = m_patientManager->editPatient(patient, errorMessage);
    if (result) {
        saveData();
    }
    return result;
}

bool AppController::deletePatient(const QString &patientId, QString *errorMessage)
{
    const bool result = m_patientManager->deletePatient(patientId, errorMessage);
    if (result) {
        saveData();
    }
    return result;
}

std::vector<Patient> AppController::searchPatients(const QString &query) const
{
    return m_patientManager->searchPatient(query);
}

std::vector<Patient> AppController::allPatients() const
{
    return m_patientManager->allPatients();
}

std::vector<LogEntry> AppController::allLogs() const
{
    return m_logger->allLogs();
}

std::vector<LogEntry> AppController::searchAndFilterLogs(const QString &query,
                                                         const QString &vitalFilter,
                                                         const QString &alertFilter,
                                                         const QString &patientFilter) const
{
    return m_logger->searchAndFilterLogs(query, vitalFilter, alertFilter, patientFilter);
}

const std::vector<AlertRecord> &AppController::alerts() const
{
    return m_alertManager->alerts();
}

VitalSigns AppController::currentReadings() const
{
    return m_sensor->snapshot();
}

AlertSeverity AppController::checkHeartRate(int value) const
{
    return m_alertManager->checkHeartRate(value);
}

AlertSeverity AppController::checkSpO2(int value) const
{
    return m_alertManager->checkSpO2(value);
}

AlertSeverity AppController::checkTemperature(double value) const
{
    return m_alertManager->checkTemperature(value);
}

AlertSeverity AppController::checkBloodPressure(int systolic, int diastolic) const
{
    return m_alertManager->checkBloodPressure(systolic, diastolic);
}

AlertSeverity AppController::checkRespiration(int value) const
{
    return m_alertManager->checkRespiration(value);
}

const AppSettings &AppController::settings() const
{
    return m_currentSettings;
}

void AppController::applySettings(const AppSettings &settings)
{
    m_currentSettings = settings;
    m_database->settings() = settings;
    emit settingsApplied();
}

void AppController::saveData() const
{
    m_database->saveAll(m_patientManager->allPatients(), m_logger->allLogs(), m_currentSettings);
}

void AppController::startMonitoring()
{
    m_sensor->start();
}

void AppController::stopMonitoring()
{
    m_sensor->stop();
}

QString AppController::monitoredPatientName() const
{
    const std::vector<Patient> patients = m_patientManager->allPatients();
    if (!patients.empty()) {
        return patients.front().name();
    }
    return QStringLiteral("Monitored Patient");
}

void AppController::loadData()
{
    try {
        std::vector<Patient> patients;
        std::vector<LogEntry> logs;
        AppSettings settings;

        m_database->loadAll(&patients, &logs, &settings);
        m_patientManager->setPatients(patients);
        m_logger->setLogs(logs);
        m_currentSettings = settings;
    } catch (const DatabaseException &) {
        m_patientManager->setPatients({});
        m_logger->setLogs({});
        m_currentSettings = m_database->settings();
    }
}

QString AppController::currentPatientName() const
{
    return monitoredPatientName();
}

void AppController::dispatchVitalChange(const QString &vital,
                                       const QString &oldValue,
                                       const QString &newValue,
                                       AlertSeverity severity)
{
    if (oldValue.isEmpty() || oldValue == QStringLiteral("--") || oldValue == newValue) {
        return;
    }

    m_logger->logChange(currentPatientName(), vital, oldValue, newValue, AlertManager::severityToString(severity));
}

void AppController::onHeartRateUpdated(int value, bool abnormal)
{
    const AlertSeverity severity = m_alertManager->checkHeartRate(value);
    const QString newValue = QString::number(value);
    const QString oldValue = QString::number(m_lastReadings.heartRate);
    dispatchVitalChange(QStringLiteral("Heart Rate"), oldValue, newValue, severity);
    m_lastReadings.heartRate = value;
    m_lastReadings.heartRateAbnormal = abnormal;
    m_alertManager->evaluateHeartRate(value, monitoredPatientName());
    emit heartRateUpdated(value, abnormal, severity);
}

void AppController::onSpO2Updated(int value, bool abnormal)
{
    const AlertSeverity severity = m_alertManager->checkSpO2(value);
    const QString newValue = QString::number(value);
    const QString oldValue = QString::number(m_lastReadings.spO2);
    dispatchVitalChange(QStringLiteral("SpO2"), oldValue, newValue, severity);
    m_lastReadings.spO2 = value;
    m_lastReadings.spO2Abnormal = abnormal;
    m_alertManager->evaluateSpO2(value, monitoredPatientName());
    emit spO2Updated(value, abnormal, severity);
}

void AppController::onTemperatureUpdated(double value, bool abnormal)
{
    const AlertSeverity severity = m_alertManager->checkTemperature(value);
    const QString newValue = QString::number(value, 'f', 1);
    const QString oldValue = QString::number(m_lastReadings.temperature, 'f', 1);
    dispatchVitalChange(QStringLiteral("Temperature"), oldValue, newValue, severity);
    m_lastReadings.temperature = value;
    m_lastReadings.temperatureAbnormal = abnormal;
    m_alertManager->evaluateTemperature(value, monitoredPatientName());
    emit temperatureUpdated(value, abnormal, severity);
}

void AppController::onBloodPressureUpdated(int systolic, int diastolic, bool abnormal)
{
    const AlertSeverity severity = m_alertManager->checkBloodPressure(systolic, diastolic);
    const QString newValue = QStringLiteral("%1/%2").arg(systolic).arg(diastolic);
    const QString oldValue = QStringLiteral("%1/%2").arg(m_lastReadings.systolic).arg(m_lastReadings.diastolic);
    dispatchVitalChange(QStringLiteral("Blood Pressure"), oldValue, newValue, severity);
    m_lastReadings.systolic = systolic;
    m_lastReadings.diastolic = diastolic;
    m_lastReadings.bloodPressureAbnormal = abnormal;
    m_alertManager->evaluateBloodPressure(systolic, diastolic, monitoredPatientName());
    emit bloodPressureUpdated(systolic, diastolic, abnormal, severity);
}

void AppController::onRespirationUpdated(int value, bool abnormal)
{
    const AlertSeverity severity = m_alertManager->checkRespiration(value);
    const QString newValue = QString::number(value);
    const QString oldValue = QString::number(m_lastReadings.respiration);
    dispatchVitalChange(QStringLiteral("Respiration"), oldValue, newValue, severity);
    m_lastReadings.respiration = value;
    m_lastReadings.respirationAbnormal = abnormal;
    m_alertManager->evaluateRespiration(value, monitoredPatientName());
    emit respirationUpdated(value, abnormal, severity);
}
