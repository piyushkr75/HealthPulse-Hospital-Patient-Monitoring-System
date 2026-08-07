#include "AppController.h"
#include "mainwindow.h"
#include "ThemeManager.h"
#include "ui_mainwindow.h"

#include <QAbstractItemView>
#include <QApplication>
#include <QAbstractAnimation>
#include <QBrush>
#include <QButtonGroup>
#include <QCheckBox>
#include <QCloseEvent>
#include <QColor>
#include <QComboBox>
#include <QDateTime>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFont>
#include <QFormLayout>
#include <QFrame>
#include <QGraphicsOpacityEffect>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QSet>
#include <QSizePolicy>
#include <QSpinBox>
#include <QStackedWidget>
#include <QStyle>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTextEdit>
#include <QTimer>
#include <QVBoxLayout>

MainWindow::MainWindow(AppController *controller, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_controller(controller)
{
    ui->setupUi(this);

    setWindowTitle(QStringLiteral("MediWatch - Real-Time Hospital Patient Monitoring System"));
    resize(1440, 900);
    setMinimumSize(1200, 760);

    setupNavigation();
    setupPages();
    setupPatientManagement();
    setupLogsPage();
    setupSettingsPage();
    setupDashboard();
    setupVitalsCards();
    setupVitalsCharts();
    setupAlertsTable();
    setupAlertManager();
    setupSensorSimulation();
    setupActivityLog();

    if (m_controller) {
        applySettings();
        refreshPatientsTable(m_controller->allPatients());
        refreshLogsTable(m_controller->allLogs());
        connect(m_controller, &AppController::settingsApplied, this, &MainWindow::applySettings);
    }

    m_clockTimer = new QTimer(this);
    connect(m_clockTimer, &QTimer::timeout, this, &MainWindow::updateDateTime);
    m_clockTimer->start(1000);
    updateDateTime();

    refreshDashboardSummary();
}

MainWindow::~MainWindow()
{
    if (m_controller) {
        m_controller->shutdown();
    }
    delete ui;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    savePersistedData();
    QMainWindow::closeEvent(event);
}

void MainWindow::loadPersistedData()
{
    if (!m_controller) {
        return;
    }

    refreshPatientsTable(m_controller->allPatients());

    const std::vector<Patient> patients = m_controller->allPatients();
    if (!patients.empty()) {
        const Patient &patient = patients.front();
        ui->lblPatientName->setText(patient.name());
        ui->lblPatientId->setText(patient.patientId());
        ui->lblRoom->setText(QStringLiteral("%1 / Bed %2").arg(patient.ward(), patient.bedNumber()));
        ui->lblAge->setText(QStringLiteral("%1 years").arg(patient.age()));
    }

    refreshLogsTable(m_controller->allLogs());
    appendActivityLog(QStringLiteral("Database: Loaded patients, settings, and logs."));
}

void MainWindow::savePersistedData()
{
    if (!m_controller) {
        return;
    }

    try {
        const AppSettings settings = m_controller->settings();
        if (settings.autoSaveEnabled) {
            m_controller->saveData();
        }
    } catch (const DatabaseException &exception) {
        QMessageBox::warning(this,
                             QStringLiteral("Database"),
                             QString::fromUtf8(exception.what()));
    }
}

void MainWindow::applySettings()
{
    if (!m_controller) {
        return;
    }

    const AppSettings &settings = m_controller->settings();

    if (ui->hospitalLogoText) {
        ui->hospitalLogoText->setText(settings.hospitalName);
    }
    if (m_hospitalNameEdit) {
        m_hospitalNameEdit->setText(settings.hospitalName);
    }
    if (m_themeCombo) {
        const QString theme = ThemeManager::normalizeThemeName(settings.applicationTheme);
        const int themeIndex = m_themeCombo->findData(theme);
        if (themeIndex >= 0) {
            m_themeCombo->setCurrentIndex(themeIndex);
        }
    }
    if (m_alertPopupsCheck) {
        m_alertPopupsCheck->setChecked(settings.alertPopupsEnabled);
    }
    if (m_alertCooldownSpin) {
        m_alertCooldownSpin->setValue(settings.alertCooldownSeconds);
    }
    if (m_autoSaveCheck) {
        m_autoSaveCheck->setChecked(settings.autoSaveEnabled);
    }

    ThemeManager::applyTheme(qApp, settings.applicationTheme);
}

void MainWindow::setupNavigation()
{
    const QList<QPushButton *> navButtons = {
        ui->btnDashboard,
        ui->btnPatients,
        ui->btnAlerts,
        ui->btnLogs,
        ui->btnSettings
    };

    auto *navGroup = new QButtonGroup(this);
    navGroup->setExclusive(true);

    for (int i = 0; i < navButtons.size(); ++i) {
        navGroup->addButton(navButtons.at(i), i);
        connect(navButtons.at(i), &QPushButton::clicked, this, &MainWindow::onNavButtonClicked);
    }

    ui->btnDashboard->setText(QStringLiteral("  \u25C9  Dashboard"));
    ui->btnPatients->setText(QStringLiteral("  \u263A  Patients"));
    ui->btnAlerts->setText(QStringLiteral("  \u26A0  Alerts"));
    ui->btnLogs->setText(QStringLiteral("  \u2630  Logs"));
    ui->btnSettings->setText(QStringLiteral("  \u2699  Settings"));

    setActiveNavButton(0);
}

void MainWindow::setupPages()
{
    auto *contentLayout = ui->contentPanel->layout();
    if (!contentLayout) {
        return;
    }

    auto *vLayout = qobject_cast<QVBoxLayout *>(contentLayout);
    if (!vLayout) {
        return;
    }

    const int scrollIndex = vLayout->indexOf(ui->centerScrollArea);
    const int bottomIndex = vLayout->indexOf(ui->bottomPanel);
    if (scrollIndex < 0 || bottomIndex < 0) {
        return;
    }

    auto *dashboardPage = new QWidget;
    auto *dashboardLayout = new QVBoxLayout(dashboardPage);
    dashboardLayout->setContentsMargins(0, 0, 0, 0);
    dashboardLayout->setSpacing(0);

    vLayout->removeWidget(ui->centerScrollArea);
    vLayout->removeWidget(ui->bottomPanel);

    dashboardLayout->addWidget(ui->centerScrollArea);
    dashboardLayout->addWidget(ui->bottomPanel);

    m_mainStack = new QStackedWidget;
    m_mainStack->setObjectName(QStringLiteral("mainStack"));
    m_mainStack->addWidget(dashboardPage);

    auto *patientsPage = new QWidget;
    patientsPage->setObjectName(QStringLiteral("patientsPage"));
    m_mainStack->addWidget(patientsPage);

    auto *logsPage = new QWidget;
    logsPage->setObjectName(QStringLiteral("logsPage"));
    m_mainStack->addWidget(logsPage);

    auto *settingsPage = new QWidget;
    settingsPage->setObjectName(QStringLiteral("settingsPage"));
    m_mainStack->addWidget(settingsPage);

    vLayout->insertWidget(1, m_mainStack, 1);
}

void MainWindow::setupDashboard()
{
    auto *centerLayout = qobject_cast<QVBoxLayout *>(ui->centerContent->layout());
    if (!centerLayout) {
        return;
    }

    auto *summaryContainer = new QWidget;
    summaryContainer->setObjectName(QStringLiteral("summaryCardsContainer"));
    auto *summaryLayout = new QHBoxLayout(summaryContainer);
    summaryLayout->setContentsMargins(0, 0, 0, 0);
    summaryLayout->setSpacing(16);

    auto createSummaryCard = [](const QString &icon,
                                const QString &title,
                                const QString &objectName,
                                const QString &valueObjectName,
                                QLabel **valueOut) -> QFrame * {
        auto *card = new QFrame;
        card->setObjectName(objectName);
        card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(20, 18, 20, 18);
        layout->setSpacing(6);

        auto *headerRow = new QHBoxLayout;
        auto *iconLabel = new QLabel(icon);
        iconLabel->setObjectName(QStringLiteral("summaryCardIcon"));

        auto *titleLabel = new QLabel(title);
        titleLabel->setObjectName(QStringLiteral("summaryCardTitle"));

        auto *valueLabel = new QLabel(QStringLiteral("0"));
        valueLabel->setObjectName(valueObjectName);
        valueLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

        headerRow->addWidget(iconLabel);
        headerRow->addWidget(titleLabel);
        headerRow->addStretch();

        layout->addLayout(headerRow);
        layout->addWidget(valueLabel);

        if (valueOut) {
            *valueOut = valueLabel;
        }
        return card;
    };

    summaryLayout->addWidget(createSummaryCard(QStringLiteral("\u263A"),
                                               QStringLiteral("Total Patients"),
                                               QStringLiteral("summaryPatientsCard"),
                                               QStringLiteral("summaryPatientsValue"),
                                               &m_summaryPatientsValue), 1);
    summaryLayout->addWidget(createSummaryCard(QStringLiteral("\u26A0"),
                                               QStringLiteral("Critical Alerts"),
                                               QStringLiteral("summaryCriticalCard"),
                                               QStringLiteral("summaryCriticalValue"),
                                               &m_summaryCriticalValue), 1);
    summaryLayout->addWidget(createSummaryCard(QStringLiteral("\u2714"),
                                               QStringLiteral("Normal Patients"),
                                               QStringLiteral("summaryNormalCard"),
                                               QStringLiteral("summaryNormalValue"),
                                               &m_summaryNormalValue), 1);

    centerLayout->insertWidget(0, summaryContainer);
}

void MainWindow::setupVitalsCards()
{
    auto *grid = qobject_cast<QGridLayout *>(ui->vitalsContainer->layout());
    if (!grid) {
        return;
    }

    m_heartRateCard = new VitalCardWidget(QStringLiteral("Heart Rate"),
                                          QStringLiteral("BPM"),
                                          QStringLiteral("vitalHeartRate"));
    m_spO2Card = new VitalCardWidget(QStringLiteral("SpO2"),
                                     QStringLiteral("%"),
                                     QStringLiteral("vitalSpO2"));
    m_temperatureCard = new VitalCardWidget(QStringLiteral("Temperature"),
                                            QStringLiteral("°C"),
                                            QStringLiteral("vitalTemperature"));
    m_bloodPressureCard = new VitalCardWidget(QStringLiteral("Blood Pressure"),
                                              QStringLiteral("mmHg"),
                                              QStringLiteral("vitalBloodPressure"));
    m_respirationCard = new VitalCardWidget(QStringLiteral("Respiration"),
                                            QStringLiteral("breaths/min"),
                                            QStringLiteral("vitalRespiration"));

    grid->addWidget(m_heartRateCard, 0, 0);
    grid->addWidget(m_spO2Card, 0, 1);
    grid->addWidget(m_temperatureCard, 0, 2);
    grid->addWidget(m_bloodPressureCard, 0, 3);
    grid->addWidget(m_respirationCard, 0, 4);

    for (int column = 0; column < 5; ++column) {
        grid->setColumnStretch(column, 1);
    }
}

void MainWindow::setupVitalsCharts()
{
    auto *centerLayout = qobject_cast<QVBoxLayout *>(ui->centerContent->layout());
    if (!centerLayout) {
        return;
    }

    auto *chartsSection = new QWidget;
    chartsSection->setObjectName(QStringLiteral("chartsSection"));
    auto *sectionLayout = new QVBoxLayout(chartsSection);
    sectionLayout->setContentsMargins(0, 0, 0, 0);
    sectionLayout->setSpacing(12);

    auto *titleLabel = new QLabel(QStringLiteral("Real-Time Vital Trends"));
    titleLabel->setObjectName(QStringLiteral("chartsSectionTitle"));

    auto *chartsGrid = new QGridLayout;
    chartsGrid->setSpacing(16);

    m_heartRateChart = new VitalChartWidget(QStringLiteral("Heart Rate Trend"),
                                            QColor(QStringLiteral("#ef4444")),
                                            50.0,
                                            130.0);
    m_spO2Chart = new VitalChartWidget(QStringLiteral("SpO2 Trend"),
                                       QColor(QStringLiteral("#0ea5e9")),
                                       88.0,
                                       100.0);
    m_temperatureChart = new VitalChartWidget(QStringLiteral("Temperature Trend"),
                                              QColor(QStringLiteral("#f59e0b")),
                                              35.0,
                                              39.5);
    m_respirationChart = new VitalChartWidget(QStringLiteral("Respiration Trend"),
                                              QColor(QStringLiteral("#10b981")),
                                              8.0,
                                              30.0);

    chartsGrid->addWidget(m_heartRateChart, 0, 0);
    chartsGrid->addWidget(m_spO2Chart, 0, 1);
    chartsGrid->addWidget(m_temperatureChart, 1, 0);
    chartsGrid->addWidget(m_respirationChart, 1, 1);
    chartsGrid->setColumnStretch(0, 1);
    chartsGrid->setColumnStretch(1, 1);
    chartsGrid->setRowStretch(0, 1);
    chartsGrid->setRowStretch(1, 1);

    sectionLayout->addWidget(titleLabel);
    sectionLayout->addLayout(chartsGrid);

    centerLayout->addWidget(chartsSection);
}

void MainWindow::refreshDashboardSummary()
{
    if (!m_controller) {
        return;
    }

    const int totalPatients = static_cast<int>(m_controller->allPatients().size());

    int criticalAlerts = 0;
    QSet<QString> criticalPatients;
    for (const AlertRecord &alert : m_controller->alerts()) {
        if (alert.status != AlertStatus::Active) {
            continue;
        }
        if (alert.severity == AlertSeverity::Critical
            || alert.severity == AlertSeverity::Emergency) {
            ++criticalAlerts;
            criticalPatients.insert(alert.patientName);
        }
    }

    const int normalPatients = qMax(0, totalPatients - criticalPatients.size());

    if (m_summaryPatientsValue) {
        m_summaryPatientsValue->setText(QString::number(totalPatients));
    }
    if (m_summaryCriticalValue) {
        m_summaryCriticalValue->setText(QString::number(criticalAlerts));
    }
    if (m_summaryNormalValue) {
        m_summaryNormalValue->setText(QString::number(normalPatients));
    }
}

void MainWindow::updateMonitoredPatientStatus()
{
    if (!m_controller) {
        return;
    }

    AlertSeverity worst = AlertSeverity::Normal;

    if (!m_lastHeartRateValue.isEmpty() && m_lastHeartRateValue != QStringLiteral("--")) {
        worst = static_cast<AlertSeverity>(qMax(static_cast<int>(worst),
                                                static_cast<int>(m_controller->checkHeartRate(m_lastHeartRateValue.toInt()))));
    }
    if (!m_lastSpO2Value.isEmpty() && m_lastSpO2Value != QStringLiteral("--")) {
        worst = static_cast<AlertSeverity>(qMax(static_cast<int>(worst),
                                                static_cast<int>(m_controller->checkSpO2(m_lastSpO2Value.toInt()))));
    }
    if (!m_lastTemperatureValue.isEmpty() && m_lastTemperatureValue != QStringLiteral("--")) {
        worst = static_cast<AlertSeverity>(qMax(static_cast<int>(worst),
                                                static_cast<int>(m_controller->checkTemperature(m_lastTemperatureValue.toDouble()))));
    }
    if (!m_lastBloodPressureValue.isEmpty() && m_lastBloodPressureValue.contains(QLatin1Char('/'))) {
        const QStringList parts = m_lastBloodPressureValue.split(QLatin1Char('/'));
        if (parts.size() == 2) {
            worst = static_cast<AlertSeverity>(qMax(static_cast<int>(worst),
                                                    static_cast<int>(m_controller->checkBloodPressure(parts.at(0).toInt(),
                                                                                                       parts.at(1).toInt()))));
        }
    }
    if (!m_lastRespirationValue.isEmpty() && m_lastRespirationValue != QStringLiteral("--")) {
        worst = static_cast<AlertSeverity>(qMax(static_cast<int>(worst),
                                                static_cast<int>(m_controller->checkRespiration(m_lastRespirationValue.toInt()))));
    }

    m_worstVitalSeverity = worst;

    if (!ui->lblStatus) {
        return;
    }

    if (worst == AlertSeverity::Emergency) {
        ui->lblStatus->setText(QStringLiteral("Emergency - Immediate Attention"));
        ui->lblStatus->setProperty("patientStatus", QStringLiteral("red"));
    } else if (worst == AlertSeverity::Critical) {
        ui->lblStatus->setText(QStringLiteral("Critical - Under Intervention"));
        ui->lblStatus->setProperty("patientStatus", QStringLiteral("red"));
    } else if (worst == AlertSeverity::Warning) {
        ui->lblStatus->setText(QStringLiteral("Warning - Closely Monitored"));
        ui->lblStatus->setProperty("patientStatus", QStringLiteral("yellow"));
    } else {
        ui->lblStatus->setText(QStringLiteral("Stable - Under Observation"));
        ui->lblStatus->setProperty("patientStatus", QStringLiteral("green"));
    }

    ui->lblStatus->style()->unpolish(ui->lblStatus);
    ui->lblStatus->style()->polish(ui->lblStatus);
}

void MainWindow::setupSensorSimulation()
{
    if (!m_controller) {
        return;
    }

    connect(m_controller, &AppController::heartRateUpdated, this, &MainWindow::onHeartRateUpdated, Qt::QueuedConnection);
    connect(m_controller, &AppController::spO2Updated, this, &MainWindow::onSpO2Updated, Qt::QueuedConnection);
    connect(m_controller, &AppController::temperatureUpdated, this, &MainWindow::onTemperatureUpdated, Qt::QueuedConnection);
    connect(m_controller, &AppController::bloodPressureUpdated, this, &MainWindow::onBloodPressureUpdated, Qt::QueuedConnection);
    connect(m_controller, &AppController::respirationUpdated, this, &MainWindow::onRespirationUpdated, Qt::QueuedConnection);

    const VitalSigns initial = m_controller->currentReadings();
    onHeartRateUpdated(initial.heartRate, initial.heartRateAbnormal, m_controller->checkHeartRate(initial.heartRate));
    onSpO2Updated(initial.spO2, initial.spO2Abnormal, m_controller->checkSpO2(initial.spO2));
    onTemperatureUpdated(initial.temperature, initial.temperatureAbnormal, m_controller->checkTemperature(initial.temperature));
    onBloodPressureUpdated(initial.systolic, initial.diastolic, initial.bloodPressureAbnormal, m_controller->checkBloodPressure(initial.systolic, initial.diastolic));
    onRespirationUpdated(initial.respiration, initial.respirationAbnormal, m_controller->checkRespiration(initial.respiration));
}

void MainWindow::onHeartRateUpdated(int value, bool /*abnormal*/, AlertSeverity severity)
{
    const QString newValue = QString::number(value);
    if (m_heartRateCard) {
        m_heartRateCard->setValueText(newValue);
        m_heartRateCard->setSeverity(severity);
    }
    if (m_heartRateChart) {
        m_heartRateChart->appendPoint(value);
    }
    m_lastHeartRateValue = newValue;
    updateMonitoredPatientStatus();
}

void MainWindow::onSpO2Updated(int value, bool /*abnormal*/, AlertSeverity severity)
{
    const QString newValue = QString::number(value);
    if (m_spO2Card) {
        m_spO2Card->setValueText(newValue);
        m_spO2Card->setSeverity(severity);
    }
    if (m_spO2Chart) {
        m_spO2Chart->appendPoint(value);
    }
    m_lastSpO2Value = newValue;
    updateMonitoredPatientStatus();
}

void MainWindow::onTemperatureUpdated(double value, bool /*abnormal*/, AlertSeverity severity)
{
    const QString newValue = QString::number(value, 'f', 1);
    if (m_temperatureCard) {
        m_temperatureCard->setValueText(newValue);
        m_temperatureCard->setSeverity(severity);
    }
    if (m_temperatureChart) {
        m_temperatureChart->appendPoint(value);
    }
    m_lastTemperatureValue = newValue;
    updateMonitoredPatientStatus();
}

void MainWindow::onBloodPressureUpdated(int systolic, int diastolic, bool /*abnormal*/, AlertSeverity severity)
{
    const QString newValue = QStringLiteral("%1/%2").arg(systolic).arg(diastolic);
    if (m_bloodPressureCard) {
        m_bloodPressureCard->setValueText(newValue);
        m_bloodPressureCard->setSeverity(severity);
    }
    m_lastBloodPressureValue = newValue;
    updateMonitoredPatientStatus();
}

void MainWindow::onRespirationUpdated(int value, bool /*abnormal*/, AlertSeverity severity)
{
    const QString newValue = QString::number(value);
    if (m_respirationCard) {
        m_respirationCard->setValueText(newValue);
        m_respirationCard->setSeverity(severity);
    }
    if (m_respirationChart) {
        m_respirationChart->appendPoint(value);
    }
    m_lastRespirationValue = newValue;
    updateMonitoredPatientStatus();
}

void MainWindow::setupAlertsTable()
{
    m_alertsTable = ui->alertsTable;
    m_alertsTable->setColumnCount(5);
    m_alertsTable->setHorizontalHeaderLabels({
        QStringLiteral("Time"),
        QStringLiteral("Severity"),
        QStringLiteral("Patient"),
        QStringLiteral("Message"),
        QStringLiteral("Status")
    });

    m_alertsTable->horizontalHeader()->setStretchLastSection(true);
    m_alertsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_alertsTable->verticalHeader()->setVisible(false);
    m_alertsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_alertsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_alertsTable->setAlternatingRowColors(true);
    m_alertsTable->setShowGrid(false);
    m_alertsTable->setRowCount(0);
}

void MainWindow::setupAlertManager()
{
    qRegisterMetaType<AlertRecord>("AlertRecord");
    if (m_controller) {
        connect(m_controller, &AppController::alertRaised, this, &MainWindow::onAlertRaised);
    }
}

void MainWindow::onAlertRaised(const AlertRecord &alert)
{
    if (!m_alertsTable) {
        return;
    }

    m_alertsTable->insertRow(0);
    addAlertRowToTable(alert, 0);

    appendActivityLog(QStringLiteral("Alert [%1]: %2 - %3")
                        .arg(AlertManager::severityToString(alert.severity),
                             alert.patientName,
                             alert.message));

    logAlertEvent(alert);
    refreshDashboardSummary();

    if (alert.severity == AlertSeverity::Warning
        || alert.severity == AlertSeverity::Critical
        || alert.severity == AlertSeverity::Emergency) {
        if (m_controller && m_controller->settings().alertPopupsEnabled) {
            showAlertPopup(alert);
        }
    }
}

void MainWindow::refreshAlertsTable()
{
    if (!m_alertsTable) {
        return;
    }

    const std::vector<AlertRecord> &alerts = m_controller ? m_controller->alerts() : std::vector<AlertRecord>{};
    m_alertsTable->setRowCount(static_cast<int>(alerts.size()));

    for (int row = 0; row < static_cast<int>(alerts.size()); ++row) {
        addAlertRowToTable(alerts.at(static_cast<std::size_t>(row)), row);
    }
}

void MainWindow::addAlertRowToTable(const AlertRecord &alert, int row)
{
    if (!m_alertsTable) {
        return;
    }

    auto *timeItem = new QTableWidgetItem(alert.timestamp.toString(QStringLiteral("hh:mm:ss")));
    auto *severityItem = new QTableWidgetItem(AlertManager::severityToString(alert.severity));
    auto *patientItem = new QTableWidgetItem(alert.patientName);
    auto *messageItem = new QTableWidgetItem(alert.message);
    auto *statusItem = new QTableWidgetItem(AlertManager::statusToString(alert.status));

    const QString colorKey = AlertManager::severityColorKey(alert.severity);
    severityItem->setData(Qt::UserRole, colorKey);

    QColor rowBackground;
    QColor rowForeground;
    if (colorKey == QStringLiteral("red")) {
        rowBackground = QColor(QStringLiteral("#fee2e2"));
        rowForeground = QColor(QStringLiteral("#991b1b"));
    } else if (colorKey == QStringLiteral("yellow")) {
        rowBackground = QColor(QStringLiteral("#fef3c7"));
        rowForeground = QColor(QStringLiteral("#92400e"));
    } else {
        rowBackground = QColor(QStringLiteral("#dcfce7"));
        rowForeground = QColor(QStringLiteral("#166534"));
    }

    if (alert.status == AlertStatus::Resolved) {
        rowBackground = QColor(QStringLiteral("#dcfce7"));
        rowForeground = QColor(QStringLiteral("#166534"));
    }

    for (QTableWidgetItem *item : {timeItem, severityItem, patientItem, messageItem, statusItem}) {
        item->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft);
        item->setBackground(rowBackground);
        item->setForeground(rowForeground);
    }

    severityItem->setFont([] {
        QFont font;
        font.setBold(true);
        return font;
    }());

    m_alertsTable->setItem(row, 0, timeItem);
    m_alertsTable->setItem(row, 1, severityItem);
    m_alertsTable->setItem(row, 2, patientItem);
    m_alertsTable->setItem(row, 3, messageItem);
    m_alertsTable->setItem(row, 4, statusItem);
}

