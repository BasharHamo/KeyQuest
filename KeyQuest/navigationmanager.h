#ifndef NAVIGATIONMANAGER_H
#define NAVIGATIONMANAGER_H

#include <QtCore/QObject>
#include <QStackedWidget>

class NavigationManager : public QObject
{
    Q_OBJECT

public:
    explicit NavigationManager(QStackedWidget* stackedWidget, QObject* parent = nullptr);

public Q_SLOTS:
    void navigateToMainPage();
    void navigateToQuizzes();
    void navigateToSettings();
    void navigateToLessons();
    void navigateToMultiplayer();
    void navigateToStatistics();
    void navigateToFreeStyle();
    void navigateToLocalMultiplayer();
    void navigateToGamePlay();
    void navigateToLessonsPageScreen();

Q_SIGNALS:
    void pageChanged(QWidget* newPage);

private:
    QStackedWidget* m_stackedWidget;
};

#endif // NAVIGATIONMANAGER_H 
