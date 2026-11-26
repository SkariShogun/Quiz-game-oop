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

    // 1 (správne B)
    add("Partner žiada vaše heslá a pravidelne kontroluje telefón: „Len sa o teba starám.“\n"
        "Partner demands your passwords and regularly checks your phone: \"I'm just caring.\"",
        "Green flag: takto vyzerá starostlivosť / Green flag: this is what care looks like",
        "Red flag: kontrola a nedostatok dôvery / Red flag: control and lack of trust",
        "Neutrálne, každý je iný / Neutral, everyone is different",
        "Green flag, ak to robí z lásky / Green flag if done out of love",
        1);

    // 2 (správne C)
    add("Po hádke partner povie: „Potrebujem sa upokojiť, porozprávajme sa o hodinu.“\n"
        "After an argument your partner says: \"I need to calm down, let's talk in an hour.\"",
        "Red flag: vyhýba sa rozhovoru / Red flag: avoids the conversation",
        "Red flag: takto sa manipuluje / Red flag: this is how manipulation works",
        "Green flag: vie sa upokojiť a vráti sa k rozhovoru / Green flag: self-regulates and returns to the conversation",
        "Neutrálne, nič to neznamená / Neutral, it means nothing",
        2);

    // 3 (správne A)
    add("Nová známa v druhom týždni povie: „Nepotrebuješ iných kamarátov, máš mňa.“\n"
        "A new acquaintance says in week two: \"You don't need other friends, you have me.\"",
        "Red flag: pokus o izoláciu / Red flag: an attempt to isolate you",
        "Green flag: záleží jej na vzťahu s tebou / Green flag: she values the relationship",
        "Green flag: je to úprimnosť / Green flag: it's sincerity",
        "Neutrálne, sú to len emócie / Neutral, just emotions",
        0);

    // 4 (správne D)
    add("Človek prizná chybu, úprimne sa ospravedlní a vysvetlí, čo urobí inak.\n"
        "A person admits a mistake, sincerely apologizes and explains what they will do differently.",
        "Red flag: slabosť / Red flag: weakness",
        "Red flag: hrá o čas / Red flag: buying time",
        "Neutrálne / Neutral",
        "Green flag: zodpovednosť a schopnosť rásť / Green flag: responsibility and ability to grow",
        3);

    // 5 (správne B)
    add("Po dvoch týždňoch známosti: drahé darčeky, „si môj osud“, plány na spoločný život.\n"
        "Two weeks in: expensive gifts, \"you are my destiny\", plans for a life together.",
        "Green flag: štedrosť a vážne úmysly / Green flag: generosity and serious intentions",
        "Red flag: love bombing, príliš rýchla intenzita / Red flag: love bombing, too-fast intensity",
        "Green flag, ak je to úprimné / Green flag if it's sincere",
        "Závisí od rozpočtu / Depends on the budget",
        1);

    // 6 (správne A)
    add("Partner má vlastných priateľov a záľuby a podporuje aj tie vaše.\n"
        "Your partner has their own friends and hobbies and supports yours too.",
        "Green flag: zdravá samostatnosť vo dvojici / Green flag: healthy autonomy in a couple",
        "Red flag: nevenuje vám dosť pozornosti / Red flag: doesn't give you enough attention",
        "Red flag: nie ste pár / Red flag: you are not a couple",
        "Neutrálne, nič to neznamená / Neutral, it means nothing",
        0);

    // 7 (správne C)
    add("Pripomeniete rozhovor, ktorý určite bol. Partner odpovie: „To sa nestalo, vymýšľaš si.“\n"
        "You mention a conversation that definitely happened. Your partner says: \"That never happened, you're making it up.\"",
        "Green flag: len zabudol / Green flag: simply forgot",
        "Neutrálne, stáva sa to každému / Neutral, happens to everyone",
        "Red flag: gaslighting, nútí vás pochybovať o vlastných spomienkach / Red flag: gaslighting, makes you doubt your own memories",
        "Green flag: bráni svoj postoj / Green flag: defends their position",
        2);

    // 8 (správne D)
    add("Partner sa nikdy nehádá a vždy so všetkým súhlasí.\n"
        "Your partner never argues and always agrees with everything.",
        "Green flag: dokonalá harmónia / Green flag: perfect harmony",
        "Red flag: vždy je to znak manipulácie / Red flag: it's always a sign of manipulation",
        "Green flag: je veľmi emocionálne zrelý / Green flag: is very emotionally mature",
        "Môže byť red flag: potláčanie vlastných potrieb a vyhýbanie sa konfliktom / Can be a red flag: suppressing own needs and avoiding conflict",
        3);

    // 9 (správne B)
    add("Po ťažkom týždni partner povie: „Potrebujem večer osamote, zajtra ti poviem, ako sa mám.“\n"
        "After a hard week your partner says: \"I need an evening alone, tomorrow I'll tell you how I'm doing.\"",
        "Red flag: odháňa vás / Red flag: pushes you away",
        "Green flag: jasne povie, čo potrebuje, a sľúbi, že sa ozve / Green flag: clearly states a need and promises to reconnect",
        "Red flag: každá túžba byť sám škodí vzťahu / Red flag: any wish to be alone harms the relationship",
        "Neutrálne, závisí od nálady / Neutral, depends on mood",
        1);

    // 10 (správne C)
    add("Partner občas žiarli a úprimne to povie, ale nič nezakazuje ani nekontroluje.\n"
        "Your partner sometimes feels jealous and says so honestly, but forbids and controls nothing.",
        "Red flag: žiarlivosť je vždy varovný signál / Red flag: jealousy is always a warning sign",
        "Green flag: žiarlivosť dokazuje skutočnú lásku / Green flag: jealousy proves true love",
        "Žiarlivosť je normálna emócia, red flag začína pri kontrole / Jealousy is a normal emotion, the red flag starts with control",
        "Red flag: chce vedieť všetko o vašom živote / Red flag: wants to know everything about your life",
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