QString MainWindow::monitoredPatientName() const
{
    if (m_controller) {
        const std::vector<Patient> patients = m_controller->allPatients();
        if (!patients.empty()) {
            return patients.front().name();
        }
    }

    if (ui->lblPatientName && !ui->lblPatientName->text().isEmpty()) {
        return ui->lblPatientName->text();
    }

    return QStringLiteral("Monitored Patient");
}

void MainWindow::showAlertPopup(const AlertRecord &alert)
{
    const QString title = QStringLiteral("MediWatch Alert - %1")
                              .arg(AlertManager::severityToString(alert.severity));
    const QString body = QStringLiteral("%1\n\nPatient: %2\nTime: %3")
                             .arg(alert.message,
                                  alert.patientName,
                                  alert.timestamp.toString(QStringLiteral("hh:mm:ss AP")));

    switch (alert.severity) {
    case AlertSeverity::Emergency:
    case AlertSeverity::Critical:
        QMessageBox::critical(this, title, body);
        break;
    case AlertSeverity::Warning:
        QMessageBox::warning(this, title, body);
        break;
    default:
        break;
    }
}

void MainWindow::setupActivityLog()
{
    ui->activityLog->setReadOnly(true);
    ui->activityLog->setPlainText(QStringLiteral("[System] MediWatch monitoring started. Alert manager online.\n"));
}

