#include "command_functions.hpp"

#include "containers.hpp" // needed for listall command/function
#include "functions.hpp"  // needed for find command
#include "io.hpp"         // needed for listall command/function
#include "logger.hpp"

#include <fstream> // needed for help command
#include <iostream>
#include <string> // string needed for help command

// reads 'commands.txt' file which has all the commands in it..
void f_help(std::vector<std::string> &tokens)
{
    std::ifstream help_text_reader(std::string(std::getenv("HOME")) +
                                   std::string("/.local/share/taskman/commands.txt"));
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
}

/*****************************************************************************************************************/

void f_pshow(std::vector<std::string> &tokens)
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

/*****************************************************************************************************************/

void f_tshow(std::vector<std::string> &tokens)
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

/*****************************************************************************************************************/

void f_find(std::vector<std::string> &tokens)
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

/*****************************************************************************************************************/

void f_completed(std::vector<std::string> &tokens)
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

/*****************************************************************************************************************/

void f_undone(std::vector<std::string> &tokens)
{
    if (tokens.size() > 1)
    {
        mark_task_as_undone(tokens);
    }
    else
    {
        std::cerr << "Where are the tasks?\n";
        logwarn << "No tasks given";
    }
}

/*****************************************************************************************************************/

void f_edit(std::vector<std::string> &tokens)
{
    if (tokens.size() > 1)
    {
        edit_task(tokens);
    }
    else
    {
        std::cerr << "Where are the task title(s)?\n";
        logwarn << "No tasks given";
    }
}

/*****************************************************************************************************************/

void f_delete(std::vector<std::string> &tokens)
{
    if (tokens.size() < 2)
    {
        std::cerr << "Need task names\n";
        logwarn << "No tasks given";
        return;
    }

    if (tokens.at(1) == "%ALL")
    {
        containers::clearall();
        std::cout << "Deleted all tasks\n";
    }
    else
    {
        containers::clear(tokens.at(1)) ? std::cout << "Deleted " << tokens.at(1) << "\n"
                                        : std::cout << tokens.at(1) << " does not exist\n";
    }
}

/*****************************************************************************************************************/

void f_listall(std::vector<std::string> &tokens)
{
    // shows tasks through priority till its end (thats why
    // VEC_task_priority.size() is given) else only 10 tasks will be
    // printed
    output::display::tasks(VEC_task_not_completed, VEC_task_not_completed.size(), "INCOMPLETE");
    output::display::tasks(VEC_task_completed, VEC_task_completed.size(), "COMPLETED");
}

/*****************************************************************************************************************/

void f_random(std::vector<std::string> &tokens)
{
}

/*****************************************************************************************************************/

void f_listdone(std::vector<std::string> &tokens)
{
    output::display::tasks(VEC_task_completed, VEC_task_completed.size(), "COMPLETED");
}

/*****************************************************************************************************************/

void f_showkw(std::vector<std::string> &tokens)
{
    loginfo_FNSTART;

    if (tokens.size() <= 1)
    {
        std::cerr << "Task names are required...\n";
        logwarn << "Didn't give task names, returning";
        return;
    }

    for (uint i = 1; i < tokens.size(); i++)
    {
        auto it = UOMAP_task_title.find(tokens.at(i));

        if (it == UOMAP_task_title.end())
        {
            std::cout << "\nNo such task name as '" << tokens.at(i) << "'";
        }
        else
        {
            std::cout << "\n'" << tokens.at(i) << "' Task Keywords: ";

            for (const std::string &s : it->second->keywords)
            {
                std::cout << s << "; ";
            }
        }
    }

    loginfo_FNEND;
}
