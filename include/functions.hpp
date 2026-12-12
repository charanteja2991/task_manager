#pragma once

#include "classes.hpp"

#include <vector>

void mark_task_as_done(std::vector<std::string> &);
void find_task_and_display(std::vector<std::string> &);
bool is_valid_time_string(const std::string &);
void add_task_to_containers(Task);
void create_new_task(const std::vector<std::string> &);
void edit_task(const std::vector<std::string> &);
void start() noexcept(true);
void test();
