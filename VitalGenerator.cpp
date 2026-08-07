#include "VitalGenerator.h"

#include <algorithm>

namespace {

constexpr double kAbnormalEpisodeChance = 0.08;
constexpr int kMinEpisodeSeconds = 4;
constexpr int kMaxEpisodeSeconds = 12;

} // namespace

bool VitalSigns::hasAnyAbnormal() const
{
    return heartRateAbnormal
        || spO2Abnormal
        || temperatureAbnormal
        || bloodPressureAbnormal
        || respirationAbnormal;
}

QString VitalSigns::bloodPressureText() const
{
    return QStringLiteral("%1/%2").arg(systolic).arg(diastolic);
}

namespace {

int drawInt(std::mt19937 &rng, int min, int max)
{
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

double drawDouble(std::mt19937 &rng, double min, double max)
{
    std::uniform_real_distribution<double> dist(min, max);
    return dist(rng);
}

bool drawChance(std::mt19937 &rng, double probability)
{
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(rng) < probability;
}

void driftInt(std::mt19937 &rng, int &value, int target, int maxStep)
{
    if (value < target) {
        value = std::min(value + drawInt(rng, 1, maxStep), target);
    } else if (value > target) {
        value = std::max(value - drawInt(rng, 1, maxStep), target);
    }
}

void driftDouble(std::mt19937 &rng, double &value, double target, double maxStep)
{
    if (value < target) {
        value = std::min(value + drawDouble(rng, 0.05, maxStep), target);
    } else if (value > target) {
        value = std::max(value - drawDouble(rng, 0.05, maxStep), target);
    }
}

void beginEpisode(std::mt19937 &rng, bool &active, int &ticksRemaining)
{
    active = true;
    ticksRemaining = drawInt(rng, kMinEpisodeSeconds, kMaxEpisodeSeconds);
}

} // namespace

HeartRateGenerator::HeartRateGenerator()
    : m_rng(std::random_device{}())
{
}

int HeartRateGenerator::randomInt(int min, int max)
{
    return drawInt(m_rng, min, max);
}

bool HeartRateGenerator::rollChance(double probability)
{
    return drawChance(m_rng, probability);
}

void HeartRateGenerator::stepToward(int &value, int target, int maxStep)
{
    driftInt(m_rng, value, target, maxStep);
}

int HeartRateGenerator::generateNext(bool *abnormal)
{
    if (!m_abnormalEpisode && rollChance(kAbnormalEpisodeChance)) {
        beginEpisode(m_rng, m_abnormalEpisode, m_episodeTicksRemaining);
    }

    if (m_abnormalEpisode) {
        const int profile = randomInt(0, 2);
        if (profile == 0) {
            stepToward(m_current, randomInt(105, 125), 3);
        } else if (profile == 1) {
            stepToward(m_current, randomInt(58, 68), 2);
        } else {
            stepToward(m_current, randomInt(95, 115), 2);
        }
        --m_episodeTicksRemaining;
        if (m_episodeTicksRemaining <= 0) {
            m_abnormalEpisode = false;
        }
    } else {
        stepToward(m_current, randomInt(68, 82), 2);
        if (rollChance(0.05)) {
            m_current += randomInt(-1, 1);
        }
    }

    const bool isAbnormal = m_current < 60 || m_current > 100;
    if (abnormal) {
        *abnormal = isAbnormal;
    }
    return m_current;
}

SpO2Generator::SpO2Generator()
    : m_rng(std::random_device{}())
{
}

int SpO2Generator::randomInt(int min, int max)
{
    return drawInt(m_rng, min, max);
}

bool SpO2Generator::rollChance(double probability)
{
    return drawChance(m_rng, probability);
}

void SpO2Generator::stepToward(int &value, int target, int maxStep)
{
    driftInt(m_rng, value, target, maxStep);
}

int SpO2Generator::generateNext(bool *abnormal)
{
    if (!m_abnormalEpisode && rollChance(kAbnormalEpisodeChance)) {
        beginEpisode(m_rng, m_abnormalEpisode, m_episodeTicksRemaining);
    }

    if (m_abnormalEpisode) {
        stepToward(m_current, randomInt(90, 94), 1);
        --m_episodeTicksRemaining;
        if (m_episodeTicksRemaining <= 0) {
            m_abnormalEpisode = false;
        }
    } else {
        stepToward(m_current, randomInt(96, 100), 1);
    }

    const bool isAbnormal = m_current < 95;
    if (abnormal) {
        *abnormal = isAbnormal;
    }
    return m_current;
}

TemperatureGenerator::TemperatureGenerator()
    : m_rng(std::random_device{}())
{
}

double TemperatureGenerator::randomDouble(double min, double max)
{
    return drawDouble(m_rng, min, max);
}

bool TemperatureGenerator::rollChance(double probability)
{
    return drawChance(m_rng, probability);
}

void TemperatureGenerator::stepToward(double &value, double target, double maxStep)
{
    driftDouble(m_rng, value, target, maxStep);
}

double TemperatureGenerator::generateNext(bool *abnormal)
{
    if (!m_abnormalEpisode && rollChance(kAbnormalEpisodeChance)) {
        beginEpisode(m_rng, m_abnormalEpisode, m_episodeTicksRemaining);
    }

    if (m_abnormalEpisode) {
        const bool highFever = rollChance(0.6);
        if (highFever) {
            stepToward(m_current, randomDouble(38.0, 39.0), 0.2);
        } else {
            stepToward(m_current, randomDouble(35.4, 36.0), 0.15);
        }
        --m_episodeTicksRemaining;
        if (m_episodeTicksRemaining <= 0) {
            m_abnormalEpisode = false;
        }
    } else {
        stepToward(m_current, randomDouble(36.4, 37.1), 0.15);
    }

    const bool isAbnormal = m_current < 36.0 || m_current > 37.5;
    if (abnormal) {
        *abnormal = isAbnormal;
    }
    return m_current;
}

BloodPressureGenerator::BloodPressureGenerator()
    : m_rng(std::random_device{}())
{
}

int BloodPressureGenerator::randomInt(int min, int max)
{
    return drawInt(m_rng, min, max);
}

bool BloodPressureGenerator::rollChance(double probability)
{
    return drawChance(m_rng, probability);
}

void BloodPressureGenerator::stepToward(int &value, int target, int maxStep)
{
    driftInt(m_rng, value, target, maxStep);
}

BloodPressureReading BloodPressureGenerator::generateNext()
{
    if (!m_abnormalEpisode && rollChance(kAbnormalEpisodeChance)) {
        beginEpisode(m_rng, m_abnormalEpisode, m_episodeTicksRemaining);
    }

    if (m_abnormalEpisode) {
        const bool hypertensive = rollChance(0.55);
        if (hypertensive) {
            stepToward(m_systolic, randomInt(145, 165), 3);
            stepToward(m_diastolic, randomInt(92, 105), 2);
        } else {
            stepToward(m_systolic, randomInt(85, 98), 2);
            stepToward(m_diastolic, randomInt(55, 62), 2);
        }
        --m_episodeTicksRemaining;
        if (m_episodeTicksRemaining <= 0) {
            m_abnormalEpisode = false;
        }
    } else {
        stepToward(m_systolic, randomInt(112, 128), 2);
        stepToward(m_diastolic, randomInt(72, 84), 2);
    }

    BloodPressureReading reading;
    reading.systolic = m_systolic;
    reading.diastolic = m_diastolic;
    reading.abnormal = m_systolic > 140
        || m_systolic < 90
        || m_diastolic > 90
        || m_diastolic < 60;
    return reading;
}

RespirationGenerator::RespirationGenerator()
    : m_rng(std::random_device{}())
{
}

int RespirationGenerator::randomInt(int min, int max)
{
    return drawInt(m_rng, min, max);
}

bool RespirationGenerator::rollChance(double probability)
{
    return drawChance(m_rng, probability);
}

void RespirationGenerator::stepToward(int &value, int target, int maxStep)
{
    driftInt(m_rng, value, target, maxStep);
}

int RespirationGenerator::generateNext(bool *abnormal)
{
    if (!m_abnormalEpisode && rollChance(kAbnormalEpisodeChance)) {
        beginEpisode(m_rng, m_abnormalEpisode, m_episodeTicksRemaining);
    }

    if (m_abnormalEpisode) {
        const bool rapid = rollChance(0.6);
        if (rapid) {
            stepToward(m_current, randomInt(22, 28), 1);
        } else {
            stepToward(m_current, randomInt(8, 11), 1);
        }
        --m_episodeTicksRemaining;
        if (m_episodeTicksRemaining <= 0) {
            m_abnormalEpisode = false;
        }
    } else {
        stepToward(m_current, randomInt(14, 18), 1);
    }

    const bool isAbnormal = m_current < 12 || m_current > 20;
    if (abnormal) {
        *abnormal = isAbnormal;
    }
    return m_current;
}
