#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include "keyboard.h"
#include "scoringsystem.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void navigateToSettings();  // Function to switch screens
    void navigateToMainPage();
    void scaleAllButtons();
    void exitApplication();
    void navigateToLessons();
    void navigateToStatistics();
    void navigateToQuizzes();
    void navigateToMultiplayer();
    void navigateToFreeStyle();
    // White Keys
    void onCKeyClicked();
    void onDKeyClicked();
    void onEKeyClicked();
    void onFKeyClicked();
    void onGKeyClicked();
    void onAKeyClicked();
    void onBKeyClicked();
    void onC2KeyClicked();

    // Sharp Keys (Black Keys)
    void onCSharpKeyClicked();
    void onDSharpKeyClicked();
    void onFSharpKeyClicked();
    void onGSharpKeyClicked();
    void onASharpKeyClicked();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;


private:
    Ui::MainWindow *ui;
    Keyboard *keyboard;
    ScoringSystem *scoringSystem;
    // Map key presses to buttons
    QMap<int, QPushButton*> keyToButton;

    // Used to update the accuracy label on the freestyle page.
    void updateAccuracyLabel();
};

#endif // MAINWINDOW_H
