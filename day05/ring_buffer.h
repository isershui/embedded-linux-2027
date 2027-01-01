 
#ifndef RING_BUFFER_H    
#define RING_BUFFER_H
#include <stddef.h>
#include <stdint.h>
#include <pthread.h>

// 网关遥测数据包（以后 AHT20 和 Modbus 采到的数据直接塞这个结构体！）
typedef struct {
    uint32_t seq;         // 递增序号（方便验证零丢包、零乱序）
    uint32_t timestamp;   // 时间戳（秒）
    uint8_t  sensor_id;   // 传感器编号（如 1=AHT20，2=Modbus）
    float    temperature; // 温度（℃）
    float    humidity;    // 湿度（%RH）
} SensorData;

// 线程安全环形缓冲区（数据 + 锁 + 条件变量 全部打包在一起）
typedef struct {
    SensorData     *buf;       // 堆上动态分配的环形数组
    size_t          capacity;  // 总容量（最多能存多少条）
    size_t          head;      // 写下标（生产者往这写，写完 (head + 1) % capacity）
    size_t          tail;      // 读下标（消费者从这取，取完 (tail + 1) % capacity）
    size_t          count;     // 当前已存条数（0 = 空，capacity = 满）
    int             shutdown;  // 停机标志（0 = 正常运行，1 = 准备退出，防止死等）
    pthread_mutex_t mutex;     // 保护上面所有字段的互斥锁
    pthread_cond_t  not_full;  // 生产者休息室（满的时候在这等）
    pthread_cond_t  not_empty; // 消费者休息室（空的时候在这等）
} RingBuffer;

// 5 个对外接口（成功返回 0，失败/已停机返回 -1）
int  rb_init(RingBuffer *rb, size_t capacity);
int  rb_push(RingBuffer *rb, const SensorData *item);
int  rb_pop(RingBuffer *rb, SensorData *out_item);
void rb_shutdown(RingBuffer *rb);
void rb_destroy(RingBuffer *rb);
#endif