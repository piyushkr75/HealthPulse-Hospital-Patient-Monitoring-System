#ifndef PATIENTMANAGER_H
#define PATIENTMANAGER_H

#include "Patient.h"

#include <QString>
#include <vector>

class PatientManager
{
public:
    PatientManager() = default;

    bool addPatient(const Patient &patient, QString *errorMessage = nullptr);
    bool deletePatient(const QString &patientId, QString *errorMessage = nullptr);
    bool editPatient(const Patient &patient, QString *errorMessage = nullptr);
    std::vector<Patient> searchPatient(const QString &query) const;

    void setPatients(const std::vector<Patient> &patients);
    const std::vector<Patient> &allPatients() const;
    bool patientExists(const QString &patientId) const;
    bool getPatient(const QString &patientId, Patient *patient) const;

private:
    std::vector<Patient>::iterator findById(const QString &patientId);
    std::vector<Patient>::const_iterator findById(const QString &patientId) const;
    bool matchesQuery(const Patient &patient, const QString &query) const;

    std::vector<Patient> m_patients;
};

#endif // PATIENTMANAGER_H
