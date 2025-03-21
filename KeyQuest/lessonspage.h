#ifndef LESSONSPAGE_H
#define LESSONSPAGE_H

#include "lessonsbackgroundpage.h"

class LessonsPage : public LessonsbackgroundPage
{
    Q_OBJECT
public:
    explicit LessonsPage(QWidget *parent = nullptr);
};

#endif // LESSONSPAGE_H
