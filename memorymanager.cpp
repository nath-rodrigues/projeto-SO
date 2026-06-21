#include "memorymanager.h"
#include <algorithm>

// Construtor: calcula quantos quadros cabem na memória física e inicializa
// as estruturas de controle (quadros vazios e contadores de LRU zerados)
GerenciadorMemoria::GerenciadorMemoria(int memoria_fisica, int memoria_virtual, int tam_pagina, std::string politica_algoritmo)
    : memoria_fisica_total(memoria_fisica), memoria_virtual_total(memoria_virtual),
    tamanho_pagina(tam_pagina), faltas_pagina(0), politica(politica_algoritmo), tempo_global(0) {
    total_quadros = memoria_fisica_total / tamanho_pagina;
    quadros.resize(total_quadros, "");
    contador_lru.resize(total_quadros, 0);
}

// Reseta todo o estado interno do gerenciador, permitindo rodar uma nova simulação do zero
void GerenciadorMemoria::limpar() {
    std::fill(quadros.begin(), quadros.end(), "");
    std::fill(contador_lru.begin(), contador_lru.end(), 0);
    while (!fila_fifo.empty()) fila_fifo.pop();
    faltas_pagina = 0;
    tempo_global = 0;
}

// Percorre os quadros procurando algum que ainda esteja livre (vazio)
int GerenciadorMemoria::encontrar_quadro_livre() {
    for (int i = 0; i < total_quadros; ++i) {
        if (quadros[i] == "") return i;
    }
    return -1;
}

// Simula o acesso de um processo a uma página específica.
// Se a página já estiver carregada em algum quadro (hit), apenas atualiza o
// contador de LRU. Caso contrário (miss), conta uma falta de página e carrega
// a página em um quadro livre ou, se não houver nenhum livre, substitui uma
// página existente de acordo com a política configurada (FIFO, LRU ou ÓTIMO).
bool GerenciadorMemoria::acessar_pagina(const std::string& id_processo, int id_pagina, const std::vector<Processo>& todos_processos, int tempo_simulacao_atual) {
    tempo_global++;
    std::string chave_pagina = id_processo + "_" + std::to_string(id_pagina);

    // Verifica se a página já está presente em algum quadro (hit de memória)
    for (int i = 0; i < total_quadros; ++i) {
        if (quadros[i] == chave_pagina) {
            contador_lru[i] = tempo_global;
            return true;
        }
    }

    // Página não encontrada: ocorreu uma falta de página (page fault)
    faltas_pagina++;
    int quadro_livre = encontrar_quadro_livre();

    if (quadro_livre != -1) {
        // Existe espaço livre: carrega a página diretamente nesse quadro
        quadros[quadro_livre] = chave_pagina;
        fila_fifo.push(quadro_livre);
        contador_lru[quadro_livre] = tempo_global;
    } else {
        // Memória cheia: é necessário escolher um quadro para substituir
        int quadro_a_substituir = -1;
        if (politica == "FIFO") quadro_a_substituir = substituir_pagina_fifo();
        else if (politica == "LRU") quadro_a_substituir = substituir_pagina_lru();
        else if (politica == "OPTIMAL" || politica == "ÓTIMO") quadro_a_substituir = substituir_pagina_otima(todos_processos, tempo_simulacao_atual);
        else quadro_a_substituir = substituir_pagina_fifo();

        quadros[quadro_a_substituir] = chave_pagina;
        contador_lru[quadro_a_substituir] = tempo_global;
    }
    return false;
}

// Política FIFO: substitui sempre o quadro que está há mais tempo na memória
// (o primeiro que entrou é o primeiro a sair)
int GerenciadorMemoria::substituir_pagina_fifo() {
    int quadro_alvo = fila_fifo.front();
    fila_fifo.pop();
    fila_fifo.push(quadro_alvo);
    return quadro_alvo;
}

// Política LRU: substitui o quadro cuja página foi acessada há mais tempo
// (Least Recently Used = menos recentemente utilizada)
int GerenciadorMemoria::substituir_pagina_lru() {
    int menor_tempo = tempo_global + 1;
    int quadro_alvo = 0;
    for (int i = 0; i < total_quadros; ++i) {
        if (contador_lru[i] < menor_tempo) {
            menor_tempo = contador_lru[i];
            quadro_alvo = i;
        }
    }
    return quadro_alvo;
}

// Política ÓTIMA (algoritmo de Belady): substitui o quadro cuja página será
// utilizada mais distante no futuro (ou nunca mais). É a política teoricamente
// ideal, usada aqui como referência de comparação com FIFO e LRU.
int GerenciadorMemoria::substituir_pagina_otima(const std::vector<Processo>& todos_processos, int tempo_simulacao_atual) {
    int uso_mais_distante = -1;
    int quadro_alvo = 0;

    for (int i = 0; i < total_quadros; ++i) {
        std::string token_atual = quadros[i];
        size_t delimitador = token_atual.find('_');
        std::string id_proc = token_atual.substr(0, delimitador);
        int pagina_proc = std::stoi(token_atual.substr(delimitador + 1));

        int proximo_uso = 1e9; // valor alto = "não será usada tão cedo / nunca mais"

        // Procura, na sequência de acessos futuros do processo dono da página,
        // quando ela será solicitada novamente
        for (const auto& proc : todos_processos) {
            if (proc.id == id_proc && proc.tempo_restante > 0) {
                for (size_t k = proc.indice_pagina_atual; k < proc.solicitacoes_paginas.size(); ++k) {
                    if (proc.solicitacoes_paginas[k] == pagina_proc) {
                        proximo_uso = k;
                        break;
                    }
                }
                break;
            }
        }

        // Mantém como alvo o quadro cuja próxima utilização está mais distante no tempo
        if (proximo_uso > uso_mais_distante) {
            uso_mais_distante = proximo_uso;
            quadro_alvo = i;
        }
    }
    return quadro_alvo;
}
