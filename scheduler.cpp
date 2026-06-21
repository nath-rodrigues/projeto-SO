#include "scheduler.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

// Função auxiliar que reinicia completamente o estado de cada processo antes
// de iniciar uma nova simulação (necessário porque o mesmo vetor de processos
// é reaproveitado quando o usuário troca de algoritmo e roda de novo)
static void reiniciar_processos(std::vector<Processo>& processos) {
    for (auto& p : processos) {
        p.tempo_restante      = p.tempo_execucao;
        p.tempo_espera        = 0;
        p.tempo_resposta      = -1;  // -1 = ainda não recebeu CPU
        p.tempo_conclusao     = 0;
        p.tempo_inicio        = -1;
        p.indice_pagina_atual = 0;
    }
}

// Gera o relatório final de desempenho: linha do tempo de execução, métricas
// individuais por processo (espera, resposta, turnaround) e métricas globais
// (médias e total de faltas de página)
std::string Escalonador::gerar_relatorio_metricas(const std::vector<Processo>& processos, int total_faltas_pagina, const std::vector<std::string>& linha_tempo) {
    std::stringstream ss;
    double soma_espera = 0;
    double soma_resposta = 0;
    int n = processos.size();

    ss << "==================================================\n";
    ss << "             RELATÓRIO DE DESEMPENHO              \n";
    ss << "==================================================\n";

    ss << "Linha do Tempo de Execução:\n| ";
    for (size_t i = 0; i < linha_tempo.size(); ++i) {
        ss << linha_tempo[i] << " | ";
        if ((i + 1) % 15 == 0 && i != linha_tempo.size() - 1) ss << "\n| ";
    }
    ss << "\n\nMétricas por Processo:\n";

    for (const auto& p : processos) {
        int turnaround = p.tempo_conclusao - p.tempo_chegada;
        soma_espera   += p.tempo_espera;
        soma_resposta += p.tempo_resposta;

        ss << "Processo " << p.id
           << " | Espera: "     << p.tempo_espera
           << " | Resposta: "   << p.tempo_resposta
           << " | Turnaround: " << turnaround << "\n";
    }

    ss << "\nMétricas Globais:\n";
    ss << "Tempo Médio de Espera: "   << (soma_espera   / n) << " u.t.\n";
    ss << "Tempo Médio de Resposta: " << (soma_resposta / n) << " u.t.\n";
    ss << "Total de Faltas de Página (Page Faults): " << total_faltas_pagina << "\n";
    ss << "==================================================\n";

    return ss.str();
}

// Algoritmo Round-Robin: cada processo pronto recebe a CPU por, no máximo,
// "quantum" unidades de tempo, revezando em uma fila circular. Se o processo
// não terminar dentro do quantum, volta para o fim da fila.
std::string Escalonador::executar_round_robin(std::vector<Processo>& processos, GerenciadorMemoria& memoria, int quantum) {
    memoria.limpar();
    reiniciar_processos(processos);

    int tempo_atual = 0;
    size_t concluidos = 0;
    std::vector<std::string> linha_tempo;
    std::vector<size_t> fila_prontos;

    while (concluidos < processos.size()) {
        // Adiciona à fila de prontos todo processo que já chegou e ainda não terminou
        for (size_t i = 0; i < processos.size(); ++i) {
            if (processos[i].tempo_chegada <= tempo_atual && processos[i].tempo_restante > 0) {
                if (std::find(fila_prontos.begin(), fila_prontos.end(), i) == fila_prontos.end()) {
                    fila_prontos.push_back(i);
                }
            }
        }

        // Nenhum processo pronto neste instante: CPU ociosa, avança o relógio
        if (fila_prontos.empty()) {
            linha_tempo.push_back("-");
            tempo_atual++;
            continue;
        }

        // Retira o processo da frente da fila para executar
        size_t idx = fila_prontos.front();
        fila_prontos.erase(fila_prontos.begin());
        Processo& p = processos[idx];

        if (p.tempo_resposta == -1) {
            p.tempo_resposta = tempo_atual - p.tempo_chegada;
            p.tempo_inicio   = tempo_atual;
        }

        // Executa pelo menor valor entre o quantum e o tempo restante do processo
        int tempo_a_executar = std::min(quantum, p.tempo_restante);
        for (int t = 0; t < tempo_a_executar; ++t) {
            // A cada unidade de tempo executada, simula um acesso à página de memória
            int pagina_a_acessar = p.solicitacoes_paginas[p.indice_pagina_atual];
            memoria.acessar_pagina(p.id, pagina_a_acessar, processos, tempo_atual);
            if (p.indice_pagina_atual + 1 < (int)p.solicitacoes_paginas.size()) {
                p.indice_pagina_atual++;
            }

            linha_tempo.push_back(p.id);

            // Incrementa o tempo de espera de todos os demais processos já chegados
            for (size_t i = 0; i < processos.size(); ++i) {
                if (i != idx && processos[i].tempo_chegada <= tempo_atual && processos[i].tempo_restante > 0) {
                    processos[i].tempo_espera++;
                }
            }
            tempo_atual++;
            p.tempo_restante--;
        }

        if (p.tempo_restante == 0) {
            // Processo terminou sua execução
            p.tempo_conclusao = tempo_atual;
            concluidos++;
        } else {
            // Processo ainda não terminou: volta para o fim da fila de prontos
            for (size_t i = 0; i < processos.size(); ++i) {
                if (processos[i].tempo_chegada <= tempo_atual && processos[i].tempo_restante > 0 && i != idx) {
                    if (std::find(fila_prontos.begin(), fila_prontos.end(), i) == fila_prontos.end()) {
                        fila_prontos.push_back(i);
                    }
                }
            }
            fila_prontos.push_back(idx);
        }
    }
    return gerar_relatorio_metricas(processos, memoria.obter_faltas_pagina(), linha_tempo);
}

