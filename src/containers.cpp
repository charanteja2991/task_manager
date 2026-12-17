// container.cpp

#include "containers.hpp"

#include "logger.hpp"

// this is where all the main tasks addresses are lived.
std::vector<std::shared_ptr<Task>> VEC_tasks;

// these sort pointers according to priority an  d time
std::vector<std::shared_ptr<Task>> VEC_task_priority, VEC_task_time, VEC_task_completed,
    VEC_task_not_completed;

// hash map for string : *tasks that makes searching easy through keywords
std::unordered_map<std::string, std::vector<std::shared_ptr<Task>>> UOMAP_global_keywords;

// hash map for string : *tasks that makes finding the task by title name
// easy...
std::unordered_map<std::string, std::shared_ptr<Task>> UOMAP_task_title;

void containers::clearall()
{
    loginfo_FUNSTART;

    VEC_tasks.clear();
    VEC_task_priority.clear();
    VEC_task_time.clear();
    VEC_task_completed.clear();
    VEC_task_not_completed.clear();
    UOMAP_global_keywords.clear();
    UOMAP_task_title.clear();

    loginfo_FUNEND;
}

/*****************************************************************************************************************/

bool containers::clear(const std::string &name)
{
    loginfo_FUNSTART;

    auto it = UOMAP_task_title.find(name);

    if (it == UOMAP_task_title.end())
    {
        return false;
        logwarn << "Returning cuz no value found";
    }

    // UOMAP_task_title.erase(name);
    std::shared_ptr<Task> task_ptr = it->second;
    (task_ptr->title).clear();
    (task_ptr->description).clear();
    (task_ptr->keywords).clear();

    loginfo_FUNEND;
    return true;
}
