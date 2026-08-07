#include "Database.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QStandardPaths>
#include <algorithm>

namespace {

Patient patientFromJson(const QJsonObject &object)
{
    Patient patient;
    patient.setPatientId(object.value(QStringLiteral("patientId")).toString());
    patient.setName(object.value(QStringLiteral("name")).toString());
    patient.setAge(object.value(QStringLiteral("age")).toInt());
    patient.setGender(object.value(QStringLiteral("gender")).toString());
    patient.setWard(object.value(QStringLiteral("ward")).toString());
    patient.setBedNumber(object.value(QStringLiteral("bedNumber")).toString());
    return patient;
}

QJsonObject patientToJson(const Patient &patient)
{
    QJsonObject object;
    object.insert(QStringLiteral("patientId"), patient.patientId());
    object.insert(QStringLiteral("name"), patient.name());
    object.insert(QStringLiteral("age"), patient.age());
    object.insert(QStringLiteral("gender"), patient.gender());
    object.insert(QStringLiteral("ward"), patient.ward());
    object.insert(QStringLiteral("bedNumber"), patient.bedNumber());
    return object;
}

LogEntry logEntryFromJson(const QJsonObject &object)
{
    LogEntry entry;
    entry.timestamp = QDateTime::fromString(object.value(QStringLiteral("timestamp")).toString(), Qt::ISODate);
    entry.patient = object.value(QStringLiteral("patient")).toString();
    entry.vital = object.value(QStringLiteral("vital")).toString();
    entry.oldValue = object.value(QStringLiteral("oldValue")).toString();
    entry.newValue = object.value(QStringLiteral("newValue")).toString();
    entry.alert = object.value(QStringLiteral("alert")).toString();
    return entry;
}

QJsonObject logEntryToJson(const LogEntry &entry)
{
    QJsonObject object;
    object.insert(QStringLiteral("timestamp"), entry.timestamp.toString(Qt::ISODate));
    object.insert(QStringLiteral("patient"), entry.patient);
    object.insert(QStringLiteral("vital"), entry.vital);
    object.insert(QStringLiteral("oldValue"), entry.oldValue);
    object.insert(QStringLiteral("newValue"), entry.newValue);
    object.insert(QStringLiteral("alert"), entry.alert);
    return object;
}

AppSettings settingsFromJson(const QJsonObject &object)
{
    AppSettings settings;
    settings.hospitalName = object.value(QStringLiteral("hospitalName")).toString(settings.hospitalName);
    settings.applicationTheme = object.value(QStringLiteral("applicationTheme")).toString(settings.applicationTheme);
    settings.alertPopupsEnabled = object.value(QStringLiteral("alertPopupsEnabled")).toBool(settings.alertPopupsEnabled);
    settings.alertCooldownSeconds = object.value(QStringLiteral("alertCooldownSeconds")).toInt(settings.alertCooldownSeconds);
    settings.autoSaveEnabled = object.value(QStringLiteral("autoSaveEnabled")).toBool(settings.autoSaveEnabled);
    return settings;
}

QJsonObject settingsToJson(const AppSettings &settings)
{
    QJsonObject object;
    object.insert(QStringLiteral("hospitalName"), settings.hospitalName);
    object.insert(QStringLiteral("applicationTheme"), settings.applicationTheme);
    object.insert(QStringLiteral("alertPopupsEnabled"), settings.alertPopupsEnabled);
    object.insert(QStringLiteral("alertCooldownSeconds"), settings.alertCooldownSeconds);
    object.insert(QStringLiteral("autoSaveEnabled"), settings.autoSaveEnabled);
    return object;
}

} // namespace

DatabaseException::DatabaseException(const std::string &message)
    : std::runtime_error(message)
{
}

DatabaseException::DatabaseException(const QString &message)
    : std::runtime_error(message.toStdString())
{
}

Database::Database()
{
    m_dataDirectory = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (m_dataDirectory.isEmpty()) {
        throw DatabaseException(QStringLiteral("Unable to resolve application data directory."));
    }

    if (!QDir().mkpath(m_dataDirectory)) {
        throw DatabaseException(QStringLiteral("Unable to create application data directory."));
    }
}

void Database::loadAll(std::vector<Patient> *patients,
                       std::vector<LogEntry> *logs,
                       AppSettings *settings)
{
    if (patients == nullptr || logs == nullptr || settings == nullptr) {
        throw DatabaseException(QStringLiteral("Invalid storage targets for database load."));
    }

    try {
        *patients = loadPatients();
    } catch (const DatabaseException &) {
        *patients = {};
    }

    try {
        *logs = loadLogs();
    } catch (const DatabaseException &) {
        *logs = {};
    }

    try {
        *settings = loadSettings();
    } catch (const DatabaseException &) {
        *settings = m_settings;
    }

    m_settings = *settings;
}

void Database::saveAll(const std::vector<Patient> &patients,
                       const std::vector<LogEntry> &logs,
                       const AppSettings &settings)
{
    m_settings = settings;

    savePatients(patients);
    saveLogs(logs);
    saveSettings(settings);
}

AppSettings &Database::settings()
{
    return m_settings;
}

const AppSettings &Database::settings() const
{
    return m_settings;
}

QString Database::dataDirectory() const
{
    return m_dataDirectory;
}

QString Database::patientsFilePath() const
{
    return m_dataDirectory + QStringLiteral("/patients.json");
}

QString Database::settingsFilePath() const
{
    return m_dataDirectory + QStringLiteral("/settings.json");
}

QString Database::logsFilePath() const
{
    return m_dataDirectory + QStringLiteral("/logs.json");
}

