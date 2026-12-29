#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include<stdint.h>
#pragma pack(push, 1)
typedef struct {
       uint32_t seq;        // 采集序号（如 1, 2, 3）
       int16_t  temp_x10;   
       uint16_t humi_x10;  
   } SensorRecord;
#pragma pack(pop)
int main(void){
     SensorRecord logs[3] = {
          {1, 254, 602},
          {2, 268, 585},
          {3, 271, 590}
      };
    int fd=open("sensor_data.bin",O_RDWR|O_CREAT|O_TRUNC,0644);
    if(fd<0){
        perror("opean failed");
        return 1;
    } 
    ssize_t written = write(fd, logs, sizeof(logs));
    if(written != (ssize_t)sizeof(logs)){
        perror("write failed");
        close(fd);
        return 1;
    }
   off_t file_size = lseek(fd, 0, SEEK_END);
    if(file_size == (off_t)-1){
        perror("leak end failed");
        close(fd);
        return 1;
    }
    printf("文件总长度为%ld\n",(long)file_size);
    off_t target_offset = (off_t)(1 * sizeof(SensorRecord));
    if(lseek(fd, target_offset, SEEK_SET) == (off_t)-1){
        perror("lseak failed");
        close(fd);
        return 1;
    }
    SensorRecord rec;
   
    if (read(fd, &rec, sizeof(rec)) != (ssize_t)sizeof(rec)) 
    { perror("read failed");
         close(fd); 
         return 1; }
    printf("Record[1]: seq=%u, temp=%.1fC, humi=%.1f%%\n", rec.seq, rec.temp_x10 / 10.0, rec.humi_x10 / 10.0);

  
close(fd);

  
return 0;

}
