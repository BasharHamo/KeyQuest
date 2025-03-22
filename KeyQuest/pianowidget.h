#ifndef PIANOWIDGET_H
#define PIANOWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QVector>
#include <QFrame>
#include <QLabel>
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
    QVector<QLabel*> m_whiteKeyLabels;      // Labels for white keys
    QVector<QLabel*> m_blackKeyLabels;      // Labels for black keys
    QPushButton* m_labelToggleButton;       // Button to toggle labels
    QFrame* m_currentPlaceholder;
    Keyboard* m_keyboard;
    QMap<int, QPushButton*> m_keyToButton;
    bool m_showLabels;                      // Whether labels are currently shown

    // Setup methods
    void initializePiano();
    void setupKeys(QWidget* container);
    void applyKeyStyles();
    void connectKeySignals();
    void setupKeyboardMapping();
    void setupKeyLabels();                  // New method to setup key labels
    void updateKeyLabelsVisibility();       // New method to update label visibility

private Q_SLOTS:
    void onWhiteKeyPressed();
    void onBlackKeyPressed();
    void onKeyReleased();
    void onToggleLabels();                 // New slot for toggle button

Q_SIGNALS:
    void keyPressed(int noteIndex);
    void keyReleased(int noteIndex);
};

#endif // PIANOWIDGET_H 