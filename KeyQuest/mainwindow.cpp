#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QScreen>
#include "mathutils.h"
#include <QKeyEvent>
#include <QtCore/QTimer>
#include "pianowidget.h"
#include <QPainter>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , navigationManager(nullptr)
    , gameWidget(nullptr)
{
    ui->setupUi(this);

    // Get the primary screen
    QScreen* screen = QGuiApplication::primaryScreen();
    QSize screenSize = screen->size();
    
    // Ensure we don't exceed 4K resolution (3840x2160)
    if (screenSize.width() > 3840 || screenSize.height() > 2160) {
        // Calculate the scaling factor to fit within 4K
        double scaleX = 3840.0 / screenSize.width();
        double scaleY = 2160.0 / screenSize.height();
        double scale = qMin(scaleX, scaleY);
        
        screenSize = QSize(screenSize.width() * scale, screenSize.height() * scale);
    }
    
    // Set window to full screen
    showFullScreen();
    
    // Scale widgets based on the actual screen size
    scaleAllButtons();

    setupNavigation();
    setupConnections();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete navigationManager;
}

void MainWindow::setupNavigation()
{
    navigationManager = new NavigationManager(ui->stackedWidget, this);
    connect(navigationManager, &NavigationManager::pageChanged, this, &MainWindow::handlePageChange);
}

void MainWindow::setupConnections()
{
    // Connect navigation buttons
    connect(ui->settingsButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToSettings);
    connect(ui->lessonsButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToLessons);
    connect(ui->statisticsButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToStatistics);
    connect(ui->quizzesButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToQuizzes);
    connect(ui->multiplayerButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToMultiplayer);
    connect(ui->freeStyleButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToFreeStyle);
    connect(ui->exitButton, &QPushButton::clicked, this, &MainWindow::exitApplication);
    connect(ui->localMatchButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToLocalMultiplayer);
    
    // Connect game mode buttons with specific topic IDs
    connect(ui->generalGamePlay, &QPushButton::clicked, this, &MainWindow::startGeneralGamePlay);
    connect(ui->multiplayerMajorMinorChords, &QPushButton::clicked, this, &MainWindow::startMajorMinorGamePlay);

    // Connect return buttons
    connect(ui->returnFromSettingsButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToMainPage);
    connect(ui->returnFromLessonsButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToMainPage);
    connect(ui->returnFromMultiplayerButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToMainPage);
    connect(ui->returnFromQuizzesButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToMainPage);
    connect(ui->returnFromStatisticsButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToMainPage);
    connect(ui->returnFromFreeStyleButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToLessons);
    connect(ui->returnToLocalGamePlayScreen, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToLocalMultiplayer);
    connect(ui->returnFromLocalButton, &QPushButton::clicked, navigationManager, &NavigationManager::navigateToMultiplayer);
}

void MainWindow::startGameWithTopicId(int topicId)
{
    // Navigate to the game play screen
    navigationManager->navigateToGamePlay();
    
    // The handlePageChange method will be called automatically due to the navigation,
    // but we need to ensure the game widget is created with the correct topic ID
    if (gameWidget) {
        delete gameWidget;
        gameWidget = nullptr;
    }
    
    auto piano = PianoWidget::instance();
    piano->attachToPlaceholder(ui->pianoLocalPlaceholder);
    
    gameWidget = new MultiplayerGameWidget(this, topicId);
    gameWidget->setParent(ui->gamePlayPlaceHolder);
    gameWidget->setGeometry(ui->gamePlayPlaceHolder->rect());
    gameWidget->show();
    
    // Connect piano's keyPressed signal to game widget
    connect(piano, &PianoWidget::keyPressed, gameWidget, &MultiplayerGameWidget::handleKeyPressed);
}

void MainWindow::startGeneralGamePlay()
{
    startGameWithTopicId(MultiplayerGameWidget::GENERAL_TOPIC_ID);
}

