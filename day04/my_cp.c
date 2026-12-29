#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#define BUF_SIZE 4096
static ssize_t write_all(int fd ,const void *buf,size_t count){
    const unsigned char *p=(const unsigned char *)buf;
    size_t total_written=0;
    while(total_written<count){
        ssize_t n=write(fd,p+total_written,count-total_written);
        if(n<0){
            if(errno==EINTR){
                continue;
            }
            else{
                perror("write error");
                return -1;
            }
        }
        if(n==0){
            return -1;
        }
        total_written += (size_t)n;
        
    }
    return (ssize_t)total_written;
}
int main(int argc,char *argv[]){
    if(argc!=3){
        fprintf(stderr, "Usage: %s <src> <dst>\n", argv[0]);
        return 1;
    }
     int src_fd = open(argv[1], O_RDONLY);
        if(src_fd<0){
          perror("open src failed"); 
          return 1;  
        }
     
     int dst_fd=open(argv[2],O_WRONLY|O_CREAT|O_TRUNC,0644);
        if(dst_fd<0){
            perror("open dst failed");
             close(src_fd);
            return 1;
        }
     unsigned char buf[BUF_SIZE];
    ssize_t bytes_read;
     size_t total_bytes = 0;
    while(1){
        bytes_read = read(src_fd, buf, sizeof(buf));
        if(bytes_read==0){
            break;
        }
        if(bytes_read<0){
            if(errno==EINTR){
                continue;
            }
            else{
                perror("read failed");
                close(src_fd);
                close(dst_fd);
                return 1;
            }

        }
        if(write_all(dst_fd, buf, (size_t)bytes_read)<0){
            perror("write failed");
            close(src_fd);
            close(dst_fd);
            return 1;
        }
        else{
            total_bytes += (size_t)bytes_read;
        }

    }
    close(src_fd);
    close(dst_fd);
    printf("Copy done: %zu bytes\n", total_bytes);
    return 0;
}