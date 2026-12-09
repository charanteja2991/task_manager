

// io.cpp

#include "io.hpp"

#include "logger.hpp"
#include "classes.hpp" // for task class and exceptions that also includes logger.cpp
#include "converts.hpp"
#include "containers.hpp" // for global variables


#include <iostream>
#include <thread>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>





std::vector<std::string> input::user::get_tokens() noexcept(true)
{
    loginfo << "function start";
    std::string input, chunk;
    std::cout << "\n>> ";
    std::getline(std::cin, input);

    std::vector<std::string> tokens;
    bool inside_cotations = false;

    for(char &c: input)
    {
        // condition: ["]<-- this is a test string"
        if(c == '"' && !inside_cotations)
        {
            inside_cotations = true;
        }

        // condition: "this is a test string -->["]
        else if(c == '"' && inside_cotations)
        {
            inside_cotations = false;
            if(!chunk.empty())
            {
                tokens.push_back(chunk);
                chunk.clear();
            }
        }

        // condition: this[]<--is a test "string"
        else if(c == ' ' && !inside_cotations && !chunk.empty())
        {
            tokens.push_back(chunk);
            chunk.clear();
        }

        // condition: "this"[]<--is a test string
        // this catches 'space'. or else it goes into else case and adds into chunk getting this kind of result after cotated string: []string
        else if(c == ' ' && !inside_cotations && chunk.empty())
        {
            continue;
        }

        else
        {
            // why this condition?
            if(c != '"') 
            {
                chunk += c;
            }
        }
    } // range for loop end
    if(!chunk.empty())
        tokens.push_back(chunk);

    loginfo << "function end";

    return tokens;
}





/*****************************************************************************************************************/





unsigned long input::user::string_to_time(std::string time)
{
    loginfo << "function start";
    std::string chunk;

    if(time.empty())
        std::getline(std::cin, time);

    unsigned long UL_time = 0, number = 0;
    bool minute = false, hour = false, day = false;


    for(char &c: time)
    {
        if(!(c >= '0' && c <= '9'))
        {
            switch(c)
            {
                case 'd': case 'D':
                {
                    // okavela hour, minute, day false unte, we make day true
                    // this is so that only one time these letters are encountered.
                    // malli encounter aithe we return false
                    if(!hour && !minute && !day) // !minute && !hour is to avoid 12m15h kind... 
                    {
                       day = true;
                       UL_time += (number * 24 * 60);
                       number = 0;
                    }
                    else
                    {
                        logwarn << "throwing 'invalid_time_day_input'";
                        throw invalid_time_day_input("Invalid Time format\n");
                    }
                } break;
                case 'h': case 'H':
                {
                    // okavela hour, minute, day false unte, we make day true
                    // this is so that only one time these letters are encountered.
                    // malli encounter aithe we return false
                    if(!minute && !hour) // !minute is to avoid 12m15h kind... 
                    {
                        hour = true;
                    }
                    else
                    {
                        logwarn << "throwing 'invalid_time_day_input'";
                        throw invalid_time_day_input("Invalid Time format\n");
                    }
                    // to avoid 12d12345d....
                    if(day && number > 24)
                    {
                        logwarn << "throwing 'invalid_time_hour_input'";
                        throw invalid_time_hour_input("Invalid Hour format\n");
                    }
                    else
                    {
                        UL_time += (number * 60);
                        number = 0;
                    }
                } break;
                case 'm': case 'M':
                {   
                    // okavela hour, minute, day false unte, we make day true
                    // this is so that only one time these letters are encountered.
                    // malli encounter aithe we return false
                    if(!minute)
                    {
                        minute = true;
                    }
                    else
                    {
                        logwarn << "throwing 'invalid_time_input'";
                        throw invalid_time_input("Invalid Time format\n");
                    }

                    // to avoid 12d24h12342342m
                    if((day || hour) && number > 60)
                    {
                        logwarn << "throwing 'invalid_time_minute_input'";
                        throw invalid_time_minute_input("Invalid Minute format\n");
                    }
                    else
                    {
                        UL_time += number;
                        number = 0;
                    }
                } break;
                // okavela other than d, m, h letters osthe we return this as false string.
                default:
                {
                    logwarn << "throwing 'invalid_time_input'";
                    throw invalid_time_input("Invalid Time format\n");
                }
            } // switch end
        } // if end
        else
        {
            number *= 10;
            number += (c - '0');

            // to avoid 12d24h12342342 where minute doesnt have 'm' at the end
            if((day || hour) && number > 60)
            {
                logwarn << "throwing 'invalid_time_minute_input'";
                throw invalid_time_minute_input("Invalid Minute format\n");
            }
        } // else end
    } // range based for loop end
    
    /********************** check for 17374 and 12d15h12 kind of inputs... *********************************/ 
    // PROBLEM: will this work for 12345m ?
    // for strings like 1234, 12d15h12m, minute variable doesnt get envoked, so it stays on false... we modify the string based on that now...
    if(!minute && number > 0)
    {
        (day == true || hour == true) ? 
            UL_time += number : // this is for 12d15h12, last m got missed, for that cases, this line is needed
            UL_time = number; // this is for 1234, only numbers that are taken in as minutes
    }

    loginfo << "function end";
    return UL_time;
}





