#pragma once

// converts.cpp

#include "converts.hpp"
#include "logger.hpp"


task convert::string_to_task_object(const std::string &str)
{
    loginfo << "function start";
    task task_obj;
    std::string chunk;
    int where = 0;

    for(const char &c: str)
    {
        if(c == '|' || c == ',')
        {
            switch(where)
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

            if(where != 5)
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





std::string convert::string_to_time_string(unsigned long time)
{
    loginfo << "functions start";
    std::string str_time;
    unsigned long day_in_mins = 24 * 60, hour_in_mins = 60;

    if(time / day_in_mins > 0)
    {
        str_time += (std::to_string(time / day_in_mins) + 'd');
        time %= day_in_mins;
    }
    if(time / hour_in_mins > 0)
    {
        str_time += (std::to_string(time / hour_in_mins) + 'h');
        time %= hour_in_mins;
    }
    if(time > 0)
    {
        str_time += (std::to_string(time) + 'm');
    }



    loginfo << "function end";
    return str_time;
}





/*****************************************************************************************************************/






unsigned long convert::timestring_to_unsigned_long(const std::string &time_str)
{
    return 0;
}





/*****************************************************************************************************************/



