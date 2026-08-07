#ifndef APPCONTROLLER_H
#define APPCONTROLLER_H

#include "AlertManager.h"
#include "Database.h"
#include "Logger.h"
#include "PatientManager.h"
#include "Sensor.h"

#include <QObject>
#include <memory>
#include <vector>

class AppController : public QObject
{
    Q_OBJECT

public:
    explicit AppController(QObject *parent = nullptr);
    ~AppController() override;

    void initialize();
    void shutdown();
    void reloadData();

    bool addPatient(const Patient &patient, QString *errorMessage = nullptr);
    bool editPatient(const Patient &patient, QString *errorMessage = nullptr);
    bool deletePatient(const QString &patientId, QString *errorMessage = nullptr);
    std::vector<Patient> searchPatients(const QString &query) const;
    std::vector<Patient> allPatients() const;

    std::vector<LogEntry> allLogs() const;
    std::vector<LogEntry> searchAndFilterLogs(const QString &query,
                                              const QString &vitalFilter,
                                              const QString &alertFilter,
                                              const QString &patientFilter) const;

    const std::vector<AlertRecord> &alerts() const;
    VitalSigns currentReadings() const;

    AlertSeverity checkHeartRate(int value) const;
    AlertSeverity checkSpO2(int value) const;
    AlertSeverity checkTemperature(double value) const;
    AlertSeverity checkBloodPressure(int systolic, int diastolic) const;
    AlertSeverity checkRespiration(int value) const;

    const AppSettings &settings() const;
    void applySettings(const AppSettings &settings);
    void saveData() const;
    void startMonitoring();
    void stopMonitoring();
    QString monitoredPatientName() const;

signals:
    void heartRateUpdated(int value, bool abnormal, AlertSeverity severity);
    void spO2Updated(int value, bool abnormal, AlertSeverity severity);
    void temperatureUpdated(double value, bool abnormal, AlertSeverity severity);
    void bloodPressureUpdated(int systolic, int diastolic, bool abnormal, AlertSeverity severity);
    void respirationUpdated(int value, bool abnormal, AlertSeverity severity);
    void alertRaised(const AlertRecord &alert);
    void settingsApplied();

private:
    void loadData();
    void dispatchVitalChange(const QString &vital,
                             const QString &oldValue,
                             const QString &newValue,
                             AlertSeverity severity);
    QString currentPatientName() const;

    void onHeartRateUpdated(int value, bool abnormal);
    void onSpO2Updated(int value, bool abnormal);
    void onTemperatureUpdated(double value, bool abnormal);
    void onBloodPressureUpdated(int systolic, int diastolic, bool abnormal);
    void onRespirationUpdated(int value, bool abnormal);

    std::unique_ptr<PatientManager> m_patientManager;
    std::unique_ptr<AlertManager> m_alertManager;
    std::unique_ptr<Logger> m_logger;
    std::unique_ptr<Database> m_database;
    std::unique_ptr<Sensor> m_sensor;
    VitalSigns m_lastReadings;
    AppSettings m_currentSettings;
};

#endif // APPCONTROLLER_H
