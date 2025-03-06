#include "mathutils.h"

void MathUtils::scaleWidget(QWidget *widget, int x, int y, int w, int h,
                            int screenWidth, int screenHeight,
                            int designWidth, int designHeight)
{
    // Scale position and size relative to design resolution
    int scaledX = (x * screenWidth) / designWidth;
    int scaledY = (y * screenHeight) / designHeight;
    int scaledW = (w * screenWidth) / designWidth;
    int scaledH = (h * screenHeight) / designHeight;

    widget->setGeometry(scaledX, scaledY, scaledW, scaledH);
}
