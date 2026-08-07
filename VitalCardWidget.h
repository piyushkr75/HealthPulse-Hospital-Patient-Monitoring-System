#ifndef VITALCARDWIDGET_H
#define VITALCARDWIDGET_H

#include "AlertManager.h"

#include <QFrame>
#include <QEvent>

class QEnterEvent;
class QGraphicsDropShadowEffect;
class QLabel;
class QPropertyAnimation;

class VitalCardWidget : public QFrame
{
    Q_OBJECT

public:
    explicit VitalCardWidget(const QString &title,
                             const QString &unit,
                             const QString &objectName,
                             QWidget *parent = nullptr);

    void setValueText(const QString &value);
    void setSeverity(AlertSeverity severity);

protected:
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    void playUpdateAnimation();
    void updateStatusIndicator(AlertSeverity severity);

    QLabel *m_valueLabel = nullptr;
    QLabel *m_statusDot = nullptr;
    QLabel *m_statusText = nullptr;
    QGraphicsDropShadowEffect *m_shadowEffect = nullptr;
    QPropertyAnimation *m_pulseAnimation = nullptr;
};

#endif // VITALCARDWIDGET_H
