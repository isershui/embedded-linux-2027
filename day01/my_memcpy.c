#include <stdio.h>
#include <stddef.h>
#include <string.h>
//dest,拷到哪里 src:从哪里拷  n:拷几位
void *my_memcpy(void *dest,const void *src,size_t n )
{
   if(dest==NULL||src==NULL)
{
return NULL;
}
unsigned char *d=(unsigned char*)dest;
const unsigned char* s=(const unsigned char*)src;
for(size_t i=0;i<n;i++)
{
d[i]=s[i];
}
return dest;
}
int main()
{

char dst1[32]={0};
char src1[]="hello orange pi";
my_memcpy(dst1,src1,strlen(src1)+1);
printf("test1%s\n",dst1);
return 0;




}
