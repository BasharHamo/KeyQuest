#ifndef PIANOWIDGET_H
#define PIANOWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QVector>
#include <QFrame>
#include "keyboard.h"

class PianoWidget : public QWidget {
    Q_OBJECT

public:
    static PianoWidget* instance();
    void attachToPlaceholder(QFrame* placeholder);
    void detach();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;

private:
    explicit PianoWidget(QWidget* parent = nullptr);
    static PianoWidget* s_instance;

    // UI Elements
    QVector<QPushButton*> m_whiteKeys;
    QVector<QPushButton*> m_blackKeys;
    QFrame* m_currentPlaceholder;
    Keyboard* m_keyboard;
    QMap<int, QPushButton*> m_keyToButton;

    // Setup methods
    void initializePiano();
    void setupKeys(QWidget* container);
    void applyKeyStyles();
    void connectKeySignals();
    void setupKeyboardMapping();

private Q_SLOTS:
    void onWhiteKeyPressed();
    void onBlackKeyPressed();
    void onKeyReleased();

Q_SIGNALS:
    void keyPressed(int noteIndex);
    void keyReleased(int noteIndex);
};

#endif // PIANOWIDGET_H 