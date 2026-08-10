#include "VitalCardWidget.h"

#include <QColor>
#include <QEnterEvent>
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QLabel>
#include <QPropertyAnimation>
#include <QStyle>
#include <QVBoxLayout>

VitalCardWidget::VitalCardWidget(const QString &title,
                                 const QString &unit,
                                 const QString &objectName,
                                 QWidget *parent)
    : QFrame(parent)
{
    setObjectName(objectName);
    setProperty("vital", true);

    auto *shadow = new QGraphicsDropShadowEffect(this);
    m_shadowEffect = shadow;
    shadow->setBlurRadius(18);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(15, 76, 138, 35));
    setGraphicsEffect(shadow);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(6);

    auto *headerRow = new QHBoxLayout;
    auto *titleLabel = new QLabel(title);
    titleLabel->setObjectName(QStringLiteral("vitalTitle"));

    m_statusDot = new QLabel;
    m_statusDot->setObjectName(QStringLiteral("vitalStatusDot"));
    m_statusDot->setFixedSize(10, 10);

    m_statusText = new QLabel(QStringLiteral("Normal"));
    m_statusText->setObjectName(QStringLiteral("vitalStatusText"));

    headerRow->addWidget(titleLabel);
    headerRow->addStretch();
    headerRow->addWidget(m_statusDot);
    headerRow->addWidget(m_statusText);

    m_valueLabel = new QLabel(QStringLiteral("--"));
    m_valueLabel->setObjectName(QStringLiteral("vitalValue"));
    m_valueLabel->setAlignment(Qt::AlignCenter);

    auto *unitLabel = new QLabel(unit);
    unitLabel->setObjectName(QStringLiteral("vitalUnit"));
    unitLabel->setAlignment(Qt::AlignCenter);

    layout->addLayout(headerRow);
    layout->addWidget(m_valueLabel);
    layout->addWidget(unitLabel);
    layout->addStretch();

    m_pulseAnimation = new QPropertyAnimation(m_shadowEffect, "blurRadius", this);
    m_pulseAnimation->setDuration(320);
    m_pulseAnimation->setStartValue(18);
    m_pulseAnimation->setKeyValueAt(0.45, 32);
    m_pulseAnimation->setEndValue(18);

    setSeverity(AlertSeverity::Normal);
}

void VitalCardWidget::setValueText(const QString &value)
{
    if (!m_valueLabel) {
        return;
    }

    if (m_valueLabel->text() != value) {
        m_valueLabel->setText(value);
        playUpdateAnimation();
    }
}

void VitalCardWidget::setSeverity(AlertSeverity severity)
{
    if (!m_valueLabel) {
        return;
    }

    m_valueLabel->setProperty("severityColor", AlertManager::severityColorKey(severity));
    m_valueLabel->setProperty("abnormal", severity == AlertSeverity::Critical
                                         || severity == AlertSeverity::Emergency);
    m_valueLabel->style()->unpolish(m_valueLabel);
    m_valueLabel->style()->polish(m_valueLabel);

    updateStatusIndicator(severity);
    setProperty("severityState", AlertManager::severityColorKey(severity));
    style()->unpolish(this);
    style()->polish(this);
}

void VitalCardWidget::playUpdateAnimation()
{
    if (m_pulseAnimation) {
        m_pulseAnimation->stop();
        m_pulseAnimation->start();
    }
}

void VitalCardWidget::updateStatusIndicator(AlertSeverity severity)
{
    const QString colorKey = AlertManager::severityColorKey(severity);
    m_statusDot->setProperty("statusColor", colorKey);

    switch (severity) {
    case AlertSeverity::Emergency:
        m_statusText->setText(QStringLiteral("Emergency"));
        break;
    case AlertSeverity::Critical:
        m_statusText->setText(QStringLiteral("Critical"));
        break;
    case AlertSeverity::Warning:
        m_statusText->setText(QStringLiteral("Warning"));
        break;
    case AlertSeverity::Normal:
    default:
        m_statusText->setText(QStringLiteral("Normal"));
        break;
    }

    m_statusDot->style()->unpolish(m_statusDot);
    m_statusDot->style()->polish(m_statusDot);
    m_statusText->style()->unpolish(m_statusText);
    m_statusText->style()->polish(m_statusText);
}

void VitalCardWidget::enterEvent(QEnterEvent *event)
{
    if (m_shadowEffect) {
        m_shadowEffect->setBlurRadius(28);
        m_shadowEffect->setOffset(0, 6);
        m_shadowEffect->setColor(QColor(15, 76, 138, 55));
    }
    QFrame::enterEvent(event);
}

void VitalCardWidget::leaveEvent(QEvent *event)
{
    if (m_shadowEffect) {
        m_shadowEffect->setBlurRadius(18);
        m_shadowEffect->setOffset(0, 4);
        m_shadowEffect->setColor(QColor(15, 76, 138, 35));
    }
    QFrame::leaveEvent(event);
}
