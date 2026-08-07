#ifndef VITALGENERATOR_H
#define VITALGENERATOR_H

#include <QString>
#include <random>

struct VitalSigns
{
    int heartRate = 0;
    int spO2 = 0;
    double temperature = 0.0;
    int systolic = 0;
    int diastolic = 0;
    int respiration = 0;

    bool heartRateAbnormal = false;
    bool spO2Abnormal = false;
    bool temperatureAbnormal = false;
    bool bloodPressureAbnormal = false;
    bool respirationAbnormal = false;

    bool hasAnyAbnormal() const;
    QString bloodPressureText() const;
};

struct BloodPressureReading
{
    int systolic = 0;
    int diastolic = 0;
    bool abnormal = false;
};

class HeartRateGenerator
{
public:
    HeartRateGenerator();

    int generateNext(bool *abnormal = nullptr);

private:
    int randomInt(int min, int max);
    bool rollChance(double probability);
    void stepToward(int &value, int target, int maxStep);

    std::mt19937 m_rng;
    int m_current = 72;
    bool m_abnormalEpisode = false;
    int m_episodeTicksRemaining = 0;
};

class SpO2Generator
{
public:
    SpO2Generator();

    int generateNext(bool *abnormal = nullptr);

private:
    int randomInt(int min, int max);
    bool rollChance(double probability);
    void stepToward(int &value, int target, int maxStep);

    std::mt19937 m_rng;
    int m_current = 98;
    bool m_abnormalEpisode = false;
    int m_episodeTicksRemaining = 0;
};

class TemperatureGenerator
{
public:
    TemperatureGenerator();

    double generateNext(bool *abnormal = nullptr);

private:
    double randomDouble(double min, double max);
    bool rollChance(double probability);
    void stepToward(double &value, double target, double maxStep);

    std::mt19937 m_rng;
    double m_current = 36.8;
    bool m_abnormalEpisode = false;
    int m_episodeTicksRemaining = 0;
};

class BloodPressureGenerator
{
public:
    BloodPressureGenerator();

    BloodPressureReading generateNext();

private:
    int randomInt(int min, int max);
    bool rollChance(double probability);
    void stepToward(int &value, int target, int maxStep);

    std::mt19937 m_rng;
    int m_systolic = 120;
    int m_diastolic = 80;
    bool m_abnormalEpisode = false;
    int m_episodeTicksRemaining = 0;
};

class RespirationGenerator
{
public:
    RespirationGenerator();

    int generateNext(bool *abnormal = nullptr);

private:
    int randomInt(int min, int max);
    bool rollChance(double probability);
    void stepToward(int &value, int target, int maxStep);

    std::mt19937 m_rng;
    int m_current = 16;
    bool m_abnormalEpisode = false;
    int m_episodeTicksRemaining = 0;
};

#endif // VITALGENERATOR_H
