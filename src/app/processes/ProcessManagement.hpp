#ifndef P_M_HPP
#define p_M_HPP

#include <queue>
#include <iostream>
#include "Task.hpp"
#include <memory>


class ProcessManagement{

    public:
        ProcessManagement();
        bool submitToQueue(std::unique_ptr<Task> task);
        void executeTasks();

    private:
        std::queue<std::unique_ptr<Task>> taskQueue;
};




#endif
