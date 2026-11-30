#pragma once

#include "logger.cpp"

#include <string>
#include <unordered_set>
#include <iostream>


struct task
{
    std::string title, description;
    unsigned long time_needed, priority;
	bool completed;
	std::unordered_set<std::string> keywords;

    /**************** default ctor & mtor START ****************/

    task() = default;
    task(const task&) = default;
    task(task&&) noexcept= default;
    
    task& operator= (const task&) = default;
    task& operator= (task&&) noexcept= default;

    /************ default ctor & mtor END ****************/

    task(std::string tit, std::string desc = "NULL", unsigned long tm_needed = 0, unsigned long pri = 0, bool isdone = false) :
        title(tit), description(desc), time_needed(tm_needed), priority(pri), completed(isdone) {}


    // overload 1; converts string to task object 
    task operator() (const std::string &str)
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
};





class exception
{
    const std::string message;
public:
    exception() : message("classes.cpp -> exception::what()") {}
    exception(const std::string &msg) : message(msg) {}
    void what() { std::cerr << message << '\n'; }
};





class invalid_time_input : public exception
{
public:
    invalid_time_input() : exception("classes.cpp -> invalid_time_input") {}
    invalid_time_input(const std::string &msg) : exception(msg) {}
};





class invalid_time_hour_input: public invalid_time_input
{
public:
    invalid_time_hour_input():invalid_time_input("classes.cpp -> invalid_time_hour_input") {}
    invalid_time_hour_input(const std::string &msg) : invalid_time_input(msg) {}
};





class invalid_time_day_input: public invalid_time_input
{
public:
    invalid_time_day_input(): invalid_time_input("classes.cpp -> invalid_time_day_input") {}
    invalid_time_day_input(const std::string &msg) : invalid_time_input(msg) {}
};





class invalid_time_minute_input: public invalid_time_input 
{
public:
    invalid_time_minute_input(): invalid_time_input("classes.cpp -> invalid_time_minute_input") {}
    invalid_time_minute_input(const std::string &msg) : invalid_time_input(msg) {}
};
