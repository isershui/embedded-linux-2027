#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
typedef struct {
    int id;
    float temp;
    char *name;
} SensorNode;
SensorNode *create_node(int id, float temp, const char *name)
{
   SensorNode* node=malloc(sizeof(SensorNode));
   if(node==NULL)
   return NULL;
node->id=id;
node->temp=temp;
size_t len = strlen(name) + 1;
node->name=malloc(len);
if(node->name==NULL)
{   free(node);
    return NULL;
}
memcpy(node->name,name,len);
return node;


}
void destroy_node(SensorNode *node){
    if(node==NULL)
     {
        return;
     }
     else {
        
        free(node->name);
        free(node);}
}
int main(){
   SensorNode *s = create_node(1, 25.6f, "AHT20_Node1"); 
   if(s==NULL)
   return 1;
   printf("id=%d, name=%s, temp=%.1f\n", s->id, s->name, s->temp);
   destroy_node(s);
   s=NULL;
   return 0;
}

