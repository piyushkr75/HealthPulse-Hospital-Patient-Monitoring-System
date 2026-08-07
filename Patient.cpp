#include "Patient.h"

#include <QRegularExpression>
#include <QStringList>

Patient::Patient(QString patientId,
                 QString name,
                 int age,
                 QString gender,
                 QString ward,
                 QString bedNumber)
    : m_patientId(std::move(patientId))
    , m_name(std::move(name))
    , m_age(age)
    , m_gender(std::move(gender))
    , m_ward(std::move(ward))
    , m_bedNumber(std::move(bedNumber))
{
}

QString Patient::patientId() const
{
    return m_patientId;
}

QString Patient::name() const
{
    return m_name;
}

int Patient::age() const
{
    return m_age;
}

QString Patient::gender() const
{
    return m_gender;
}

QString Patient::ward() const
{
    return m_ward;
}

QString Patient::bedNumber() const
{
    return m_bedNumber;
}

void Patient::setPatientId(const QString &patientId)
{
    m_patientId = patientId.trimmed();
}

void Patient::setName(const QString &name)
{
    m_name = name.trimmed();
}

void Patient::setAge(int age)
{
    m_age = age;
}

void Patient::setGender(const QString &gender)
{
    m_gender = gender.trimmed();
}

void Patient::setWard(const QString &ward)
{
    m_ward = ward.trimmed();
}

void Patient::setBedNumber(const QString &bedNumber)
{
    m_bedNumber = bedNumber.trimmed();
}

bool Patient::isValidPatientId(const QString &patientId, QString *errorMessage)
{
    const QString trimmed = patientId.trimmed();
    if (trimmed.isEmpty()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Patient ID is required.");
        }
        return false;
    }

    static const QRegularExpression pattern(QStringLiteral("^[A-Za-z0-9\\-]{3,20}$"));
    if (!pattern.match(trimmed).hasMatch()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Patient ID must be 3-20 characters (letters, numbers, hyphen).");
        }
        return false;
    }

    return true;
}

bool Patient::isValidName(const QString &name, QString *errorMessage)
{
    const QString trimmed = name.trimmed();
    if (trimmed.length() < 2) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Name must be at least 2 characters.");
        }
        return false;
    }

    static const QRegularExpression pattern(QStringLiteral("^[A-Za-z\\s\\.'\\-]{2,80}$"));
    if (!pattern.match(trimmed).hasMatch()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Name contains invalid characters.");
        }
        return false;
    }

    return true;
}

bool Patient::isValidAge(int age, QString *errorMessage)
{
    if (age < 0 || age > 150) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Age must be between 0 and 150.");
        }
        return false;
    }

    return true;
}

bool Patient::isValidGender(const QString &gender, QString *errorMessage)
{
    const QString trimmed = gender.trimmed();
    static const QStringList allowed = {
        QStringLiteral("Male"),
        QStringLiteral("Female"),
        QStringLiteral("Other")
    };

    if (!allowed.contains(trimmed, Qt::CaseInsensitive)) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Gender must be Male, Female, or Other.");
        }
        return false;
    }

    return true;
}

bool Patient::isValidWard(const QString &ward, QString *errorMessage)
{
    const QString trimmed = ward.trimmed();
    if (trimmed.isEmpty()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Ward is required.");
        }
        return false;
    }

    if (trimmed.length() > 40) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Ward must not exceed 40 characters.");
        }
        return false;
    }

    return true;
}

bool Patient::isValidBedNumber(const QString &bedNumber, QString *errorMessage)
{
    const QString trimmed = bedNumber.trimmed();
    if (trimmed.isEmpty()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Bed number is required.");
        }
        return false;
    }

    static const QRegularExpression pattern(QStringLiteral("^[A-Za-z0-9\\-]{1,10}$"));
    if (!pattern.match(trimmed).hasMatch()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("Bed number must be 1-10 alphanumeric characters.");
        }
        return false;
    }

    return true;
}

bool Patient::isValid(QString *errorMessage) const
{
    if (!isValidPatientId(m_patientId, errorMessage)) {
        return false;
    }
    if (!isValidName(m_name, errorMessage)) {
        return false;
    }
    if (!isValidAge(m_age, errorMessage)) {
        return false;
    }
    if (!isValidGender(m_gender, errorMessage)) {
        return false;
    }
    if (!isValidWard(m_ward, errorMessage)) {
        return false;
    }
    if (!isValidBedNumber(m_bedNumber, errorMessage)) {
        return false;
    }

    return true;
}
