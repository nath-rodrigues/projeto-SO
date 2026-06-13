#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"
#include "memorymanager.h"
#include <vector>
#include <string>

class Scheduler {
public:
    static std::string run_round_robin(std::vector<Process>& processes, MemoryManager& memory, int quantum);
    static std::string run_sjf_preemptive(std::vector<Process>& processes, MemoryManager& memory);
    static std::string run_priority_preemptive(std::vector<Process>& processes, MemoryManager& memory);

private:
    static std::string generate_metrics_report(const std::vector<Process>& processes, int total_page_faults, const std::vector<std::string>& timeline);
};

#endif // SCHEDULER_H
