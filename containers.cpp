// container.cpp

#include "containers.hpp"


// this is where all the main tasks addresses are lived.
std::vector<std::shared_ptr<task>> VEC_tasks;

// these sort pointers according to priority and time
std::vector<std::shared_ptr<task>>
    VEC_task_priority,
    VEC_task_time,
    VEC_task_completed,
    VEC_task_not_completed;

// hash map for string : *tasks that makes searching easy through keywords
std::unordered_map<std::string, std::vector<std::shared_ptr<task>>> UOMAP_global_keywords;

// hash map for string : *tasks that makes finding the task by title name easy...
std::unordered_map<std::string, std::shared_ptr<task>> UOMAP_task_title;