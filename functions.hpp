#pragma once

#include "classes.hpp"

#include <memory>
#include <unordered_map>
#include <vector>
#include <unordered_map>



extern std::vector<std::shared_ptr<task>> VEC_tasks;
extern std::vector<std::shared_ptr<task>> VEC_task_priority, VEC_task_time;

extern std::unordered_map<std::string, std::vector<std::shared_ptr<task>>> UOMAP_gloabl_keywords;


bool is_valid_time_string(const std::string&);
bool load_tasks_into_containers() noexcept(true);
void show_tasks(std::vector<std::shared_ptr<task>>&, int) noexcept(true);
void show_tasks(std::vector<std::shared_ptr<task>>&, unsigned long, unsigned long) noexcept(true);
bool save_tasks_into_file();
void add_task_to_containers(task);
void create_new_task(const std::vector<std::string>&);
void show_range(std::vector<std::string>&);
void start() noexcept(true);
