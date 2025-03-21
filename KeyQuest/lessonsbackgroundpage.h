#ifndef LESSONSBACKGROUNDPAGE_H
#define LESSONSBACKGROUNDPAGE_H

#include <QWidget>
#include <QPainter>
#include <QStyleOption>


class LessonsbackgroundPage: public QWidget
{
        Q_OBJECT
public:
    explicit LessonsbackgroundPage(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif // LESSONSBACKGROUNDPAGE_H

