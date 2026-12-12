// functions.cpp

#include "functions.hpp"

#include "classes.hpp"    // for task class and exceptions
#include "containers.hpp" // for global variables
#include "io.hpp"         // for input outputs
#include "logger.hpp"     // for logs

#include <fstream>  // for ifstream for help command
#include <iostream> // for cerr
#include <memory>
#include <string>
#include <thread>
#include <vector>

void test()
{
    //    output::display::tasks(VEC_task_completed, VEC_task_completed.size());
    //    output::display::tasks(VEC_task_not_completed,
    //    VEC_task_not_completed.size());
}

bool is_valid_time_string(const std::string &time)
{
    bool hour = false, minute = false, day = false;
    unsigned long number = 0, UL_time = 0;

    for (const char &c : time)
    {
        if (!(c >= '0' && c <= '9'))
        {
            switch (c)
            {
            case 'd':
            case 'D':
            {
                // okavela hour, minute, day false unte, we make day true
                // this is so that only one time these letters are encountered.
                // malli encounter aithe we return false
                if (!hour && !minute &&
                    !day) // !minute && !hour is to avoid 12m15h kind...
                {
                    day = true;
                    UL_time += (number * 24 * 60);
                    number = 0;
                }
                else
                {
                    logwarn << "returning cuz invalid_time_day_input";
                    return false;
                }
            }
            break;
            case 'h':
            case 'H':
            {
                // okavela hour, minute, day false unte, we make day true
                // this is so that only one time these letters are encountered.
                // malli encounter aithe we return false
                if (!minute && !hour) // !minute is to avoid 12m15h kind...
                {
                    hour = true;
                }
                else
                {
                    logwarn << "returning cuz 'invalid_time_day_input'";
                    return false;
                }
                // to avoid 12d12345d....
                if (day && number > 24)
                {
                    logwarn << "returning cuz invalid_time_hour_input'";
                    return false;
                }
                else
                {
                    UL_time += (number * 60);
                    number = 0;
                }
            }
            break;
            case 'm':
            case 'M':
            {
                // okavela hour, minute, day false unte, we make day true
                // this is so that only one time these letters are encountered.
                // malli encounter aithe we return false
                if (!minute)
                {
                    minute = true;
                }
                else
                {
                    logwarn << "returning cuz 'invalid_time_input'";
                    return false;
                }

                // to avoid 12d24h12342342m
                if ((day || hour) && number > 60)
                {
                    logwarn << "returning cuz 'invalid_time_minute_input'";
                    return false;
                }
                else
                {
                    UL_time += number;
                    number = 0;
                }
            }
            break;
            // okavela other than d, m, h letters osthe we return this as false
            // string.
            default:
            {
                logwarn << "returning cuz 'invalid_time_input'";
                return false;
            }
            } // switch end
        } // if end
        else
        {
            number *= 10;
            number += (c - '0');

            // to avoid 12d24h12342342 where minute doesnt have 'm' at the end
            if ((day || hour) && number > 60)
            {
                logwarn << "returning cuz 'invalid_time_minute_input'";
                return false;
            }
        } // else end
    } // range based for loop end

    return true;
}

/***********************************************************************************************************************/

void find_task_and_display(std::vector<std::string> &tokens)
{
    for (int index = 1; index < tokens.size(); index++)
    {
        output::display::tasks(UOMAP_global_keywords[tokens[index]],
                               UOMAP_global_keywords[tokens[index]].size(),
                               tokens[index]);
    }
}

/***********************************************************************************************************************/

