#include <stdio.h>
       
typedef struct list {
    // 对于定义一个结构体而言，我们要思考的是尽可能独立，尽可能原子化，尽量不可再分
    char *next;
    int data;        
} linked;
    
linked* init_linked() 
{
    linked l;
    l->next=NULL;
    l->data=0;
    return &l;
}

int print_data(linked* l)
{
    while(l->next!=NULL)
        {
            print("%d",l->data);
            l = l-next;
        }
    return 0;
}

void append_list(linked* l, int d)
{
    l1 = init_linked();
    l1->data = d;
    l->next=l1;
}
    
int main {
    list1 = init_linked();    
    append_list(list1, 2);
    print_data(list1);
    return 0;
}
