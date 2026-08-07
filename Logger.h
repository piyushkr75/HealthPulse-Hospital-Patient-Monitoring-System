#ifndef LOGGER_H
#define LOGGER_H

#include <QDateTime>
#include <QString>

#include <mutex>
#include <vector>

struct LogEntry
{
    QDateTime timestamp;
    QString patient;
    QString vital;
    QString oldValue;
    QString newValue;
    QString alert;
};

class Logger
{
public:
    Logger() = default;

    bool logChange(const QString &patient,
                   const QString &vital,
                   const QString &oldValue,
                   const QString &newValue,
                   const QString &alert);

    void setLogs(const std::vector<LogEntry> &logs);
    const std::vector<LogEntry> &allLogs() const;
    std::vector<LogEntry> searchLogs(const QString &query) const;
    std::vector<LogEntry> filterLogs(const QString &vitalFilter,
                                     const QString &alertFilter,
                                     const QString &patientFilter) const;
    std::vector<LogEntry> searchAndFilterLogs(const QString &query,
                                              const QString &vitalFilter,
                                              const QString &alertFilter,
                                              const QString &patientFilter) const;

private:
    bool matchesQuery(const LogEntry &entry, const QString &query) const;
    bool matchesFilters(const LogEntry &entry,
                        const QString &vitalFilter,
                        const QString &alertFilter,
                        const QString &patientFilter) const;

    mutable std::mutex m_mutex;
    std::vector<LogEntry> m_logs;
};

#endif // LOGGER_H
