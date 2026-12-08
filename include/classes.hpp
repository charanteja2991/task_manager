#pragma once

#include <string>
#include <unordered_set>
#include <memory>

struct task
{
    std::string title, description;
    unsigned long time_needed, priority;
	bool completed;
    std::unordered_set<std::string> keywords;
    std::shared_ptr<std::shared_ptr<task>> ptr_completed, ptr_not_completed;

    /**************** default ctor & mtor START ****************/

    task() = default;
    task(const task &) = default;
    task(task &&) noexcept= default;
    
    task& operator= (const task &) = default;
    task& operator= (task &&) noexcept = default;

    /************ default ctor & mtor END ****************/

    task(std::string, std::string, unsigned long, unsigned long, bool);


    // overload 1; converts string to task object 
    task operator() (const std::string &);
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





class invalid_time_hour_input: public invalid_time_input
{
public:
    invalid_time_hour_input();
    invalid_time_hour_input(const std::string &);
};





class invalid_time_day_input: public invalid_time_input
{
public:
    invalid_time_day_input();
    invalid_time_day_input(const std::string &);
};





class invalid_time_minute_input: public invalid_time_input 
{
public:
    invalid_time_minute_input();
    invalid_time_minute_input(const std::string &);
};
