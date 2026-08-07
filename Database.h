#ifndef DATABASE_H
#define DATABASE_H

#include "Logger.h"
#include "Patient.h"

#include <QJsonDocument>
#include <QString>

#include <exception>
#include <stdexcept>
#include <vector>

struct AppSettings
{
    QString hospitalName = QStringLiteral("City General Hospital");
    QString applicationTheme = QStringLiteral("hospital-blue");
    bool alertPopupsEnabled = true;
    int alertCooldownSeconds = 20;
    bool autoSaveEnabled = true;
};

class DatabaseException : public std::runtime_error
{
public:
    explicit DatabaseException(const std::string &message);
    explicit DatabaseException(const QString &message);
};

class Database
{
public:
    Database();

    void loadAll(std::vector<Patient> *patients,
                 std::vector<LogEntry> *logs,
                 AppSettings *settings);
    void saveAll(const std::vector<Patient> &patients,
                 const std::vector<LogEntry> &logs,
                 const AppSettings &settings);

    AppSettings &settings();
    const AppSettings &settings() const;

    QString dataDirectory() const;
    QString patientsFilePath() const;
    QString settingsFilePath() const;
    QString logsFilePath() const;

private:
    std::vector<Patient> loadPatients();
    std::vector<LogEntry> loadLogs();
    AppSettings loadSettings();

    void savePatients(const std::vector<Patient> &patients);
    void saveLogs(const std::vector<LogEntry> &logs);
    void saveSettings(const AppSettings &settings);

    QJsonDocument readJsonFile(const QString &filePath) const;
    void writeJsonFile(const QString &filePath, const QJsonDocument &document) const;
    void backupCorruptedFile(const QString &filePath, const QString &reason) const;
    std::vector<LogEntry> migrateLegacyLogsTextFile() const;

    AppSettings m_settings;
    QString m_dataDirectory;
};

#endif // DATABASE_H
