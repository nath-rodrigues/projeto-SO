#include "janelaprincipal.h"
#include "ui_janelaprincipal.h"
#include "process.h"
#include "memorymanager.h"
#include "scheduler.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <fstream>
#include <sstream>

// Lê o arquivo CSV de processos e monta o vetor de processos da simulação.
// Cada linha do CSV (id, tempo de chegada, tempo de execução, prioridade e
// memória necessária) é convertida em um Processo. Também é calculada, para
// cada processo, a quantidade de páginas que ele ocupa (com base no tamanho
// de página informado) e uma sequência simulada de acessos a páginas, usada
// depois pelo GerenciadorMemoria.
std::vector<Processo> ler_csv(const std::string& nome_arquivo, int tamanho_pagina) {
    std::vector<Processo> processos;
    std::ifstream arquivo(nome_arquivo);
    if (!arquivo.is_open()) return processos;

    std::string linha;
    std::getline(arquivo, linha); // descarta a linha de cabeçalho do CSV

    while (std::getline(arquivo, linha)) {
        if (linha.empty()) continue;
        std::stringstream ss(linha);
        std::string celula;
        Processo p;

        std::getline(ss, p.id, ',');
        std::getline(ss, celula, ','); p.tempo_chegada = std::stoi(celula);
        std::getline(ss, celula, ','); p.tempo_execucao = std::stoi(celula);
        std::getline(ss, celula, ','); p.prioridade = std::stoi(celula);
        std::getline(ss, celula, ','); p.memoria_necessaria_mb = std::stoi(celula);

        // Calcula quantas páginas o processo ocupa, arredondando para cima
        p.quantidade_paginas = (p.memoria_necessaria_mb + tamanho_pagina - 1) / tamanho_pagina;
        // Gera uma sequência de acessos às páginas, percorrendo-as ciclicamente
        for (int i = 0; i < p.tempo_execucao * 2; ++i) {
            p.solicitacoes_paginas.push_back(i % p.quantidade_paginas);
        }
        processos.push_back(p);
    }
    return processos;
}

JanelaPrincipal::JanelaPrincipal(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::JanelaPrincipal)
{
    ui->setupUi(this);
    // Exibe, já na abertura da janela, a memória virtual correspondente ao
    // valor padrão da memória física (256 MB -> 512 MB de memória virtual)
    ui->lineEditMemoriaVirtual->setText(QString::number(ui->spinBoxMemoria->value() * 2));
}

JanelaPrincipal::~JanelaPrincipal()
{
    delete ui;
}

// Abre o seletor de arquivos para o usuário escolher o CSV com a lista de processos
void JanelaPrincipal::on_btnSelecionarCSV_clicked()
{
    QString nomeArquivo = QFileDialog::getOpenFileName(this, "Selecionar Ficheiro de Processos", "", "Ficheiros CSV (*.csv)");

    if (!nomeArquivo.isEmpty()) {
        m_caminhoArquivoCSV = nomeArquivo;
        ui->textEditSaida->append("✅ Ficheiro carregado: " + nomeArquivo);
    }
}

// Sempre que o valor da memória física é alterado pelo usuário, recalcula e
// exibe na hora a memória virtual correspondente.
// Regra adotada no projeto: memória virtual = 2 x memória física.
void JanelaPrincipal::on_spinBoxMemoria_valueChanged(int valor)
{
    int memoriaVirtual = valor * 2;
    ui->lineEditMemoriaVirtual->setText(QString::number(memoriaVirtual));
}

// Lê os parâmetros configurados na interface, carrega os processos do CSV
// selecionado e executa o algoritmo de escalonamento escolhido, exibindo o
// relatório de métricas resultante na caixa de texto de saída.
void JanelaPrincipal::on_btnIniciar_clicked()
{
    if (m_caminhoArquivoCSV.isEmpty()) {
        QMessageBox::warning(this, "Atenção", "Por favor, selecione o ficheiro CSV antes de iniciar.");
        return;
    }

    int quantum   = ui->spinBoxQuantum->value();
    int memFisica = ui->spinBoxMemoria->value();
    int tamPagina = ui->spinBoxQuadro->value();
    int memVirtual = memFisica * 2; // Mesma regra usada na caixa de memória virtual da interface

    std::string politica = ui->comboBoxPolitica->currentText().toStdString();
    QString algoritmo = ui->comboBoxAlgoritmo->currentText();

    std::vector<Processo> processos = ler_csv(m_caminhoArquivoCSV.toStdString(), tamPagina);
    if (processos.empty()) {
        QMessageBox::critical(this, "Erro", "O ficheiro CSV está vazio ou formatado incorretamente.");
        return;
    }

    ui->textEditSaida->clear();
    ui->textEditSaida->append(QString("A iniciar simulação com Política: %1 | Algoritmo: %2").arg(politica.c_str()).arg(algoritmo));

    GerenciadorMemoria gerenciadorMemoria(memFisica, memVirtual, tamPagina, politica);
    std::string resultado = "";

    // Seleciona o algoritmo de escalonamento de acordo com o texto escolhido na interface
    if (algoritmo.contains("Round", Qt::CaseInsensitive)) {
        resultado = Escalonador::executar_round_robin(processos, gerenciadorMemoria, quantum);
    }
    else if (algoritmo.contains("SJF", Qt::CaseInsensitive)) {
        resultado = Escalonador::executar_sjf_preemptivo(processos, gerenciadorMemoria);
    }
    else if (algoritmo.contains("Prioridade", Qt::CaseInsensitive)) {
        resultado = Escalonador::executar_prioridade_preemptiva(processos, gerenciadorMemoria);
    }

    ui->textEditSaida->append(QString::fromStdString(resultado));
    m_simulacaoExecutada = true;
}

// Exporta o conteúdo do relatório exibido na caixa de texto de saída para um
// arquivo .txt escolhido pelo usuário. Reaproveita exatamente o texto
// mostrado em tela (cabeçalho da simulação + relatório de métricas), para
// que o arquivo exportado seja fiel ao que foi visualizado na interface.
void JanelaPrincipal::on_btnExportarTXT_clicked()
{
    if (!m_simulacaoExecutada || ui->textEditSaida->toPlainText().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Atenção", "Execute uma simulação antes de exportar o relatório.");
        return;
    }

    QString nomeSugerido = QString("relatorio_simulacao_%1.txt")
                                .arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss"));

    QString caminhoArquivo = QFileDialog::getSaveFileName(
        this, "Exportar Relatório", nomeSugerido, "Ficheiros de Texto (*.txt)");

    if (caminhoArquivo.isEmpty()) {
        return; // Usuário cancelou a exportação
    }
    if (!caminhoArquivo.endsWith(".txt", Qt::CaseInsensitive)) {
        caminhoArquivo += ".txt";
    }

    QFile arquivo(caminhoArquivo);
    if (!arquivo.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Erro", "Não foi possível criar o ficheiro:\n" + caminhoArquivo);
        return;
    }

    QTextStream saida(&arquivo);
    saida << ui->textEditSaida->toPlainText();
    arquivo.close();

    QMessageBox::information(this, "Sucesso", "Relatório exportado com sucesso para:\n" + caminhoArquivo);
}
