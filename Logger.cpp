#include "Logger.h"

bool Logger::logChange(const QString &patient,
                       const QString &vital,
                       const QString &oldValue,
                       const QString &newValue,
                       const QString &alert)
{
    LogEntry entry;
    entry.timestamp = QDateTime::currentDateTime();
    entry.patient = patient.trimmed();
    entry.vital = vital.trimmed();
    entry.oldValue = oldValue.trimmed();
    entry.newValue = newValue.trimmed();
    entry.alert = alert.trimmed();

    std::lock_guard<std::mutex> lock(m_mutex);
    m_logs.insert(m_logs.begin(), entry);
    if (m_logs.size() > 5000) {
        m_logs.pop_back();
    }

    return true;
}

void Logger::setLogs(const std::vector<LogEntry> &logs)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_logs = logs;
}

const std::vector<LogEntry> &Logger::allLogs() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_logs;
}

std::vector<LogEntry> Logger::searchLogs(const QString &query) const
{
    return searchAndFilterLogs(query, QString(), QString(), QString());
}

std::vector<LogEntry> Logger::filterLogs(const QString &vitalFilter,
                                         const QString &alertFilter,
                                         const QString &patientFilter) const
{
    return searchAndFilterLogs(QString(), vitalFilter, alertFilter, patientFilter);
}

std::vector<LogEntry> Logger::searchAndFilterLogs(const QString &query,
                                                   const QString &vitalFilter,
                                                   const QString &alertFilter,
                                                   const QString &patientFilter) const
{
    std::lock_guard<std::mutex> lock(m_mutex);

    std::vector<LogEntry> results;
    results.reserve(m_logs.size());

    for (const LogEntry &entry : m_logs) {
        if (!matchesQuery(entry, query)) {
            continue;
        }
        if (!matchesFilters(entry, vitalFilter, alertFilter, patientFilter)) {
            continue;
        }
        results.push_back(entry);
    }

    return results;
}

bool Logger::matchesQuery(const LogEntry &entry, const QString &query) const
{
    const QString trimmed = query.trimmed();
    if (trimmed.isEmpty()) {
        return true;
    }

    return entry.patient.contains(trimmed, Qt::CaseInsensitive)
        || entry.vital.contains(trimmed, Qt::CaseInsensitive)
        || entry.oldValue.contains(trimmed, Qt::CaseInsensitive)
        || entry.newValue.contains(trimmed, Qt::CaseInsensitive)
        || entry.alert.contains(trimmed, Qt::CaseInsensitive)
        || entry.timestamp.toString(QStringLiteral("yyyy-MM-dd hh:mm:ss")).contains(trimmed, Qt::CaseInsensitive);
}

bool Logger::matchesFilters(const LogEntry &entry,
                            const QString &vitalFilter,
                            const QString &alertFilter,
                            const QString &patientFilter) const
{
    const QString vital = vitalFilter.trimmed();
    if (!vital.isEmpty() && vital != QStringLiteral("All")
        && entry.vital.compare(vital, Qt::CaseInsensitive) != 0) {
        return false;
    }

    const QString alert = alertFilter.trimmed();
    if (!alert.isEmpty() && alert != QStringLiteral("All")
        && entry.alert.compare(alert, Qt::CaseInsensitive) != 0) {
        return false;
    }

    const QString patient = patientFilter.trimmed();
    if (!patient.isEmpty()
        && !entry.patient.contains(patient, Qt::CaseInsensitive)) {
        return false;
    }

    return true;
}
