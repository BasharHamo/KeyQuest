QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    keyboard.cpp \
    scoringsystem.cpp \
    main.cpp \
    mainwindow.cpp \
    mathutils.cpp

HEADERS += \
    keyboard.h \
    scoringsystem.h \
    mainwindow.h \
    mathutils.h

FORMS += \
    mainwindow.ui

# **Cross-Platform FluidSynth Settings**
win32 {
    INCLUDEPATH += C:/FluidSynth/include
    LIBS += -LC:/FluidSynth/lib -lfluidsynth
}

unix:!macx {
    INCLUDEPATH += /usr/include
    LIBS += -L/usr/lib -lfluidsynth
}

macx {
    INCLUDEPATH += /opt/homebrew/include
    LIBS += -L/opt/homebrew/lib -lfluidsynth
}

# Default rules for deployment.
qnx: target.path = /tmp/$$TARGET/bin
else: unix:!android: target.path = /opt/$$TARGET/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc \
    soundFiles.qrc \
    lessonsImages.qrc \
    pianoImages.qrc \
    multiplayerImages.qrc
