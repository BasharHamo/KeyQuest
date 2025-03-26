#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "navigationmanager.h"
#include "multiplayergamewidget.h"
#include "lessonswidget.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private Q_SLOTS:
    void handlePageChange(QWidget* newPage);
    void exitApplication();
    void startGeneralGamePlay();
    void startMajorMinorGamePlay();
    void startMajorThirdGamePlay();
    void startScale();
    void startTriad();
    void startRhythm();



private:
    void setupNavigation();
    void setupConnections();
    void scaleAllButtons();
    void startGameWithTopicId(int topicId);

    Ui::MainWindow *ui;
    NavigationManager* navigationManager;
    MultiplayerGameWidget* gameWidget;
    LessonsWidget* lessonsWidget;
};

#endif // MAINWINDOW_H