/*****************************************************************************************************************/





std::unordered_set<std::string> input::user::task_keywords()
{
    loginfo << "functions start";
    std::unordered_set<std::string> keywords;
    std::string user_input, chunk;
    std::cin.ignore();
    std::getline(std::cin, user_input);

    for(const char &c: user_input)
    {
        if(c == 32)
        {
            keywords.insert(chunk);
            chunk.clear();
        }
        else
        {
            chunk += c;
        }
    }
    keywords.insert(chunk);
    user_input.clear();
    chunk.clear();

    loginfo << "function end";
    return keywords;
}






////////////////////////////////////////////////////////////////////////////////////////////////////////

bool input::file::tasks_into_containers() noexcept(true)
{
    loginfo << "function start";
    // opening tasks.txt file
    std::ifstream tasks_file_reader("tasks.txt");

    // if opened file doesnt open, this function returns false
    if(!tasks_file_reader.is_open())
    {
        std::cerr << "No Tasks found\n";
        loginfo << "function end";
        return false;
    }
    
    std::string STR_line;

    // string is broken down here and new TASK objects are created and pushed into containers
    while(std::getline(tasks_file_reader, STR_line))
    {
        // creating a temporary task object
        task task_obj = convert::string_to_task_object(STR_line);

        VEC_tasks.push_back(std::make_shared<task>(task_obj)); // -------------------[]
        VEC_task_priority.push_back(VEC_tasks.back()); // __________________________/
        VEC_task_time.push_back(VEC_tasks.back()); // _____________________________/

        UOMAP_task_title[task_obj.title] = VEC_tasks.back();

        // searching by name goes easy...
        UOMAP_global_keywords[task_obj.title].push_back(VEC_tasks.back());

        if(task_obj.completed)
        {
            VEC_task_completed.push_back(VEC_tasks.back());
            VEC_task_completed.back()->ptr_completed = &VEC_task_completed[VEC_task_completed.size() - 1];
            VEC_task_completed.back()->ptr_not_completed = nullptr;
        }
        else
        {
            VEC_task_not_completed.push_back(VEC_tasks.back());
            VEC_task_not_completed.back()->ptr_not_completed = &VEC_task_not_completed[VEC_task_not_completed.size() - 1];
            VEC_task_not_completed.back()->ptr_completed = nullptr;
        }

            

        // keywords to store in unordred map so that searching globally would be easy
        for(auto &s: task_obj.keywords)
        {
            UOMAP_global_keywords[s].push_back(VEC_tasks.back());
        }
    }

    std::thread priority_sort_thread(
        []()
        {
            std::sort(VEC_task_priority.begin(), VEC_task_priority.end(),
                [](std::shared_ptr<task> a, std::shared_ptr<task> b)
                {
                    return a->priority < b->priority;
                }
            );
        }
    );
    
    std::thread time_sort_thread(
        []()
        {
            std::sort(VEC_task_time.begin(), VEC_task_time.end(),
                [](std::shared_ptr<task> a, std::shared_ptr<task> b)
                {
                    return a->time_needed < b->time_needed;
                }
            );
        }
    );
    
    priority_sort_thread.join();
    time_sort_thread.join(); 

    
    loginfo << "function end";
    return true;
}





