#ifndef GERENCIADOR_MEMORIA_H
#define GERENCIADOR_MEMORIA_H

#include "process.h"
#include <vector>
#include <string>
#include <queue>

// Responsável por simular a memória do sistema operacional, incluindo
// paginação e as três políticas de substituição de página suportadas:
// FIFO, LRU (Least Recently Used) e ÓTIMO (algoritmo de Belady).
class GerenciadorMemoria {
private:
    int memoria_fisica_total;   // Capacidade total da memória física (RAM), em MB
    int memoria_virtual_total;  // Capacidade total da memória virtual, em MB (definida como 2x a física)
    int tamanho_pagina;         // Tamanho de cada página/quadro de memória, em MB
    int total_quadros;          // Quantidade de quadros disponíveis na memória física

    std::vector<std::string> quadros;  // Quadros de memória física; cada posição guarda a página alocada (ou vazia)
    int faltas_pagina;                 // Contador de faltas de página (page faults) ocorridas
    std::string politica;              // Política de substituição de página em uso (FIFO, LRU ou ÓTIMO)

    std::queue<int> fila_fifo;      // Fila de ordem de chegada dos quadros, usada pela política FIFO
    std::vector<int> contador_lru;  // Guarda o último instante em que cada quadro foi acessado (usado pela LRU)
    int tempo_global;               // Relógio interno, incrementado a cada acesso à memória

public:
    // Cria o gerenciador definindo memória física/virtual, tamanho de página e política de substituição
    GerenciadorMemoria(int memoria_fisica, int memoria_virtual, int tam_pagina, std::string politica_algoritmo);

    // Simula o acesso a uma página de um processo.
    // Retorna true se a página já estava na memória (hit) ou false se houve
    // falta de página (miss), caso em que ela é carregada para um quadro.
    bool acessar_pagina(const std::string& id_processo, int id_pagina, const std::vector<Processo>& todos_processos, int tempo_simulacao_atual);

    // Retorna o total de faltas de página ocorridas até o momento
    int obter_faltas_pagina() const { return faltas_pagina; }

    // Reinicia todo o estado do gerenciador (quadros, contadores e fila) para uma nova simulação
    void limpar();

private:
    int encontrar_quadro_livre();  // Procura um quadro vazio na memória física

    // Estratégias de substituição de página: cada uma escolhe qual quadro será liberado
    int substituir_pagina_fifo();                                                                          // Política FIFO
    int substituir_pagina_lru();                                                                           // Política LRU
    int substituir_pagina_otima(const std::vector<Processo>& todos_processos, int tempo_simulacao_atual);  // Política ÓTIMA
};

#endif // GERENCIADOR_MEMORIA_H
