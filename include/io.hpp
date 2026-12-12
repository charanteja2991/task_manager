#pragma once

// io.hpp

#include "classes.hpp"

#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

int get_index(std::vector<std::shared_ptr<Task>> &, unsigned long,
              const char); // for pshow and tshow functions only, not for others

namespace input
{
namespace user
{
std::vector<std::string> get_tokens() noexcept(true);
unsigned long string_to_time(std::string time = "");
std::unordered_set<std::string> task_keywords();
} // namespace user

namespace file
{
bool tasks_into_containers() noexcept(true);
}
} // namespace input

namespace output
{
namespace display
{
void range(std::vector<std::string> &);
void tasks(std::vector<std::shared_ptr<Task>> &, int iterate = 10,
           const std::string &message = "TASKS") noexcept(true);
void tasks(std::vector<std::shared_ptr<Task>> &, long, long,
           const std::string &message = "TASKS") noexcept(true);

void pshow(std::vector<std::string> &);
void tshow(std::vector<std::string> &);
} // namespace display
namespace file
{
bool tasks_into_file();
}
} // namespace output
