#include "AlertManager.h"

#include <cmath>

namespace {

constexpr int kAlertCooldownSeconds = 20;

} // namespace

AlertManager::AlertManager(QObject *parent)
    : QObject(parent)
{
}

const std::vector<AlertRecord> &AlertManager::alerts() const
{
    return m_alerts;
}

void AlertManager::evaluateHeartRate(int value, const QString &patientName)
{
    QString message;
    const AlertSeverity severity = classifyHeartRate(value, &message);
    processReading(QStringLiteral("Heart Rate"), severity, patientName, message);
}

void AlertManager::evaluateSpO2(int value, const QString &patientName)
{
    QString message;
    const AlertSeverity severity = classifySpO2(value, &message);
    processReading(QStringLiteral("SpO2"), severity, patientName, message);
}

void AlertManager::evaluateTemperature(double value, const QString &patientName)
{
    QString message;
    const AlertSeverity severity = classifyTemperature(value, &message);
    processReading(QStringLiteral("Temperature"), severity, patientName, message);
}

void AlertManager::evaluateBloodPressure(int systolic, int diastolic, const QString &patientName)
{
    QString message;
    const AlertSeverity severity = classifyBloodPressure(systolic, diastolic, &message);
    processReading(QStringLiteral("Blood Pressure"), severity, patientName, message);
}

void AlertManager::evaluateRespiration(int value, const QString &patientName)
{
    QString message;
    const AlertSeverity severity = classifyRespiration(value, &message);
    processReading(QStringLiteral("Respiration"), severity, patientName, message);
}

void AlertManager::acknowledgeAlert(int index)
{
    if (index < 0 || index >= static_cast<int>(m_alerts.size())) {
        return;
    }
    if (m_alerts.at(static_cast<std::size_t>(index)).status == AlertStatus::Active) {
        m_alerts.at(static_cast<std::size_t>(index)).status = AlertStatus::Acknowledged;
    }
}

void AlertManager::resolveAlert(int index)
{
    if (index < 0 || index >= static_cast<int>(m_alerts.size())) {
        return;
    }
    m_alerts.at(static_cast<std::size_t>(index)).status = AlertStatus::Resolved;
}

QString AlertManager::severityToString(AlertSeverity severity)
{
    switch (severity) {
    case AlertSeverity::Warning:
        return QStringLiteral("Warning");
    case AlertSeverity::Critical:
        return QStringLiteral("Critical");
    case AlertSeverity::Emergency:
        return QStringLiteral("Emergency");
    case AlertSeverity::Normal:
    default:
        return QStringLiteral("Normal");
    }
}

QString AlertManager::statusToString(AlertStatus status)
{
    switch (status) {
    case AlertStatus::Acknowledged:
        return QStringLiteral("Acknowledged");
    case AlertStatus::Resolved:
        return QStringLiteral("Resolved");
    case AlertStatus::Active:
    default:
        return QStringLiteral("Active");
    }
}

QString AlertManager::severityColorKey(AlertSeverity severity)
{
    switch (severity) {
    case AlertSeverity::Emergency:
    case AlertSeverity::Critical:
        return QStringLiteral("red");
    case AlertSeverity::Warning:
        return QStringLiteral("yellow");
    case AlertSeverity::Normal:
    default:
        return QStringLiteral("green");
    }
}

AlertSeverity AlertManager::classifyHeartRate(int value, QString *message) const
{
    if (value < 50 || value > 120) {
        if (message) {
            *message = QStringLiteral("Heart rate emergency: %1 BPM (normal 60-100)").arg(value);
        }
        return AlertSeverity::Emergency;
    }
    if (value < 55 || value > 110) {
        if (message) {
            *message = QStringLiteral("Heart rate critical: %1 BPM (normal 60-100)").arg(value);
        }
        return AlertSeverity::Critical;
    }
    if (value < 60 || value > 100) {
        if (message) {
            *message = QStringLiteral("Heart rate warning: %1 BPM (normal 60-100)").arg(value);
        }
        return AlertSeverity::Warning;
    }
    if (message) {
        *message = QStringLiteral("Heart rate normal: %1 BPM").arg(value);
    }
    return AlertSeverity::Normal;
}