void MainWindow::startMajorMinorGamePlay()
{
    startGameWithTopicId(MultiplayerGameWidget::MAJOR_MINOR_CHORDS_TOPIC_ID);
}

void MainWindow::handlePageChange(QWidget* newPage)
{
    auto piano = PianoWidget::instance();
    
    // First detach piano from its current location
    piano->detach();
    
    // If we're entering the freestyle page, attach the piano
    if (newPage == ui->freeStylePage) {
        piano->attachToPlaceholder(ui->pianoPlaceholder);
        // Disconnect piano from game widget if it was connected
        disconnect(piano, nullptr, gameWidget, nullptr);
        
        // Delete the game widget when leaving the game screen
        if (gameWidget) {
            delete gameWidget;
            gameWidget = nullptr;
        }
    } else if (newPage != ui->localGamePlayScreen) {
        // If navigating to any other page except game screen, cleanup the game widget
        if (gameWidget) {
            delete gameWidget;
            gameWidget = nullptr;
        }
    }
}

void MainWindow::scaleAllButtons()
{
    // Get the primary screen
    QScreen* screen = QGuiApplication::primaryScreen();
    QSize screenSize = screen->size();
    
    // Ensure we don't exceed 4K resolution
    if (screenSize.width() > 3840 || screenSize.height() > 2160) {
        double scaleX = 3840.0 / screenSize.width();
        double scaleY = 2160.0 / screenSize.height();
        double scale = qMin(scaleX, scaleY);
        
        screenSize = QSize(screenSize.width() * scale, screenSize.height() * scale);
    }

    // scaling parameters of the UI when it was designed
    int designWidth = 1920;
    int designHeight = 1080;

    QList<QLabel*> labels = {
        ui->selectGameModeLabel, ui->selectLesson, ui->accuracyLabel,
        ui->star1, ui->star2, ui->star3, ui->star4, ui->star5, ui->selectGameMode1
    };

    // Scale buttons only once
    QList<QPushButton*> buttons = {
        ui->lessonsButton, ui->quizzesButton, ui->statisticsButton,
        ui->settingsButton, ui->exitButton, ui->multiplayerButton, 
        ui->returnFromLessonsButton, ui->returnFromSettingsButton, 
        ui->returnFromMultiplayerButton, ui->returnFromQuizzesButton,
        ui->returnFromStatisticsButton, ui->onlineMatchButton, 
        ui->localMatchButton, ui->freeStyleButton, ui->lessonOneButton, 
        ui->lessonTwoButton, ui->lessonThreeButton, ui->lessonFourButton,
        ui->lessonFiveButton, ui->lessonSixButton, ui->returnFromFreeStyleButton,
        ui->generalGamePlay, ui->returnFromLocalButton, ui->returnToLocalGamePlayScreen,
        ui->multiplayerMajorMinorChords
    };

    QList<QFrame*> frames = {
                              ui->pianoPlaceholder, ui->pianoLocalPlaceholder, ui->gamePlayPlaceHolder
    };

    // Scale the stacked widget to fill the window
    ui->stackedWidget->setGeometry(0, 0, screenSize.width(), screenSize.height());

    for (QPushButton* btn : buttons) {
        // Get the original geometry and scale it
        QRect geo = btn->geometry();
        MathUtils::scaleWidget(btn, geo.x(), geo.y(), 
                             geo.width(), geo.height(),
                             screenSize.width(), screenSize.height(), 
                             designWidth, designHeight);
    }

    for (QLabel* lbl : labels) {
        // Get the original geometry and scale it
        QRect geo = lbl->geometry();
        MathUtils::scaleWidget(lbl, geo.x(), geo.y(), 
                             geo.width(), geo.height(),
                             screenSize.width(), screenSize.height(), 
                             designWidth, designHeight);
    }

    for (QFrame* frm : frames){
        QRect geo = frm->geometry();
        MathUtils::scaleWidget(frm, geo.x(), geo.y(),
                               geo.width(), geo.height(),
                               screenSize.width(), screenSize.height(),
                               designWidth, designHeight);
    }
}

void MainWindow::exitApplication()
{
    QCoreApplication::quit();
}


