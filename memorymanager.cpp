#include "MemoryManager.h"
#include <algorithm>

MemoryManager::MemoryManager(int physical_mem, int virtual_mem, int p_size, std::string algo_policy)
    : total_physical_memory(physical_mem), total_virtual_memory(virtual_mem),
    page_size(p_size), page_faults(0), policy(algo_policy), global_time(0) {
    total_frames = total_physical_memory / page_size;
    frames.resize(total_frames, "");
    lru_counter.resize(total_frames, 0);
}

void MemoryManager::clear() {
    std::fill(frames.begin(), frames.end(), "");
    std::fill(lru_counter.begin(), lru_counter.end(), 0);
    while(!fifo_queue.empty()) fifo_queue.pop();
    page_faults = 0;
    global_time = 0;
}

int MemoryManager::find_free_frame() {
    for (int i = 0; i < total_frames; ++i) {
        if (frames[i] == "") return i;
    }
    return -1;
}

bool MemoryManager::access_page(const std::string& process_id, int page_id, const std::vector<Process>& all_processes, int current_sim_time) {
    global_time++;
    std::string page_key = process_id + "_" + std::to_string(page_id);

    for (int i = 0; i < total_frames; ++i) {
        if (frames[i] == page_key) {
            lru_counter[i] = global_time;
            return true;
        }
    }

    page_faults++;
    int free_frame = find_free_frame();

    if (free_frame != -1) {
        frames[free_frame] = page_key;
        fifo_queue.push(free_frame);
        lru_counter[free_frame] = global_time;
    } else {
        int frame_to_replace = -1;
        if (policy == "FIFO") frame_to_replace = replace_page_fifo();
        else if (policy == "LRU") frame_to_replace = replace_page_lru();
        else if (policy == "OPTIMAL" || policy == "ÓTIMO") frame_to_replace = replace_page_optimal(all_processes, current_sim_time);
        else frame_to_replace = replace_page_fifo();

        frames[frame_to_replace] = page_key;
        lru_counter[frame_to_replace] = global_time;
    }
    return false;
}

int MemoryManager::replace_page_fifo() {
    int target_frame = fifo_queue.front();
    fifo_queue.pop();
    fifo_queue.push(target_frame);
    return target_frame;
}

int MemoryManager::replace_page_lru() {
    int min_time = global_time + 1;
    int target_frame = 0;
    for (int i = 0; i < total_frames; ++i) {
        if (lru_counter[i] < min_time) {
            min_time = lru_counter[i];
            target_frame = i;
        }
    }
    return target_frame;
}

int MemoryManager::replace_page_optimal(const std::vector<Process>& all_processes, int current_sim_time) {
    int farthest = -1;
    int target_frame = 0;

    for (int i = 0; i < total_frames; ++i) {
        std::string current_token = frames[i];
        size_t delim = current_token.find('_');
        std::string p_id = current_token.substr(0, delim);
        int p_page = std::stoi(current_token.substr(delim + 1));

        int next_use = 1e9;

        for (const auto& proc : all_processes) {
            if (proc.id == p_id && proc.remaining_time > 0) {
                for (size_t k = proc.current_page_index; k < proc.page_requests.size(); ++k) {
                    if (proc.page_requests[k] == p_page) {
                        next_use = k;
                        break;
                    }
                }
                break;
            }
        }

        if (next_use > farthest) {
            farthest = next_use;
            target_frame = i;
        }
    }
    return target_frame;
}
