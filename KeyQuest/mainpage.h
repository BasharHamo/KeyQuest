#ifndef MAINPAGE_H
#define MAINPAGE_H

#include "backgroundpage.h"

class MainPage : public BackgroundPage
{
    Q_OBJECT

public:
    explicit MainPage(QWidget *parent = nullptr);
};

#endif // MAINPAGE_H 