// Algoritmo SJF Preemptivo (Shortest Job First): a cada instante, executa o
// processo pronto com menor tempo restante de execução. Pode ser interrompido
// caso chegue um processo com tempo restante ainda menor.
std::string Escalonador::executar_sjf_preemptivo(std::vector<Processo>& processos, GerenciadorMemoria& memoria) {
    memoria.limpar();
    reiniciar_processos(processos);

    int tempo_atual = 0;
    int concluidos   = 0;
    std::vector<std::string> linha_tempo;
    int n = processos.size();

    while (concluidos < n) {
        int idx_mais_curto  = -1;
        int menor_restante  = 1e9;

        // Procura, entre os processos já chegados e não concluídos, o de menor tempo restante
        for (int i = 0; i < n; ++i) {
            if (processos[i].tempo_chegada <= tempo_atual && processos[i].tempo_restante > 0) {
                if (processos[i].tempo_restante < menor_restante) {
                    menor_restante  = processos[i].tempo_restante;
                    idx_mais_curto  = i;
                }
            }
        }

        // Nenhum processo pronto: CPU ociosa, avança o relógio
        if (idx_mais_curto == -1) {
            linha_tempo.push_back("-");
            tempo_atual++;
            continue;
        }

        Processo& p = processos[idx_mais_curto];
        if (p.tempo_resposta == -1) {
            p.tempo_resposta = tempo_atual - p.tempo_chegada;
            p.tempo_inicio   = tempo_atual;
        }

        // Executa uma única unidade de tempo e simula o respectivo acesso à memória
        int pagina_a_acessar = p.solicitacoes_paginas[p.indice_pagina_atual];
        memoria.acessar_pagina(p.id, pagina_a_acessar, processos, tempo_atual);
        if (p.indice_pagina_atual + 1 < (int)p.solicitacoes_paginas.size()) {
            p.indice_pagina_atual++;
        }

        linha_tempo.push_back(p.id);
        p.tempo_restante--;

        // Atualiza o tempo de espera dos demais processos já chegados
        for (int i = 0; i < n; ++i) {
            if (i != idx_mais_curto && processos[i].tempo_chegada <= tempo_atual && processos[i].tempo_restante > 0) {
                processos[i].tempo_espera++;
            }
        }

        tempo_atual++;

        if (p.tempo_restante == 0) {
            p.tempo_conclusao = tempo_atual;
            concluidos++;
        }
    }
    return gerar_relatorio_metricas(processos, memoria.obter_faltas_pagina(), linha_tempo);
}

// Algoritmo de Prioridade Preemptiva: a cada instante, executa o processo
// pronto com maior prioridade. Pode ser interrompido caso chegue um processo
// com prioridade ainda mais alta.
std::string Escalonador::executar_prioridade_preemptiva(std::vector<Processo>& processos, GerenciadorMemoria& memoria) {
    memoria.limpar();
    reiniciar_processos(processos);

    int tempo_atual = 0;
    int concluidos   = 0;
    std::vector<std::string> linha_tempo;
    int n = processos.size();

    while (concluidos < n) {
        int idx_maior_prioridade = -1;
        int maior_prioridade     = -1e9;

        // Procura, entre os processos já chegados e não concluídos, o de maior prioridade
        for (int i = 0; i < n; ++i) {
            if (processos[i].tempo_chegada <= tempo_atual && processos[i].tempo_restante > 0) {
                if (processos[i].prioridade > maior_prioridade) {
                    maior_prioridade     = processos[i].prioridade;
                    idx_maior_prioridade = i;
                }
            }
        }

        // Nenhum processo pronto: CPU ociosa, avança o relógio
        if (idx_maior_prioridade == -1) {
            linha_tempo.push_back("-");
            tempo_atual++;
            continue;
        }

        Processo& p = processos[idx_maior_prioridade];
        if (p.tempo_resposta == -1) {
            p.tempo_resposta = tempo_atual - p.tempo_chegada;
            p.tempo_inicio   = tempo_atual;
        }

        // Executa uma única unidade de tempo e simula o respectivo acesso à memória
        int pagina_a_acessar = p.solicitacoes_paginas[p.indice_pagina_atual];
        memoria.acessar_pagina(p.id, pagina_a_acessar, processos, tempo_atual);
        if (p.indice_pagina_atual + 1 < (int)p.solicitacoes_paginas.size()) {
            p.indice_pagina_atual++;
        }

        linha_tempo.push_back(p.id);
        p.tempo_restante--;

        // Atualiza o tempo de espera dos demais processos já chegados
        for (int i = 0; i < n; ++i) {
            if (i != idx_maior_prioridade && processos[i].tempo_chegada <= tempo_atual && processos[i].tempo_restante > 0) {
                processos[i].tempo_espera++;
            }
        }
        tempo_atual++;

        if (p.tempo_restante == 0) {
            p.tempo_conclusao = tempo_atual;
            concluidos++;
        }
    }
    return gerar_relatorio_metricas(processos, memoria.obter_faltas_pagina(), linha_tempo);
}
