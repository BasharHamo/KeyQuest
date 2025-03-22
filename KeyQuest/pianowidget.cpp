#include "pianowidget.h"
#include "mathutils.h"
#include <QVBoxLayout>
#include <QGridLayout>
#include <QKeyEvent>
#include <QScreen>
#include <QGuiApplication>

// Initialize static instance pointer
PianoWidget* PianoWidget::s_instance = nullptr;

// Singleton instance getter
PianoWidget* PianoWidget::instance() {
    if (!s_instance) {
        s_instance = new PianoWidget();
    }
    return s_instance;
}

// Constructor
PianoWidget::PianoWidget(QWidget* parent)
    : QWidget(parent)
    , m_currentPlaceholder(nullptr)
    , m_keyboard(new Keyboard())
    , m_labelToggleButton(new QPushButton(this))
    , m_showLabels(false)
{
    // Set focus policy to receive keyboard events
    setFocusPolicy(Qt::StrongFocus);
    
    // Setup toggle button
    m_labelToggleButton->setText("Keys");
    m_labelToggleButton->setCheckable(true);
    m_labelToggleButton->setStyleSheet(
        "QPushButton {"
        "    background-color: #333;"
        "    color: white;"
        "    border: 1px solid #666;"
        "    border-radius: 4px;"
        "    padding: 4px 8px;"
        "}"
        "QPushButton:checked {"
        "    background-color: #666;"
        "    border: 1px solid #999;"
        "}"
    );
    connect(m_labelToggleButton, &QPushButton::toggled, this, &PianoWidget::onToggleLabels);
    
    initializePiano();
    setupKeyboardMapping();
}

void PianoWidget::initializePiano() {
    // Set focus policy to receive keyboard events
    setFocusPolicy(Qt::StrongFocus);
    
    // Create white keys first (they go in the back)
    const int numWhiteKeys = 8;
    for (int i = 0; i < numWhiteKeys; i++) {
        QPushButton* key = new QPushButton(this);
        m_whiteKeys.append(key);
        
        // Create label for this key
        QLabel* label = new QLabel(this);
        label->setAlignment(Qt::AlignCenter);
        label->hide();
        m_whiteKeyLabels.append(label);
    }

    // Create black keys (they go on top)
    const int numBlackKeys = 5;
    for (int i = 0; i < numBlackKeys; i++) {
        QPushButton* key = new QPushButton(this);
        m_blackKeys.append(key);
        
        // Create label for this key
        QLabel* label = new QLabel(this);
        label->setAlignment(Qt::AlignCenter);
        label->hide();
        m_blackKeyLabels.append(label);
    }

    applyKeyStyles();
    setupKeyLabels();
    connectKeySignals();
}

void PianoWidget::setupKeyboardMapping() {
    // Map computer keyboard keys to piano keys
    const Qt::Key whiteKeyMapping[] = {
        Qt::Key_A, Qt::Key_S, Qt::Key_D, Qt::Key_F,
        Qt::Key_G, Qt::Key_H, Qt::Key_J, Qt::Key_K
    };
    
    const Qt::Key blackKeyMapping[] = {
        Qt::Key_W, Qt::Key_E, Qt::Key_T, Qt::Key_Y, Qt::Key_U
    };
    
    // Map white keys
    for (int i = 0; i < m_whiteKeys.size(); i++) {
        m_keyToButton[whiteKeyMapping[i]] = m_whiteKeys[i];
    }
    
    // Map black keys
    for (int i = 0; i < m_blackKeys.size(); i++) {
        m_keyToButton[blackKeyMapping[i]] = m_blackKeys[i];
    }
}

void PianoWidget::applyKeyStyles() {
    // White key style
    QString whiteKeyStyle = 
        "QPushButton {"
        "    background-color: white;"
        "    border: 1px solid #999;"
        "    border-bottom-left-radius: 4px;"
        "    border-bottom-right-radius: 4px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #f0f0f0;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #e0e0e0;"
        "    border: 1px solid #666;"
        "}";

    // Black key style
    QString blackKeyStyle = 
        "QPushButton {"
        "    background-color: #111;"
        "    border: 1px solid #000;"
        "    border-bottom-left-radius: 4px;"
        "    border-bottom-right-radius: 4px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #222;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #333;"
        "    border: 1px solid #000;"
        "}";

    // Apply styles
    for (auto key : m_whiteKeys) {
        key->setStyleSheet(whiteKeyStyle);
    }
    for (auto key : m_blackKeys) {
        key->setStyleSheet(blackKeyStyle);
    }
}

