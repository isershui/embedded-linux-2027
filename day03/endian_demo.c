#include<stdint.h>
#include <stddef.h>
#include <stdio.h>
int is_little_endian_ptr(void){
     uint32_t x=0x12345678;
    const uint8_t *p=(const uint8_t *)&x;
    if(*p==0x78)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
int is_little_endian_union(void){
    union EndianCheck {
    uint32_t u32;   // 占 4 字节（起始偏移 0）
    uint8_t  u8;    // 占 1 字节（起始偏移也是 0，正好盖住 u32 的最低地址第 1 字节！）
};
union EndianCheck ec;
ec.u32=0x12345678;
if(ec.u8==0x78){
    return 1;
}
else{
    return 0;
}
}
uint16_t swap_uint16(uint16_t val){
    //感觉不用直接加就行uint16_t *temp=(const uint8_t *)&val;
    return (uint16_t)  ((val >>8)|(val<<8));
}
int main (void){
  printf("ptr check:   %d (1=Little, 0=Big)\n", is_little_endian_ptr());
printf("union check: %d (1=Little, 0=Big)\n", is_little_endian_union());
    uint32_t num = 0x12345678;
    const uint8_t *bytes = (const uint8_t *)&num;
    for (size_t i = 0; i < sizeof(num); i++){
        printf("0x%0x",bytes[i]);
    }

    uint16_t raw = 0x1234;
    uint16_t swapped=swap_uint16(raw);
    printf("swap_uint16: 0x%04X -> 0x%04X\n", raw, swapped);

    return 0;
}