std::vector<Patient> Database::loadPatients()
{
    const QJsonDocument document = readJsonFile(patientsFilePath());
    if (document.isNull() || document.isEmpty()) {
        return {};
    }

    if (!document.isArray()) {
        throw DatabaseException(QStringLiteral("Patients file must contain a JSON array."));
    }

    std::vector<Patient> patients;
    const QJsonArray array = document.array();
    patients.reserve(static_cast<std::size_t>(array.size()));

    for (const QJsonValue &value : array) {
        if (!value.isObject()) {
            continue;
        }

        const Patient patient = patientFromJson(value.toObject());
        QString validationError;
        if (!patient.isValid(&validationError)) {
            continue;
        }

        const auto duplicate = std::find_if(patients.begin(), patients.end(), [&patient](const Patient &existing) {
            return existing.patientId().compare(patient.patientId(), Qt::CaseInsensitive) == 0;
        });
        if (duplicate == patients.end()) {
            patients.push_back(patient);
        }
    }

    return patients;
}

std::vector<LogEntry> Database::loadLogs()
{
    const QString jsonPath = logsFilePath();
    if (!QFile::exists(jsonPath)) {
        return migrateLegacyLogsTextFile();
    }

    const QJsonDocument document = readJsonFile(jsonPath);
    if (document.isNull() || document.isEmpty()) {
        return migrateLegacyLogsTextFile();
    }

    if (!document.isArray()) {
        throw DatabaseException(QStringLiteral("Logs file must contain a JSON array."));
    }

    std::vector<LogEntry> logs;
    const QJsonArray array = document.array();
    logs.reserve(static_cast<std::size_t>(array.size()));

    for (const QJsonValue &value : array) {
        if (!value.isObject()) {
            continue;
        }

        const LogEntry entry = logEntryFromJson(value.toObject());
        if (entry.timestamp.isValid()) {
            logs.push_back(entry);
        }
    }

    return logs;
}

AppSettings Database::loadSettings()
{
    const QJsonDocument document = readJsonFile(settingsFilePath());
    if (document.isNull() || document.isEmpty()) {
        return m_settings;
    }

    if (!document.isObject()) {
        throw DatabaseException(QStringLiteral("Settings file must contain a JSON object."));
    }

    return settingsFromJson(document.object());
}

void Database::savePatients(const std::vector<Patient> &patients)
{
    QJsonArray array;
    for (const Patient &patient : patients) {
        array.append(patientToJson(patient));
    }

    writeJsonFile(patientsFilePath(), QJsonDocument(array));
}

void Database::saveLogs(const std::vector<LogEntry> &logs)
{
    QJsonArray array;
    for (const LogEntry &entry : logs) {
        array.append(logEntryToJson(entry));
    }

    writeJsonFile(logsFilePath(), QJsonDocument(array));
}

void Database::saveSettings(const AppSettings &settings)
{
    writeJsonFile(settingsFilePath(), QJsonDocument(settingsToJson(settings)));
}

QJsonDocument Database::readJsonFile(const QString &filePath) const
{
    QFile file(filePath);
    if (!file.exists()) {
        return QJsonDocument();
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw DatabaseException(QStringLiteral("Unable to open file for reading: %1").arg(filePath));
    }

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    file.close();

    if (parseError.error != QJsonParseError::NoError) {
        backupCorruptedFile(filePath, parseError.errorString());
        throw DatabaseException(QStringLiteral("Corrupted JSON in %1: %2")
                                    .arg(filePath, parseError.errorString()));
    }

    return document;
}

void Database::writeJsonFile(const QString &filePath, const QJsonDocument &document) const
{
    const QFileInfo fileInfo(filePath);
    QDir().mkpath(fileInfo.absolutePath());

    QSaveFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        throw DatabaseException(QStringLiteral("Unable to open file for writing: %1").arg(filePath));
    }

    file.write(document.toJson(QJsonDocument::Indented));
    if (!file.commit()) {
        throw DatabaseException(QStringLiteral("Failed to save file: %1").arg(filePath));
    }
}

void Database::backupCorruptedFile(const QString &filePath, const QString &reason) const
{
    const QString backupPath = filePath
        + QStringLiteral(".corrupt.")
        + QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_hhmmss"));

    if (QFile::exists(filePath)) {
        QFile::remove(backupPath);
        QFile::copy(filePath, backupPath);
    }

    QSaveFile reasonFile(backupPath + QStringLiteral(".txt"));
    if (reasonFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        reasonFile.write(reason.toUtf8());
        reasonFile.commit();
    }
}

std::vector<LogEntry> Database::migrateLegacyLogsTextFile() const
{
    const QString legacyPath = m_dataDirectory + QStringLiteral("/logs.txt");
    QFile file(legacyPath);
    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return {};
    }

    std::vector<LogEntry> logs;
    while (!file.atEnd()) {
        const QString line = QString::fromUtf8(file.readLine()).trimmed();
        if (line.isEmpty()) {
            continue;
        }

        const QStringList parts = line.split(QLatin1Char('|'));
        if (parts.size() < 6) {
            continue;
        }

        LogEntry entry;
        entry.timestamp = QDateTime::fromString(parts.at(0), Qt::ISODate);
        entry.patient = parts.at(1);
        entry.vital = parts.at(2);
        entry.oldValue = parts.at(3);
        entry.newValue = parts.at(4);
        entry.alert = parts.at(5);

        if (entry.timestamp.isValid()) {
            logs.push_back(entry);
        }
    }

    return logs;
}
