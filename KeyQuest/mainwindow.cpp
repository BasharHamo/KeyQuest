#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QScreen>
#include "mathutils.h"
#include <QKeyEvent>
#include <QtCore/QTimer>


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

    // Initialize the keyboard
    keyboard = new Keyboard();
    // Initialize the scoring system.
    scoringSystem = new ScoringSystem();

    // Map QPushButtons to keyboard keys
    keyToButton[Qt::Key_A] = ui->cKey;     // 'A' -> C4
    keyToButton[Qt::Key_S] = ui->dKey;     // 'S' -> D4
    keyToButton[Qt::Key_D] = ui->eKey;     // 'D' -> E4
    keyToButton[Qt::Key_F] = ui->fKey;     // 'F' -> F4
    keyToButton[Qt::Key_G] = ui->gKey;     // 'G' -> G4
    keyToButton[Qt::Key_H] = ui->aKey;     // 'H' -> A4
    keyToButton[Qt::Key_J] = ui->bKey;     // 'J' -> B4
    keyToButton[Qt::Key_K] = ui->cKey2;    // 'K' -> C5

    // Sharp keys (Black Keys)
    keyToButton[Qt::Key_W] = ui->cSharp;   // 'W' -> C#4
    keyToButton[Qt::Key_E] = ui->dSharp;   // 'E' -> D#4
    keyToButton[Qt::Key_T] = ui->fSharp;   // 'T' -> F#4
    keyToButton[Qt::Key_Y] = ui->gSharp;   // 'Y' -> G#4
    keyToButton[Qt::Key_U] = ui->aSharp;   // 'U' -> A#4

    // Connect each key to its corresponding function (White Keys)
    connect(ui->cKey, &QPushButton::clicked, this, &MainWindow::onCKeyClicked);
    connect(ui->dKey, &QPushButton::clicked, this, &MainWindow::onDKeyClicked);
    connect(ui->eKey, &QPushButton::clicked, this, &MainWindow::onEKeyClicked);
    connect(ui->fKey, &QPushButton::clicked, this, &MainWindow::onFKeyClicked);
    connect(ui->gKey, &QPushButton::clicked, this, &MainWindow::onGKeyClicked);
    connect(ui->aKey, &QPushButton::clicked, this, &MainWindow::onAKeyClicked);
    connect(ui->bKey, &QPushButton::clicked, this, &MainWindow::onBKeyClicked);
    connect(ui->cKey2, &QPushButton::clicked, this, &MainWindow::onC2KeyClicked);

    // Connect each sharp key to its corresponding function (Black Keys)
    connect(ui->cSharp, &QPushButton::clicked, this, &MainWindow::onCSharpKeyClicked);
    connect(ui->dSharp, &QPushButton::clicked, this, &MainWindow::onDSharpKeyClicked);
    connect(ui->fSharp, &QPushButton::clicked, this, &MainWindow::onFSharpKeyClicked);
    connect(ui->gSharp, &QPushButton::clicked, this, &MainWindow::onGSharpKeyClicked);
    connect(ui->aSharp, &QPushButton::clicked, this, &MainWindow::onASharpKeyClicked);


}

