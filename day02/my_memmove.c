#include <stdio.h>
#include <stddef.h>
#include <string.h>
void *my_memove(void* dest,const void* src,size_t n)
{
    if(dest==NULL||src==NULL)
    return NULL;
unsigned char*d=(unsigned char*)dest;
const unsigned char*s=(const unsigned char*)src;
if (d>s&&d<s+n)
{
while(n>0)
{   n--;
   
    d[n]=s[n];
   
}
}
else{
for(size_t i=0;i<n;i++)
{
    d[i]=s[i];
}
}
return dest;

}
int main()
{
    
    char dest1[32]="abcdefg";
    my_memove(dest1+2,dest1,5);
    printf("test1:%s\n",dest1);
    return 0;
}