void MainWindow::updateDateTime()
{
    const QDateTime now = QDateTime::currentDateTime();
    ui->lblCurrentTime->setText(now.toString(QStringLiteral("hh:mm:ss AP")));
    ui->lblCurrentDate->setText(now.toString(QStringLiteral("dddd, MMMM d, yyyy")));
}

void MainWindow::onNavButtonClicked()
{
    auto *button = qobject_cast<QPushButton *>(sender());
    if (!button) {
        return;
    }

    const QList<QPushButton *> navButtons = {
        ui->btnDashboard,
        ui->btnPatients,
        ui->btnAlerts,
        ui->btnLogs,
        ui->btnSettings
    };

    const int index = navButtons.indexOf(button);
    setActiveNavButton(index);
    showPage(index);
}

void MainWindow::showPage(int index)
{
    if (!m_mainStack) {
        return;
    }

    int targetIndex = 0;
    if (index == 1) {
        targetIndex = 1;
        refreshPatientsTable(m_controller ? m_controller->allPatients() : std::vector<Patient>{});
    } else if (index == 3) {
        targetIndex = 2;
        refreshLogsTable(currentLogQueryResults());
    } else if (index == 4) {
        targetIndex = 3;
    }

    animatePageTransition(targetIndex);
}

void MainWindow::animatePageTransition(int targetIndex)
{
    if (!m_mainStack) {
        return;
    }

    if (m_mainStack->currentIndex() == targetIndex) {
        return;
    }

    m_mainStack->setCurrentIndex(targetIndex);

    QWidget *page = m_mainStack->widget(targetIndex);
    if (!page) {
        return;
    }

    auto *effect = new QGraphicsOpacityEffect(page);
    page->setGraphicsEffect(effect);
    effect->setOpacity(0.0);

    auto *animation = new QPropertyAnimation(effect, "opacity", page);
    animation->setDuration(220);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    connect(animation, &QPropertyAnimation::finished, page, [page]() {
        page->setGraphicsEffect(nullptr);
    });
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void MainWindow::setupPatientManagement()
{
    if (!m_mainStack || m_mainStack->count() < 2) {
        return;
    }

    auto *patientsPage = m_mainStack->widget(1);
    auto *pageLayout = new QVBoxLayout(patientsPage);
    pageLayout->setContentsMargins(24, 24, 24, 24);
    pageLayout->setSpacing(16);

    auto *titleLabel = new QLabel(QStringLiteral("Patient Management"));
    titleLabel->setObjectName(QStringLiteral("patientsPageTitle"));

    auto *toolbarFrame = new QFrame;
    toolbarFrame->setObjectName(QStringLiteral("patientsToolbar"));
    auto *toolbarLayout = new QHBoxLayout(toolbarFrame);
    toolbarLayout->setContentsMargins(16, 12, 16, 12);
    toolbarLayout->setSpacing(12);

    m_patientSearchEdit = new QLineEdit;
    m_patientSearchEdit->setObjectName(QStringLiteral("patientSearchEdit"));
    m_patientSearchEdit->setPlaceholderText(QStringLiteral("Search by ID, name, ward, bed..."));
    m_patientSearchEdit->setClearButtonEnabled(true);

    auto *searchButton = new QPushButton(QStringLiteral("Search"));
    searchButton->setObjectName(QStringLiteral("btnSearchPatients"));

    auto *clearButton = new QPushButton(QStringLiteral("Clear"));
    clearButton->setObjectName(QStringLiteral("btnClearPatientSearch"));

    auto *addButton = new QPushButton(QStringLiteral("Add Patient"));
    addButton->setObjectName(QStringLiteral("btnAddPatient"));

    auto *editButton = new QPushButton(QStringLiteral("Edit Patient"));
    editButton->setObjectName(QStringLiteral("btnEditPatient"));

    auto *deleteButton = new QPushButton(QStringLiteral("Delete Patient"));
    deleteButton->setObjectName(QStringLiteral("btnDeletePatient"));

    auto *reloadButton = new QPushButton(QStringLiteral("Reload"));
    reloadButton->setObjectName(QStringLiteral("btnReloadPatients"));

    toolbarLayout->addWidget(m_patientSearchEdit, 1);
    toolbarLayout->addWidget(searchButton);
    toolbarLayout->addWidget(clearButton);
    toolbarLayout->addStretch();
    toolbarLayout->addWidget(addButton);
    toolbarLayout->addWidget(editButton);
    toolbarLayout->addWidget(deleteButton);
    toolbarLayout->addWidget(reloadButton);

    m_patientsTable = new QTableWidget;
    m_patientsTable->setObjectName(QStringLiteral("patientsTable"));
    m_patientsTable->setColumnCount(6);
    m_patientsTable->setHorizontalHeaderLabels({
        QStringLiteral("Patient ID"),
        QStringLiteral("Name"),
        QStringLiteral("Age"),
        QStringLiteral("Gender"),
        QStringLiteral("Ward"),
        QStringLiteral("Bed Number")
    });
    m_patientsTable->horizontalHeader()->setStretchLastSection(true);
    m_patientsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_patientsTable->verticalHeader()->setVisible(false);
    m_patientsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_patientsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_patientsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_patientsTable->setAlternatingRowColors(true);
    m_patientsTable->setShowGrid(false);
    m_patientsTable->setSortingEnabled(true);

    pageLayout->addWidget(titleLabel);
    pageLayout->addWidget(toolbarFrame);
    pageLayout->addWidget(m_patientsTable, 1);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::onAddPatient);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::onEditPatient);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::onDeletePatient);
    connect(searchButton, &QPushButton::clicked, this, &MainWindow::onSearchPatients);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::onClearPatientSearch);
    connect(reloadButton, &QPushButton::clicked, this, &MainWindow::onReloadPatients);
    connect(m_patientSearchEdit, &QLineEdit::returnPressed, this, &MainWindow::onSearchPatients);
}