MainWindow::~MainWindow()
{
    delete keyboard;
    delete scoringSystem;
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
                              ui->selectGameModeLabel, ui->selectLesson, ui->pianoOctave, ui->accuracyLabel
    };

    // Scale buttons only once
    QList<QPushButton*> buttons = {
        ui->lessonsButton, ui->quizzesButton, ui->statisticsButton,
        ui->settingsButton, ui->exitButton, ui->multiplayerButton, ui->returnFromLessonsButton, ui->returnFromSettingsButton, ui->returnFromMultiplayerButton, ui->returnFromQuizzesButton,
        ui->returnFromStatisticsButton, ui->onlineMatchButton, ui->localMatchButton, ui->freeStyleButton, ui->lessonOneButton, ui->lessonTwoButton, ui->lessonThreeButton, ui->lessonFourButton,
        ui->lessonFiveButton, ui->lessonSixButton, ui->cKey, ui->dKey, ui->eKey, ui->fKey, ui->gKey, ui->aKey, ui->bKey, ui->cKey, ui->returnFromFreeStyleButton, ui->cSharp, ui->dSharp, ui->fSharp,
        ui->gSharp, ui->aSharp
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
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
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
    scoringSystem->reset();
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

// Button click handlers
void MainWindow::onCKeyClicked() {
    qDebug() << "C Key Pressed!";
    keyboard->playNote(60);  // C4

    // DEBUG
    scoringSystem->checkExpectedInput(60, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onCSharpKeyClicked() {
    qDebug() << "C# Key Pressed!";
    keyboard->playNote(61);  // C#4

    // DEBUG
    scoringSystem->checkExpectedInput(61, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onDKeyClicked() {
    qDebug() << "D Key Pressed!";
    keyboard->playNote(62);  // D4

    // DEBUG
    scoringSystem->checkExpectedInput(62, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onDSharpKeyClicked() {
    qDebug() << "D# Key Pressed!";
    keyboard->playNote(63);  // D#4

    // DEBUG
    scoringSystem->checkExpectedInput(63, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onEKeyClicked() {
    qDebug() << "E Key Pressed!";
    keyboard->playNote(64);  // E4

    // DEBUG
    scoringSystem->checkExpectedInput(64, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onFKeyClicked() {
    qDebug() << "F Key Pressed!";
    keyboard->playNote(65);  // F4

    // DEBUG
    scoringSystem->checkExpectedInput(65, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onFSharpKeyClicked() {
    qDebug() << "F# Key Pressed!";
    keyboard->playNote(66);  // F#4

    // DEBUG
    scoringSystem->checkExpectedInput(66, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onGKeyClicked() {
    qDebug() << "G Key Pressed!";
    keyboard->playNote(67);  // G4

    // DEBUG
    scoringSystem->checkExpectedInput(67, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onGSharpKeyClicked() {
    qDebug() << "G# Key Pressed!";
    keyboard->playNote(68);  // G#4

    // DEBUG
    scoringSystem->checkExpectedInput(68, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onAKeyClicked() {
    qDebug() << "A Key Pressed!";
    keyboard->playNote(69);  // A4

    // DEBUG
    scoringSystem->checkExpectedInput(69, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onASharpKeyClicked() {
    qDebug() << "A# Key Pressed!";
    keyboard->playNote(70);  // A#4

    // DEBUG
    scoringSystem->checkExpectedInput(70, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onBKeyClicked() {
    qDebug() << "B Key Pressed!";
    keyboard->playNote(71);  // B4

    // DEBUG
    scoringSystem->checkExpectedInput(71, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::onC2KeyClicked() {
    qDebug() << "C Key Pressed!";
    keyboard->playNote(72);  // C4

    // DEBUG
    scoringSystem->checkExpectedInput(72, scoringSystem->getExpectedNote());
    updateAccuracyLabel();
    scoringSystem->generateNextExpectedNode(72, 60);
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    if (ui->stackedWidget->currentWidget() != ui->freeStylePiano) {
        return;
    }

    if (event->isAutoRepeat()) return;  // Ignore repeated key events

    if (keyToButton.contains(event->key())) {
        QPushButton *button = keyToButton[event->key()];
        if (button) {
            qDebug() << "Keyboard Pressed: " << event->text();

            // Set button as pressed
            button->setDown(true);
            button->repaint();

            // Play the note
            button->click();
        }
    }
}

void MainWindow::keyReleaseEvent(QKeyEvent *event) {
    if (ui->stackedWidget->currentWidget() != ui->freeStylePiano) {
        return;
    }

    if (event->isAutoRepeat()) return;  // Ignore repeated key events

    if (keyToButton.contains(event->key())) {
        QPushButton *button = keyToButton[event->key()];
        if (button) {
            qDebug() << "Keyboard Released: " << event->text();

            // Release button when key is lifted
            button->setDown(false);
            button->repaint();
        }
    }
}

// Updates the accuracy label on the freestyle page.
void MainWindow::updateAccuracyLabel() {
    std::string accuracyString = "ACCURACY: ";
    accuracyString += std::to_string(scoringSystem->getAccuracy());
    accuracyString += "%";
    const QString labelText = QString::fromStdString(accuracyString);
    ui->accuracyLabel->setText(labelText);
}