void PianoWidget::setupKeyLabels() {
    // White key labels (notes only)
    const QString whiteKeyNotes[] = {"C", "D", "E", "F", "G", "A", "B", "C"};
    
    for (int i = 0; i < m_whiteKeyLabels.size(); i++) {
        m_whiteKeyLabels[i]->setText(whiteKeyNotes[i]);
        m_whiteKeyLabels[i]->setStyleSheet(
            "QLabel {"
            "    color: black;"
            "    background: transparent;"
            "    font-size: 14px;"  // Made font slightly larger since we have less text
            "    font-weight: bold;"
            "}"
        );
    }
    
    // Black key labels (notes only)
    const QString blackKeyNotes[] = {"C#", "D#", "F#", "G#", "A#"};
    
    for (int i = 0; i < m_blackKeyLabels.size(); i++) {
        m_blackKeyLabels[i]->setText(blackKeyNotes[i]);
        m_blackKeyLabels[i]->setStyleSheet(
            "QLabel {"
            "    color: white;"
            "    background: transparent;"
            "    font-size: 12px;"
            "    font-weight: bold;"
            "}"
        );
    }
}

void PianoWidget::updateKeyLabelsVisibility() {
    for (auto label : m_whiteKeyLabels) {
        label->setVisible(m_showLabels);
    }
    for (auto label : m_blackKeyLabels) {
        label->setVisible(m_showLabels);
    }
}

void PianoWidget::onToggleLabels() {
    m_showLabels = m_labelToggleButton->isChecked();
    updateKeyLabelsVisibility();
}

void PianoWidget::connectKeySignals() {
    // Connect white keys
    for (auto key : m_whiteKeys) {
        connect(key, &QPushButton::clicked, this, &PianoWidget::onWhiteKeyPressed);
        connect(key, &QPushButton::released, this, &PianoWidget::onKeyReleased);
    }
    
    // Connect black keys
    for (auto key : m_blackKeys) {
        connect(key, &QPushButton::clicked, this, &PianoWidget::onBlackKeyPressed);
        connect(key, &QPushButton::released, this, &PianoWidget::onKeyReleased);
    }
}

void PianoWidget::attachToPlaceholder(QFrame* placeholder) {
    if (!placeholder) return;
    
    m_currentPlaceholder = placeholder;
    
    // Set this widget's size to match placeholder
    this->setParent(placeholder);
    this->setGeometry(0, 0, placeholder->width(), placeholder->height());
    
    // Position toggle button in top-right corner
    const int buttonWidth = 60;
    const int buttonHeight = 25;
    const int buttonMargin = 10;
    m_labelToggleButton->setFixedSize(buttonWidth, buttonHeight);
    m_labelToggleButton->move(placeholder->width() - buttonWidth - buttonMargin, buttonMargin);
    m_labelToggleButton->raise();
    m_labelToggleButton->show();
    
    // Calculate key dimensions based on placeholder size
    const int containerWidth = placeholder->width();
    const int containerHeight = placeholder->height();
    const int numWhiteKeys = 8;
    
    // Calculate white key dimensions
    const int whiteKeyWidth = containerWidth / numWhiteKeys;
    const int whiteKeyHeight = containerHeight * 0.9; // 90% of container height
    const int whiteKeyY = containerHeight * 0.05; // 5% padding from top
    
    // Calculate black key dimensions
    const int blackKeyWidth = whiteKeyWidth * 0.6; // 60% of white key width
    const int blackKeyHeight = whiteKeyHeight * 0.6; // 60% of white key height
    
    // Position white keys and their labels
    for (int i = 0; i < m_whiteKeys.size(); i++) {
        QPushButton* key = m_whiteKeys[i];
        key->setFixedSize(whiteKeyWidth, whiteKeyHeight);
        key->move(i * whiteKeyWidth, whiteKeyY);
        key->show();
        
        // Position label
        QLabel* label = m_whiteKeyLabels[i];
        label->setFixedSize(whiteKeyWidth, whiteKeyHeight / 3);
        label->move(i * whiteKeyWidth, whiteKeyY + whiteKeyHeight * 0.6);
        label->setVisible(m_showLabels);
    }
    
    // Position black keys and their labels
    const double blackKeyPositions[] = {
        whiteKeyWidth - (blackKeyWidth / 2.0),  // C#
        whiteKeyWidth * 2 - (blackKeyWidth / 2.0),  // D#
        whiteKeyWidth * 4 - (blackKeyWidth / 2.0),  // F#
        whiteKeyWidth * 5 - (blackKeyWidth / 2.0),  // G#
        whiteKeyWidth * 6 - (blackKeyWidth / 2.0)   // A#
    };
    
    for (int i = 0; i < m_blackKeys.size(); i++) {
        QPushButton* key = m_blackKeys[i];
        key->setFixedSize(blackKeyWidth, blackKeyHeight);
        key->move(blackKeyPositions[i], whiteKeyY);
        key->raise();
        key->show();
        
        // Position label
        QLabel* label = m_blackKeyLabels[i];
        label->setFixedSize(blackKeyWidth, blackKeyHeight / 2);
        label->move(blackKeyPositions[i], whiteKeyY + blackKeyHeight * 0.1);
        label->raise();
        label->setVisible(m_showLabels);
    }
    
    this->show();
    this->raise();
    
    // Set focus to receive keyboard events immediately
    this->setFocus();
    
    // Also grab keyboard focus when clicked anywhere on the piano
    this->setFocusPolicy(Qt::StrongFocus);
    for (auto key : m_whiteKeys) {
        key->setFocusProxy(this);
    }
    for (auto key : m_blackKeys) {
        key->setFocusProxy(this);
    }
}