void MainWindow::setupLogsPage()
{
    if (!m_mainStack || m_mainStack->count() < 3) {
        return;
    }

    auto *logsPage = m_mainStack->widget(2);
    auto *pageLayout = new QVBoxLayout(logsPage);
    pageLayout->setContentsMargins(24, 24, 24, 24);
    pageLayout->setSpacing(16);

    auto *titleLabel = new QLabel(QStringLiteral("System Logs"));
    titleLabel->setObjectName(QStringLiteral("logsPageTitle"));

    auto *toolbarFrame = new QFrame;
    toolbarFrame->setObjectName(QStringLiteral("logsToolbar"));
    auto *toolbarLayout = new QGridLayout(toolbarFrame);
    toolbarLayout->setContentsMargins(16, 12, 16, 12);
    toolbarLayout->setHorizontalSpacing(12);
    toolbarLayout->setVerticalSpacing(10);

    m_logSearchEdit = new QLineEdit;
    m_logSearchEdit->setObjectName(QStringLiteral("logSearchEdit"));
    m_logSearchEdit->setPlaceholderText(QStringLiteral("Search logs..."));
    m_logSearchEdit->setClearButtonEnabled(true);

    m_logPatientFilter = new QLineEdit;
    m_logPatientFilter->setObjectName(QStringLiteral("logPatientFilter"));
    m_logPatientFilter->setPlaceholderText(QStringLiteral("Filter by patient"));

    m_logVitalFilter = new QComboBox;
    m_logVitalFilter->setObjectName(QStringLiteral("logVitalFilter"));
    m_logVitalFilter->addItems({
        QStringLiteral("All"),
        QStringLiteral("Heart Rate"),
        QStringLiteral("SpO2"),
        QStringLiteral("Temperature"),
        QStringLiteral("Blood Pressure"),
        QStringLiteral("Respiration")
    });

    m_logAlertFilter = new QComboBox;
    m_logAlertFilter->setObjectName(QStringLiteral("logAlertFilter"));
    m_logAlertFilter->addItems({
        QStringLiteral("All"),
        QStringLiteral("Normal"),
        QStringLiteral("Warning"),
        QStringLiteral("Critical"),
        QStringLiteral("Emergency")
    });

    auto *searchButton = new QPushButton(QStringLiteral("Search"));
    searchButton->setObjectName(QStringLiteral("btnSearchLogs"));

    auto *clearButton = new QPushButton(QStringLiteral("Clear Filters"));
    clearButton->setObjectName(QStringLiteral("btnClearLogFilters"));

    auto *reloadButton = new QPushButton(QStringLiteral("Reload"));
    reloadButton->setObjectName(QStringLiteral("btnReloadLogs"));

    toolbarLayout->addWidget(new QLabel(QStringLiteral("Search")), 0, 0);
    toolbarLayout->addWidget(m_logSearchEdit, 0, 1, 1, 2);
    toolbarLayout->addWidget(new QLabel(QStringLiteral("Patient")), 0, 3);
    toolbarLayout->addWidget(m_logPatientFilter, 0, 4);

    toolbarLayout->addWidget(new QLabel(QStringLiteral("Vital")), 1, 0);
    toolbarLayout->addWidget(m_logVitalFilter, 1, 1);
    toolbarLayout->addWidget(new QLabel(QStringLiteral("Alert")), 1, 2);
    toolbarLayout->addWidget(m_logAlertFilter, 1, 3);

    auto *buttonRow = new QHBoxLayout;
    buttonRow->addWidget(searchButton);
    buttonRow->addWidget(clearButton);
    buttonRow->addWidget(reloadButton);
    buttonRow->addStretch();
    toolbarLayout->addLayout(buttonRow, 1, 4);

    m_logsTable = new QTableWidget;
    m_logsTable->setObjectName(QStringLiteral("logsTable"));
    m_logsTable->setColumnCount(6);
    m_logsTable->setHorizontalHeaderLabels({
        QStringLiteral("Timestamp"),
        QStringLiteral("Patient"),
        QStringLiteral("Vital"),
        QStringLiteral("Old Value"),
        QStringLiteral("New Value"),
        QStringLiteral("Alert")
    });
    m_logsTable->horizontalHeader()->setStretchLastSection(true);
    m_logsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_logsTable->verticalHeader()->setVisible(false);
    m_logsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_logsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_logsTable->setAlternatingRowColors(true);
    m_logsTable->setShowGrid(false);
    m_logsTable->setSortingEnabled(true);

    pageLayout->addWidget(titleLabel);
    pageLayout->addWidget(toolbarFrame);
    pageLayout->addWidget(m_logsTable, 1);

    connect(searchButton, &QPushButton::clicked, this, &MainWindow::onSearchLogs);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::onClearLogFilters);
    connect(reloadButton, &QPushButton::clicked, this, &MainWindow::onReloadLogs);
    connect(m_logSearchEdit, &QLineEdit::returnPressed, this, &MainWindow::onSearchLogs);
    connect(m_logVitalFilter, &QComboBox::currentIndexChanged, this, &MainWindow::onSearchLogs);
    connect(m_logAlertFilter, &QComboBox::currentIndexChanged, this, &MainWindow::onSearchLogs);
}

