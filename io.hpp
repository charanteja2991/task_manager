#pragma once

// io.hpp

#include <unordered_set>
#include <vector>
#include <string>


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
