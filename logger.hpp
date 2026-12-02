#pragma once

#include <string>
#include <fstream>

extern std::ofstream logfile;

#define loginfo logger(logfile, 'i', __FILE__, __LINE__, __PRETTY_FUNCTION__)
#define logerr logger(logfile, 'e', __FILE__, __LINE__, __PRETTY_FUNCTION__)
#define logwarn logger(logfile, 'w', __FILE__, __LINE__, __PRETTY_FUNCTION__)




class logger
{
    std::string level, filename, function_name;
    unsigned int line;
    std::ofstream &logfile;

    std::string get_current_time_stamp();
public:

    logger(std::ofstream&, char, const std::string&, int, const std::string&);
    
    template <typename data_type>
    logger& operator << (const data_type &data);
};
