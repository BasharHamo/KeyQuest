#include "mainwindow.h"

#include "testscoringsystem.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    // Enable High DPI scaling
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    
    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    // Run tests
    TestScoringSystem tss;
    QTest::qExec(&tss, argc, argv);

    return a.exec();
}
