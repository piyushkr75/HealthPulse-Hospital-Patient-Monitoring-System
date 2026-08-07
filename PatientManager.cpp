#include "PatientManager.h"

#include <algorithm>

bool PatientManager::addPatient(const Patient &patient, QString *errorMessage)
{
    QString validationError;
    if (!patient.isValid(&validationError)) {
        if (errorMessage) {
            *errorMessage = validationError;
        }
        return false;
    }

    if (patientExists(patient.patientId())) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Patient ID already exists.");
        }
        return false;
    }

    m_patients.push_back(patient);
    return true;
}

bool PatientManager::deletePatient(const QString &patientId, QString *errorMessage)
{
    const auto it = findById(patientId.trimmed());
    if (it == m_patients.end()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Patient not found.");
        }
        return false;
    }

    m_patients.erase(it);
    return true;
}

bool PatientManager::editPatient(const Patient &patient, QString *errorMessage)
{
    QString validationError;
    if (!patient.isValid(&validationError)) {
        if (errorMessage) {
            *errorMessage = validationError;
        }
        return false;
    }

    const auto it = findById(patient.patientId());
    if (it == m_patients.end()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Patient not found.");
        }
        return false;
    }

    *it = patient;
    return true;
}

std::vector<Patient> PatientManager::searchPatient(const QString &query) const
{
    const QString trimmedQuery = query.trimmed();
    if (trimmedQuery.isEmpty()) {
        return m_patients;
    }

    std::vector<Patient> results;
    results.reserve(m_patients.size());

    for (const Patient &patient : m_patients) {
        if (matchesQuery(patient, trimmedQuery)) {
            results.push_back(patient);
        }
    }

    return results;
}

void PatientManager::setPatients(const std::vector<Patient> &patients)
{
    m_patients = patients;
}

const std::vector<Patient> &PatientManager::allPatients() const
{
    return m_patients;
}

bool PatientManager::patientExists(const QString &patientId) const
{
    return findById(patientId) != m_patients.end();
}

bool PatientManager::getPatient(const QString &patientId, Patient *patient) const
{
    const auto it = findById(patientId);
    if (it == m_patients.end() || patient == nullptr) {
        return false;
    }

    *patient = *it;
    return true;
}

std::vector<Patient>::iterator PatientManager::findById(const QString &patientId)
{
    const QString trimmedId = patientId.trimmed();
    return std::find_if(m_patients.begin(), m_patients.end(), [&trimmedId](const Patient &patient) {
        return patient.patientId().compare(trimmedId, Qt::CaseInsensitive) == 0;
    });
}

std::vector<Patient>::const_iterator PatientManager::findById(const QString &patientId) const
{
    const QString trimmedId = patientId.trimmed();
    return std::find_if(m_patients.cbegin(), m_patients.cend(), [&trimmedId](const Patient &patient) {
        return patient.patientId().compare(trimmedId, Qt::CaseInsensitive) == 0;
    });
}

bool PatientManager::matchesQuery(const Patient &patient, const QString &query) const
{
    return patient.patientId().contains(query, Qt::CaseInsensitive)
        || patient.name().contains(query, Qt::CaseInsensitive)
        || patient.ward().contains(query, Qt::CaseInsensitive)
        || patient.bedNumber().contains(query, Qt::CaseInsensitive)
        || patient.gender().contains(query, Qt::CaseInsensitive)
        || QString::number(patient.age()).contains(query, Qt::CaseInsensitive);
}