void MainWindow::setupSettingsPage()
{
    if (!m_mainStack || m_mainStack->count() < 4) {
        return;
    }

    auto *settingsPage = m_mainStack->widget(3);
    auto *pageLayout = new QVBoxLayout(settingsPage);
    pageLayout->setContentsMargins(24, 24, 24, 24);
    pageLayout->setSpacing(16);

    auto *titleLabel = new QLabel(QStringLiteral("Application Settings"));
    titleLabel->setObjectName(QStringLiteral("settingsPageTitle"));

    auto *panel = new QFrame;
    panel->setObjectName(QStringLiteral("settingsPanel"));
    auto *formLayout = new QFormLayout(panel);
    formLayout->setContentsMargins(24, 24, 24, 24);
    formLayout->setSpacing(14);
    formLayout->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);

    auto *generalTitle = new QLabel(QStringLiteral("General"));
    generalTitle->setObjectName(QStringLiteral("settingsSectionTitle"));
    formLayout->addRow(generalTitle);

    m_hospitalNameEdit = new QLineEdit;
    m_hospitalNameEdit->setObjectName(QStringLiteral("hospitalNameEdit"));
    m_hospitalNameEdit->setPlaceholderText(QStringLiteral("Hospital display name"));
    formLayout->addRow(QStringLiteral("Hospital Name"), m_hospitalNameEdit);

    m_themeCombo = new QComboBox;
    m_themeCombo->setObjectName(QStringLiteral("themeCombo"));
    m_themeCombo->addItem(QStringLiteral("Light Theme"), QStringLiteral("light"));
    m_themeCombo->addItem(QStringLiteral("Dark Theme"), QStringLiteral("dark"));
    formLayout->addRow(QStringLiteral("Theme"), m_themeCombo);

    auto *alertsTitle = new QLabel(QStringLiteral("Alerts"));
    alertsTitle->setObjectName(QStringLiteral("settingsSectionTitle"));
    formLayout->addRow(alertsTitle);

    m_alertPopupsCheck = new QCheckBox(QStringLiteral("Show alert popup notifications"));
    formLayout->addRow(QString(), m_alertPopupsCheck);

    m_alertCooldownSpin = new QSpinBox;
    m_alertCooldownSpin->setRange(5, 300);
    m_alertCooldownSpin->setSuffix(QStringLiteral(" sec"));
    formLayout->addRow(QStringLiteral("Alert Cooldown"), m_alertCooldownSpin);

    auto *dataTitle = new QLabel(QStringLiteral("Data"));
    dataTitle->setObjectName(QStringLiteral("settingsSectionTitle"));
    formLayout->addRow(dataTitle);

    m_autoSaveCheck = new QCheckBox(QStringLiteral("Auto-save patients, logs, and settings on exit"));
    formLayout->addRow(QString(), m_autoSaveCheck);

    auto *applyButton = new QPushButton(QStringLiteral("Save Settings"));
    applyButton->setObjectName(QStringLiteral("btnApplyTheme"));

    auto *buttonRow = new QHBoxLayout;
    buttonRow->addStretch();
    buttonRow->addWidget(applyButton);

    pageLayout->addWidget(titleLabel);
    pageLayout->addWidget(panel);
    pageLayout->addLayout(buttonRow);
    pageLayout->addStretch();

    connect(applyButton, &QPushButton::clicked, this, &MainWindow::onApplySettings);
}

