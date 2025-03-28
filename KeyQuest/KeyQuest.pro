QT       += core gui widgets multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# Add Qt include path for macOS
macx {
    INCLUDEPATH += /opt/homebrew/opt/qt/include
    LIBS += -L/opt/homebrew/opt/qt/lib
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
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc \
    soundFiles.qrc \
    lessonsImages.qrc \
    pianoImages.qrc \
    multiplayerImages.qrc \
    lessons.qrc
