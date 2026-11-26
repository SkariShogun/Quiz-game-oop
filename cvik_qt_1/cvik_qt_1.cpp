#include "cvik_qt_1.h"
#include <QMessageBox>
#include <algorithm>
#include <random>

cvik_qt_1::cvik_qt_1(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    running = false;
    current = 0;
    score = 0;
    jokersLeft = 0;
    handled = 0;
    loadQuestions();
    setIdleState();
}

cvik_qt_1::~cvik_qt_1()
{}

void cvik_qt_1::on_btnNewGame_clicked() {
    // 1. ім'я не може бути порожнім
    if (ui.lineName->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Chyba", "Zadaj meno.");
        return;
    }

    // 2. скидання стану
    score = 0;
    current = 0;
    handled = 0;
    running = true;

    // 3. кількість жолíків за рівнем
    int level = ui.comboLevel->currentIndex();
    if (level == 0) jokersLeft = 3;
    else if (level == 1) jokersLeft = 2;
    else jokersLeft = 1;

    // 4. порядок питань 0..9
    order.clear();
    for (int i = 0; i < 10; i++) {
        order.push_back(i);
    }

    // 5. перемішування, якщо стоїть галочка
    if (ui.checkRandom->isChecked()) {
        std::shuffle(order.begin(), order.end(), std::mt19937(std::random_device{}()));
    }

    // 6. що вимкнути і що ввімкнути
    ui.lineName->setEnabled(false);
    ui.comboLevel->setEnabled(false);
    ui.checkRandom->setEnabled(false);
    ui.btnNewGame->setEnabled(false);

    ui.groupOptions->setEnabled(true);
    ui.btnConfirm->setEnabled(true);
    ui.btnSkip->setEnabled(true);
    ui.btnEndGame->setEnabled(true);

    // 7. жолíки: скільки кнопок ввімкнути
    ui.btnJoker1->setEnabled(jokersLeft >= 1);
    ui.btnJoker2->setEnabled(jokersLeft >= 2);
    ui.btnJoker3->setEnabled(jokersLeft >= 3);

    // 8. рахунок і перше питання
    ui.lineScore->setText(QString::number(score, 'f', 1));
    showQuestion();
}

void cvik_qt_1::on_btnConfirm_clicked() {
    int chosen = -1;
    if (ui.radioA->isChecked()) chosen = 0;
    else if (ui.radioB->isChecked()) chosen = 1;
    else if (ui.radioC->isChecked()) chosen = 2;
    else if (ui.radioD->isChecked()) chosen = 3;

    if (chosen == -1) {
        QMessageBox::information(this, "Info", "Vyber odpoveď.");
        return;
    }

    const Question& q = questions[order[current]];
    if (chosen == q.correct) {
        score += 1;
        QMessageBox::information(this, "Výsledok", "Správne!");
    }
    else {
        score -= 1;
        QMessageBox::information(this, "Výsledok", "Nesprávne.");
    }
    handled++;
    nextQuestion();
}

void cvik_qt_1::nextQuestion() {
    ui.lineScore->setText(QString::number(score, 'f', 1));
    current++;
    if (current >= 10) {
        endGame();
    }
    else {
        showQuestion();
    }
}

void cvik_qt_1::setIdleState() {
    running = false;
    ui.btnJoker1->setEnabled(false);
    ui.btnJoker2->setEnabled(false);
    ui.btnJoker3->setEnabled(false);
    ui.groupOptions->setEnabled(false);
    ui.btnConfirm->setEnabled(false);
    ui.btnSkip->setEnabled(false);
    ui.btnEndGame->setEnabled(false);

    // те, що можна міняти перед грою
    ui.lineName->setEnabled(true);
    ui.comboLevel->setEnabled(true);
    ui.checkRandom->setEnabled(true);
    ui.btnNewGame->setEnabled(true);

    ui.labelQuestion->clear();
    ui.labelOptions->clear();
}

void cvik_qt_1::on_btnSkip_clicked() {
    score -= 0.5;
    handled++;
    nextQuestion();
}

void cvik_qt_1::useJoker() {
    const Question& q = questions[order[current]];

    // 1. знайти один неправильний варіант, який залишиться
    int keepWrong = -1;
    for (int i = 0; i < 4; i++) {
        if (i != q.correct) {
            keepWrong = i;
            break;
        }
    }

    // 2. вимкнути решту двох неправильних, показати лише 2 варіанти
    QRadioButton* radios[4] = { ui.radioA, ui.radioB, ui.radioC, ui.radioD };
    const char letters[4] = { 'A', 'B', 'C', 'D' };
    QString opts;
    for (int i = 0; i < 4; i++) {
        if (i == q.correct || i == keepWrong) {
            opts += QString(letters[i]) + ") " + q.options[i] + "\n";
        }
        else {
            radios[i]->setAutoExclusive(false);
            radios[i]->setChecked(false);
            radios[i]->setAutoExclusive(true);
            radios[i]->setEnabled(false);
        }
    }
    ui.labelOptions->setText(opts);

    // 3. жолík витрачено
    jokersLeft--;

    // 4. на це питання більше не можна, тому вимикаємо всі три
    ui.btnJoker1->setEnabled(false);
    ui.btnJoker2->setEnabled(false);
    ui.btnJoker3->setEnabled(false);
}

