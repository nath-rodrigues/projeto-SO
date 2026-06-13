/********************************************************************************
** Form generated from reading UI file 'janelaprincipal.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_JANELAPRINCIPAL_H
#define UI_JANELAPRINCIPAL_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_JanelaPrincipal
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QFormLayout *formLayout;
    QLabel *labelQuantum;
    QSpinBox *spinBoxQuantum;
    QLabel *labelMemoria;
    QSpinBox *spinBoxMemoria;
    QLabel *labelQuadro;
    QSpinBox *spinBoxQuadro;
    QLabel *labelPolitica;
    QComboBox *comboBoxPolitica;
    QLabel *labelAlgoritmo;
    QComboBox *comboBoxAlgoritmo;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnSelecionarCSV;
    QPushButton *btnIniciar;
    QTextEdit *textEditSaida;

    void setupUi(QMainWindow *JanelaPrincipal)
    {
        if (JanelaPrincipal->objectName().isEmpty())
            JanelaPrincipal->setObjectName("JanelaPrincipal");
        JanelaPrincipal->resize(650, 550);
        centralwidget = new QWidget(JanelaPrincipal);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        labelQuantum = new QLabel(centralwidget);
        labelQuantum->setObjectName("labelQuantum");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, labelQuantum);

        spinBoxQuantum = new QSpinBox(centralwidget);
        spinBoxQuantum->setObjectName("spinBoxQuantum");
        spinBoxQuantum->setValue(2);

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, spinBoxQuantum);

        labelMemoria = new QLabel(centralwidget);
        labelMemoria->setObjectName("labelMemoria");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, labelMemoria);

        spinBoxMemoria = new QSpinBox(centralwidget);
        spinBoxMemoria->setObjectName("spinBoxMemoria");
        spinBoxMemoria->setMaximum(16384);
        spinBoxMemoria->setValue(256);

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, spinBoxMemoria);

        labelQuadro = new QLabel(centralwidget);
        labelQuadro->setObjectName("labelQuadro");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, labelQuadro);

        spinBoxQuadro = new QSpinBox(centralwidget);
        spinBoxQuadro->setObjectName("spinBoxQuadro");
        spinBoxQuadro->setValue(4);

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, spinBoxQuadro);

        labelPolitica = new QLabel(centralwidget);
        labelPolitica->setObjectName("labelPolitica");

        formLayout->setWidget(3, QFormLayout::ItemRole::LabelRole, labelPolitica);

        comboBoxPolitica = new QComboBox(centralwidget);
        comboBoxPolitica->addItem(QString());
        comboBoxPolitica->addItem(QString());
        comboBoxPolitica->addItem(QString());
        comboBoxPolitica->setObjectName("comboBoxPolitica");

        formLayout->setWidget(3, QFormLayout::ItemRole::FieldRole, comboBoxPolitica);

        labelAlgoritmo = new QLabel(centralwidget);
        labelAlgoritmo->setObjectName("labelAlgoritmo");

        formLayout->setWidget(4, QFormLayout::ItemRole::LabelRole, labelAlgoritmo);

        comboBoxAlgoritmo = new QComboBox(centralwidget);
        comboBoxAlgoritmo->addItem(QString());
        comboBoxAlgoritmo->addItem(QString());
        comboBoxAlgoritmo->addItem(QString());
        comboBoxAlgoritmo->setObjectName("comboBoxAlgoritmo");

        formLayout->setWidget(4, QFormLayout::ItemRole::FieldRole, comboBoxAlgoritmo);


        verticalLayout->addLayout(formLayout);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        btnSelecionarCSV = new QPushButton(centralwidget);
        btnSelecionarCSV->setObjectName("btnSelecionarCSV");

        horizontalLayout->addWidget(btnSelecionarCSV);

        btnIniciar = new QPushButton(centralwidget);
        btnIniciar->setObjectName("btnIniciar");

        horizontalLayout->addWidget(btnIniciar);


        verticalLayout->addLayout(horizontalLayout);

        textEditSaida = new QTextEdit(centralwidget);
        textEditSaida->setObjectName("textEditSaida");
        textEditSaida->setReadOnly(true);
        QFont font;
        font.setFamilies({QString::fromUtf8("Consolas")});
        font.setPointSize(10);
        textEditSaida->setFont(font);

        verticalLayout->addWidget(textEditSaida);

        JanelaPrincipal->setCentralWidget(centralwidget);

        retranslateUi(JanelaPrincipal);

        QMetaObject::connectSlotsByName(JanelaPrincipal);
    } // setupUi

    void retranslateUi(QMainWindow *JanelaPrincipal)
    {
        JanelaPrincipal->setWindowTitle(QCoreApplication::translate("JanelaPrincipal", "Simulador de Sistemas Operacionais", nullptr));
        labelQuantum->setText(QCoreApplication::translate("JanelaPrincipal", "Quantum (Para Round-Robin):", nullptr));
        labelMemoria->setText(QCoreApplication::translate("JanelaPrincipal", "Mem\303\263ria F\303\255sica Total (MB):", nullptr));
        labelQuadro->setText(QCoreApplication::translate("JanelaPrincipal", "Tamanho do Quadro/P\303\241gina (MB):", nullptr));
        labelPolitica->setText(QCoreApplication::translate("JanelaPrincipal", "Pol\303\255tica de Substitui\303\247\303\243o de P\303\241ginas:", nullptr));
        comboBoxPolitica->setItemText(0, QCoreApplication::translate("JanelaPrincipal", "LRU", nullptr));
        comboBoxPolitica->setItemText(1, QCoreApplication::translate("JanelaPrincipal", "FIFO", nullptr));
        comboBoxPolitica->setItemText(2, QCoreApplication::translate("JanelaPrincipal", "\303\223TIMO", nullptr));

        labelAlgoritmo->setText(QCoreApplication::translate("JanelaPrincipal", "Algoritmo de Escalonamento:", nullptr));
        comboBoxAlgoritmo->setItemText(0, QCoreApplication::translate("JanelaPrincipal", "Round-Robin", nullptr));
        comboBoxAlgoritmo->setItemText(1, QCoreApplication::translate("JanelaPrincipal", "SJF Preemptivo", nullptr));
        comboBoxAlgoritmo->setItemText(2, QCoreApplication::translate("JanelaPrincipal", "Prioridade Preemptiva", nullptr));

        btnSelecionarCSV->setText(QCoreApplication::translate("JanelaPrincipal", "1. Selecionar Arquivo CSV...", nullptr));
        btnIniciar->setText(QCoreApplication::translate("JanelaPrincipal", "2. INICIAR SIMULA\303\207\303\203O", nullptr));
        btnIniciar->setStyleSheet(QCoreApplication::translate("JanelaPrincipal", "font-weight: bold; background-color: #0078D7; color: white; padding: 5px;", nullptr));
        textEditSaida->setHtml(QCoreApplication::translate("JanelaPrincipal", "<html><head/><body><p>Aguardando inicializa\303\247\303\243o...</p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class JanelaPrincipal: public Ui_JanelaPrincipal {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_JANELAPRINCIPAL_H