void MainWindow::onApplySettings()
{
    if (!m_controller) {
        return;
    }

    AppSettings settings = m_controller->settings();
    if (m_hospitalNameEdit) {
        settings.hospitalName = m_hospitalNameEdit->text().trimmed();
        if (settings.hospitalName.isEmpty()) {
            settings.hospitalName = QStringLiteral("City General Hospital");
        }
    }
    if (m_themeCombo) {
        settings.applicationTheme = m_themeCombo->currentData().toString();
    }
    if (m_alertPopupsCheck) {
        settings.alertPopupsEnabled = m_alertPopupsCheck->isChecked();
    }
    if (m_alertCooldownSpin) {
        settings.alertCooldownSeconds = m_alertCooldownSpin->value();
    }
    if (m_autoSaveCheck) {
        settings.autoSaveEnabled = m_autoSaveCheck->isChecked();
    }

    m_controller->applySettings(settings);
    m_controller->saveData();
    appendActivityLog(QStringLiteral("Settings: Applied configuration changes."));
}

void MainWindow::refreshLogsTable(const std::vector<LogEntry> &entries)
{
    if (!m_logsTable) {
        return;
    }

    m_logsTable->setSortingEnabled(false);
    m_logsTable->setRowCount(static_cast<int>(entries.size()));

    for (int row = 0; row < static_cast<int>(entries.size()); ++row) {
        addLogRowToTable(entries.at(static_cast<std::size_t>(row)), row);
    }

    m_logsTable->setSortingEnabled(true);
}