void add_task_to_containers(task new_task)
{
    loginfo << "function start";
    // this pushes into main vector, that is VEC_tasks....
    VEC_tasks.push_back(std::make_shared<task>(new_task));

    auto insert_task = [](std::vector<std::shared_ptr<task>> &container,
                          const char arg) mutable
    {
        int startindex = 0, endindex = container.size() - 1, midindex = 0;

        if (arg == 'p' || arg == 'P')
        {
            // this loops locates where should the object be inserted...
            while (startindex < endindex)
            {
                midindex = startindex + (endindex - startindex) / 2;

                if (container[midindex]->priority > VEC_tasks.back()->priority)
                {
                    endindex = midindex - 1;
                }
                else if (container[midindex]->priority <
                         VEC_tasks.back()->priority)
                {
                    startindex = midindex + 1;
                }
                else
                {
                    break;
                }
            }

            container.insert(container.begin() + midindex, VEC_tasks.back());
        }
        else if (arg == 't' || arg == 'T')
        {
            // this loops locates where should the object be inserted...
            while (startindex < endindex)
            {
                midindex = startindex + (endindex - startindex) / 2;

                if (container[midindex]->time_needed >
                    VEC_tasks.back()->time_needed)
                {
                    endindex = midindex - 1;
                }
                else if (container[midindex]->time_needed <
                         VEC_tasks.back()->time_needed)
                {
                    startindex = midindex + 1;
                }
                else
                {
                    break;
                }
            }

            container.insert(container.begin() + midindex, VEC_tasks.back());
        }
    };

    std::thread priority_insert_thread(insert_task, std::ref(VEC_task_priority),
                                       'p');
    std::thread time_insert_thread(insert_task, std::ref(VEC_task_time), 't');

    priority_insert_thread.join();
    time_insert_thread.join();

    if (new_task.completed)
    {
        VEC_task_completed.push_back(VEC_tasks.back());
        VEC_task_completed.back()->completed_vec_index =
            VEC_task_completed.size() - 1;
    }
    else
    {
        VEC_task_not_completed.push_back(VEC_tasks.back());
        VEC_task_not_completed.back()->not_completed_vec_index =
            VEC_task_not_completed.size() - 1;
    }

    UOMAP_task_title[new_task.title] = VEC_tasks.back();

    // searching by name goes easy...
    UOMAP_global_keywords[new_task.title].push_back(VEC_tasks.back());

    for (const std::string &s : new_task.keywords)
    {
        UOMAP_global_keywords[s].push_back(VEC_tasks.back());
    }

    loginfo << "function end";
}

/*****************************************************************************************************************/

void create_new_task(const std::vector<std::string> &tokens)
{
    loginfo << "function start";

    task new_task;

    try
    {
        // Task title input
        if (tokens.size() <= 1)
        {
            std::cout << "Task Title: ";
            std::getline(std::cin, new_task.title);

            if (UOMAP_task_title.find(new_task.title) != UOMAP_task_title.end())
            {
                std::cout << "A task already exists with that title\n";
                logwarn << "Existing task title entered.... returning";
                loginfo << "function end";
                return;
            }
        }
        else
        {
            if (UOMAP_task_title.find(tokens.at(1)) != UOMAP_task_title.end())
            {
                std::cout << "A task already exists with that title\n";
                logwarn << "Existing task title entered.... returning";
                loginfo << "function end";
                return;
            }
            new_task.title = tokens.at(1);
        }

        // Task description input
        if (tokens.size() <= 2)
        {
            std::cout << "Task Description: ";
            std::getline(std::cin, new_task.description);
        }
        else
        {
            new_task.description = tokens.at(2);
        }

        // Task time_needed input
        if (tokens.size() <= 3)
        {
            std::cout << "Time needed to complete this task(XdXhXm): ";
            new_task.time_needed = input::user::string_to_time();
        }
        else
        {
            if (is_valid_time_string(tokens.at(3)))
            {
                new_task.time_needed =
                    input::user::string_to_time(tokens.at(3));
            }
            else
            {
                loginfo << "Invalid time Format";
                throw invalid_time_input("Invalid Format\n");
            }
        }

        // Task Priority input
        if (tokens.size() <= 4)
        {
            std::cout << "Priority of this task compared to other tasks (0 < "
                         "priority <= 10): ";
            std::cin >> new_task.priority;
            if (new_task.priority > 10)
            {
                new_task.priority = 10;
            }
        }
        else
        {
            try
            {
                new_task.priority = std::stoul(tokens.at(4));
                if (new_task.priority > 10)
                {
                    new_task.priority = 10;
                }
            }
            catch (...)
            {
                std::cerr << "Priority Should be a number 0 < and <= 10\n";
                logwarn << "returning cuz priority is not a number";
                return;
            }
        }

        std::cout
            << "Keyword to identify this task (space seperates keywords): ";
        new_task.keywords = input::user::task_keywords();

        new_task.completed = false;

        try
        {
            add_task_to_containers(new_task);
        }
        catch (...)
        {
            std::cerr
                << "Standard Exception: in function.cpp -> create_new_task()\n";
            logwarn << "Caught an exception";
        }

        std::cout << "Succesfully added Task into database\n";
    }
    catch (exception &excep)
    {
        excep.what();
    }
    catch (...)
    {
        std::cerr << "functions.cpp -> create_new_task() -> standard error "
                     "probably...\n";
        logwarn << "Caught an exception";
    }
    loginfo << "function end";
}

/*****************************************************************************************************************/

