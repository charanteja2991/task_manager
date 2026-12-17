#pragma once

#include "classes.hpp"

#include <memory>
#include <vector>

void mark_task_as_done(std::vector<std::string> &);
void find_task_and_display(std::vector<std::string> &);
bool is_valid_time_string(const std::string &);
void add_task_to_containers(Task);
void create_new_task(const std::vector<std::string> &);
void edit_task_checks(std::vector<std::string> &, std::shared_ptr<Task> &);
void edit_task(std::vector<std::string> &);
void start() noexcept(true);
void test();
void mark_task_as_undone(std::vector<std::string> &);
