#pragma once

// converts.hpp

#include "classes.hpp"

namespace convert
{
    task string_to_task_object(const std::string &str);
    std::string string_to_time_string(unsigned long time);
    unsigned long timestring_to_unsigned_long(const std::string &time_str);
}
