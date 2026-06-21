#ifndef JANELAPRINCIPAL_H
#define JANELAPRINCIPAL_H

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui { class JanelaPrincipal; }
QT_END_NAMESPACE

// Janela principal da aplicação: reúne os controles de configuração da
// simulação (CSV, quantum, memória, política, algoritmo) e exibe o
// relatório de saída gerado pelo Escalonador
class JanelaPrincipal : public QMainWindow
{
    Q_OBJECT

public:
    JanelaPrincipal(QWidget *parent = nullptr);
    ~JanelaPrincipal();

private slots:
    void on_btnSelecionarCSV_clicked();              // Abre o diálogo para escolher o arquivo CSV de processos
    void on_btnIniciar_clicked();                     // Executa a simulação com os parâmetros configurados
    void on_spinBoxMemoria_valueChanged(int valor);   // Atualiza a caixa de memória virtual sempre que a memória física é alterada

private:
    Ui::JanelaPrincipal *ui;
    QString m_caminhoArquivoCSV;  // Caminho do arquivo CSV selecionado pelo usuário
};

#endif // JANELAPRINCIPAL_H
