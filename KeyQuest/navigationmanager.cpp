#include "navigationmanager.h"

NavigationManager::NavigationManager(QStackedWidget* stackedWidget, QObject* parent)
    : QObject(parent)
    , m_stackedWidget(stackedWidget)
{
}

void NavigationManager::navigateToMainPage()
{
    if (m_stackedWidget) {
        m_stackedWidget->setCurrentIndex(0);  // mainPage
        emit pageChanged(m_stackedWidget->currentWidget());
    }
}

void NavigationManager::navigateToQuizzes()
{
    if (m_stackedWidget) {
        m_stackedWidget->setCurrentIndex(3);  // quizzesPage
        emit pageChanged(m_stackedWidget->currentWidget());
    }
}

void NavigationManager::navigateToSettings()
{
    if (m_stackedWidget) {
        m_stackedWidget->setCurrentIndex(4);  // settingsPage
        emit pageChanged(m_stackedWidget->currentWidget());
    }
}

void NavigationManager::navigateToLessons()
{
    if (m_stackedWidget) {
        m_stackedWidget->setCurrentIndex(5);  // lessonsPage
        emit pageChanged(m_stackedWidget->currentWidget());
    }
}

void NavigationManager::navigateToMultiplayer()
{
    if (m_stackedWidget) {
        m_stackedWidget->setCurrentIndex(6);  // multiplayerPage
        emit pageChanged(m_stackedWidget->currentWidget());
    }
}

void NavigationManager::navigateToStatistics()
{
    if (m_stackedWidget) {
        m_stackedWidget->setCurrentIndex(7);  // statisticsPage
        emit pageChanged(m_stackedWidget->currentWidget());
    }
}

void NavigationManager::navigateToFreeStyle()
{
    if (m_stackedWidget) {
        m_stackedWidget->setCurrentIndex(8);  // freeStylePage
        emit pageChanged(m_stackedWidget->currentWidget());
    }
}

void NavigationManager::navigateToLocalMultiplayer()
{
    if (m_stackedWidget) {
        m_stackedWidget->setCurrentIndex(1);  // LocalMultiplayerPage
        emit pageChanged(m_stackedWidget->currentWidget());
    }
}

void NavigationManager::navigateToGamePlay()
{
    if (m_stackedWidget) {
        m_stackedWidget->setCurrentIndex(2);  // localGamePlayScreen
        emit pageChanged(m_stackedWidget->currentWidget());
    }
}
