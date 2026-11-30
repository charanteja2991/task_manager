#pragma once

#include "classes.cpp"

#include <iostream>
#include <string>
#include <vector>

namespace input
{
    namespace user
    {
        std::vector<std::string> get_tokens() noexcept(true)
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




        
        unsigned long string_to_time(std::string time = "")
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





        std::unordered_set<std::string> task_keywords()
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
    } // user namespace end

////////////////////////////////////////////////////////////////////////////////////////////////////////

    namespace file
    {
        
    } // file namespace end
}
