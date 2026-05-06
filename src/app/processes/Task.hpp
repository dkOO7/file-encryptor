#ifndef TASK_HPP
#define TASK_HPP

#include <string>
#include <iostream>
#include <sstream>
#include "../fileHandling/IO.hpp"

enum class Action
{
    ENCRYPT,
    DECRYPT
};

struct Task
{
    std::fstream f_stream;
    Action action;
    std::string filepath;

    Task(std::fstream &&stream, Action act, std::string filepath) : f_stream(std::move(stream)), action(act), filepath(filepath) {};

    std::string toString()
    {
        std::ostringstream oss;
        oss << filepath << "," << (action == Action::ENCRYPT ? "ENCRYPT" : "DECRYPT");

        //  encrypt test.txt
        // test.txt,encrypt
        return oss.str();
    }

    static Task fromString(const std::string &taskData)
    {
        std::istringstream iss(taskData);
        std::string filePath;
        std::string actionStr;

        if (std::getline(iss, filePath, ',') && std::getline(iss, actionStr)){
            // test.txt , encrypt
            Action action = (actionStr == "ENCRYPT")? Action::ENCRYPT: Action::DECRYPT;
            IO io(filePath);
            std::fstream f_stream = io.getFileStream();
            if(f_stream.is_open()){
                return Task(std::move(f_stream), action , filePath);
            }
            else{
                throw std::runtime_error("Failed to open file: "+ filePath);
            }
        }
        else{
            throw std::runtime_error("Invalid task data format");
        }
    }
};

#endif
