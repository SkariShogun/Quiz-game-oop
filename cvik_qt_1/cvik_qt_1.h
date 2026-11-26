#define QT_NO_DEPRECATED_WARNINGS
#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_cvik_qt_1.h"
#include <qstring.h>
#include <qvector.h>

struct Question {
    QString text;
    QString options[4]; // варіанти A, B, C, D
    int correct;        // індекс правильного (0 = A, 1 = B, 2 = C, 3 = D)
};

class cvik_qt_1 : public QMainWindow
{
    Q_OBJECT

public:
    cvik_qt_1(QWidget *parent = nullptr);
    ~cvik_qt_1();

private:
    Ui::cvik_qt_1Class ui;
    QVector<Question> questions;  // усі 10 питань
    QVector<int> order;           // порядок показу (індекси в questions)
    int current;                  // номер поточного питання в order (0..9)
    double score;                 // рахунок (бувають .5, тому double)
    int jokersLeft;               // скільки жолíків лишилось
    bool running;                 // чи йде гра зараз
    int handled;                  // скільки питань уже відповіли або пропустили


    void loadQuestions();   // заповнює questions
    void setIdleState();    // стан "перед запуском"
    void startGame();
    void showQuestion();    // показує поточне питання в інтерфейсі
    void nextQuestion();
    void useJoker();
    void endGame();


private slots:
    void on_btnNewGame_clicked();
    void on_btnConfirm_clicked();
    void on_btnSkip_clicked();
    void on_btnJoker1_clicked();
    void on_btnJoker2_clicked();
    void on_btnJoker3_clicked();
    void on_btnEndGame_clicked();
};