AlertSeverity AlertManager::classifySpO2(int value, QString *message) const
{
    if (value < 90) {
        if (message) {
            *message = QStringLiteral("SpO2 emergency: %1%% (normal 95+)").arg(value);
        }
        return AlertSeverity::Emergency;
    }
    if (value < 93) {
        if (message) {
            *message = QStringLiteral("SpO2 critical: %1%% (normal 95+)").arg(value);
        }
        return AlertSeverity::Critical;
    }
    if (value < 95) {
        if (message) {
            *message = QStringLiteral("SpO2 warning: %1%% (normal 95+)").arg(value);
        }
        return AlertSeverity::Warning;
    }
    if (message) {
        *message = QStringLiteral("SpO2 normal: %1%%").arg(value);
    }
    return AlertSeverity::Normal;
}

AlertSeverity AlertManager::classifyTemperature(double value, QString *message) const
{
    if (value < 35.5 || value > 38.5) {
        if (message) {
            *message = QStringLiteral("Temperature emergency: %1 C (normal 36.5-37.5)")
                           .arg(value, 0, 'f', 1);
        }
        return AlertSeverity::Emergency;
    }
    if (value < 36.0 || value > 38.0) {
        if (message) {
            *message = QStringLiteral("Temperature critical: %1 C (normal 36.5-37.5)")
                           .arg(value, 0, 'f', 1);
        }
        return AlertSeverity::Critical;
    }
    if (value < 36.5 || value > 37.5) {
        if (message) {
            *message = QStringLiteral("Temperature warning: %1 C (normal 36.5-37.5)")
                           .arg(value, 0, 'f', 1);
        }
        return AlertSeverity::Warning;
    }
    if (message) {
        *message = QStringLiteral("Temperature normal: %1 C").arg(value, 0, 'f', 1);
    }
    return AlertSeverity::Normal;
}

AlertSeverity AlertManager::classifyBloodPressure(int systolic, int diastolic, QString *message) const
{
    const int sysDelta = std::abs(systolic - 120);
    const int diaDelta = std::abs(diastolic - 80);

    if (systolic > 160 || systolic < 80 || diastolic > 100 || diastolic < 55) {
        if (message) {
            *message = QStringLiteral("Blood pressure emergency: %1/%2 mmHg (normal 120/80)")
                           .arg(systolic)
                           .arg(diastolic);
        }
        return AlertSeverity::Emergency;
    }
    if (systolic > 145 || systolic < 90 || diastolic > 95 || diastolic < 60) {
        if (message) {
            *message = QStringLiteral("Blood pressure critical: %1/%2 mmHg (normal 120/80)")
                           .arg(systolic)
                           .arg(diastolic);
        }
        return AlertSeverity::Critical;
    }
    if (sysDelta > 15 || diaDelta > 10) {
        if (message) {
            *message = QStringLiteral("Blood pressure warning: %1/%2 mmHg (normal 120/80)")
                           .arg(systolic)
                           .arg(diastolic);
        }
        return AlertSeverity::Warning;
    }
    if (message) {
        *message = QStringLiteral("Blood pressure normal: %1/%2 mmHg").arg(systolic).arg(diastolic);
    }
    return AlertSeverity::Normal;
}

