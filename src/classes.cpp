// classes.cpp

#include "classes.hpp"

#include "converts.hpp"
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
    std::string chunk; // chunk means the string is either name, desc, time, pri, or what not...
    int where = 0; // where tracks on which iteration it is... this is helpful if the iteration is
                   // in title, desc, time, pri, completed etc...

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
                std::cerr << "'where' value is not what it supposed to be\n";
            }

            // Task::keywords iterate aithunnappudu 'where' value 5 untadi, so appudu manam 'where'
            // value ni increase cheste break ayyi, migitha keywords ni copy cheyyadhu.
            if (where != 5)
                where++;

            chunk.clear();
        }
        else
        {
            chunk += c;
        }
    }

    // last ki oka keyword ni miss chestadi iteration lo... daanini malli container lo thoyyaniki ee
    // line... nothing else
    task_obj.keywords.insert(chunk);

    loginfo << "Function end";
    return task_obj;
}

std::ostream &operator<<(std::ostream &cout, const Task &task)
{
    std::string title_chunk, desc_chunk,
        time_string = convert::number_to_timestring(task.time_needed), // stores time as 1d2h3m...
        priority_string = std::to_string(task.priority); // stores numbers as strings "3"

    const char *title_ptr = &task.title[0],      // pointer pointing to start of the title
        *description_ptr = &task.description[0]; // pointer pointing to start of description...
    bool printed_time_priority = false;          // to make sure printing of time is done only once

    // both pointers '\0' point ayyentavaraku iterate aithune untadi...
    // yea bro need to study what condition i wrote...
    while ((task.title.size() > task.description.size() && *title_ptr != '\0' ||
            *description_ptr != 0) ||
           (task.title.size() <= task.description.size() && *description_ptr != '\0' ||
            *title_ptr != 0))
    {

        // title printer
        for (short int i = 0; i < 20; i++)
        {
            if (*title_ptr != 0)
            {
                std::cout << *title_ptr;
                title_ptr++;
            }
            else
            {
                std::cout << " ";
            }
        }

        std::cout << " │ ";

        // description printer
        for (short int i = 0; i < 60; i++)
        {
            if (*description_ptr != 0)
            {
                std::cout << *description_ptr;
                description_ptr++;
            }
            else
            {
                std::cout << " ";
            }
        }

        std::cout << " │ ";

        short time_string_size, priority_string_size;

        // time printer

        (time_string.size() >= 11) ? time_string_size = 7 : time_string_size = time_string.size();

        for (int i = 0; i < 10 - time_string_size; i++)
            std::cout << " ";
        time_string.size() >= 11 ? std::cout << "--INF--" << " │"
                                 : std::cout << time_string << " │";

        // priority printer

        for (int i = 0; i < 5 - priority_string.size(); i++)
            std::cout << " ";
        std::cout << priority_string << " │";

        // !task.completed ? std::cout << " INCOMP │" : std::cout << "   COMP │";

        time_string.clear();
        priority_string.clear();

        std::cout << '\n';
    }
    return cout;
}

exception::exception() : message("classes.cpp -> exception::what()")
{
}
exception::exception(const std::string &msg) : message(msg)
{
}
void exception::what()
{
    std::cerr << message << '\n';
}

invalid_time_input::invalid_time_input() : exception("classes.cpp -> invalid_time_input")
{
}
invalid_time_input::invalid_time_input(const std::string &msg) : exception(msg)
{
}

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
invalid_time_day_input::invalid_time_day_input(const std::string &msg) : invalid_time_input(msg)
{
}

invalid_time_minute_input::invalid_time_minute_input()
    : invalid_time_input("classes.cpp -> invalid_time_minute_input")
{
}
invalid_time_minute_input::invalid_time_minute_input(const std::string &msg)
    : invalid_time_input(msg)
{
}
