#include "mainpage.h"

MainPage::MainPage(QWidget *parent)
    : BackgroundPage(parent)
{
    // Enable widget to receive mouse and keyboard events directly
    setFocusPolicy(Qt::StrongFocus);
}