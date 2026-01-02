#include <iostream>
#include <stdio.h>
#include <fcntl.h> // for open syscall
#include <unistd.h> // for read and write syscall
#include <string>
#include <cstring>
#include <sys/stat.h>

void help() {
    std::cout<<"Command : copy source destination"<<"\n";
}

const char* getFileName(const char* path)
{
    const char* extractPath = strrchr(path, '/');
    return extractPath ? extractPath+1 : path;
}

int copyFile(const char* sourcePath, char* destPath)
{
    std::cout<<"source: "<<sourcePath<<" "<<"Destination: "<<destPath<<std::endl;
    int src_fd = open(sourcePath, O_RDONLY);
    if(src_fd < 0) {
        perror("Error opening the source file");
        return -1;
    }

    sourcePath = getFileName(sourcePath);

    int dst_fd = open(destPath, O_WRONLY | O_CREAT | O_TRUNC, 0664);
    if(dst_fd < 0) {
        if(errno == EISDIR) {
            std::string dst_path = std::string(destPath) + "/" + std::string(sourcePath);
            dst_fd = open(dst_path.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0664);
            if(dst_fd < 0) {
                perror("Error creating the file");
                return -1;
            }
        }
        else {
            perror("Error opening the destination file");
            return -1;
        }
    }

    std::cout<<src_fd<<" "<<dst_fd<<std::endl;

    char buffer[4096];
    ssize_t bytes_read;

    while( (bytes_read = read(src_fd, buffer, sizeof(buffer))) > 0 ) {
        ssize_t bytes_written = 0;
        while( bytes_written < bytes_read ) {
            ssize_t res = write(dst_fd, buffer+bytes_written, bytes_read-bytes_written);
            if(res < 0) {
                perror("Error in writing the data to destination file");
                return -1;
            }
            bytes_written+=res;
        }
        
    }
    if(bytes_read < 0) {
        perror("Error reading the source file");
        return -1;
    }

    close(src_fd);
    close(dst_fd);
}

void copyFileRecursive(char* sourcePath, char* destPath)
{

}

int main(int argc, char* argv[]) {
    if(argc < 3) {
        help();
        return -1;
    }

    for(int i=0; i<argc; i++) {
        std::cout<<argv[i]<<" ";
    }
    std::cout<<"\n";

    std::cout<<"argc : "<<argc<<"\n";

    struct stat st;

    for(int i=1; i<=argc-2; i++)
    {
        if(stat(argv[i], &st) == -1)
        {
            perror("stat failed");
            return -1;
        }

        if(S_ISREG(st.st_mode))
        {
            std::cout<<"argv "<<i<<" "<<argv[i]<<std::endl;
            copyFile(argv[i], argv[argc-1]);
        }
        else if(S_ISDIR(st.st_mode))
        {
            copyFileRecursive(argv[1], argv[argc-1]);

        }
    }

    return 0;
}