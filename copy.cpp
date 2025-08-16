#include <iostream>
#include <stdio.h>
#include <fcntl.h> // for open syscall
#include <unistd.h> // for read and write syscall
#include <string>

void help() {
    std::cout<<"Command : copy source destination"<<"\n";
}

int main(int argc, char* argv[]) {
    if(argc < 3) {
        help();
        return -1;
    }

    int src_fd = open(argv[1], O_RDONLY);
    if(src_fd < 0) {
        perror("Error opening the source file");
        return -1;
    }

    int dst_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
    if(dst_fd < 0) {
        if(errno == EISDIR) {
            std::string dst_path = std::string(argv[2]) + "/" + argv[1];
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
            if(bytes_written < 0) {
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

    return 0;
}