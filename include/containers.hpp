#pragma once

#include "classes.hpp"

#include <memory>
#include <unordered_map>
#include <vector>

// this is where all the main Tasks addresses are lived.
extern std::vector<std::shared_ptr<Task>> VEC_tasks;

// these sort pointers according to priority and time
extern std::vector<std::shared_ptr<Task>> VEC_task_priority, VEC_task_time, VEC_task_completed,
    VEC_task_not_completed;

// hash map for string : vector<*tasks> that makes searching easy through
// keywords
extern std::unordered_map<std::string, std::vector<std::shared_ptr<Task>>> UOMAP_global_keywords;

// hash map for string : *tasks that makes finding the task by title name
// easy...
extern std::unordered_map<std::string, std::shared_ptr<Task>> UOMAP_task_title;

namespace containers
{
void clearall();
bool clear(const std::string &);
} // namespace containers
