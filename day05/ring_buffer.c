#include "ring_buffer.h"
#include <stdio.h>
#include<stdlib.h>
#include <string.h>
int rb_init(RingBuffer* rb,size_t capacity){
    if(rb==NULL||capacity== 0){
        return -1;
    }
    rb->buf = malloc(capacity * sizeof(SensorData));
    if(rb->buf==NULL){
        return -1;
    }
   rb->capacity= capacity;
    rb->head = 0;
     rb->tail = 0;
     rb->count = 0;
     rb->shutdown = 0;
     int ret = pthread_mutex_init(&rb->mutex, NULL);
if (ret != 0) {
    fprintf(stderr, "pthread_mutex_init failed: %s\n", strerror(ret));
    free(rb->buf);
    rb->buf = NULL;
    return -1;
}
// 1. 初始化 not_full（生产者休息室）
 ret = pthread_cond_init(&rb->not_full, NULL);
if (ret != 0) {
    fprintf(stderr, "pthread_cond_init not_full failed: %s\n", strerror(ret));
    pthread_mutex_destroy(&rb->mutex); // 失败则清理前面已成功的 mutex
    free(rb->buf);
    rb->buf = NULL;
    return -1;
}

// 2. 初始化 not_empty（消费者休息室）
ret = pthread_cond_init(&rb->not_empty, NULL);
if (ret != 0) {
    fprintf(stderr, "pthread_cond_init not_empty failed: %s\n", strerror(ret));
    pthread_cond_destroy(&rb->not_full); // 失败则按逆序清理 not_full、mutex 和 buf
    pthread_mutex_destroy(&rb->mutex);
    free(rb->buf);
    rb->buf = NULL;
    return -1;
}
return 0;
}
int rb_push(RingBuffer *rb, const SensorData *item)  {
     if(rb==NULL||item== NULL){
        return -1;
    }
    pthread_mutex_lock(&rb->mutex);
    while (rb->count == rb->capacity && rb->shutdown == 0) {
                 pthread_cond_wait(&rb->not_full, &rb->mutex);
              }
    if( rb->shutdown != 0){
        
        pthread_mutex_unlock(&rb->mutex);
          
        return -1;
    }
    rb->buf[rb->head] = *item;
    rb->head = (rb->head + 1) % rb->capacity; 
     rb->count++;
     pthread_cond_signal(&rb->not_empty);//为什么要唤醒，单独写一个pop不就行了
     pthread_mutex_unlock(&rb->mutex);
     return 0;

}
int rb_pop(RingBuffer *rb, SensorData *out_item)  {
    if(rb==NULL||out_item== NULL){
        return -1;
    }
    pthread_mutex_lock(&rb->mutex);
    while (rb->count == 0 && rb->shutdown == 0) {
                 pthread_cond_wait(&rb->not_empty, &rb->mutex);
              }
    if(rb->count == 0 && rb->shutdown == 1){
      pthread_mutex_unlock(&rb->mutex);
        
        return -1;

    }
    
     *out_item = rb->buf[rb->tail];
        rb->tail = (rb->tail + 1) % rb->capacity;
         rb->count--;
         pthread_cond_signal(&rb->not_full);
         pthread_mutex_unlock(&rb->mutex);
         return 0;

 }
void rb_shutdown(RingBuffer *rb){
    if (rb == NULL) {return;}
pthread_mutex_lock(&rb->mutex);
    rb->shutdown = 1;
pthread_cond_broadcast(&rb->not_empty);
pthread_cond_broadcast(&rb->not_empty);
pthread_mutex_unlock(&rb->mutex);
}   
void rb_destroy(RingBuffer *rb)    {
    if (rb == NULL) {return;}
   pthread_cond_destroy(&rb->not_empty);
    pthread_cond_destroy(&rb->not_full);
 pthread_mutex_destroy(&rb->mutex);
    free(rb->buf); 
    rb->buf = NULL;
 }       