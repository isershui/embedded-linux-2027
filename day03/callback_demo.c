#include<stdio.h>
#include<stddef.h>
typedef void (*SensorCallback)(int sensor_id,double temp);
void on_overheat_alarm(int sensor_id, double temp){

    if(temp>=40.0){
        printf("设备%d温度过高\n",sensor_id);
    }
    else{
        printf("%.1f温度正常\n",temp);
    }
}
void dispatch_sensor_data(int sensor_id, double temp, SensorCallback cb){
    if (cb == NULL){
        printf("[ERR] callback is NULL!\n");
        return;
    }
    cb(sensor_id, temp);

}
void on_normal_log(int sensor_id, double temp){
    printf("[LOG] Sensor #%d temp = %.1f C\n",sensor_id,temp);
}
int main(void){
    dispatch_sensor_data(1, 26.5, on_normal_log);
    dispatch_sensor_data(2, 45.8, on_overheat_alarm);
    dispatch_sensor_data(3, 30.0, NULL);
    return 0;
}