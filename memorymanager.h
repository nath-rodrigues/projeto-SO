#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#include "Process.h"
#include <vector>
#include <string>
#include <queue>

class MemoryManager {
private:
    int total_physical_memory;
    int total_virtual_memory;
    int page_size;
    int total_frames;

    std::vector<std::string> frames;
    int page_faults;
    std::string policy;

    std::queue<int> fifo_queue;
    std::vector<int> lru_counter;
    int global_time;

public:
    MemoryManager(int physical_mem, int virtual_mem, int p_size, std::string algo_policy);
    bool access_page(const std::string& process_id, int page_id, const std::vector<Process>& all_processes, int current_sim_time);
    int get_page_faults() const { return page_faults; }
    void clear();

private:
    int find_free_frame();
    int replace_page_fifo();
    int replace_page_lru();
    int replace_page_optimal(const std::vector<Process>& all_processes, int current_sim_time);
};

#endif // MEMORY_MANAGER_H
