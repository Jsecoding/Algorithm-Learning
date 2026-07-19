#include <stdio.h>
#include <stdlib.h>

typedef struct Node Node;
       
struct Node{
    // 对于定义一个结构体而言，我们要思考的是尽可能独立，尽可能原子化，尽量不可再分
    Node *next;
    int data;        
};
    
Node* init_linked() 
{
    Node *l = (Node*)malloc(sizeof(Node));
    l->next=NULL;
    l->data=0;
    return l;  // 指针变量l
}

int print_data(Node* l)
{
    while(l!=NULL)
        {
            printf("%d\n",l->data);
            l = l->next;
        }
    printf("\n");
    return 0;
}

void append_list(Node* l, int d)
{
    // 找到尾节点
    while(l->next != NULL)
    {
        l = l->next;
    }
    // 尽量让变量名有意义
    Node *new_node = init_linked();
    new_node->data = d;
    l->next=new_node;
}
    
int main() {
    Node *list1 = init_linked();    
    append_list(list1, 2);
    print_data(list1);
    return 0;
}
