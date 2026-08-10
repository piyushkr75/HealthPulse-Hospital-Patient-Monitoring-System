#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "AppController.h"
#include "ThemeManager.h"
#include "VitalCardWidget.h"
#include "VitalChartWidget.h"

#include <QMainWindow>
#include <vector>

class QCheckBox;
class QComboBox;
class QCloseEvent;
class QLineEdit;
class QLabel;
class QSpinBox;
class QStackedWidget;
class QTimer;
class QTableWidget;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(AppController *controller, QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void updateDateTime();
    void onHeartRateUpdated(int value, bool abnormal, AlertSeverity severity);
    void onSpO2Updated(int value, bool abnormal, AlertSeverity severity);
    void onTemperatureUpdated(double value, bool abnormal, AlertSeverity severity);
    void onBloodPressureUpdated(int systolic, int diastolic, bool abnormal, AlertSeverity severity);
    void onRespirationUpdated(int value, bool abnormal, AlertSeverity severity);
    void onAlertRaised(const AlertRecord &alert);
    void onNavButtonClicked();
    void onAddPatient();
    void onEditPatient();
    void onDeletePatient();
    void onSearchPatients();
    void onClearPatientSearch();
    void onReloadPatients();
    void onSearchLogs();
    void onClearLogFilters();
    void onReloadLogs();
    void onApplySettings();

private:
    void setupNavigation();
    void setupPages();
    void setupDashboard();
    void setupPatientManagement();
    void setupLogsPage();
    void setupSettingsPage();
    void setupVitalsCards();
    void setupVitalsCharts();
    void setupSensorSimulation();
    void setupAlertManager();
    void setupAlertsTable();
    void setupActivityLog();
    void setActiveNavButton(int index);
    void showPage(int index);
    void animatePageTransition(int targetIndex);
    void refreshPatientsTable(const std::vector<Patient> &patients);
    void refreshLogsTable(const std::vector<LogEntry> &entries);
    void refreshAlertsTable();
    void refreshDashboardSummary();
    void addLogRowToTable(const LogEntry &entry, int row);
    void addAlertRowToTable(const AlertRecord &alert, int row);
    bool showPatientFormDialog(Patient *patient, bool isEditMode);
    void appendActivityLog(const QString &message);
    void logVitalChange(const QString &vital,
                        const QString &oldValue,
                        const QString &newValue,
                        AlertSeverity severity);
    void logAlertEvent(const AlertRecord &alert);
    QString selectedPatientId() const;
    QString monitoredPatientName() const;
    void updateMonitoredPatientStatus();
    void showAlertPopup(const AlertRecord &alert);
    std::vector<LogEntry> currentLogQueryResults() const;
    void loadPersistedData();
    void savePersistedData();
    void applySettings();

    Ui::MainWindow *ui;
    QTimer *m_clockTimer = nullptr;
    QTableWidget *m_alertsTable = nullptr;
    QStackedWidget *m_mainStack = nullptr;
    QTableWidget *m_patientsTable = nullptr;
    QTableWidget *m_logsTable = nullptr;
    QLineEdit *m_patientSearchEdit = nullptr;
    QLineEdit *m_logSearchEdit = nullptr;
    QComboBox *m_logVitalFilter = nullptr;
    QComboBox *m_logAlertFilter = nullptr;
    QLineEdit *m_logPatientFilter = nullptr;
    QLineEdit *m_hospitalNameEdit = nullptr;
    QComboBox *m_themeCombo = nullptr;
    QCheckBox *m_alertPopupsCheck = nullptr;
    QSpinBox *m_alertCooldownSpin = nullptr;
    QCheckBox *m_autoSaveCheck = nullptr;
    QLabel *m_summaryPatientsValue = nullptr;
    QLabel *m_summaryCriticalValue = nullptr;
    QLabel *m_summaryNormalValue = nullptr;
    VitalCardWidget *m_heartRateCard = nullptr;
    VitalCardWidget *m_spO2Card = nullptr;
    VitalCardWidget *m_temperatureCard = nullptr;
    VitalCardWidget *m_bloodPressureCard = nullptr;
    VitalCardWidget *m_respirationCard = nullptr;
    VitalChartWidget *m_heartRateChart = nullptr;
    VitalChartWidget *m_spO2Chart = nullptr;
    VitalChartWidget *m_temperatureChart = nullptr;
    VitalChartWidget *m_respirationChart = nullptr;
    QString m_lastHeartRateValue;
    QString m_lastSpO2Value;
    QString m_lastTemperatureValue;
    QString m_lastBloodPressureValue;
    QString m_lastRespirationValue;
    AlertSeverity m_worstVitalSeverity = AlertSeverity::Normal;
    AppController *m_controller = nullptr;
};

#endif // MAINWINDOW_H
