#include "lessonsbackgroundpage.h"

LessonsbackgroundPage::LessonsbackgroundPage(QWidget *parent)
    : QWidget(parent)
{
    // Enable widget to receive mouse and keyboard events directly
    setFocusPolicy(Qt::StrongFocus);
}


void LessonsbackgroundPage::paintEvent(QPaintEvent *event)
{
    // Handle the base widget painting first
    QStyleOption opt;
    opt.initFrom(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);

    // draws custom background
    QPixmap background(":/lessons/lessonsImages/lessonsBackground.png");
    if (!background.isNull()) {
        // Get the widget size
        QSize widgetSize = size();

        // Scale the background to fill the entire widget while maintaining aspect ratio
        QSize scaledSize = background.size().scaled(widgetSize, Qt::KeepAspectRatioByExpanding);

        // Calculate position to center the image
        int x = (widgetSize.width() - scaledSize.width()) / 2;
        int y = (widgetSize.height() - scaledSize.height()) / 2;

        // Draw the background
        p.drawPixmap(x, y, scaledSize.width(), scaledSize.height(), background);
    }
}
