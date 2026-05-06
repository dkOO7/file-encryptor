#include <iostream>
#include <filesystem>
#include <algorithm>
#include <cctype>
#include "./src/app/processes/ProcessManagement.hpp"
#include "./src/app/processes/Task.hpp"

namespace fs = std::filesystem;

int main(int argc, char *argv[])
{
    std::string directory;
    std::string action;

    std::cout << "Enter the Directory Path: " << std::endl;
    std::getline(std::cin, directory);

    std::cout << "Enter the Action \n1.Encrypt\n2.Decrypt\n";
    std::getline(std::cin, action);

    std::transform(action.begin(), action.end(), action.begin(),
                   [](unsigned char c)
                   { return std::tolower(c); });

    Action actionType = Action::DECRYPT;
    if (action == "1" || action == "encrypt")
    {
        actionType = Action::ENCRYPT;
    }

    try
    {
        if (fs::exists(directory) && fs::is_directory(directory))
        {
            ProcessManagement processManagement;
            for (const auto &entry : fs::recursive_directory_iterator(directory))
            {
                if (entry.is_regular_file())
                {
                    std::string filePath = entry.path().string();
                    IO io(filePath);
                    std::fstream f_stream = io.getFileStream();
                    if (f_stream.is_open())
                    {
                        auto task = std::make_unique<Task>(std::move(f_stream), actionType, filePath);
                        processManagement.submitToQueue(std::move(task));
                    }
                    else
                    {
                        std::cout << "Unable to open the file: " << filePath << std::endl;
                    }
                }
            }
            processManagement.executeTasks();
        }
        else
        {
            std::cout << "Invalid directory path: " << std::endl;
        }
    }
    catch (const fs::filesystem_error &ex)
    {
        std::cout << "Filesystem error: " << ex.what() << std::endl;
    }
}
