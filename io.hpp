#pragma once

// io.hpp

#include "classes.hpp"

#include <unordered_set>
#include <vector>
#include <string>
#include <memory>

int get_index (std::vector<std::shared_ptr<task>> &, unsigned long, const char); // for pshow and tshow functions only, not for others

namespace input
{
    namespace user
    {
        std::vector<std::string> get_tokens() noexcept(true);
        unsigned long string_to_time(std::string time = "");
        std::unordered_set<std::string> task_keywords();
    }

    namespace file
    {
        bool tasks_into_containers() noexcept(true);
    }
}

namespace output
{
    namespace display
    {
        void range(std::vector<std::string> &);
        void tasks(std::vector<std::shared_ptr<task>> &, int iterate = 10, const std::string &message = "TASKS") noexcept(true);
        void tasks(std::vector<std::shared_ptr<task>> &, long, long, const std::string &message = "TASKS") noexcept(true);

        void pshow(std::vector<std::string> &);
        void tshow(std::vector<std::string> &);
    }
    namespace file
    {
        bool tasks_into_file();
    }
}