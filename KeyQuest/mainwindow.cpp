#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QScreen>
#include "mathutils.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    // Make the window full screen and prevent resizing
    showFullScreen();
    setFixedSize(QGuiApplication::primaryScreen()->size());


    // Scale all buttons once at startup
    scaleAllButtons();

    // Connect the button to the screen switch function
    connect(ui->settingsButton, &QPushButton::clicked, this, &MainWindow::navigateToSettings);
    connect(ui->exitButton, &QPushButton::clicked, this, &MainWindow::exitApplication);
    connect(ui->lessonsButton, &QPushButton::clicked, this, &MainWindow::navigateToLessons);
    connect(ui->quizzesButton, &QPushButton::clicked, this, &MainWindow::navigateToQuizzes);
    connect(ui->multiplayerButton, &QPushButton::clicked, this, &MainWindow::navigateToMultiplayer);
    connect(ui->statisticsButton, &QPushButton::clicked, this, &MainWindow::navigateToStatistics);
    connect(ui->freeStyleButton, &QPushButton::clicked, this, &MainWindow::navigateToFreeStyle);


    // Connect return button to navigate back to mainPage
    connect(ui->returnFromSettingsButton, &QPushButton::clicked, this, &MainWindow::navigateToMainPage);
    connect(ui->returnFromLessonsButton, &QPushButton::clicked, this, &MainWindow::navigateToMainPage);
    connect(ui->returnFromMultiplayerButton, &QPushButton::clicked, this, &MainWindow::navigateToMainPage);
    connect(ui->returnFromQuizzesButton, &QPushButton::clicked, this, &MainWindow::navigateToMainPage);
    connect(ui->returnFromStatisticsButton, &QPushButton::clicked, this, &MainWindow::navigateToMainPage);
    connect(ui->returnFromFreeStyleButton, &QPushButton::clicked, this, &MainWindow::navigateToLessons);

}

MainWindow::~MainWindow()
{
    delete ui;
}


// Function to scale all buttons and adjust them relatively to the screen
void MainWindow::scaleAllButtons()
{
    int screenWidth = QGuiApplication::primaryScreen()->size().width();
    int screenHeight = QGuiApplication::primaryScreen()->size().height();

    // scaling parameters of the UI when it was designed
    int designWidth = 1920;
    int designHeight = 1080;

    QList<QLabel*> labels = {
                              ui->selectGameModeLabel, ui->selectLesson, ui->pianoOctave
    };

    // Scale buttons only once
    QList<QPushButton*> buttons = {
        ui->lessonsButton, ui->quizzesButton, ui->statisticsButton,
        ui->settingsButton, ui->exitButton, ui->multiplayerButton, ui->returnFromLessonsButton, ui->returnFromSettingsButton, ui->returnFromMultiplayerButton, ui->returnFromQuizzesButton,
        ui->returnFromStatisticsButton, ui->onlineMatchButton, ui->localMatchButton, ui->freeStyleButton, ui->lessonOneButton, ui->lessonTwoButton, ui->lessonThreeButton, ui->lessonFourButton,
        ui->lessonFiveButton, ui->lessonSixButton, ui->cKey, ui->dKey, ui->eKey, ui->fKey, ui->gKey, ui->aKey, ui->bKey, ui->cKey, ui->returnFromFreeStyleButton
    };

    for (QPushButton* btn : buttons) {
        MathUtils::scaleWidget(btn, btn->geometry().x(), btn->geometry().y(), btn->geometry().width(), btn->geometry().height(),
                               screenWidth, screenHeight, designWidth, designHeight);
    }

    for (QLabel* lbl : labels){
        MathUtils::scaleWidget(lbl, lbl->geometry().x(), lbl->geometry().y(), lbl->geometry().width(), lbl->geometry().height(),
                               screenWidth, screenHeight, designWidth, designHeight);
    }
}

void MainWindow::navigateToSettings()
{
    ui->stackedWidget->setCurrentWidget(ui->settingsPage);
}

void MainWindow::navigateToFreeStyle()
{
    ui->stackedWidget->setCurrentWidget(ui->freeStylePiano);
}

void MainWindow::navigateToMainPage()
{
    ui->stackedWidget->setCurrentWidget(ui->mainPage);
}

void MainWindow::exitApplication()
{
    QApplication::quit();
}

void MainWindow::navigateToLessons()
{
    ui->stackedWidget->setCurrentWidget(ui->lessonsPage);
}

void MainWindow::navigateToQuizzes()
{
    ui->stackedWidget->setCurrentWidget(ui->quizzesPage);
}

void MainWindow::navigateToMultiplayer()
{
    ui->stackedWidget->setCurrentWidget(ui->multiplayerPage);
}

void MainWindow::navigateToStatistics()
{
    ui->stackedWidget->setCurrentWidget(ui->statisticsPage);
}
