// classes.cpp

#include "classes.hpp"

#include "logger.hpp"

#include <iostream> // for std::cerr
#include <string>
#include <unordered_set>

Task::Task(std::string tit, std::string desc = "NULL", unsigned long tm_needed = 0,
           unsigned long pri = 0, bool isdone = false)
    : title(tit), description(desc), time_needed(tm_needed), priority(pri), completed(isdone)
{
}

// overload 1; converts string to task object
Task Task::operator()(const std::string &str)
{
    loginfo << "function start";
    Task task_obj;
    std::string chunk;
    int where = 0;

    for (const char &c : str)
    {
        if (c == '|' || c == ',')
        {
            switch (where)
            {
            case 0:
                task_obj.title = chunk;
                break;
            case 1:
                task_obj.description = chunk;
                break;
            case 2:
                task_obj.time_needed = std::stoul(chunk);
                break;
            case 3:
                task_obj.priority = std::stoul(chunk);
                break;
            case 4:
                task_obj.completed = std::stoi(chunk);
                break;
            case 5:
                task_obj.keywords.insert(chunk);
                break;
            default:
                logerr << "faulty variable 'where' values\n";
            }

            if (where != 5)
                where++;

            chunk.clear();
        }
        else
        {
            chunk += c;
        }
    }
    task_obj.keywords.insert(chunk);

    loginfo << "Function end";
    return task_obj;
}

std::ostream &operator<<(std::ostream &cout, const Task &task)
{
    std::cout << "nigga";
    return cout;
}

exception::exception() : message("classes.cpp -> exception::what()") {}
exception::exception(const std::string &msg) : message(msg) {}
void exception::what()
{
    std::cerr << message << '\n';
}

invalid_time_input::invalid_time_input() : exception("classes.cpp -> invalid_time_input") {}
invalid_time_input::invalid_time_input(const std::string &msg) : exception(msg) {}

invalid_time_hour_input::invalid_time_hour_input()
    : invalid_time_input("classes.cpp -> invalid_time_hour_input")
{
}
invalid_time_hour_input::invalid_time_hour_input(const std::string &msg) : invalid_time_input(msg)
{
}

invalid_time_day_input::invalid_time_day_input()
    : invalid_time_input("classes.cpp -> invalid_time_day_input")
{
}
invalid_time_day_input::invalid_time_day_input(const std::string &msg) : invalid_time_input(msg) {}

invalid_time_minute_input::invalid_time_minute_input()
    : invalid_time_input("classes.cpp -> invalid_time_minute_input")
{
}
invalid_time_minute_input::invalid_time_minute_input(const std::string &msg)
    : invalid_time_input(msg)
{
}
