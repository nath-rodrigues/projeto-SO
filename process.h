#ifndef PROCESS_H
#define PROCESS_H

#include <string>
#include <vector>

struct Process {
    std::string id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int priority;
    int memory_size_mb;

    int start_time = -1;
    int completion_time = 0;
    int wait_time = 0;
    int response_time = -1;

    int pages_count = 0;
    std::vector<int> page_requests;
    int current_page_index = 0;
};

#endif // PROCESS_H
