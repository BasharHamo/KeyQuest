#ifndef LESSONSWIDGET_H
#define LESSONSWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QMessageBox>
#include "lessonsgame.h"
#include <QtCore/QTimer>

class LessonsWidget : public QWidget
{
    Q_OBJECT
public:
    // Topic IDs
    static const int GENERAL_TOPIC_ID = 101;
    static const int MAJOR_MINOR_CHORDS_TOPIC_ID = 102;
    static const int TRIAD_TOPIC_ID = 103;
    static const int MAJOR_SCALE_ID = 104;
    static const int PERFECT_ID = 105;
    static const int MELODY_ID = 106;

    explicit LessonsWidget(QWidget *parent = nullptr, int topicId = GENERAL_TOPIC_ID);
    ~LessonsWidget();

public slots:
    void handleKeyPressed(int noteIndex);
    void updateGameUI(int playerScore, QString title, QString description, double accuracy);
    void handleGameOver(int playerScore, double accuracy);

signals:
    void gameFinished(int topicId);

private:
    void setupUI();
    void startGame();
    QString noteIndexToName(int noteIndex);
    void processNoteInput(const QString& noteName);
    void submitChord();

    Lessonsgame *game;
    QLabel *titleLabel;
    QLabel *descriptionLabel;
    QLabel *playerScoreLabel;
    QLabel *accuracyLabel;
    QVBoxLayout *mainLayout;
    int currentTopicId;

    // For handling chords
    QStringList currentChordNotes;
    static const int CHORD_TIMEOUT_MS = 500;  // Time window for chord input
    QTimer* chordTimer;
};
#endif // LESSONSWIDGET_H
