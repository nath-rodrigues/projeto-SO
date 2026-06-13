#include "janelaprincipal.h"
#include "ui_janelaprincipal.h"
#include "process.h"
#include "memorymanager.h"
#include "scheduler.h"

#include <QFileDialog>
#include <QMessageBox>
#include <fstream>
#include <sstream>

std::vector<Process> read_csv(const std::string& filename, int page_size) {
    std::vector<Process> processes;
    std::ifstream file(filename);
    if (!file.is_open()) return processes;

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        if(line.empty()) continue;
        std::stringstream ss(line);
        std::string cell;
        Process p;

        std::getline(ss, p.id, ',');
        std::getline(ss, cell, ','); p.arrival_time = std::stoi(cell);
        std::getline(ss, cell, ','); p.burst_time = std::stoi(cell);
        std::getline(ss, cell, ','); p.priority = std::stoi(cell);
        std::getline(ss, cell, ','); p.memory_size_mb = std::stoi(cell);

        p.pages_count = (p.memory_size_mb + page_size - 1) / page_size;
        for (int i = 0; i < p.burst_time * 2; ++i) {
            p.page_requests.push_back(i % p.pages_count);
        }
        processes.push_back(p);
    }
    return processes;
}

JanelaPrincipal::JanelaPrincipal(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::JanelaPrincipal)
{
    ui->setupUi(this);
}

JanelaPrincipal::~JanelaPrincipal()
{
    delete ui;
}

void JanelaPrincipal::on_btnSelecionarCSV_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Selecionar Ficheiro de Processos", "", "Ficheiros CSV (*.csv)");

    if (!fileName.isEmpty()) {
        m_caminhoArquivoCSV = fileName;
        ui->textEditSaida->append("✅ Ficheiro carregado: " + fileName);
    }
}

void JanelaPrincipal::on_btnIniciar_clicked()
{
    if (m_caminhoArquivoCSV.isEmpty()) {
        QMessageBox::warning(this, "Atenção", "Por favor, selecione o ficheiro CSV antes de iniciar.");
        return;
    }

    int quantum = ui->spinBoxQuantum->value();
    int memFisica = ui->spinBoxMemoria->value();
    int tamPagina = ui->spinBoxQuadro->value();
    int memVirtual = memFisica * 2;

    std::string politica = ui->comboBoxPolitica->currentText().toStdString();
    QString algoritmo = ui->comboBoxAlgoritmo->currentText();

    std::vector<Process> processes = read_csv(m_caminhoArquivoCSV.toStdString(), tamPagina);
    if (processes.empty()) {
        QMessageBox::critical(this, "Erro", "O ficheiro CSV está vazio ou formatado incorretamente.");
        return;
    }

    ui->textEditSaida->clear();
    ui->textEditSaida->append(QString("A iniciar simulação com Política: %1 | Algoritmo: %2").arg(politica.c_str()).arg(algoritmo));

    MemoryManager mem_manager(memFisica, memVirtual, tamPagina, politica);
    std::string resultado = "";

    if (algoritmo.contains("Round", Qt::CaseInsensitive)) {
        resultado = Scheduler::run_round_robin(processes, mem_manager, quantum);
    }
    else if (algoritmo.contains("SJF", Qt::CaseInsensitive)) {
        resultado = Scheduler::run_sjf_preemptive(processes, mem_manager);
    }
    else if (algoritmo.contains("Prioridade", Qt::CaseInsensitive)) {
        resultado = Scheduler::run_priority_preemptive(processes, mem_manager);
    }

    ui->textEditSaida->append(QString::fromStdString(resultado));
}
