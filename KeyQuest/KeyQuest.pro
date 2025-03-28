QT       += core gui multimedia widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Enable parallel compilation
CONFIG += parallel_mode
QMAKE_CXXFLAGS += -MP
QMAKE_CXXFLAGS += -O2

# Use available CPU cores for compilation
unix:!macx {
    QMAKE_MAKEFLAGS += -j$$system(nproc)
}
macx {
    QMAKE_MAKEFLAGS += -j$$system(sysctl -n hw.ncpu)
}
win32 {
    QMAKE_MAKEFLAGS += -j$$(NUMBER_OF_PROCESSORS)
}

# Precompiled headers for faster compilation
CONFIG += precompile_header
PRECOMPILED_HEADER = stable.h

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# Add Qt include path for macOS
macx {
    INCLUDEPATH += /opt/homebrew/Cellar/qt/6.7.3/include
    INCLUDEPATH += /opt/homebrew/Cellar/qt/6.7.3/lib/QtCore.framework/Headers
    INCLUDEPATH += /opt/homebrew/Cellar/qt/6.7.3/lib/QtGui.framework/Headers
    INCLUDEPATH += /opt/homebrew/Cellar/qt/6.7.3/lib/QtWidgets.framework/Headers
    INCLUDEPATH += /opt/homebrew/Cellar/qt/6.7.3/lib/QtMultimedia.framework/Headers
    LIBS += -L/opt/homebrew/Cellar/qt/6.7.3/lib
    LIBS += -F/opt/homebrew/Cellar/qt/6.7.3/lib
}

SOURCES += \
    backgroundpage.cpp \
    keyboard.cpp \
    lessonsbackgroundpage.cpp \
    lessonsgame.cpp \
    lessonspage.cpp \
    lessonswidget.cpp \
    main.cpp \
    mainpage.cpp \
    mainwindow.cpp \
    mathutils.cpp \
    multiplayergame.cpp \
    multiplayergamewidget.cpp \
    navigationmanager.cpp \
    pianowidget.cpp \
    soundmanager.cpp

HEADERS += \
    backgroundpage.h \
    keyboard.h \
    lessonsbackgroundpage.h \
    lessonsgame.h \
    lessonspage.h \
    lessonswidget.h \
    mainpage.h \
    mainwindow.h \
    mathutils.h \
    multiplayergame.h \
    multiplayergamewidget.h \
    navigationmanager.h \
    pianowidget.h \
    soundmanager.h

FORMS += \
    mainwindow.ui 

unix:!macx {
    INCLUDEPATH += /usr/include
    LIBS += -L/usr/lib -lfluidsynth
}

macx {
    INCLUDEPATH += /opt/homebrew/include
    LIBS += -L/opt/homebrew/lib -lfluidsynth
}

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += resources.qrc \
             soundFiles.qrc \
             lessonsImages.qrc \
             pianoImages.qrc \
             multiplayerImages.qrc \
             lessons.qrc
