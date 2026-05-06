#include "Cryption.hpp"
#include "../processes/Task.hpp"
#include "../fileHandling/ReadEnv.hpp"

int executeCryption(const std::string &taskData)
{
    Task task = Task::fromString(taskData);
    ReadEnv env;

    std::string envKey = env.getenv();
    int key = std::stoi(envKey);

    if (task.action == Action::ENCRYPT)
    {
        char ch;
        task.f_stream.clear();
        task.f_stream.seekg(0);

        while (task.f_stream.get(ch))
        {
            std::streampos pos = task.f_stream.tellg();

            unsigned char uch = static_cast<unsigned char>(ch);
            uch = (uch + key) % 256;

            ch = static_cast<char>(uch);

            task.f_stream.seekp(pos - std::streamoff(1));
            task.f_stream.put(ch);

            task.f_stream.seekg(pos);
        }
    }
    else
    {
        char ch;
        task.f_stream.clear();
        task.f_stream.seekg(0);

        while (task.f_stream.get(ch))
        {
            unsigned char uch = static_cast<unsigned char>(ch);
            uch = (uch - key + 256) % 256;
            ch = static_cast<char>(uch);

            task.f_stream.seekp(-1, std::ios::cur);
            task.f_stream.put(ch);
        }
    }
    task.f_stream.close();
    return 0;
}
