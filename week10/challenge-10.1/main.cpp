#include <iostream>
#include <string>
#include <stdexcept>
#include <unistd.h>
#include <fcntl.h>


class FileWriter {
    int fd;
    public:
        FileWriter(std::string name) {fd = open(name.c_str(), O_WRONLY | O_TRUNC | O_CREAT, 0666); if(fd == -1){throw std::runtime_error("error opening file");}}
        ~FileWriter(){close(fd);}
        void write(std::string data);
        FileWriter(const FileWriter&) = delete;
        FileWriter& operator=(const FileWriter&) = delete;
        FileWriter(FileWriter&&) = delete;
        FileWriter& operator=(const FileWriter&&) = delete;

};

void FileWriter::write(std::string data){
    // Write the data.
    ssize_t bytes_written;

    if ((bytes_written = ::write(fd, data.c_str(), data.size())) == -1)
        throw std::runtime_error("error writing file");

    if (static_cast<size_t>(bytes_written) != data.size())
        throw std::runtime_error("incomplete write");
}

void write_to_file(std::string filename, std::string data)
{
    FileWriter fw(filename);
    fw.write(data);
}

int main()
{
    write_to_file("foo.txt", "This is bad foo\n");
    write_to_file("bar.txt", "This is bad bar\n");
}