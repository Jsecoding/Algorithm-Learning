#include <stdio.h>
// 枚举和int的统一性可以组合成许多

typedef enum weekday
{
    mon=1, tue, wed, thu, fri, sat, sun
}Weekday;  // 这里有个冒号

int main() 
{
    // enum weekday a;
    Weekday a;
    a = mon;
    // enum weekday b;
    Weekday b;
    b = tue;
    printf("%d\n", a);
    printf("%d\n", b);
    return 0;
}
