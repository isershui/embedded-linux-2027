#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include "ring_buffer.h"

// 1. 生产者线程函数
void *producer_thread(void *arg) {
    if (arg == NULL) {
        return NULL;
    }

    RingBuffer *rb = (RingBuffer *)arg;

    for (uint32_t i = 1; i <= 50; i++) {
        SensorData data;
        data.seq = i;
        data.timestamp = 1700000000 + i;
        data.sensor_id = 1;
        data.temperature = 25.0f + (float)(i % 10) * 0.1f;
        data.humidity = 50.0f;

        if (rb_push(rb, &data) != 0) {
            break;
        }

        printf("[Producer] push seq=%u, temp=%.1f\n", data.seq, data.temperature);
        usleep(10000); // 模拟每 10ms 采集 1 次
    }

    printf("[Producer] done!\n");
    return NULL;
}

// 2. 消费者线程函数
void *consumer_thread(void *arg) {
    if (arg == NULL) {
        return NULL;
    }

    RingBuffer *rb = (RingBuffer *)arg;
    SensorData item;
    uint32_t expected_seq = 1;

    while (rb_pop(rb, &item) == 0) {
        // 严格验序：发现丢包或乱序立刻报警
        if (item.seq != expected_seq) {
            fprintf(stderr, "[Consumer] ERROR: seq mismatch! expected=%u, got=%u\n",
                    expected_seq, item.seq);
        }
        expected_seq++;

        printf("[Consumer] pop  seq=%u, temp=%.1f, hum=%.1f\n",
               item.seq, item.temperature, item.humidity);
        usleep(30000); // 模拟慢速 MQTT 上报（30ms/条），逼出队列满阻塞
    }

    printf("[Consumer] done! total received = %u\n", expected_seq - 1);
    return NULL;
}

// 3. 主函数（4 步优雅停机）
int main(void) {
    RingBuffer rb;

    if (rb_init(&rb, 8) != 0) {
        fprintf(stderr, "rb_init failed\n");
        return 1;
    }

    pthread_t prod, cons;
    int ret;

    ret = pthread_create(&prod, NULL, producer_thread, &rb);
    if (ret != 0) {
        fprintf(stderr, "pthread_create producer failed: %s\n", strerror(ret));
        rb_destroy(&rb);
        return 1;
    }

    ret = pthread_create(&cons, NULL, consumer_thread, &rb);
    if (ret != 0) {
        fprintf(stderr, "pthread_create consumer failed: %s\n", strerror(ret));
        rb_shutdown(&rb);
        pthread_join(prod, NULL);
        rb_destroy(&rb);
        return 1;
    }

    // ★ 4 步优雅停机顺序：
    pthread_join(prod, NULL); // ① 先等生产者把 50 条全塞完
    rb_shutdown(&rb);         // ② 再广播通知停机（不新进货了）
    pthread_join(cons, NULL); // ③ 等消费者把队列里剩下的尾巴全吐完并退出
    rb_destroy(&rb);          // ④ 确认所有线程回收完毕，最后销毁资源

    return 0;
}