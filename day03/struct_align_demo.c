#include <stddef.h>   // 提供 size_t 和 offsetof 宏
#include <stdint.h>   // 提供定宽整数 uint8_t / uint16_t / uint32_t
#include <stdio.h>    // 提供 printf

// 1. 默认对齐（成员顺序散乱 -> 产生空洞，总计 12 字节）
struct SensorFrameDefault {
    uint8_t head;
    uint32_t ts;
    uint16_t temp;
    uint8_t crc;
};

// 2. 默认对齐 + 成员从大到小重排（不靠编译器指令就立省 4 字节 -> 总计 8 字节）
struct SensorFrameReordered {
    uint32_t ts;
    uint16_t temp;
    uint8_t head;
    uint8_t crc;
};

// 3. 三明治包裹：强制 1 字节紧凑对齐（零空洞，专为串口/网络协议帧服务 -> 总计 8 字节）
#pragma pack(push, 1)
struct SensorFramePacked {
    uint8_t head;
    uint32_t ts;
    uint16_t temp;
    uint8_t crc;
};
#pragma pack(pop)

int main(void) {
    // 直接对类型求 sizeof，不需要额外定义无用变量
    printf("sizeof(Default)   = %zu\n", sizeof(struct SensorFrameDefault));
    printf("sizeof(Reordered) = %zu\n", sizeof(struct SensorFrameReordered));
    printf("sizeof(Packed)    = %zu\n", sizeof(struct SensorFramePacked));

    // 各用 1 行 printf 对比默认对齐 vs 1 字节紧凑对齐的成员起始偏移量
    printf("Default offsets: head=%zu ts=%zu temp=%zu crc=%zu\n",
           offsetof(struct SensorFrameDefault, head),
           offsetof(struct SensorFrameDefault, ts),
           offsetof(struct SensorFrameDefault, temp),
           offsetof(struct SensorFrameDefault, crc));

    printf("Packed  offsets: head=%zu ts=%zu temp=%zu crc=%zu\n",
           offsetof(struct SensorFramePacked, head),
           offsetof(struct SensorFramePacked, ts),
           offsetof(struct SensorFramePacked, temp),
           offsetof(struct SensorFramePacked, crc));

    // 串联任务块 A：把紧凑帧当只读字节数组，逐字节打印出来看真实内存排布
    struct SensorFramePacked frame = {0xAA, 0x11223344, 0x00FA, 0x55};
    const uint8_t *d = (const uint8_t *)&frame;   // 注意左边变量 d 必须带 * 号！
    printf("Raw packed bytes: ");
    for (size_t i = 0; i < sizeof(frame); i++) {
        printf("0x%02X ", d[i]);
    }
    printf("\n");

    return 0;
}