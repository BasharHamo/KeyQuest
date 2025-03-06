#ifndef MATHUTILS_H
#define MATHUTILS_H

#include <QWidget>

class MathUtils {
public:
    // Function to scale a widget's position and size based on screen size
    static void scaleWidget(QWidget *widget, int x, int y, int w, int h,
                            int screenWidth, int screenHeight,
                            int designWidth, int designHeight);
};

#endif // MATHUTILS_H