/*****************************************************************************************************************/





bool output::file::tasks_into_file()
{
    loginfo << "Function start";
    std::ofstream tasks_file_writer("tasks.txt");

    for(std::shared_ptr<task> &ptr: VEC_tasks)
    {
        std::string data = "";

        data += (ptr->title + '|'
             + ptr->description + '|'
             + std::to_string(ptr->time_needed) + '|'
             + std::to_string(ptr->priority) + '|'
             + std::to_string(ptr->completed) + '|');

        for(const std::string &s: ptr->keywords)
        {
            data += (s + ',');
        }
        data.resize(data.size()-1);

        tasks_file_writer << data << '\n';
    }

    loginfo << "function end";
    return true;

}





/*******************************************************************************************************************/





void output::display::tasks(std::vector<std::shared_ptr<task>> &temp, int iterate, const std::string &message) noexcept(true)
{
    loginfo << "function start";
    //std::cout << "\n======================================================================================================\n\n";

    std::cout << '\n';

    for(int i = 0; i <= 100 - message.size(); i++)
    {
        if(i == (100 - message.size()) / 2)
        {
            std::cout << "  " << message << "  ";
        }
        else
        {
            std::cout << "-";
        }
    }

    std::cout << "\n\n";


    /************************** temporary code START ********************************/
    for(int i = 0; i < temp.size() && i < iterate; i++)
    {
        std::cout << temp[i]->title << "    "
                  << temp[i]->description << "    "
                  << convert::string_to_time_string(temp[i]->time_needed) << "    "
                  << temp[i]->priority << '\n';
    }
    /************************** temporary code END ********************************/

    std::cout << '\n';
    for(int i = 0; i < 104; i++)
    {
        std::cout << "-";
    }
    std::cout << '\n';
    loginfo << "function end";
}





void output::display::tasks(std::vector<std::shared_ptr<task>> &temp, long from_index, long to_index, const std::string &message) noexcept(true)
{
    loginfo << "function start";

    std::cout << '\n';

    for(int i = 0; i <= 100 - message.size(); i++)
    {
        if(i == (100 - message.size()) / 2)
        {
            std::cout << "  " << message << "  ";
        }
        else
        {
            std::cout << "-";
        }
    }

    std::cout << "\n\n";


    if(from_index > to_index)
    {
        for(long index = from_index; index >= to_index; index--)
        {
            std::cout << temp[index]->title << "    "
                      << temp[index]->description << "    "
                      << convert::string_to_time_string(temp[index]->time_needed) << "    "
                      << temp[index]->priority << '\n';
        }
    }
    else // (to_index <= from_index)
    {
         for(long index = from_index; index <= to_index; index++)
        {
            std::cout << temp[index]->title << "    "
                      << temp[index]->description << "    "
                      << convert::string_to_time_string(temp[index]->time_needed) << "    "
                      << temp[index]->priority << '\n';
        }
    }


    std::cout << '\n';
    for(int i = 0; i < 104; i++)
    {
        std::cout << "-";
    }
    std::cout << '\n';
    loginfo << "function end";
}





/*****************************************************************************************************************/





