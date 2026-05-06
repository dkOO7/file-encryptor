#ifndef IO_HPP
#define IO_HPP

#include <fstream>
#include <string>
#include <memory>

class IO
{
public:
    IO(const std::string &file_path);
    ~IO();
    std::fstream getFileStream();
    void keepStreamOpen();

private:
    std::fstream file_stream;
    bool keep_open;
};

#endif
