#ifndef ESCALONADOR_H
#define ESCALONADOR_H

#include "process.h"
#include "memorymanager.h"
#include <vector>
#include <string>

// Implementa os três algoritmos de escalonamento de processos simulados pela
// aplicação: Round-Robin, SJF Preemptivo e Prioridade Preemptiva. Cada método
// roda a simulação completa (integrando com o GerenciadorMemoria a cada
// unidade de tempo executada) e devolve um relatório textual com as métricas.
class Escalonador {
public:
    static std::string executar_round_robin(std::vector<Processo>& processos, GerenciadorMemoria& memoria, int quantum);
    static std::string executar_sjf_preemptivo(std::vector<Processo>& processos, GerenciadorMemoria& memoria);
    static std::string executar_prioridade_preemptiva(std::vector<Processo>& processos, GerenciadorMemoria& memoria);

private:
    // Monta o relatório final com a linha do tempo de execução, métricas por
    // processo e métricas globais (médias e total de faltas de página)
    static std::string gerar_relatorio_metricas(const std::vector<Processo>& processos, int total_faltas_pagina, const std::vector<std::string>& linha_tempo);
};

#endif // ESCALONADOR_H
