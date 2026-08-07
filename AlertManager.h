#ifndef ALERTMANAGER_H
#define ALERTMANAGER_H

#include <QDateTime>
#include <QMetaType>
#include <QObject>
#include <QString>

#include <vector>

enum class AlertSeverity
{
    Normal,
    Warning,
    Critical,
    Emergency
};

enum class AlertStatus
{
    Active,
    Acknowledged,
    Resolved
};

struct AlertRecord
{
    QDateTime timestamp;
    QString patientName;
    AlertSeverity severity = AlertSeverity::Normal;
    QString vitalType;
    QString message;
    AlertStatus status = AlertStatus::Active;
};

Q_DECLARE_METATYPE(AlertRecord)

class AlertManager : public QObject
{
    Q_OBJECT

public:
    explicit AlertManager(QObject *parent = nullptr);

    void evaluateHeartRate(int value, const QString &patientName);
    void evaluateSpO2(int value, const QString &patientName);
    void evaluateTemperature(double value, const QString &patientName);
    void evaluateBloodPressure(int systolic, int diastolic, const QString &patientName);
    void evaluateRespiration(int value, const QString &patientName);

    AlertSeverity checkHeartRate(int value, QString *message = nullptr) const;
    AlertSeverity checkSpO2(int value, QString *message = nullptr) const;
    AlertSeverity checkTemperature(double value, QString *message = nullptr) const;
    AlertSeverity checkBloodPressure(int systolic, int diastolic, QString *message = nullptr) const;
    AlertSeverity checkRespiration(int value, QString *message = nullptr) const;

    const std::vector<AlertRecord> &alerts() const;
    void acknowledgeAlert(int index);
    void resolveAlert(int index);

    static QString severityToString(AlertSeverity severity);
    static QString statusToString(AlertStatus status);
    static QString severityColorKey(AlertSeverity severity);

signals:
    void alertRaised(const AlertRecord &alert);

private:
    AlertSeverity classifyHeartRate(int value, QString *message) const;
    AlertSeverity classifySpO2(int value, QString *message) const;
    AlertSeverity classifyTemperature(double value, QString *message) const;
    AlertSeverity classifyBloodPressure(int systolic, int diastolic, QString *message) const;
    AlertSeverity classifyRespiration(int value, QString *message) const;

    void processReading(const QString &vitalType,
                        AlertSeverity severity,
                        const QString &patientName,
                        const QString &message);

    bool shouldRaiseAlert(const QString &vitalType, AlertSeverity severity) const;
    static bool isMoreSevere(AlertSeverity lhs, AlertSeverity rhs);

    std::vector<AlertRecord> m_alerts;
    struct VitalAlertState {
        AlertSeverity lastSeverity = AlertSeverity::Normal;
        QDateTime lastRaised;
    };
    VitalAlertState m_lastHeartRate;
    VitalAlertState m_lastSpO2;
    VitalAlertState m_lastTemperature;
    VitalAlertState m_lastBloodPressure;
    VitalAlertState m_lastRespiration;
};

#endif // ALERTMANAGER_H