void cvik_qt_1::on_btnJoker1_clicked() { useJoker(); }
void cvik_qt_1::on_btnJoker2_clicked() { useJoker(); }
void cvik_qt_1::on_btnJoker3_clicked() { useJoker(); }

void cvik_qt_1::showQuestion() {
    const Question& q = questions[order[current]];

    ui.labelQuestion->setText(q.text);

    const char letters[4] = { 'A', 'B', 'C', 'D' };
    QString opts;
    for (int i = 0; i < 4; i++) {
        opts += QString(letters[i]) + ") " + q.options[i] + "\n";
    }
    ui.labelOptions->setText(opts);

    // зняти вибір з радіокнопок для нового питання
    QRadioButton* radios[4] = { ui.radioA, ui.radioB, ui.radioC, ui.radioD };
    for (int i = 0; i < 4; i++) {
        radios[i]->setAutoExclusive(false);
        radios[i]->setChecked(false);
        radios[i]->setAutoExclusive(true);
        radios[i]->setEnabled(true);
    }

    ui.btnJoker1->setEnabled(jokersLeft >= 1);
    ui.btnJoker2->setEnabled(jokersLeft >= 2);
    ui.btnJoker3->setEnabled(jokersLeft >= 3);
}

void cvik_qt_1::loadQuestions() {
    auto add = [this](const QString& text,
        const QString& a, const QString& b,
        const QString& c, const QString& d, int correct) {
            Question q;
            q.text = text;
            q.options[0] = a;
            q.options[1] = b;
            q.options[2] = c;
            q.options[3] = d;
            q.correct = correct;
            questions.push_back(q);
        };

    add("Your partner asks for your passwords and regularly checks your phone: \"I'm just caring.\"",
        "Green flag: this is what care looks like",
        "Red flag: control and lack of trust",
        "Neutral, everyone is different",
        "Green flag if done out of love",
        1);

    add("After an argument your partner says: \"I need to calm down, let's talk in an hour.\"",
        "Red flag: avoids the conversation",
        "Red flag: this is how manipulation works",
        "Green flag: self-regulates and returns to the conversation",
        "Neutral, it means nothing",
        2);

    add("A new acquaintance says in week two: \"You don't need other friends, you have me.\"",
        "Red flag: an attempt to isolate you",
        "Green flag: she values the relationship",
        "Green flag: it's sincerity",
        "Neutral, just emotions",
        0);

    add("A person admits a mistake, sincerely apologizes and explains what they will do differently.",
        "Red flag: weakness",
        "Red flag: buying time",
        "Neutral",
        "Green flag: responsibility and ability to grow",
        3);

    add("Two weeks in: expensive gifts, \"you are my destiny\", plans for a life together.",
        "Green flag: generosity and serious intentions",
        "Red flag: love bombing, too-fast intensity",
        "Green flag if it's sincere",
        "Depends on the budget",
        1);

    add("Your partner has their own friends and hobbies and supports yours too.",
        "Green flag: healthy autonomy in a couple",
        "Red flag: doesn't give you enough attention",
        "Red flag: you are not a couple",
        "Neutral, it means nothing",
        0);

    add("You mention a conversation that definitely happened. Your partner says: \"That never happened, you're making it up.\"",
        "Green flag: simply forgot",
        "Neutral, happens to everyone",
        "Red flag: gaslighting, makes you doubt your own memories",
        "Green flag: defends their position",
        2);

    add("Your partner never argues and always agrees with everything.",
        "Green flag: perfect harmony",
        "Red flag: it's always a sign of manipulation",
        "Green flag: is very emotionally mature",
        "Can be a red flag: suppressing own needs and avoiding conflict",
        3);

    add("After a hard week your partner says: \"I need an evening alone, tomorrow I'll tell you how I'm doing.\"",
        "Red flag: pushes you away",
        "Green flag: clearly states a need and promises to reconnect",
        "Red flag: any wish to be alone harms the relationship",
        "Neutral, depends on mood",
        1);

    add("Your partner sometimes feels jealous and says so honestly, but forbids and controls nothing.",
        "Red flag: jealousy is always a warning sign",
        "Green flag: jealousy proves true love",
        "Jealousy is a normal emotion; the red flag starts with control",
        "Red flag: wants to know everything about your life",
        2);
}

void cvik_qt_1::endGame() {
    // штраф 0,5 за кожне питання без відповіді і без пропуску
    // (після 10 питань handled == 10, тож штрафу немає)
    score -= 0.5 * (10 - handled);

    ui.lineScore->setText(QString::number(score, 'f', 1));
    QMessageBox::information(this, "Koniec hry",
        "Skóre: " + QString::number(score, 'f', 1));

    setIdleState();   // повернення у стан перед запуском
}

void cvik_qt_1::on_btnEndGame_clicked() {
    endGame();
}