#pragma once

// converts.hpp

#include "classes.hpp"

namespace convert
{
Task string_to_task_object(const std::string &);
std::string number_to_timestring(unsigned long);
unsigned long timestring_to_unsigned_long(const std::string &);
} // namespace convert