AlertSeverity AlertManager::classifyRespiration(int value, QString *message) const
{
    if (value < 8 || value > 28) {
        if (message) {
            *message = QStringLiteral("Respiration emergency: %1 breaths/min (normal 12-20)").arg(value);
        }
        return AlertSeverity::Emergency;
    }
    if (value < 10 || value > 24) {
        if (message) {
            *message = QStringLiteral("Respiration critical: %1 breaths/min (normal 12-20)").arg(value);
        }
        return AlertSeverity::Critical;
    }
    if (value < 12 || value > 20) {
        if (message) {
            *message = QStringLiteral("Respiration warning: %1 breaths/min (normal 12-20)").arg(value);
        }
        return AlertSeverity::Warning;
    }
    if (message) {
        *message = QStringLiteral("Respiration normal: %1 breaths/min").arg(value);
    }
    return AlertSeverity::Normal;
}

void AlertManager::processReading(const QString &vitalType,
                                  AlertSeverity severity,
                                  const QString &patientName,
                                  const QString &message)
{
    VitalAlertState *state = nullptr;
    if (vitalType == QStringLiteral("Heart Rate")) {
        state = &m_lastHeartRate;
    } else if (vitalType == QStringLiteral("SpO2")) {
        state = &m_lastSpO2;
    } else if (vitalType == QStringLiteral("Temperature")) {
        state = &m_lastTemperature;
    } else if (vitalType == QStringLiteral("Blood Pressure")) {
        state = &m_lastBloodPressure;
    } else if (vitalType == QStringLiteral("Respiration")) {
        state = &m_lastRespiration;
    }

    if (!state) {
        return;
    }

    if (severity == AlertSeverity::Normal) {
        state->lastSeverity = AlertSeverity::Normal;
        return;
    }

    if (!shouldRaiseAlert(vitalType, severity)) {
        state->lastSeverity = severity;
        return;
    }

    AlertRecord alert;
    alert.timestamp = QDateTime::currentDateTime();
    alert.patientName = patientName;
    alert.severity = severity;
    alert.vitalType = vitalType;
    alert.message = message;
    alert.status = AlertStatus::Active;

    m_alerts.insert(m_alerts.begin(), alert);
    if (m_alerts.size() > 100) {
        m_alerts.pop_back();
    }

    state->lastSeverity = severity;
    state->lastRaised = alert.timestamp;

    emit alertRaised(alert);
}

bool AlertManager::shouldRaiseAlert(const QString &vitalType, AlertSeverity severity) const
{
    const VitalAlertState *state = nullptr;
    if (vitalType == QStringLiteral("Heart Rate")) {
        state = &m_lastHeartRate;
    } else if (vitalType == QStringLiteral("SpO2")) {
        state = &m_lastSpO2;
    } else if (vitalType == QStringLiteral("Temperature")) {
        state = &m_lastTemperature;
    } else if (vitalType == QStringLiteral("Blood Pressure")) {
        state = &m_lastBloodPressure;
    } else if (vitalType == QStringLiteral("Respiration")) {
        state = &m_lastRespiration;
    }

    if (!state) {
        return true;
    }

    if (isMoreSevere(severity, state->lastSeverity)) {
        return true;
    }

    if (!state->lastRaised.isValid()) {
        return true;
    }

    return state->lastRaised.secsTo(QDateTime::currentDateTime()) >= kAlertCooldownSeconds;
}

bool AlertManager::isMoreSevere(AlertSeverity lhs, AlertSeverity rhs)
{
    return static_cast<int>(lhs) > static_cast<int>(rhs);
}

AlertSeverity AlertManager::checkHeartRate(int value, QString *message) const
{
    return classifyHeartRate(value, message);
}

AlertSeverity AlertManager::checkSpO2(int value, QString *message) const
{
    return classifySpO2(value, message);
}

AlertSeverity AlertManager::checkTemperature(double value, QString *message) const
{
    return classifyTemperature(value, message);
}

AlertSeverity AlertManager::checkBloodPressure(int systolic, int diastolic, QString *message) const
{
    return classifyBloodPressure(systolic, diastolic, message);
}

AlertSeverity AlertManager::checkRespiration(int value, QString *message) const
{
    return classifyRespiration(value, message);
}
