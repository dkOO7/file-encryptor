#include <iostream>
#include "IO.hpp"
#include <fstream>

IO::IO(const std::string &file_path) : keep_open(false)
{
    file_stream.open(file_path, std::ios::in | std::ios::out | std::ios::binary);
    if (!file_stream.is_open())
    {
        std::cout << "File not opened: " << file_path << std::endl;
    }
}

std::fstream IO::getFileStream()
{
    keep_open = true;
    return std::move(file_stream);
}

void IO::keepStreamOpen()
{
    keep_open = true;
}

IO::~IO()
{
    if (file_stream.is_open() && !keep_open)
    {
        file_stream.close();
    }
}
