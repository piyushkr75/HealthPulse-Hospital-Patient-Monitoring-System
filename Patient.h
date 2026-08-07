#ifndef PATIENT_H
#define PATIENT_H

#include <QString>

class Patient
{
public:
    Patient() = default;
    Patient(QString patientId,
            QString name,
            int age,
            QString gender,
            QString ward,
            QString bedNumber);

    QString patientId() const;
    QString name() const;
    int age() const;
    QString gender() const;
    QString ward() const;
    QString bedNumber() const;

    void setPatientId(const QString &patientId);
    void setName(const QString &name);
    void setAge(int age);
    void setGender(const QString &gender);
    void setWard(const QString &ward);
    void setBedNumber(const QString &bedNumber);

    bool isValid(QString *errorMessage = nullptr) const;

    static bool isValidPatientId(const QString &patientId, QString *errorMessage = nullptr);
    static bool isValidName(const QString &name, QString *errorMessage = nullptr);
    static bool isValidAge(int age, QString *errorMessage = nullptr);
    static bool isValidGender(const QString &gender, QString *errorMessage = nullptr);
    static bool isValidWard(const QString &ward, QString *errorMessage = nullptr);
    static bool isValidBedNumber(const QString &bedNumber, QString *errorMessage = nullptr);

private:
    QString m_patientId;
    QString m_name;
    int m_age = 0;
    QString m_gender;
    QString m_ward;
    QString m_bedNumber;
};

#endif // PATIENT_H