int get_index (std::vector<std::shared_ptr<task>> &container, unsigned long number, const char arg)
{
    int startindex = 0, endindex = container.size()-1, midindex = 0;


    if(arg == 'p' || arg == 'P')
    {
        // this loops locates where should the object be inserted...
        while(startindex < endindex)
        {
            midindex = startindex + (endindex - startindex) / 2;

            if(container[midindex]->priority > number)
            {
                endindex = midindex - 1;
            }
            else if(container[midindex]->priority < number)
            {
                startindex = midindex + 1;
            }
            else
            {
                while(container[midindex]->priority == number && midindex > 0)
                {
                    midindex--;
                }
                break;
            }
        }
    }
    else if(arg == 't' || arg == 'T')
    {
        // this loops locates where should the object be inserted...
        while(startindex < endindex)
        {
            midindex = startindex + (endindex - startindex) / 2;

            if(container[midindex]->time_needed > number)
            {
                endindex = midindex - 1;
            }
            else if(container[midindex]->time_needed < number)
            {
                startindex = midindex + 1;
            }
            else
            {
                while(container[midindex]->time_needed == number && midindex > 0)
                {
                    midindex--;
                }
                break;
            }
        }
    }

    return midindex;
}





/*****************************************************************************************************************/





void output::display::pshow(std::vector<std::string> &tokens)
{
    loginfo << "function start";

    unsigned long from_number = 0, to_number = 0;

    try
    {
        from_number = std::stoul(tokens.at(1));

        if(tokens.at(2) == "+")
        {
            output::display::tasks(VEC_task_priority,
                                   get_index(VEC_task_priority, from_number, 'p') + 1, //  + 1 bcuz returned index is one before the requied index...
                                   VEC_task_priority.size()-1,
                                   "PRIORITY");
        }
        else if(tokens.at(2) == "-")
        {
            output::display::tasks(VEC_task_priority,
                                   get_index(VEC_task_priority, from_number + 1, 'p'),
                                   0,
                                   "PRIORITY");
        }
        else
        {
            to_number = std::stoul(tokens.at(2));

            // this is bcuz get_index returns the number first time encountered in the vector...
            // this is fine for the from_number, but will be problematic for to_number...
            // so we increase to_number by 1 so that it would go to first encounterd index of to_number+1
            if(from_number > to_number)
            {
                from_number++;
            }
            // same as above... but for from_number
            else if(to_number >= from_number)
            {
                to_number++;
            }

            output::display::tasks(VEC_task_priority,
                                   get_index(VEC_task_priority, from_number, 'p'),
                                   get_index(VEC_task_priority, to_number, 'p'));
        }
    }
    catch (...)
    {
        std::cerr << "Not a valid priority number\n";
        logwarn << "Not a valid priority number";
    }

    loginfo << "function end";
}





/*****************************************************************************************************************/





void output::display::tshow(std::vector<std::string> &tokens)
{
    loginfo << "function start";

    unsigned long from_number = 0, to_number = 0;

    try
    {
        from_number = std::stoul(tokens.at(1));

        if(tokens.at(2) == "+")
        {
            output::display::tasks(VEC_task_time,
                                   get_index(VEC_task_time, from_number, 't'),
                                   VEC_task_time.size()-1);
        }
        else if(tokens.at(2) == "-")
        {
            output::display::tasks(VEC_task_time,
                                   get_index(VEC_task_time, from_number + 1, 't') - 1,
                                   0);
        }
        else
        {
            to_number = std::stoul(tokens.at(2));

            // this is bcuz get_index returns the number first time encountered in the vector...
            // this is fine for the from_number, but will be problematic for to_number...
            // so we increase to_number by 1 so that it would go to first encounterd index of to_number+1
            if(from_number > to_number)
            {
                from_number++;
            }
            // same as above... but for from_number
            else if(to_number >= from_number)
            {
                to_number++;
            }

            output::display::tasks(VEC_task_time,
                                   get_index(VEC_task_time, from_number, 't'),
                                   get_index(VEC_task_time, to_number, 't'));
        }
    }
    catch (...)
    {
        std::cerr << "Not a valid time\n";
        logwarn << "Not a valid time string";
    }

    loginfo << "function end";
}





/*****************************************************************************************************************/

