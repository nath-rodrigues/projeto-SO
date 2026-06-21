# Simulador de Sistemas Operacionais

Simulador integrado de **Escalonamento de Processos** e **Gerenciamento de Memória Virtual**, desenvolvido em C++ com interface gráfica em Qt.

> Projeto da disciplina de Sistemas Operacionais — Coordenação de Engenharia de Computação — Semestre 2026.1

---

## 🎯 Objetivo

Consolidar, na prática, os principais conceitos teóricos de Sistemas Operacionais — escalonamento de CPU e gerência de memória — através da implementação de um simulador funcional com interface gráfica, capaz de:

- Carregar uma carga de processos a partir de um arquivo CSV;
- Simular diferentes políticas de escalonamento de CPU;
- Simular a paginação de memória, incluindo memória virtual e políticas de substituição de página;
- Gerar relatórios com as métricas de desempenho da simulação.

---

## ✅ Soluções implementadas

### Escalonamento de processos
Três algoritmos de escalonamento, todos implementados em `scheduler.cpp`:

| Algoritmo | Descrição |
|---|---|
| **Round-Robin** | Revezamento em fila circular, com quantum configurável pela interface |
| **SJF Preemptivo** | A cada instante, executa o processo pronto com menor tempo restante |
| **Prioridade Preemptiva** | A cada instante, executa o processo pronto com maior prioridade |

### Gerenciamento de memória
Simulação de paginação com memória física e virtual, implementada em `memorymanager.cpp`:

- Cálculo automático de quadros (frames) a partir da memória física e do tamanho de página;
- Controle de faltas de página (*page faults*);
- Três políticas de substituição de página:
  - **FIFO** — substitui o quadro mais antigo;
  - **LRU** (*Least Recently Used*) — substitui o quadro acessado há mais tempo;
  - **ÓTIMO** (algoritmo de Belady) — substitui o quadro cuja página será usada mais distante no futuro (referência teórica ideal).

### Interface gráfica (Qt)
- Seleção do arquivo CSV de processos;
- Configuração de quantum, memória física, tamanho de página/quadro, política de substituição e algoritmo de escalonamento;
- **Cálculo automático e em tempo real da memória virtual** (regra: memória virtual = 2 × memória física), exibido em uma caixa de texto que se atualiza assim que o valor da memória física é alterado;
- Exibição do relatório de saída diretamente na janela.

### Relatório de saída
Ao final de cada simulação, é exibido:
- Linha do tempo de execução dos processos;
- Métricas por processo: tempo de espera, tempo de resposta e turnaround;
- Métricas globais: tempo médio de espera, tempo médio de resposta;
- Total de faltas de página (*page faults*) ocorridas na simulação.

---

## 🗂 Estrutura do projeto

```
projeto-main/
├── CMakeLists.txt              # Configuração de build (CMake + Qt6)
├── main.cpp                    # Ponto de entrada da aplicação
├── janelaprincipal.h/.cpp/.ui  # Interface gráfica principal
├── process.h                   # Estrutura de dados do Processo
├── memorymanager.h/.cpp        # Gerenciador de memória (paginação)
├── scheduler.h/.cpp            # Algoritmos de escalonamento
└── testes/                     # Arquivos CSV de exemplo para teste
```

---

## 📥 Formato do arquivo CSV de entrada

O simulador espera um CSV com cabeçalho, no seguinte formato:

```csv
ProcessID,TempoChegada,TempoExecucao,Prioridade,MemoriaNecessaria
P1,0,6,2,16
P2,1,4,4,8
P3,2,2,1,24
```

| Coluna | Descrição |
|---|---|
| `ProcessID` | Identificador do processo (ex: P1) |
| `TempoChegada` | Instante de chegada do processo no sistema |
| `TempoExecucao` | Tempo total de CPU necessário (*burst time*) |
| `Prioridade` | Prioridade do processo (quanto maior, mais prioritário) |
| `MemoriaNecessaria` | Memória necessária para o processo, em MB |

Arquivos de exemplo estão disponíveis na pasta `testes/`.

---

## ⚙️ Como compilar e rodar

### Pré-requisitos
- **CMake** ≥ 3.19
- **Qt 6** (≥ 6.5), módulos **Core** e **Widgets**
- Um compilador C++17 (GCC, MinGW ou MSVC)

### Compilando via Qt Creator (recomendado)
1. Abra o arquivo `CMakeLists.txt` no Qt Creator;
2. Selecione o *kit* de compilação (ex: Desktop Qt 6.x MinGW 64-bit);
3. Clique em **Build** (Ctrl+B) e depois em **Run** (Ctrl+R).

### Compilando via linha de comando
```bash
mkdir build
cd build
cmake ..
cmake --build .
```
O executável gerado será `Projeto-Nicolas_Nathalia` (ou `.exe` no Windows).

---

## 🖥 Como usar

1. Clique em **"1. Selecionar Arquivo CSV..."** e escolha um arquivo da pasta `testes/` (ou o seu próprio);
2. Ajuste os parâmetros desejados:
   - **Quantum** (usado apenas no Round-Robin);
   - **Memória Física Total (MB)** — a **Memória Virtual** é recalculada automaticamente (2×) e exibida ao lado;
   - **Tamanho do Quadro/Página (MB)**;
   - **Política de Substituição de Páginas** (FIFO, LRU ou ÓTIMO);
   - **Algoritmo de Escalonamento** (Round-Robin, SJF Preemptivo ou Prioridade Preemptiva);
3. Clique em **"2. INICIAR SIMULAÇÃO"**;
4. O relatório de desempenho é exibido na caixa de texto inferior.

---

## 🎓 Critérios de avaliação do trabalho

| Item | Pontuação |
|---|---|
| Interface Gráfica | 2.0 |
| Algoritmos de Escalonamento (RR, SJF-P, Prioridade-P) | 4.0 |
| Simulação de Memória Virtual e Substituição de Páginas | 4.0 |
| **Total** | **10.0** |

**Linguagem:** C++ · **Biblioteca de GUI:** Qt
**Entrega:** 21/06 · **Apresentação:** 22 e 24/06

---

## 👥 Autores

Nicolas e Nathalia