void mark_task_as_done(std::vector<std::string> &tokens)
{
    loginfo << "Function start";
    for (int index = 1; index < tokens.size(); index++)
    {

        if (UOMAP_global_keywords.find(tokens[index]) ==
            UOMAP_global_keywords.end())
        {
            std::cerr << "No tasks found for " << tokens[index] << '\n';
            continue;
        }

        std::shared_ptr<task> task_ptr = UOMAP_task_title[tokens[index]];

        if (task_ptr->completed)
        {
            std::cerr << task_ptr->title << " is already marked as completed\n";
            continue;
        }

        task_ptr->completed = true;

        // Crashes here... blunder line this is >:(
        // VEC_task_not_completed[task_ptr->not_completed_vec_index].reset();
        VEC_task_completed.push_back(task_ptr);
        VEC_task_not_completed.erase(VEC_task_not_completed.begin() +
                                     task_ptr->not_completed_vec_index);

        task_ptr->completed_vec_index = VEC_task_completed.size() - 1;
        task_ptr->not_completed_vec_index = 0;

        std::cout << "\nMarked " << task_ptr->title << " as COMPLETED\n";
    }

    loginfo << "function end";
}

/*****************************************************************************************************************/

void start() noexcept(true)
{

    std::vector<std::string> tokens;
    loginfo << "============ NEW START ============\n\n";
    loginfo << "function start";
    // loads task objects into VEC_task, VEC_task_priority, VEC_task_time,
    // UOMAP_global_keywords
    if (input::file::tasks_into_containers())
    {
        output::display::tasks(VEC_task_not_completed, 10, "INCOMPLETE");
    }
    else
    {
        logerr << "Couldn't load task objects into containers";
    }

    while (true)
    {
        tokens = input::user::get_tokens();
        try
        {
            if (tokens.at(0) == "new")
            {
                create_new_task(tokens);
                tokens.clear();
            }
            else if (tokens.at(0) == "listall" || tokens.at(0) == "showall")
            {
                // shows tasks through priority till its end (thats why
                // VEC_task_priority.size() is given) else only 10 tasks will be
                // printed
                output::display::tasks(VEC_task_not_completed,
                                       VEC_task_not_completed.size(),
                                       "INCOMPLETE");
                output::display::tasks(VEC_task_completed,
                                       VEC_task_completed.size(), "COMPLETED");
            }
            else if (tokens.at(0) == "random")
            {
            }
            else if (tokens.at(0) == "help")
            {
                std::ifstream help_text_reader("commands.txt");
                std::string line;

                if (help_text_reader.is_open())
                {
                    while (std::getline(help_text_reader, line))
                    {
                        std::cout << line << '\n';
                    }
                }
                else
                {
                    std::cerr << "Could not open commands.txt\n";
                }
                tokens.clear();
            }
            else if (tokens.at(0) == "exit")
            {
                std::cout << "Saving into file..." << '\n';
                if (output::file::tasks_into_file())
                {
                    std::cout << "Done\n";
                    loginfo << "function end";
                    loginfo << "============ END ============";
                    return;
                }

                std::cout << "Couldn't save into file..\n";
            }
            else if (tokens.at(0) == "pshow" || tokens.at(0) == "showp")
            {
                if (tokens.size() == 3)
                {
                    output::display::pshow(tokens);
                }
                else
                {
                    std::cerr << "Wrong usage of command\n";
                    logwarn << "Wrong usage of pshow command";
                }
            }
            else if (tokens.at(0) == "tshow" || tokens.at(0) == "showt")
            {
                if (tokens.size() == 3)
                {
                    output::display::tshow(tokens);
                }
                else
                {
                    std::cerr << "Wrong usage of command\n";
                    logwarn << "Wrong usage of tshow command";
                }
            }
            else if (tokens.at(0) == "save")
            {
                std::cout << "Saving into file..." << '\n';
                output::file::tasks_into_file();
                std::cout << "Done\n";
            }
            else if (tokens.at(0) == "find" || tokens.at(0) == "search")
            {
                if (tokens.size() > 1)
                {
                    find_task_and_display(tokens);
                }
                else
                {
                    std::cerr << "Needs Keywords to find the task...\n";
                    logwarn << "no keywords are given";
                }
            }
            else if (tokens.at(0) == "completed" || tokens.at(0) == "done")
            {
                if (tokens.size() > 1)
                {
                    mark_task_as_done(tokens);
                }
                else
                {
                    std::cerr << "Where are the tasks?\n";
                    logwarn << "No tasks given";
                }
            }
            ///////////////////////////////////
            else if (tokens.at(0) == "test")
            {
                test();
            }
            //////////////////////////////////
            else
            {
                std::cerr << "Unknown command: " << tokens[0] << '\n';
            }
        }
        catch (...)
        {
        }

        tokens.clear();
    }
}
