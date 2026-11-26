/********************************************************************************
** Form generated from reading UI file 'cvik_qt_1.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CVIK_QT_1_H
#define UI_CVIK_QT_1_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_cvik_qt_1Class
{
public:
    QWidget *centralWidget;
    QVBoxLayout *verticalLayout_2;
    QGroupBox *groupBox;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *lineName;
    QLabel *label_2;
    QLineEdit *lineScore;
    QLabel *label_3;
    QComboBox *comboLevel;
    QCheckBox *checkRandom;
    QPushButton *btnNewGame;
    QPushButton *btnEndGame;
    QGroupBox *groupBox_2;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnJoker1;
    QPushButton *btnJoker2;
    QPushButton *btnJoker3;
    QSpacerItem *horizontalSpacer_2;
    QGroupBox *groupBox_3;
    QVBoxLayout *verticalLayout;
    QLabel *labelQuestion;
    QLabel *labelOptions;
    QGroupBox *groupOptions;
    QHBoxLayout *horizontalLayout_3;
    QRadioButton *radioA;
    QRadioButton *radioB;
    QRadioButton *radioC;
    QRadioButton *radioD;
    QGroupBox *groupBox_5;
    QHBoxLayout *horizontalLayout_4;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *btnConfirm;
    QPushButton *btnSkip;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *cvik_qt_1Class)
    {
        if (cvik_qt_1Class->objectName().isEmpty())
            cvik_qt_1Class->setObjectName("cvik_qt_1Class");
        cvik_qt_1Class->resize(768, 609);
        centralWidget = new QWidget(cvik_qt_1Class);
        centralWidget->setObjectName("centralWidget");
        verticalLayout_2 = new QVBoxLayout(centralWidget);
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setContentsMargins(11, 11, 11, 11);
        verticalLayout_2->setObjectName("verticalLayout_2");
        groupBox = new QGroupBox(centralWidget);
        groupBox->setObjectName("groupBox");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(groupBox->sizePolicy().hasHeightForWidth());
        groupBox->setSizePolicy(sizePolicy);
        horizontalLayout = new QHBoxLayout(groupBox);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(groupBox);
        label->setObjectName("label");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy1);

        horizontalLayout->addWidget(label);

        lineName = new QLineEdit(groupBox);
        lineName->setObjectName("lineName");

        horizontalLayout->addWidget(lineName);

        label_2 = new QLabel(groupBox);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        lineScore = new QLineEdit(groupBox);
        lineScore->setObjectName("lineScore");
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(lineScore->sizePolicy().hasHeightForWidth());
        lineScore->setSizePolicy(sizePolicy2);
        lineScore->setMinimumSize(QSize(0, 0));
        lineScore->setMaximumSize(QSize(60, 16777215));
        lineScore->setReadOnly(true);

        horizontalLayout->addWidget(lineScore);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName("label_3");
        sizePolicy1.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy1);

        horizontalLayout->addWidget(label_3);

        comboLevel = new QComboBox(groupBox);
        comboLevel->addItem(QString());
        comboLevel->addItem(QString());
        comboLevel->addItem(QString());
        comboLevel->setObjectName("comboLevel");
        sizePolicy2.setHeightForWidth(comboLevel->sizePolicy().hasHeightForWidth());
        comboLevel->setSizePolicy(sizePolicy2);

        horizontalLayout->addWidget(comboLevel);

        checkRandom = new QCheckBox(groupBox);
        checkRandom->setObjectName("checkRandom");

        horizontalLayout->addWidget(checkRandom);

        btnNewGame = new QPushButton(groupBox);
        btnNewGame->setObjectName("btnNewGame");

        horizontalLayout->addWidget(btnNewGame);

        btnEndGame = new QPushButton(groupBox);
        btnEndGame->setObjectName("btnEndGame");

        horizontalLayout->addWidget(btnEndGame);


        verticalLayout_2->addWidget(groupBox);

        groupBox_2 = new QGroupBox(centralWidget);
        groupBox_2->setObjectName("groupBox_2");
        horizontalLayout_2 = new QHBoxLayout(groupBox_2);
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalSpacer = new QSpacerItem(228, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        btnJoker1 = new QPushButton(groupBox_2);
        btnJoker1->setObjectName("btnJoker1");
        btnJoker1->setEnabled(false);

        horizontalLayout_2->addWidget(btnJoker1);

        btnJoker2 = new QPushButton(groupBox_2);
        btnJoker2->setObjectName("btnJoker2");
        btnJoker2->setEnabled(false);

        horizontalLayout_2->addWidget(btnJoker2);

        btnJoker3 = new QPushButton(groupBox_2);
        btnJoker3->setObjectName("btnJoker3");
        btnJoker3->setEnabled(false);

        horizontalLayout_2->addWidget(btnJoker3);

        horizontalSpacer_2 = new QSpacerItem(228, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);


        verticalLayout_2->addWidget(groupBox_2);

        groupBox_3 = new QGroupBox(centralWidget);
        groupBox_3->setObjectName("groupBox_3");
        sizePolicy.setHeightForWidth(groupBox_3->sizePolicy().hasHeightForWidth());
        groupBox_3->setSizePolicy(sizePolicy);
        groupBox_3->setMinimumSize(QSize(0, 200));
        verticalLayout = new QVBoxLayout(groupBox_3);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName("verticalLayout");
        labelQuestion = new QLabel(groupBox_3);
        labelQuestion->setObjectName("labelQuestion");
        QSizePolicy sizePolicy3(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Preferred);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(labelQuestion->sizePolicy().hasHeightForWidth());
        labelQuestion->setSizePolicy(sizePolicy3);
        labelQuestion->setFrameShape(QFrame::Shape::Box);
        labelQuestion->setWordWrap(true);

        verticalLayout->addWidget(labelQuestion);

        labelOptions = new QLabel(groupBox_3);
        labelOptions->setObjectName("labelOptions");
        labelOptions->setFrameShape(QFrame::Shape::Box);
        labelOptions->setWordWrap(true);

        verticalLayout->addWidget(labelOptions);


        verticalLayout_2->addWidget(groupBox_3);

        groupOptions = new QGroupBox(centralWidget);
        groupOptions->setObjectName("groupOptions");
        horizontalLayout_3 = new QHBoxLayout(groupOptions);
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        radioA = new QRadioButton(groupOptions);
        radioA->setObjectName("radioA");

        horizontalLayout_3->addWidget(radioA);

        radioB = new QRadioButton(groupOptions);
        radioB->setObjectName("radioB");

        horizontalLayout_3->addWidget(radioB);

        radioC = new QRadioButton(groupOptions);
        radioC->setObjectName("radioC");

        horizontalLayout_3->addWidget(radioC);

        radioD = new QRadioButton(groupOptions);
        radioD->setObjectName("radioD");

        horizontalLayout_3->addWidget(radioD);


        verticalLayout_2->addWidget(groupOptions);

        groupBox_5 = new QGroupBox(centralWidget);
        groupBox_5->setObjectName("groupBox_5");
        horizontalLayout_4 = new QHBoxLayout(groupBox_5);
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        horizontalSpacer_3 = new QSpacerItem(199, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_3);

        btnConfirm = new QPushButton(groupBox_5);
        btnConfirm->setObjectName("btnConfirm");
        btnConfirm->setEnabled(false);

        horizontalLayout_4->addWidget(btnConfirm);

        btnSkip = new QPushButton(groupBox_5);
        btnSkip->setObjectName("btnSkip");
        btnSkip->setEnabled(false);

        horizontalLayout_4->addWidget(btnSkip);


        verticalLayout_2->addWidget(groupBox_5);

        cvik_qt_1Class->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(cvik_qt_1Class);
        menuBar->setObjectName("menuBar");
        menuBar->setGeometry(QRect(0, 0, 768, 21));
        cvik_qt_1Class->setMenuBar(menuBar);
        mainToolBar = new QToolBar(cvik_qt_1Class);
        mainToolBar->setObjectName("mainToolBar");
        cvik_qt_1Class->addToolBar(Qt::ToolBarArea::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(cvik_qt_1Class);
        statusBar->setObjectName("statusBar");
        cvik_qt_1Class->setStatusBar(statusBar);

        retranslateUi(cvik_qt_1Class);

        QMetaObject::connectSlotsByName(cvik_qt_1Class);
    } // setupUi

    void retranslateUi(QMainWindow *cvik_qt_1Class)
    {
        cvik_qt_1Class->setWindowTitle(QCoreApplication::translate("cvik_qt_1Class", "cvik_qt_1", nullptr));
        groupBox->setTitle(QString());
        label->setText(QCoreApplication::translate("cvik_qt_1Class", "Meno:", nullptr));
        label_2->setText(QCoreApplication::translate("cvik_qt_1Class", "Skore:", nullptr));
        lineScore->setText(QCoreApplication::translate("cvik_qt_1Class", "0,0", nullptr));
        label_3->setText(QCoreApplication::translate("cvik_qt_1Class", "Uroven:", nullptr));
        comboLevel->setItemText(0, QCoreApplication::translate("cvik_qt_1Class", "Lahka", nullptr));
        comboLevel->setItemText(1, QCoreApplication::translate("cvik_qt_1Class", "Stredna", nullptr));
        comboLevel->setItemText(2, QCoreApplication::translate("cvik_qt_1Class", "Tazka", nullptr));

        checkRandom->setText(QCoreApplication::translate("cvik_qt_1Class", "Nahodne", nullptr));
        btnNewGame->setText(QCoreApplication::translate("cvik_qt_1Class", "Nova hra", nullptr));
        btnEndGame->setText(QCoreApplication::translate("cvik_qt_1Class", "Ukocit hru", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("cvik_qt_1Class", "Zoliky", nullptr));
        btnJoker1->setText(QCoreApplication::translate("cvik_qt_1Class", "50:50", nullptr));
        btnJoker2->setText(QCoreApplication::translate("cvik_qt_1Class", "50:50", nullptr));
        btnJoker3->setText(QCoreApplication::translate("cvik_qt_1Class", "50:50", nullptr));
        groupBox_3->setTitle(QCoreApplication::translate("cvik_qt_1Class", "Ot\303\241zka", nullptr));
        labelQuestion->setText(QString());
        labelOptions->setText(QString());
        groupOptions->setTitle(QCoreApplication::translate("cvik_qt_1Class", "Mo\305\276nosti", nullptr));
        radioA->setText(QCoreApplication::translate("cvik_qt_1Class", "A", nullptr));
        radioB->setText(QCoreApplication::translate("cvik_qt_1Class", "B", nullptr));
        radioC->setText(QCoreApplication::translate("cvik_qt_1Class", "C", nullptr));
        radioD->setText(QCoreApplication::translate("cvik_qt_1Class", "D", nullptr));
        groupBox_5->setTitle(QString());
        btnConfirm->setText(QCoreApplication::translate("cvik_qt_1Class", "Potvrdi\305\245", nullptr));
        btnSkip->setText(QCoreApplication::translate("cvik_qt_1Class", "Presko\304\215i\305\245", nullptr));
    } // retranslateUi

};

namespace Ui {
    class cvik_qt_1Class: public Ui_cvik_qt_1Class {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CVIK_QT_1_H
