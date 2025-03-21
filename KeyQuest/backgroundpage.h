#ifndef BACKGROUNDPAGE_H
#define BACKGROUNDPAGE_H

#include <QWidget>
#include <QPainter>
#include <QStyleOption>

class BackgroundPage : public QWidget
{
    Q_OBJECT

public:
    explicit BackgroundPage(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif // BACKGROUNDPAGE_H 