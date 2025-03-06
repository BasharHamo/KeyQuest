/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QStackedWidget *stackedWidget;
    QWidget *mainPage;
    QPushButton *quizzesButton;
    QPushButton *lessonsButton;
    QPushButton *multiplayerButton;
    QPushButton *statisticsButton;
    QPushButton *settingsButton;
    QPushButton *exitButton;
    QWidget *quizzesPage;
    QPushButton *returnFromQuizzesButton;
    QWidget *settingsPage;
    QPushButton *returnFromSettingsButton;
    QWidget *lessonsPage;
    QPushButton *returnFromLessonsButton;
    QWidget *multiplayerPage;
    QPushButton *returnFromMultiplayerButton;
    QWidget *statisticsPage;
    QPushButton *returnFromStatisticsButton;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1920, 1080);
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(MainWindow->sizePolicy().hasHeightForWidth());
        MainWindow->setSizePolicy(sizePolicy);
        MainWindow->setMinimumSize(QSize(1280, 720));
        MainWindow->setMaximumSize(QSize(3840, 2160));
        MainWindow->setStyleSheet(QString::fromUtf8("QMainWindow{\n"
"border-image: url(:/resources/KeyQuest.png) 0 0 0 0 stretch;\n"
"}"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        sizePolicy.setHeightForWidth(centralwidget->sizePolicy().hasHeightForWidth());
        centralwidget->setSizePolicy(sizePolicy);
        centralwidget->setMinimumSize(QSize(1280, 720));
        centralwidget->setMaximumSize(QSize(3840, 2160));
        centralwidget->setStyleSheet(QString::fromUtf8(""));
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setGeometry(QRect(0, 0, 1920, 1080));
        sizePolicy.setHeightForWidth(stackedWidget->sizePolicy().hasHeightForWidth());
        stackedWidget->setSizePolicy(sizePolicy);
        stackedWidget->setMinimumSize(QSize(1280, 720));
        stackedWidget->setMaximumSize(QSize(3840, 2160));
        stackedWidget->setStyleSheet(QString::fromUtf8(""));
        mainPage = new QWidget();
        mainPage->setObjectName("mainPage");
        sizePolicy.setHeightForWidth(mainPage->sizePolicy().hasHeightForWidth());
        mainPage->setSizePolicy(sizePolicy);
        mainPage->setMinimumSize(QSize(1280, 720));
        mainPage->setMaximumSize(QSize(3840, 2160));
        quizzesButton = new QPushButton(mainPage);
        quizzesButton->setObjectName("quizzesButton");
        quizzesButton->setGeometry(QRect(920, 400, 120, 120));
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(quizzesButton->sizePolicy().hasHeightForWidth());
        quizzesButton->setSizePolicy(sizePolicy1);
        quizzesButton->setMinimumSize(QSize(120, 120));
        quizzesButton->setMaximumSize(QSize(120, 120));
        quizzesButton->setStyleSheet(QString::fromUtf8("/* Default Button Image */\n"
"QPushButton {\n"
"    border-image: url(:/resources/QuizzesButton.png) 240 240 240 240 stretch stretch;\n"
"    border: none; /* Remove border */\n"
"    padding: 0px;\n"
"}\n"
"\n"
"/* Hover Effect: Show Darker Image */\n"
"QPushButton:hover {\n"
"    border-image: url(:/resources/QuizzesDarkButton.png) 240 240 240 240 stretch stretch;\n"
"}\n"
"\n"
"/* Click Effect: Expand Image */\n"
"QPushButton:pressed {\n"
"    border-image: url(:/resources/QuizzesDarkButton.png) 240 240 240 240 stretch stretch;\n"
"    padding: -5px; /* Reduces padding to create a zoom-in effect */\n"
"    border-width: 2px; \n"
"}"));
        lessonsButton = new QPushButton(mainPage);
        lessonsButton->setObjectName("lessonsButton");
        lessonsButton->setGeometry(QRect(750, 400, 120, 120));
        sizePolicy1.setHeightForWidth(lessonsButton->sizePolicy().hasHeightForWidth());
        lessonsButton->setSizePolicy(sizePolicy1);
        lessonsButton->setMinimumSize(QSize(120, 120));
        lessonsButton->setMaximumSize(QSize(120, 120));
        lessonsButton->setStyleSheet(QString::fromUtf8("/* Default Button Image */\n"
"QPushButton {\n"
"    border-image: url(:/resources/LessonsButton.png) 240 240 240 240 stretch stretch;\n"
"    border: none; /* Remove border */\n"
"    padding: 0px;\n"
"}\n"
"\n"
"/* Hover Effect: Show Darker Image */\n"
"QPushButton:hover {\n"
"    border-image: url(:/resources/LessonsDarkButton.png) 240 240 240 240 stretch stretch;\n"
"}\n"
"\n"
"/* Click Effect: Expand Image */\n"
"QPushButton:pressed {\n"
"    border-image: url(:/resources/LessonsDarkButton.png) 240 240 240 240 stretch stretch;\n"
"    padding: -5px; /* Reduces padding to create a zoom-in effect */\n"
"    border-width: 2px;\n"
"}"));
        multiplayerButton = new QPushButton(mainPage);
        multiplayerButton->setObjectName("multiplayerButton");
        multiplayerButton->setGeometry(QRect(1100, 400, 120, 120));
        sizePolicy1.setHeightForWidth(multiplayerButton->sizePolicy().hasHeightForWidth());
        multiplayerButton->setSizePolicy(sizePolicy1);
        multiplayerButton->setMinimumSize(QSize(120, 120));
        multiplayerButton->setMaximumSize(QSize(120, 120));
        multiplayerButton->setStyleSheet(QString::fromUtf8("/* Default Button Image */\n"
"QPushButton {\n"
"    border-image: url(:/resources/MultiplayerButton.png) 240 240 240 240 stretch stretch;\n"
"    border: none; /* Remove border */\n"
"    padding: 0px;\n"
"}\n"
"\n"
"/* Hover Effect: Show Darker Image */\n"
"QPushButton:hover {\n"
"    border-image: url(:/resources/MultiplayerDarkButton.png) 240 240 240 240 stretch stretch;\n"
"}\n"
"\n"
"/* Click Effect: Expand Image */\n"
"QPushButton:pressed {\n"
"    border-image: url(:/resources/MultiplayerDarkButton.png) 240 240 240 240 stretch stretch;\n"
"    padding: -5px; /* Reduces padding to create a zoom-in effect */\n"
"    border-width: 2px; \n"
"}"));
        statisticsButton = new QPushButton(mainPage);
        statisticsButton->setObjectName("statisticsButton");
        statisticsButton->setGeometry(QRect(750, 560, 120, 120));
        sizePolicy1.setHeightForWidth(statisticsButton->sizePolicy().hasHeightForWidth());
        statisticsButton->setSizePolicy(sizePolicy1);
        statisticsButton->setMinimumSize(QSize(120, 120));
        statisticsButton->setMaximumSize(QSize(120, 120));
        statisticsButton->setStyleSheet(QString::fromUtf8("/* Default Button Image */\n"
"QPushButton {\n"
"    border-image: url(:/resources/StatisticsButton.png) 240 240 240 240 stretch stretch;\n"
"    border: none; /* Remove border */\n"
"    padding: 0px;\n"
"}\n"
"\n"
"/* Hover Effect: Show Darker Image */\n"
"QPushButton:hover {\n"
"    border-image: url(:/resources/StatisticsDarkButton.png) 240 240 240 240 stretch stretch;\n"
"}\n"
"\n"
"/* Click Effect: Expand Image */\n"
"QPushButton:pressed {\n"
"    border-image: url(:/resources/StatisticsDarkButton.png) 240 240 240 240 stretch stretch;\n"
"    padding: -5px; /* Reduces padding to create a zoom-in effect */\n"
"    border-width: 2px; \n"
"}"));
        settingsButton = new QPushButton(mainPage);
        settingsButton->setObjectName("settingsButton");
        settingsButton->setGeometry(QRect(920, 560, 120, 120));
        sizePolicy1.setHeightForWidth(settingsButton->sizePolicy().hasHeightForWidth());
        settingsButton->setSizePolicy(sizePolicy1);
        settingsButton->setMinimumSize(QSize(120, 120));
        settingsButton->setMaximumSize(QSize(120, 120));
        settingsButton->setStyleSheet(QString::fromUtf8("/* Default Button Image */\n"
"QPushButton {\n"
"    border-image: url(:/resources/SettingsButton.png) 240 240 240 240 stretch stretch;\n"
"    border: none; /* Remove border */\n"
"    padding: 0px;\n"
"}\n"
"\n"
"/* Hover Effect: Show Darker Image */\n"
"QPushButton:hover {\n"
"    border-image: url(:/resources/SettingsDarkButton.png) 240 240 240 240 stretch stretch;\n"
"}\n"
"\n"
"/* Click Effect: Expand Image */\n"
"QPushButton:pressed {\n"
"    border-image: url(:/resources/SettingsDarkButton.png) 240 240 240 240 stretch stretch;\n"
"    padding: -5px; /* Reduces padding to create a zoom-in effect */\n"
"    border-width: 2px; \n"
"}"));
        exitButton = new QPushButton(mainPage);
        exitButton->setObjectName("exitButton");
        exitButton->setGeometry(QRect(1100, 560, 120, 120));
        sizePolicy1.setHeightForWidth(exitButton->sizePolicy().hasHeightForWidth());
        exitButton->setSizePolicy(sizePolicy1);
        exitButton->setMinimumSize(QSize(120, 120));
        exitButton->setMaximumSize(QSize(120, 120));
        exitButton->setStyleSheet(QString::fromUtf8("/* Default Button Image */\n"
"QPushButton {\n"
"    border-image: url(:/resources/ExitButton.png) 240 240 240 240 stretch stretch;\n"
"    border: none; /* Remove border */\n"
"    padding: 0px;\n"
"}\n"
"\n"
"/* Hover Effect: Show Darker Image */\n"
"QPushButton:hover {\n"
"    border-image: url(:/resources/ExitDarkButton.png) 240 240 240 240 stretch stretch;\n"
"}\n"
"\n"
"/* Click Effect: Expand Image */\n"
"QPushButton:pressed {\n"
"    border-image: url(:/resources/ExitDarkButton.png) 240 240 240 240 stretch stretch;\n"
"    padding: -5px; /* Reduces padding to create a zoom-in effect */\n"
"    border-width: 2px; \n"
"}"));
        stackedWidget->addWidget(mainPage);
        quizzesPage = new QWidget();
        quizzesPage->setObjectName("quizzesPage");
        returnFromQuizzesButton = new QPushButton(quizzesPage);
        returnFromQuizzesButton->setObjectName("returnFromQuizzesButton");
        returnFromQuizzesButton->setGeometry(QRect(590, 810, 120, 120));
        sizePolicy1.setHeightForWidth(returnFromQuizzesButton->sizePolicy().hasHeightForWidth());
        returnFromQuizzesButton->setSizePolicy(sizePolicy1);
        returnFromQuizzesButton->setMinimumSize(QSize(120, 120));
        returnFromQuizzesButton->setMaximumSize(QSize(120, 120));
        returnFromQuizzesButton->setStyleSheet(QString::fromUtf8("/* Default Button Image */\n"
"QPushButton {\n"
"    border-image: url(:/resources/ReturnButton.png) 240 240 240 240 stretch stretch;\n"
"    border: none; /* Remove border */\n"
"    padding: 0px;\n"
"}\n"
"\n"
"/* Hover Effect: Show Darker Image */\n"
"QPushButton:hover {\n"
"    border-image: url(:/resources/ReturnDarkButton.png) 240 240 240 240 stretch stretch;\n"
"}\n"
"\n"
"/* Click Effect: Expand Image */\n"
"QPushButton:pressed {\n"
"    border-image: url(:/resources/ReturnDarkButton.png) 240 240 240 240 stretch stretch;\n"
"    padding: -5px; /* Reduces padding to create a zoom-in effect */\n"
"    border-width: 2px; \n"
"}"));
        stackedWidget->addWidget(quizzesPage);
        settingsPage = new QWidget();
        settingsPage->setObjectName("settingsPage");
        sizePolicy.setHeightForWidth(settingsPage->sizePolicy().hasHeightForWidth());
        settingsPage->setSizePolicy(sizePolicy);
        settingsPage->setMinimumSize(QSize(1280, 720));
        settingsPage->setMaximumSize(QSize(3840, 2160));
        returnFromSettingsButton = new QPushButton(settingsPage);
        returnFromSettingsButton->setObjectName("returnFromSettingsButton");
        returnFromSettingsButton->setGeometry(QRect(530, 710, 120, 120));
        sizePolicy1.setHeightForWidth(returnFromSettingsButton->sizePolicy().hasHeightForWidth());
        returnFromSettingsButton->setSizePolicy(sizePolicy1);
        returnFromSettingsButton->setMinimumSize(QSize(120, 120));
        returnFromSettingsButton->setMaximumSize(QSize(120, 120));
        returnFromSettingsButton->setStyleSheet(QString::fromUtf8("/* Default Button Image */\n"
"QPushButton {\n"
"    border-image: url(:/resources/ReturnButton.png) 240 240 240 240 stretch stretch;\n"
"    border: none; /* Remove border */\n"
"    padding: 0px;\n"
"}\n"
"\n"
"/* Hover Effect: Show Darker Image */\n"
"QPushButton:hover {\n"
"    border-image: url(:/resources/ReturnDarkButton.png) 240 240 240 240 stretch stretch;\n"
"}\n"
"\n"
"/* Click Effect: Expand Image */\n"
"QPushButton:pressed {\n"
"    border-image: url(:/resources/ReturnDarkButton.png) 240 240 240 240 stretch stretch;\n"
"    padding: -5px; /* Reduces padding to create a zoom-in effect */\n"
"    border-width: 2px; \n"
"}"));
        stackedWidget->addWidget(settingsPage);
        lessonsPage = new QWidget();
        lessonsPage->setObjectName("lessonsPage");
        sizePolicy.setHeightForWidth(lessonsPage->sizePolicy().hasHeightForWidth());
        lessonsPage->setSizePolicy(sizePolicy);
        returnFromLessonsButton = new QPushButton(lessonsPage);
        returnFromLessonsButton->setObjectName("returnFromLessonsButton");
        returnFromLessonsButton->setGeometry(QRect(550, 760, 120, 120));
        sizePolicy1.setHeightForWidth(returnFromLessonsButton->sizePolicy().hasHeightForWidth());
        returnFromLessonsButton->setSizePolicy(sizePolicy1);
        returnFromLessonsButton->setMinimumSize(QSize(120, 120));
        returnFromLessonsButton->setMaximumSize(QSize(120, 120));
        returnFromLessonsButton->setStyleSheet(QString::fromUtf8("/* Default Button Image */\n"
"QPushButton {\n"
"    border-image: url(:/resources/ReturnButton.png) 240 240 240 240 stretch stretch;\n"
"    border: none; /* Remove border */\n"
"    padding: 0px;\n"
"}\n"
"\n"
"/* Hover Effect: Show Darker Image */\n"
"QPushButton:hover {\n"
"    border-image: url(:/resources/ReturnDarkButton.png) 240 240 240 240 stretch stretch;\n"
"}\n"
"\n"
"/* Click Effect: Expand Image */\n"
"QPushButton:pressed {\n"
"    border-image: url(:/resources/ReturnDarkButton.png) 240 240 240 240 stretch stretch;\n"
"    padding: -5px; /* Reduces padding to create a zoom-in effect */\n"
"    border-width: 2px; \n"
"}"));
        stackedWidget->addWidget(lessonsPage);
        multiplayerPage = new QWidget();
        multiplayerPage->setObjectName("multiplayerPage");
        sizePolicy.setHeightForWidth(multiplayerPage->sizePolicy().hasHeightForWidth());
        multiplayerPage->setSizePolicy(sizePolicy);
        returnFromMultiplayerButton = new QPushButton(multiplayerPage);
        returnFromMultiplayerButton->setObjectName("returnFromMultiplayerButton");
        returnFromMultiplayerButton->setGeometry(QRect(570, 780, 120, 120));
        sizePolicy1.setHeightForWidth(returnFromMultiplayerButton->sizePolicy().hasHeightForWidth());
        returnFromMultiplayerButton->setSizePolicy(sizePolicy1);
        returnFromMultiplayerButton->setMinimumSize(QSize(120, 120));
        returnFromMultiplayerButton->setMaximumSize(QSize(120, 120));
        returnFromMultiplayerButton->setStyleSheet(QString::fromUtf8("/* Default Button Image */\n"
"QPushButton {\n"
"    border-image: url(:/resources/ReturnButton.png) 240 240 240 240 stretch stretch;\n"
"    border: none; /* Remove border */\n"
"    padding: 0px;\n"
"}\n"
"\n"
"/* Hover Effect: Show Darker Image */\n"
"QPushButton:hover {\n"
"    border-image: url(:/resources/ReturnDarkButton.png) 240 240 240 240 stretch stretch;\n"
"}\n"
"\n"
"/* Click Effect: Expand Image */\n"
"QPushButton:pressed {\n"
"    border-image: url(:/resources/ReturnDarkButton.png) 240 240 240 240 stretch stretch;\n"
"    padding: -5px; /* Reduces padding to create a zoom-in effect */\n"
"    border-width: 2px; \n"
"}"));
        stackedWidget->addWidget(multiplayerPage);
        statisticsPage = new QWidget();
        statisticsPage->setObjectName("statisticsPage");
        returnFromStatisticsButton = new QPushButton(statisticsPage);
        returnFromStatisticsButton->setObjectName("returnFromStatisticsButton");
        returnFromStatisticsButton->setGeometry(QRect(580, 820, 120, 120));
        sizePolicy1.setHeightForWidth(returnFromStatisticsButton->sizePolicy().hasHeightForWidth());
        returnFromStatisticsButton->setSizePolicy(sizePolicy1);
        returnFromStatisticsButton->setMinimumSize(QSize(120, 120));
        returnFromStatisticsButton->setMaximumSize(QSize(120, 120));
        returnFromStatisticsButton->setStyleSheet(QString::fromUtf8("/* Default Button Image */\n"
"QPushButton {\n"
"    border-image: url(:/resources/ReturnButton.png) 240 240 240 240 stretch stretch;\n"
"    border: none; /* Remove border */\n"
"    padding: 0px;\n"
"}\n"
"\n"
"/* Hover Effect: Show Darker Image */\n"
"QPushButton:hover {\n"
"    border-image: url(:/resources/ReturnDarkButton.png) 240 240 240 240 stretch stretch;\n"
"}\n"
"\n"
"/* Click Effect: Expand Image */\n"
"QPushButton:pressed {\n"
"    border-image: url(:/resources/ReturnDarkButton.png) 240 240 240 240 stretch stretch;\n"
"    padding: -5px; /* Reduces padding to create a zoom-in effect */\n"
"    border-width: 2px; \n"
"}"));
        stackedWidget->addWidget(statisticsPage);
        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "KeyQuest", nullptr));
        quizzesButton->setText(QString());
        lessonsButton->setText(QString());
        multiplayerButton->setText(QString());
        statisticsButton->setText(QString());
        settingsButton->setText(QString());
        exitButton->setText(QString());
        returnFromQuizzesButton->setText(QString());
        returnFromSettingsButton->setText(QString());
        returnFromLessonsButton->setText(QString());
        returnFromMultiplayerButton->setText(QString());
        returnFromStatisticsButton->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