void MainWindow::addLogRowToTable(const LogEntry &entry, int row)
{
    if (!m_logsTable) {
        return;
    }

    auto *timeItem = new QTableWidgetItem(entry.timestamp.toString(QStringLiteral("yyyy-MM-dd hh:mm:ss")));
    auto *patientItem = new QTableWidgetItem(entry.patient);
    auto *vitalItem = new QTableWidgetItem(entry.vital);
    auto *oldItem = new QTableWidgetItem(entry.oldValue);
    auto *newItem = new QTableWidgetItem(entry.newValue);
    auto *alertItem = new QTableWidgetItem(entry.alert);

    timeItem->setData(Qt::EditRole, entry.timestamp);

    QColor rowBackground = QColor(QStringLiteral("#ffffff"));
    QColor rowForeground = QColor(QStringLiteral("#1e293b"));

    if (entry.alert == QStringLiteral("Emergency") || entry.alert == QStringLiteral("Critical")) {
        rowBackground = QColor(QStringLiteral("#fee2e2"));
        rowForeground = QColor(QStringLiteral("#991b1b"));
    } else if (entry.alert == QStringLiteral("Warning")) {
        rowBackground = QColor(QStringLiteral("#fef3c7"));
        rowForeground = QColor(QStringLiteral("#92400e"));
    } else if (entry.alert == QStringLiteral("Normal")) {
        rowBackground = QColor(QStringLiteral("#dcfce7"));
        rowForeground = QColor(QStringLiteral("#166534"));
    }

    for (QTableWidgetItem *item : {timeItem, patientItem, vitalItem, oldItem, newItem, alertItem}) {
        item->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft);
        item->setBackground(rowBackground);
        item->setForeground(rowForeground);
    }

    alertItem->setFont([] {
        QFont font;
        font.setBold(true);
        return font;
    }());

    m_logsTable->setItem(row, 0, timeItem);
    m_logsTable->setItem(row, 1, patientItem);
    m_logsTable->setItem(row, 2, vitalItem);
    m_logsTable->setItem(row, 3, oldItem);
    m_logsTable->setItem(row, 4, newItem);
    m_logsTable->setItem(row, 5, alertItem);
}

void MainWindow::logVitalChange(const QString &/*vital*/,
                                const QString &/*oldValue*/,
                                const QString &/*newValue*/,
                                AlertSeverity /*severity*/)
{
    if (m_mainStack && m_mainStack->currentIndex() == 2) {
        refreshLogsTable(currentLogQueryResults());
    }
}

void MainWindow::logAlertEvent(const AlertRecord &/*alert*/)
{
    if (m_mainStack && m_mainStack->currentIndex() == 2) {
        refreshLogsTable(currentLogQueryResults());
    }
}

std::vector<LogEntry> MainWindow::currentLogQueryResults() const
{
    if (!m_controller) {
        return {};
    }

    const QString query = m_logSearchEdit ? m_logSearchEdit->text() : QString{};
    const QString vital = m_logVitalFilter ? m_logVitalFilter->currentText() : QString{};
    const QString alert = m_logAlertFilter ? m_logAlertFilter->currentText() : QString{};
    const QString patient = m_logPatientFilter ? m_logPatientFilter->text() : QString{};

    return m_controller->searchAndFilterLogs(query, vital, alert, patient);
}

void MainWindow::onSearchLogs()
{
    refreshLogsTable(currentLogQueryResults());
}

void MainWindow::onClearLogFilters()
{
    if (m_logSearchEdit) {
        m_logSearchEdit->clear();
    }
    if (m_logPatientFilter) {
        m_logPatientFilter->clear();
    }
    if (m_logVitalFilter) {
        m_logVitalFilter->setCurrentIndex(0);
    }
    if (m_logAlertFilter) {
        m_logAlertFilter->setCurrentIndex(0);
    }
    refreshLogsTable(m_controller ? m_controller->allLogs() : std::vector<LogEntry>{});
}

void MainWindow::onReloadLogs()
{
    if (!m_controller) {
        return;
    }

    m_controller->reloadData();

    if (m_logSearchEdit) {
        m_logSearchEdit->clear();
    }
    if (m_logPatientFilter) {
        m_logPatientFilter->clear();
    }
    if (m_logVitalFilter) {
        m_logVitalFilter->setCurrentIndex(0);
    }
    if (m_logAlertFilter) {
        m_logAlertFilter->setCurrentIndex(0);
    }

    refreshLogsTable(m_controller->allLogs());
    appendActivityLog(QStringLiteral("Logs: Reloaded from logs.json"));
}

void MainWindow::refreshPatientsTable(const std::vector<Patient> &patients)
{
    if (!m_patientsTable) {
        return;
    }

    m_patientsTable->setSortingEnabled(false);
    m_patientsTable->setRowCount(static_cast<int>(patients.size()));

    for (int row = 0; row < static_cast<int>(patients.size()); ++row) {
        const Patient &patient = patients.at(static_cast<std::size_t>(row));

        auto *idItem = new QTableWidgetItem(patient.patientId());
        auto *nameItem = new QTableWidgetItem(patient.name());
        auto *ageItem = new QTableWidgetItem(QString::number(patient.age()));
        auto *genderItem = new QTableWidgetItem(patient.gender());
        auto *wardItem = new QTableWidgetItem(patient.ward());
        auto *bedItem = new QTableWidgetItem(patient.bedNumber());

        ageItem->setData(Qt::EditRole, patient.age());
        idItem->setData(Qt::UserRole, patient.patientId());

        for (QTableWidgetItem *item : {idItem, nameItem, ageItem, genderItem, wardItem, bedItem}) {
            item->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft);
        }

        m_patientsTable->setItem(row, 0, idItem);
        m_patientsTable->setItem(row, 1, nameItem);
        m_patientsTable->setItem(row, 2, ageItem);
        m_patientsTable->setItem(row, 3, genderItem);
        m_patientsTable->setItem(row, 4, wardItem);
        m_patientsTable->setItem(row, 5, bedItem);
    }

    m_patientsTable->setSortingEnabled(true);
}