void PianoWidget::detach() {
    if (m_currentPlaceholder) {
        setParent(nullptr);
        m_currentPlaceholder = nullptr;
    }
}

void PianoWidget::onWhiteKeyPressed() {
    QPushButton* key = qobject_cast<QPushButton*>(sender());
    if (key && m_keyboard) {
        int index = m_whiteKeys.indexOf(key);
        if (index >= 0) {
            // White key note numbers: 60, 62, 64, 65, 67, 69, 71, 72 (C4 to C5)
            const int whiteKeyNotes[] = {60, 62, 64, 65, 67, 69, 71, 72};
            int noteNumber = whiteKeyNotes[index];
            m_keyboard->playNote(noteNumber);
            emit keyPressed(noteNumber);
        }
    }
}

void PianoWidget::onBlackKeyPressed() {
    QPushButton* key = qobject_cast<QPushButton*>(sender());
    if (key && m_keyboard) {
        int index = m_blackKeys.indexOf(key);
        if (index >= 0) {
            // Black key note numbers: 61, 63, 66, 68, 70
            const int blackKeyNotes[] = {61, 63, 66, 68, 70};
            int noteNumber = blackKeyNotes[index];
            m_keyboard->playNote(noteNumber);
            emit keyPressed(noteNumber);
        }
    }
}

void PianoWidget::onKeyReleased() {
    // Note: The Keyboard class handles note duration internally
    // We just emit the keyReleased signal for any other listeners
    QPushButton* key = qobject_cast<QPushButton*>(sender());
    if (key) {
        if (m_whiteKeys.contains(key)) {
            int index = m_whiteKeys.indexOf(key);
            // White key note numbers: 60, 62, 64, 65, 67, 69, 71, 72 (C4 to C5)
            const int whiteKeyNotes[] = {60, 62, 64, 65, 67, 69, 71, 72};
            int noteNumber = whiteKeyNotes[index];
            emit keyReleased(noteNumber);
        } else if (m_blackKeys.contains(key)) {
            int index = m_blackKeys.indexOf(key);
            const int blackKeyNotes[] = {61, 63, 66, 68, 70};
            int noteNumber = blackKeyNotes[index];
            emit keyReleased(noteNumber);
        }
    }
}

void PianoWidget::keyPressEvent(QKeyEvent* event) {
    if (event->isAutoRepeat()) return;  // Ignore key repeat events

    auto it = m_keyToButton.find(static_cast<Qt::Key>(event->key()));
    if (it != m_keyToButton.end()) {
        QPushButton* button = it.value();
        if (button) {
            // Simulate button press with visual feedback
            button->setDown(true);
            button->update(); // Force visual update
            
            // Play the note directly based on the button
            if (m_whiteKeys.contains(button)) {
                int index = m_whiteKeys.indexOf(button);
                if (index >= 0) {
                    // White key note numbers: 60, 62, 64, 65, 67, 69, 71, 72 (C4 to C5)
                    const int whiteKeyNotes[] = {60, 62, 64, 65, 67, 69, 71, 72};
                    int noteNumber = whiteKeyNotes[index];
                    m_keyboard->playNote(noteNumber);
                    emit keyPressed(noteNumber);
                }
            } else {
                int index = m_blackKeys.indexOf(button);
                if (index >= 0) {
                    // Black key note numbers: 61, 63, 66, 68, 70 (C#4 to A#4)
                    const int blackKeyNotes[] = {61, 63, 66, 68, 70};
                    int noteNumber = blackKeyNotes[index];
                    m_keyboard->playNote(noteNumber);
                    emit keyPressed(noteNumber);
                }
            }
        }
    }
    QWidget::keyPressEvent(event);
}

void PianoWidget::keyReleaseEvent(QKeyEvent* event) {
    if (event->isAutoRepeat()) return;  // Ignore key repeat events

    auto it = m_keyToButton.find(static_cast<Qt::Key>(event->key()));
    if (it != m_keyToButton.end()) {
        QPushButton* button = it.value();
        if (button) {
            // Simulate button release with visual feedback
            button->setDown(false);
            button->update(); // Force visual update
            
            // Handle note release
            if (m_whiteKeys.contains(button)) {
                int index = m_whiteKeys.indexOf(button);
                // White key note numbers: 60, 62, 64, 65, 67, 69, 71, 72 (C4 to C5)
                const int whiteKeyNotes[] = {60, 62, 64, 65, 67, 69, 71, 72};
                int noteNumber = whiteKeyNotes[index];
                emit keyReleased(noteNumber);
            } else if (m_blackKeys.contains(button)) {
                int index = m_blackKeys.indexOf(button);
                const int blackKeyNotes[] = {61, 63, 66, 68, 70};
                int noteNumber = blackKeyNotes[index];
                emit keyReleased(noteNumber);
            }
        }
    }
    QWidget::keyReleaseEvent(event);
} 