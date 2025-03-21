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
    void navigateToSettings();
    void navigateToLessons();
    void navigateToQuizzes();
    void navigateToMultiplayer();
    void navigateToStatistics();
    void navigateToFreeStyle();

Q_SIGNALS:
    void pageChanged(QWidget* newPage);

private:
    QStackedWidget* m_stackedWidget;
};

#endif // NAVIGATIONMANAGER_H 
