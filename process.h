#ifndef PROCESSO_H
#define PROCESSO_H

#include <string>
#include <vector>

// Estrutura que representa um processo do sistema operacional simulado.
// Guarda tanto os dados lidos do CSV de entrada quanto as métricas
// calculadas durante a simulação (escalonamento + memória).
struct Processo {
    std::string id;             // Identificador do processo (ex: "P1")
    int tempo_chegada;          // Instante em que o processo chega ao sistema
    int tempo_execucao;         // Tempo total de CPU necessário (burst time)
    int tempo_restante;         // Tempo de CPU que ainda falta executar
    int prioridade;             // Prioridade do processo (quanto maior, mais prioritário)
    int memoria_necessaria_mb;  // Quantidade de memória que o processo precisa, em MB

    int tempo_inicio = -1;      // Instante em que o processo recebeu CPU pela 1ª vez (-1 = ainda não)
    int tempo_conclusao = 0;    // Instante em que o processo terminou de executar
    int tempo_espera = 0;       // Tempo total que o processo ficou esperando na fila
    int tempo_resposta = -1;    // Tempo entre a chegada e o primeiro atendimento (-1 = ainda não respondido)

    int quantidade_paginas = 0;             // Número de páginas de memória que o processo ocupa
    std::vector<int> solicitacoes_paginas;  // Sequência simulada de páginas acessadas pelo processo
    int indice_pagina_atual = 0;            // Posição atual dentro da sequência de páginas acessadas
};

#endif // PROCESSO_H
