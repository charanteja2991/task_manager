#pragma once

// converts.hpp

#include "classes.hpp"

namespace convert
{
    task string_to_task_object(const std::string &);
    std::string string_to_time_string(unsigned long);
    unsigned long timestring_to_unsigned_long(const std::string &);
}
