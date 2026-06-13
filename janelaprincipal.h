#ifndef JANELAPRINCIPAL_H
#define JANELAPRINCIPAL_H

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui { class JanelaPrincipal; }
QT_END_NAMESPACE

class JanelaPrincipal : public QMainWindow
{
    Q_OBJECT

public:
    JanelaPrincipal(QWidget *parent = nullptr);
    ~JanelaPrincipal();

private slots:
    void on_btnSelecionarCSV_clicked();
    void on_btnIniciar_clicked();

private:
    Ui::JanelaPrincipal *ui;
    QString m_caminhoArquivoCSV;
};

#endif // JANELAPRINCIPAL_H
