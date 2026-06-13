#include "scheduler.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

// Helper para resetar completamente o estado de cada processo antes de simular
static void reset_processes(std::vector<Process>& processes) {
    for (auto& p : processes) {
        p.remaining_time     = p.burst_time;
        p.wait_time          = 0;
        p.response_time      = -1;   // -1 = ainda não recebeu CPU
        p.completion_time    = 0;
        p.start_time         = -1;
        p.current_page_index = 0;
    }
}

std::string Scheduler::generate_metrics_report(const std::vector<Process>& processes, int total_page_faults, const std::vector<std::string>& timeline) {
    std::stringstream ss;
    double total_wait = 0;
    double total_response = 0;
    int n = processes.size();

    ss << "==================================================\n";
    ss << "             RELATÓRIO DE DESEMPENHO              \n";
    ss << "==================================================\n";

    ss << "Linha do Tempo de Execução:\n| ";
    for (size_t i = 0; i < timeline.size(); ++i) {
        ss << timeline[i] << " | ";
        if ((i + 1) % 15 == 0 && i != timeline.size() - 1) ss << "\n| ";
    }
    ss << "\n\nMétricas por Processo:\n";

    for (const auto& p : processes) {
        int turnaround = p.completion_time - p.arrival_time;
        total_wait     += p.wait_time;
        total_response += p.response_time;

        ss << "Processo " << p.id
           << " | Espera: "     << p.wait_time
           << " | Resposta: "   << p.response_time
           << " | Turnaround: " << turnaround << "\n";
    }

    ss << "\nMétricas Globais:\n";
    ss << "Tempo Médio de Espera: "    << (total_wait     / n) << " u.t.\n";
    ss << "Tempo Médio de Resposta: "  << (total_response / n) << " u.t.\n";
    ss << "Total de Faltas de Página (Page Faults): " << total_page_faults << "\n";
    ss << "==================================================\n";

    return ss.str();
}

std::string Scheduler::run_round_robin(std::vector<Process>& processes, MemoryManager& memory, int quantum) {
    memory.clear();
    reset_processes(processes); // FIX: reset completo

    int current_time = 0;
    size_t completed = 0;
    std::vector<std::string> timeline;
    std::vector<size_t> ready_queue;

    while (completed < processes.size()) {
        for (size_t i = 0; i < processes.size(); ++i) {
            if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                if (std::find(ready_queue.begin(), ready_queue.end(), i) == ready_queue.end()) {
                    ready_queue.push_back(i);
                }
            }
        }

        if (ready_queue.empty()) {
            timeline.push_back("-");
            current_time++;
            continue;
        }

        size_t idx = ready_queue.front();
        ready_queue.erase(ready_queue.begin());
        Process& p = processes[idx];

        if (p.response_time == -1) {
            p.response_time = current_time - p.arrival_time;
            p.start_time    = current_time;
        }

        int time_to_run = std::min(quantum, p.remaining_time);
        for (int t = 0; t < time_to_run; ++t) {
            int page_to_access = p.page_requests[p.current_page_index];
            memory.access_page(p.id, page_to_access, processes, current_time);
            if (p.current_page_index + 1 < (int)p.page_requests.size()) {
                p.current_page_index++;
            }

            timeline.push_back(p.id);
            current_time++;

            // FIX: <= para contar espera de quem chegou exatamente neste instante
            for (size_t i = 0; i < processes.size(); ++i) {
                if (i != idx && processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                    processes[i].wait_time++;
                }
            }
            p.remaining_time--;
        }

        if (p.remaining_time == 0) {
            p.completion_time = current_time;
            completed++;
        } else {
            for (size_t i = 0; i < processes.size(); ++i) {
                if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0 && i != idx) {
                    if (std::find(ready_queue.begin(), ready_queue.end(), i) == ready_queue.end()) {
                        ready_queue.push_back(i);
                    }
                }
            }
            ready_queue.push_back(idx);
        }
    }
    return generate_metrics_report(processes, memory.get_page_faults(), timeline);
}

std::string Scheduler::run_sjf_preemptive(std::vector<Process>& processes, MemoryManager& memory) {
    memory.clear();
    reset_processes(processes); // FIX: reset completo

    int current_time = 0;
    int completed    = 0;
    std::vector<std::string> timeline;
    int n = processes.size();

    while (completed < n) {
        int shortest_idx  = -1;
        int min_remaining = 1e9;

        for (int i = 0; i < n; ++i) {
            if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                if (processes[i].remaining_time < min_remaining) {
                    min_remaining = processes[i].remaining_time;
                    shortest_idx  = i;
                }
            }
        }

        if (shortest_idx == -1) {
            timeline.push_back("-");
            current_time++;
            continue;
        }

        Process& p = processes[shortest_idx];
        if (p.response_time == -1) {
            p.response_time = current_time - p.arrival_time;
            p.start_time    = current_time;
        }

        int page_to_access = p.page_requests[p.current_page_index];
        memory.access_page(p.id, page_to_access, processes, current_time);
        if (p.current_page_index + 1 < (int)p.page_requests.size()) {
            p.current_page_index++;
        }

        timeline.push_back(p.id);
        p.remaining_time--;
        current_time++;

        // FIX: <= para contar espera de quem chegou exatamente neste instante
        for (int i = 0; i < n; ++i) {
            if (i != shortest_idx && processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                processes[i].wait_time++;
            }
        }

        if (p.remaining_time == 0) {
            p.completion_time = current_time;
            completed++;
        }
    }
    return generate_metrics_report(processes, memory.get_page_faults(), timeline);
}

std::string Scheduler::run_priority_preemptive(std::vector<Process>& processes, MemoryManager& memory) {
    memory.clear();
    reset_processes(processes); // FIX: reset completo

    int current_time = 0;
    int completed    = 0;
    std::vector<std::string> timeline;
    int n = processes.size();

    while (completed < n) {
        int highest_priority_idx = -1;
        int max_priority         = -1e9;

        for (int i = 0; i < n; ++i) {
            if (processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                if (processes[i].priority > max_priority) {
                    max_priority         = processes[i].priority;
                    highest_priority_idx = i;
                }
            }
        }

        if (highest_priority_idx == -1) {
            timeline.push_back("-");
            current_time++;
            continue;
        }

        Process& p = processes[highest_priority_idx];
        if (p.response_time == -1) {
            p.response_time = current_time - p.arrival_time;
            p.start_time    = current_time;
        }

        int page_to_access = p.page_requests[p.current_page_index];
        memory.access_page(p.id, page_to_access, processes, current_time);
        if (p.current_page_index + 1 < (int)p.page_requests.size()) {
            p.current_page_index++;
        }

        timeline.push_back(p.id);
        p.remaining_time--;
        current_time++;

        // FIX: <= para contar espera de quem chegou exatamente neste instante
        for (int i = 0; i < n; ++i) {
            if (i != highest_priority_idx && processes[i].arrival_time <= current_time && processes[i].remaining_time > 0) {
                processes[i].wait_time++;
            }
        }

        if (p.remaining_time == 0) {
            p.completion_time = current_time;
            completed++;
        }
    }
    return generate_metrics_report(processes, memory.get_page_faults(), timeline);
}
