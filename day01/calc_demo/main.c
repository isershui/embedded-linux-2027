#include <stdio.h>
#include "calc.h"

int main(void)
{
    int x = add(10, 5);
    int y = sub(10, 5);
	
    printf("add = %d, sub = %d\n", x, y);
    return 0;
}