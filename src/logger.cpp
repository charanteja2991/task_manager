// logger.cpp

#include "logger.hpp"

#include <iostream>
#include <sstream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <string>


std::ofstream logfile("tmlog.log", std::ios::app);

#define loginfo logger(logfile, 'i', __FILE__, __LINE__, __PRETTY_FUNCTION__)
#define logerr logger(logfile, 'e', __FILE__, __LINE__, __PRETTY_FUNCTION__)
#define logwarn logger(logfile, 'w', __FILE__, __LINE__, __PRETTY_FUNCTION__)



/************************************************************************************************/


std::string logger::get_current_time_stamp()
{
    /*************** COPIED FROM AI *********************/

    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::stringstream ss;

    ss << std::put_time(std::localtime(&now_c), "%d-%m-%Y %H:%M:%S");
    return ss.str();

    /****************************************************/
}


/************************************************************************************************/


logger::logger(std::ofstream &logfile_, char c, const std::string &filename, int line, const std::string &function_name) : logfile(logfile_), filename(filename), line(line), function_name(function_name)
{
    switch(c)
    {
        case 'e': case 'E':
            level = "ERROR";
            break;
        case 'w': case 'W':
            level = "WARNING";
            break;
        case 'i': case 'I':
            level = "INFO";
        default:
            {}
    }
}


/************************************************************************************************/


/*template <typename data_type>
logger& logger::operator << (const data_type &data)
{
    // logformat: [time & date] <filename> (line) 'function_name' [level] = message
    logfile << "[" << get_current_time_stamp() << "] <"
            << filename << "> ("
            << line << ") '"
            << function_name << "' ["
            << level << "] = "
            << data << std::endl;

    return *this;
}*/