bool MainWindow::showPatientFormDialog(Patient *patient, bool isEditMode)
{
    if (!patient) {
        return false;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(isEditMode ? QStringLiteral("Edit Patient")
                                     : QStringLiteral("Add Patient"));
    dialog.setMinimumWidth(420);

    auto *formLayout = new QFormLayout;
    formLayout->setSpacing(12);

    auto *idEdit = new QLineEdit(patient->patientId());
    idEdit->setPlaceholderText(QStringLiteral("e.g. P-1024"));
    if (isEditMode) {
        idEdit->setReadOnly(true);
    }

    auto *nameEdit = new QLineEdit(patient->name());
    auto *ageSpin = new QSpinBox;
    ageSpin->setRange(0, 150);
    ageSpin->setValue(patient->age());

    auto *genderCombo = new QComboBox;
    genderCombo->addItems({QStringLiteral("Male"), QStringLiteral("Female"), QStringLiteral("Other")});
    const int genderIndex = genderCombo->findText(patient->gender(), Qt::MatchFixedString);
    genderCombo->setCurrentIndex(genderIndex >= 0 ? genderIndex : 0);

    auto *wardEdit = new QLineEdit(patient->ward());
    auto *bedEdit = new QLineEdit(patient->bedNumber());

    formLayout->addRow(QStringLiteral("Patient ID"), idEdit);
    formLayout->addRow(QStringLiteral("Name"), nameEdit);
    formLayout->addRow(QStringLiteral("Age"), ageSpin);
    formLayout->addRow(QStringLiteral("Gender"), genderCombo);
    formLayout->addRow(QStringLiteral("Ward"), wardEdit);
    formLayout->addRow(QStringLiteral("Bed Number"), bedEdit);

    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    auto *dialogLayout = new QVBoxLayout(&dialog);
    dialogLayout->addLayout(formLayout);
    dialogLayout->addWidget(buttonBox);

    connect(buttonBox->button(QDialogButtonBox::Save), &QPushButton::clicked, &dialog, [&]() {
        Patient draft;
        draft.setPatientId(idEdit->text());
        draft.setName(nameEdit->text());
        draft.setAge(ageSpin->value());
        draft.setGender(genderCombo->currentText());
        draft.setWard(wardEdit->text());
        draft.setBedNumber(bedEdit->text());

        QString validationError;
        if (!draft.isValid(&validationError)) {
            QMessageBox::warning(&dialog, QStringLiteral("Validation Error"), validationError);
            return;
        }

        *patient = draft;
        dialog.accept();
    });

    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }

    return true;
}

void MainWindow::appendActivityLog(const QString &message)
{
    ui->activityLog->append(QDateTime::currentDateTime().toString(QStringLiteral("[hh:mm:ss] ")) + message);
}

QString MainWindow::selectedPatientId() const
{
    if (!m_patientsTable) {
        return {};
    }

    const QList<QTableWidgetItem *> selected = m_patientsTable->selectedItems();
    if (selected.isEmpty()) {
        return {};
    }

    const int row = selected.first()->row();
    const QTableWidgetItem *idItem = m_patientsTable->item(row, 0);
    return idItem ? idItem->text() : QString{};
}

void MainWindow::onAddPatient()
{
    if (!m_controller) {
        return;
    }

    Patient patient;
    if (!showPatientFormDialog(&patient, false)) {
        return;
    }

    QString errorMessage;
    if (!m_controller->addPatient(patient, &errorMessage)) {
        QMessageBox::warning(this, QStringLiteral("Add Patient"), errorMessage);
        return;
    }

    refreshPatientsTable(m_controller->allPatients());
    refreshDashboardSummary();
    appendActivityLog(QStringLiteral("Patients: Added patient %1 (%2)")
                          .arg(patient.patientId(), patient.name()));
}

void MainWindow::onEditPatient()
{
    if (!m_controller) {
        return;
    }

    const QString patientId = selectedPatientId();
    if (patientId.isEmpty()) {
        QMessageBox::information(this,
                                 QStringLiteral("Edit Patient"),
                                 QStringLiteral("Select a patient to edit."));
        return;
    }

    Patient patient;
    if (!m_controller->allPatients().empty() && !m_controller->searchPatients(patientId).empty()) {
        m_controller->searchPatients(patientId);
    }

    if (!m_controller->allPatients().empty()) {
        // use existing controller data when possible
    }

    if (!m_controller->searchPatients(patientId).empty()) {
        patient = m_controller->searchPatients(patientId).front();
    } else if (!m_controller->allPatients().empty()) {
        for (const Patient &existingPatient : m_controller->allPatients()) {
            if (existingPatient.patientId().compare(patientId, Qt::CaseInsensitive) == 0) {
                patient = existingPatient;
                break;
            }
        }
    }

    if (patient.patientId().isEmpty()) {
        QMessageBox::warning(this,
                             QStringLiteral("Edit Patient"),
                             QStringLiteral("Selected patient could not be found."));
        return;
    }

    if (!showPatientFormDialog(&patient, true)) {
        return;
    }

    QString errorMessage;
    if (!m_controller->editPatient(patient, &errorMessage)) {
        QMessageBox::warning(this, QStringLiteral("Edit Patient"), errorMessage);
        return;
    }

    refreshPatientsTable(m_controller->allPatients());
    appendActivityLog(QStringLiteral("Patients: Updated patient %1 (%2)")
                          .arg(patient.patientId(), patient.name()));
}

void MainWindow::onDeletePatient()
{
    if (!m_controller) {
        return;
    }

    const QString patientId = selectedPatientId();
    if (patientId.isEmpty()) {
        QMessageBox::information(this,
                                 QStringLiteral("Delete Patient"),
                                 QStringLiteral("Select a patient to delete."));
        return;
    }

    Patient patient;
    const std::vector<Patient> patients = m_controller->allPatients();
    for (const Patient &existing : patients) {
        if (existing.patientId().compare(patientId, Qt::CaseInsensitive) == 0) {
            patient = existing;
            break;
        }
    }
    if (patient.patientId().isEmpty()) {
        QMessageBox::warning(this,
                             QStringLiteral("Delete Patient"),
                             QStringLiteral("Selected patient could not be found."));
        return;
    }

    const auto reply = QMessageBox::question(
        this,
        QStringLiteral("Delete Patient"),
        QStringLiteral("Delete patient %1 (%2)?").arg(patient.patientId(), patient.name()),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (reply != QMessageBox::Yes) {
        return;
    }

    QString errorMessage;
    if (!m_controller->deletePatient(patientId, &errorMessage)) {
        QMessageBox::warning(this, QStringLiteral("Delete Patient"), errorMessage);
        return;
    }

    refreshPatientsTable(m_controller->allPatients());
    refreshDashboardSummary();
    appendActivityLog(QStringLiteral("Patients: Deleted patient %1 (%2)")
                          .arg(patient.patientId(), patient.name()));
}

void MainWindow::onSearchPatients()
{
    if (!m_controller) {
        return;
    }

    const QString query = m_patientSearchEdit ? m_patientSearchEdit->text() : QString{};
    refreshPatientsTable(m_controller->searchPatients(query));
}

void MainWindow::onClearPatientSearch()
{
    if (m_patientSearchEdit) {
        m_patientSearchEdit->clear();
    }
    if (!m_controller) {
        return;
    }
    refreshPatientsTable(m_controller->allPatients());
}

void MainWindow::onReloadPatients()
{
    if (!m_controller) {
        return;
    }

    m_controller->reloadData();

    if (m_patientSearchEdit) {
        m_patientSearchEdit->clear();
    }

    refreshPatientsTable(m_controller->allPatients());
    refreshDashboardSummary();
    appendActivityLog(QStringLiteral("Patients: Reloaded patient records from storage."));
}

void MainWindow::setActiveNavButton(int index)
{
    const QList<QPushButton *> navButtons = {
        ui->btnDashboard,
        ui->btnPatients,
        ui->btnAlerts,
        ui->btnLogs,
        ui->btnSettings
    };

    for (int i = 0; i < navButtons.size(); ++i) {
        navButtons.at(i)->setProperty("active", i == index);
        navButtons.at(i)->style()->unpolish(navButtons.at(i));
        navButtons.at(i)->style()->polish(navButtons.at(i));
        navButtons.at(i)->update();
    }
}
