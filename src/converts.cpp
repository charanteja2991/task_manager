// converts.cpp

#include "converts.hpp"
#include "classes.hpp"
#include "functions.hpp"
#include "logger.hpp"

Task convert::string_to_task_object(const std::string &str)
{
    loginfo << "function start";
    Task task_obj;
    std::string chunk;
    int where = 0;

    for (const char &c : str)
    {
        if (c == '|' || c == ',' && where == 5) // 'where' is so that in description, when we use
                                                // commas, it doesnt increase... so only when ,
                                                // detected and where is at 5, this exectues.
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

/*****************************************************************************************************************/

// bro wtf? where are you taking string as input?
std::string convert::number_to_timestring(unsigned long time)
{
    loginfo << "functions start";
    std::string str_time;
    unsigned long day_in_mins = 24 * 60, hour_in_mins = 60;

    if (time / day_in_mins > 0)
    {
        str_time += (std::to_string(time / day_in_mins) + 'd');
        time %= day_in_mins;
    }
    if (time / hour_in_mins > 0)
    {
        str_time += (std::to_string(time / hour_in_mins) + 'h');
        time %= hour_in_mins;
    }
    if (time > 0)
    {
        str_time += (std::to_string(time) + 'm');
    }

    loginfo << "function end";
    return str_time;
}

/*****************************************************************************************************************/

unsigned long convert::timestring_to_unsigned_long(const std::string &time_str)
{
    if (!is_valid_time_string(time_str))
    {
        throw invalid_time_input("Not a correct time");
    }

    unsigned long time_number = 0;

    for (const char &c : time_str)
    {
        if (c >= '0' && c <= '9')
        {
            time_number *= 10;
            time_number += (c - '0');
        }
        else
        {
            switch (c)
            {
            case 'd':
            case 'D':
                time_number *= (24 * 60);
                break;
            case 'h':
            case 'H':
                time_number *= (60);
                break;
            case 'm':
            case 'M':
                break;
            }
        }
    }

    return time_number;
}

/*****************************************************************************************************************/
