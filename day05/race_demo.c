#include <stdio.h>
#include <string.h>
#include <pthread.h>
typedef struct{
    int count;
    int loops;
    pthread_mutex_t mutex;
} SharedCounter;
void *worker_thread(void* arg){
    if(arg==NULL){
        return NULL;
    }
   SharedCounter *ctx = (SharedCounter *)arg;
   for(int i=0;i<ctx->loops;i++){
    pthread_mutex_lock(&ctx->mutex); 
    ctx->count++;
    pthread_mutex_unlock(&ctx->mutex); 
    
   }
   return NULL;


}
int main(){
    SharedCounter ctx;
    ctx.count=0;
    ctx.loops=100000;
    int ret = pthread_mutex_init(&ctx.mutex, NULL);
   if( ret!=0){
    fprintf(stderr,"init error%s\n", strerror(ret));
    return 1;
   }
   pthread_t t1, t2;
  ret = pthread_create(&t1, NULL, worker_thread, &ctx);        
if (ret != 0) {                                               
    fprintf(stderr, "create t1 failed: %s\n", strerror(ret)); 
    pthread_mutex_destroy(&ctx.mutex);                       
    return 1;                                                 
}

ret = pthread_create(&t2, NULL, worker_thread, &ctx);        
if (ret != 0) {                                              
    fprintf(stderr, "create t2 failed: %s\n", strerror(ret)); 
    pthread_join(t1, NULL);                                  
    pthread_mutex_destroy(&ctx.mutex);                       
    return 1;                                                 
   }
    pthread_join(t1, NULL);
     pthread_join(t2, NULL);
     printf("expected = %d, actual = %d\n", ctx.loops * 2, ctx.count);
     pthread_mutex_destroy(&ctx.mutex);
     return 0;

}