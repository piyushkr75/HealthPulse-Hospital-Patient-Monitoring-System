/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *mainHorizontalLayout;
    QFrame *sidebar;
    QVBoxLayout *sidebarLayout;
    QLabel *sidebarLogo;
    QLabel *sidebarSubtitle;
    QSpacerItem *sidebarTopSpacer;
    QPushButton *btnDashboard;
    QPushButton *btnPatients;
    QPushButton *btnAlerts;
    QPushButton *btnLogs;
    QPushButton *btnSettings;
    QSpacerItem *sidebarBottomSpacer;
    QLabel *sidebarVersion;
    QWidget *contentPanel;
    QVBoxLayout *contentPanelLayout;
    QFrame *topBar;
    QHBoxLayout *topBarLayout;
    QFrame *hospitalLogoFrame;
    QHBoxLayout *hospitalLogoLayout;
    QLabel *hospitalLogoIcon;
    QLabel *hospitalLogoText;
    QSpacerItem *topBarSpacer;
    QFrame *dateTimeFrame;
    QVBoxLayout *dateTimeLayout;
    QLabel *lblCurrentTime;
    QLabel *lblCurrentDate;
    QFrame *connectionStatusFrame;
    QHBoxLayout *connectionStatusLayout;
    QLabel *connectionStatusDot;
    QLabel *connectionStatusText;
    QScrollArea *centerScrollArea;
    QWidget *centerContent;
    QVBoxLayout *centerContentLayout;
    QFrame *patientInfoCard;
    QVBoxLayout *patientInfoLayout;
    QLabel *patientInfoTitle;
    QGridLayout *patientDetailsGrid;
    QLabel *lblPatientNameCaption;
    QLabel *lblPatientName;
    QLabel *lblPatientIdCaption;
    QLabel *lblPatientId;
    QLabel *lblRoomCaption;
    QLabel *lblRoom;
    QLabel *lblAgeCaption;
    QLabel *lblAge;
    QLabel *lblAttendingCaption;
    QLabel *lblAttending;
    QLabel *lblStatusCaption;
    QLabel *lblStatus;
    QWidget *vitalsSection;
    QVBoxLayout *vitalsSectionLayout;
    QLabel *vitalsSectionTitle;
    QWidget *vitalsContainer;
    QGridLayout *vitalsGrid;
    QFrame *bottomPanel;
    QHBoxLayout *bottomPanelLayout;
    QFrame *alertsPanel;
    QVBoxLayout *alertsPanelLayout;
    QLabel *alertsPanelTitle;
    QTableWidget *alertsTable;
    QFrame *activityLogPanel;
    QVBoxLayout *activityLogPanelLayout;
    QLabel *activityLogTitle;
    QTextEdit *activityLog;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1440, 900);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        mainHorizontalLayout = new QHBoxLayout(centralwidget);
        mainHorizontalLayout->setSpacing(0);
        mainHorizontalLayout->setObjectName("mainHorizontalLayout");
        mainHorizontalLayout->setContentsMargins(0, 0, 0, 0);
        sidebar = new QFrame(centralwidget);
        sidebar->setObjectName("sidebar");
        sidebar->setMinimumSize(QSize(240, 0));
        sidebar->setMaximumSize(QSize(240, 16777215));
        sidebarLayout = new QVBoxLayout(sidebar);
        sidebarLayout->setSpacing(8);
        sidebarLayout->setObjectName("sidebarLayout");
        sidebarLayout->setContentsMargins(16, 24, 16, 24);
        sidebarLogo = new QLabel(sidebar);
        sidebarLogo->setObjectName("sidebarLogo");
        sidebarLogo->setAlignment(Qt::AlignCenter);

        sidebarLayout->addWidget(sidebarLogo);

        sidebarSubtitle = new QLabel(sidebar);
        sidebarSubtitle->setObjectName("sidebarSubtitle");
        sidebarSubtitle->setAlignment(Qt::AlignCenter);

        sidebarLayout->addWidget(sidebarSubtitle);

        sidebarTopSpacer = new QSpacerItem(20, 24, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        sidebarLayout->addItem(sidebarTopSpacer);

        btnDashboard = new QPushButton(sidebar);
        btnDashboard->setObjectName("btnDashboard");
        btnDashboard->setCheckable(true);

        sidebarLayout->addWidget(btnDashboard);

        btnPatients = new QPushButton(sidebar);
        btnPatients->setObjectName("btnPatients");
        btnPatients->setCheckable(true);

        sidebarLayout->addWidget(btnPatients);

        btnAlerts = new QPushButton(sidebar);
        btnAlerts->setObjectName("btnAlerts");
        btnAlerts->setCheckable(true);

        sidebarLayout->addWidget(btnAlerts);

        btnLogs = new QPushButton(sidebar);
        btnLogs->setObjectName("btnLogs");
        btnLogs->setCheckable(true);

        sidebarLayout->addWidget(btnLogs);

        btnSettings = new QPushButton(sidebar);
        btnSettings->setObjectName("btnSettings");
        btnSettings->setCheckable(true);

        sidebarLayout->addWidget(btnSettings);

        sidebarBottomSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        sidebarLayout->addItem(sidebarBottomSpacer);

        sidebarVersion = new QLabel(sidebar);
        sidebarVersion->setObjectName("sidebarVersion");
        sidebarVersion->setAlignment(Qt::AlignCenter);

        sidebarLayout->addWidget(sidebarVersion);


        mainHorizontalLayout->addWidget(sidebar);

        contentPanel = new QWidget(centralwidget);
        contentPanel->setObjectName("contentPanel");
        contentPanelLayout = new QVBoxLayout(contentPanel);
        contentPanelLayout->setSpacing(0);
        contentPanelLayout->setObjectName("contentPanelLayout");
        contentPanelLayout->setContentsMargins(0, 0, 0, 0);
        topBar = new QFrame(contentPanel);
        topBar->setObjectName("topBar");
        topBar->setMinimumSize(QSize(0, 72));
        topBar->setMaximumSize(QSize(16777215, 72));
        topBarLayout = new QHBoxLayout(topBar);
        topBarLayout->setSpacing(16);
        topBarLayout->setObjectName("topBarLayout");
        topBarLayout->setContentsMargins(24, 12, 24, 12);
        hospitalLogoFrame = new QFrame(topBar);
        hospitalLogoFrame->setObjectName("hospitalLogoFrame");
        hospitalLogoLayout = new QHBoxLayout(hospitalLogoFrame);
        hospitalLogoLayout->setSpacing(12);
        hospitalLogoLayout->setObjectName("hospitalLogoLayout");
        hospitalLogoLayout->setContentsMargins(12, 8, 16, 8);
        hospitalLogoIcon = new QLabel(hospitalLogoFrame);
        hospitalLogoIcon->setObjectName("hospitalLogoIcon");
        hospitalLogoIcon->setMinimumSize(QSize(36, 36));
        hospitalLogoIcon->setMaximumSize(QSize(36, 36));
        hospitalLogoIcon->setAlignment(Qt::AlignCenter);

        hospitalLogoLayout->addWidget(hospitalLogoIcon);

        hospitalLogoText = new QLabel(hospitalLogoFrame);
        hospitalLogoText->setObjectName("hospitalLogoText");

        hospitalLogoLayout->addWidget(hospitalLogoText);


        topBarLayout->addWidget(hospitalLogoFrame);

        topBarSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        topBarLayout->addItem(topBarSpacer);

        dateTimeFrame = new QFrame(topBar);
        dateTimeFrame->setObjectName("dateTimeFrame");
        dateTimeLayout = new QVBoxLayout(dateTimeFrame);
        dateTimeLayout->setSpacing(2);
        dateTimeLayout->setObjectName("dateTimeLayout");
        dateTimeLayout->setContentsMargins(16, 6, 16, 6);
        lblCurrentTime = new QLabel(dateTimeFrame);
        lblCurrentTime->setObjectName("lblCurrentTime");
        lblCurrentTime->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

        dateTimeLayout->addWidget(lblCurrentTime);

        lblCurrentDate = new QLabel(dateTimeFrame);
        lblCurrentDate->setObjectName("lblCurrentDate");
        lblCurrentDate->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

        dateTimeLayout->addWidget(lblCurrentDate);


        topBarLayout->addWidget(dateTimeFrame);

        connectionStatusFrame = new QFrame(topBar);
        connectionStatusFrame->setObjectName("connectionStatusFrame");
        connectionStatusLayout = new QHBoxLayout(connectionStatusFrame);
        connectionStatusLayout->setSpacing(8);
        connectionStatusLayout->setObjectName("connectionStatusLayout");
        connectionStatusLayout->setContentsMargins(14, 8, 14, 8);
        connectionStatusDot = new QLabel(connectionStatusFrame);
        connectionStatusDot->setObjectName("connectionStatusDot");
        connectionStatusDot->setMinimumSize(QSize(10, 10));
        connectionStatusDot->setMaximumSize(QSize(10, 10));

        connectionStatusLayout->addWidget(connectionStatusDot);

        connectionStatusText = new QLabel(connectionStatusFrame);
        connectionStatusText->setObjectName("connectionStatusText");

        connectionStatusLayout->addWidget(connectionStatusText);


        topBarLayout->addWidget(connectionStatusFrame);


        contentPanelLayout->addWidget(topBar);

        centerScrollArea = new QScrollArea(contentPanel);
        centerScrollArea->setObjectName("centerScrollArea");
        centerScrollArea->setWidgetResizable(true);
        centerScrollArea->setFrameShape(QFrame::NoFrame);
        centerContent = new QWidget();
        centerContent->setObjectName("centerContent");
        centerContentLayout = new QVBoxLayout(centerContent);
        centerContentLayout->setSpacing(20);
        centerContentLayout->setObjectName("centerContentLayout");
        centerContentLayout->setContentsMargins(24, 24, 24, 12);
        patientInfoCard = new QFrame(centerContent);
        patientInfoCard->setObjectName("patientInfoCard");
        patientInfoLayout = new QVBoxLayout(patientInfoCard);
        patientInfoLayout->setSpacing(12);
        patientInfoLayout->setObjectName("patientInfoLayout");
        patientInfoLayout->setContentsMargins(24, 20, 24, 20);
        patientInfoTitle = new QLabel(patientInfoCard);
        patientInfoTitle->setObjectName("patientInfoTitle");

        patientInfoLayout->addWidget(patientInfoTitle);

        patientDetailsGrid = new QGridLayout();
        patientDetailsGrid->setObjectName("patientDetailsGrid");
        patientDetailsGrid->setHorizontalSpacing(32);
        patientDetailsGrid->setVerticalSpacing(12);
        lblPatientNameCaption = new QLabel(patientInfoCard);
        lblPatientNameCaption->setObjectName("lblPatientNameCaption");

        patientDetailsGrid->addWidget(lblPatientNameCaption, 0, 0, 1, 1);

        lblPatientName = new QLabel(patientInfoCard);
        lblPatientName->setObjectName("lblPatientName");

        patientDetailsGrid->addWidget(lblPatientName, 0, 1, 1, 1);

        lblPatientIdCaption = new QLabel(patientInfoCard);
        lblPatientIdCaption->setObjectName("lblPatientIdCaption");

        patientDetailsGrid->addWidget(lblPatientIdCaption, 0, 2, 1, 1);

        lblPatientId = new QLabel(patientInfoCard);
        lblPatientId->setObjectName("lblPatientId");

        patientDetailsGrid->addWidget(lblPatientId, 0, 3, 1, 1);

        lblRoomCaption = new QLabel(patientInfoCard);
        lblRoomCaption->setObjectName("lblRoomCaption");

        patientDetailsGrid->addWidget(lblRoomCaption, 1, 0, 1, 1);

        lblRoom = new QLabel(patientInfoCard);
        lblRoom->setObjectName("lblRoom");

        patientDetailsGrid->addWidget(lblRoom, 1, 1, 1, 1);

        lblAgeCaption = new QLabel(patientInfoCard);
        lblAgeCaption->setObjectName("lblAgeCaption");

        patientDetailsGrid->addWidget(lblAgeCaption, 1, 2, 1, 1);

        lblAge = new QLabel(patientInfoCard);
        lblAge->setObjectName("lblAge");

        patientDetailsGrid->addWidget(lblAge, 1, 3, 1, 1);

        lblAttendingCaption = new QLabel(patientInfoCard);
        lblAttendingCaption->setObjectName("lblAttendingCaption");

        patientDetailsGrid->addWidget(lblAttendingCaption, 2, 0, 1, 1);

        lblAttending = new QLabel(patientInfoCard);
        lblAttending->setObjectName("lblAttending");

        patientDetailsGrid->addWidget(lblAttending, 2, 1, 1, 1);

        lblStatusCaption = new QLabel(patientInfoCard);
        lblStatusCaption->setObjectName("lblStatusCaption");

        patientDetailsGrid->addWidget(lblStatusCaption, 2, 2, 1, 1);

        lblStatus = new QLabel(patientInfoCard);
        lblStatus->setObjectName("lblStatus");

        patientDetailsGrid->addWidget(lblStatus, 2, 3, 1, 1);


        patientInfoLayout->addLayout(patientDetailsGrid);


        centerContentLayout->addWidget(patientInfoCard);

        vitalsSection = new QWidget(centerContent);
        vitalsSection->setObjectName("vitalsSection");
        vitalsSectionLayout = new QVBoxLayout(vitalsSection);
        vitalsSectionLayout->setSpacing(12);
        vitalsSectionLayout->setObjectName("vitalsSectionLayout");
        vitalsSectionLayout->setContentsMargins(0, 0, 0, 0);
        vitalsSectionTitle = new QLabel(vitalsSection);
        vitalsSectionTitle->setObjectName("vitalsSectionTitle");

        vitalsSectionLayout->addWidget(vitalsSectionTitle);

        vitalsContainer = new QWidget(vitalsSection);
        vitalsContainer->setObjectName("vitalsContainer");
        vitalsGrid = new QGridLayout(vitalsContainer);
        vitalsGrid->setSpacing(16);
        vitalsGrid->setObjectName("vitalsGrid");
        vitalsGrid->setContentsMargins(0, 0, 0, 0);

        vitalsSectionLayout->addWidget(vitalsContainer);


        centerContentLayout->addWidget(vitalsSection);

        centerScrollArea->setWidget(centerContent);

        contentPanelLayout->addWidget(centerScrollArea);

        bottomPanel = new QFrame(contentPanel);
        bottomPanel->setObjectName("bottomPanel");
        bottomPanel->setMinimumSize(QSize(0, 260));
        bottomPanelLayout = new QHBoxLayout(bottomPanel);
        bottomPanelLayout->setSpacing(20);
        bottomPanelLayout->setObjectName("bottomPanelLayout");
        bottomPanelLayout->setContentsMargins(24, 16, 24, 24);
        alertsPanel = new QFrame(bottomPanel);
        alertsPanel->setObjectName("alertsPanel");
        alertsPanelLayout = new QVBoxLayout(alertsPanel);
        alertsPanelLayout->setSpacing(10);
        alertsPanelLayout->setObjectName("alertsPanelLayout");
        alertsPanelLayout->setContentsMargins(16, 16, 16, 16);
        alertsPanelTitle = new QLabel(alertsPanel);
        alertsPanelTitle->setObjectName("alertsPanelTitle");

        alertsPanelLayout->addWidget(alertsPanelTitle);

        alertsTable = new QTableWidget(alertsPanel);
        alertsTable->setObjectName("alertsTable");

        alertsPanelLayout->addWidget(alertsTable);


        bottomPanelLayout->addWidget(alertsPanel);

        activityLogPanel = new QFrame(bottomPanel);
        activityLogPanel->setObjectName("activityLogPanel");
        activityLogPanelLayout = new QVBoxLayout(activityLogPanel);
        activityLogPanelLayout->setSpacing(10);
        activityLogPanelLayout->setObjectName("activityLogPanelLayout");
        activityLogPanelLayout->setContentsMargins(16, 16, 16, 16);
        activityLogTitle = new QLabel(activityLogPanel);
        activityLogTitle->setObjectName("activityLogTitle");

        activityLogPanelLayout->addWidget(activityLogTitle);

        activityLog = new QTextEdit(activityLogPanel);
        activityLog->setObjectName("activityLog");

        activityLogPanelLayout->addWidget(activityLog);


        bottomPanelLayout->addWidget(activityLogPanel);


        contentPanelLayout->addWidget(bottomPanel);


        mainHorizontalLayout->addWidget(contentPanel);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MediWatch - Real-Time Hospital Patient Monitoring System", nullptr));
        sidebarLogo->setText(QCoreApplication::translate("MainWindow", "MediWatch", nullptr));
        sidebarSubtitle->setText(QCoreApplication::translate("MainWindow", "Patient Monitoring", nullptr));
        btnDashboard->setText(QCoreApplication::translate("MainWindow", "  Dashboard", nullptr));
        btnPatients->setText(QCoreApplication::translate("MainWindow", "  Patients", nullptr));
        btnAlerts->setText(QCoreApplication::translate("MainWindow", "  Alerts", nullptr));
        btnLogs->setText(QCoreApplication::translate("MainWindow", "  Logs", nullptr));
        btnSettings->setText(QCoreApplication::translate("MainWindow", "  Settings", nullptr));
        sidebarVersion->setText(QCoreApplication::translate("MainWindow", "v1.0.0 \342\200\242 UI Preview", nullptr));
        hospitalLogoIcon->setText(QCoreApplication::translate("MainWindow", "+", nullptr));
        hospitalLogoText->setText(QCoreApplication::translate("MainWindow", "City General Hospital", nullptr));
        lblCurrentTime->setText(QCoreApplication::translate("MainWindow", "00:00:00 AM", nullptr));
        lblCurrentDate->setText(QCoreApplication::translate("MainWindow", "Friday, August 7, 2026", nullptr));
        connectionStatusDot->setText(QString());
        connectionStatusText->setText(QCoreApplication::translate("MainWindow", "Connected", nullptr));
        patientInfoTitle->setText(QCoreApplication::translate("MainWindow", "Patient Information", nullptr));
        lblPatientNameCaption->setText(QCoreApplication::translate("MainWindow", "Patient Name", nullptr));
        lblPatientName->setText(QCoreApplication::translate("MainWindow", "John Doe", nullptr));
        lblPatientIdCaption->setText(QCoreApplication::translate("MainWindow", "Patient ID", nullptr));
        lblPatientId->setText(QCoreApplication::translate("MainWindow", "P-1024", nullptr));
        lblRoomCaption->setText(QCoreApplication::translate("MainWindow", "Room / Bed", nullptr));
        lblRoom->setText(QCoreApplication::translate("MainWindow", "ICU-4 / Bed 302", nullptr));
        lblAgeCaption->setText(QCoreApplication::translate("MainWindow", "Age", nullptr));
        lblAge->setText(QCoreApplication::translate("MainWindow", "45 years", nullptr));
        lblAttendingCaption->setText(QCoreApplication::translate("MainWindow", "Attending Physician", nullptr));
        lblAttending->setText(QCoreApplication::translate("MainWindow", "Dr. Sarah Mitchell", nullptr));
        lblStatusCaption->setText(QCoreApplication::translate("MainWindow", "Status", nullptr));
        lblStatus->setText(QCoreApplication::translate("MainWindow", "Stable - Under Observation", nullptr));
        vitalsSectionTitle->setText(QCoreApplication::translate("MainWindow", "Live Vitals", nullptr));
        alertsPanelTitle->setText(QCoreApplication::translate("MainWindow", "Alerts", nullptr));
        activityLogTitle->setText(QCoreApplication::translate("MainWindow", "Activity Log", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
