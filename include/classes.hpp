#pragma once

#include <string>
#include <unordered_set>

struct Task
{
    std::string title, description;
    unsigned long time_needed, priority;
    bool completed;
    std::unordered_set<std::string> keywords;
    size_t completed_vec_index, not_completed_vec_index;

    /**************** default ctor & mtor START ****************/

    Task() = default;
    Task(const Task &) = default;
    Task(Task &&) noexcept = default;

    Task &operator=(const Task &) = default;
    Task &operator=(Task &&) noexcept = default;

    /************ default ctor & mtor END ****************/

    Task(std::string, std::string, unsigned long, unsigned long, bool);

    // overload 1; converts string to Task object
    Task operator()(const std::string &);
    friend std::ostream &operator<<(std::ostream &, const Task &);
};

struct T
{
};

class exception
{
    const std::string message;

  public:
    exception();
    exception(const std::string &);
    void what();
};

class invalid_time_input : public exception
{
  public:
    invalid_time_input();
    invalid_time_input(const std::string &);
};

class invalid_time_hour_input : public invalid_time_input
{
  public:
    invalid_time_hour_input();
    invalid_time_hour_input(const std::string &);
};

class invalid_time_day_input : public invalid_time_input
{
  public:
    invalid_time_day_input();
    invalid_time_day_input(const std::string &);
};

class invalid_time_minute_input : public invalid_time_input
{
  public:
    invalid_time_minute_input();
    invalid_time_minute_input(const std::string &);
};
