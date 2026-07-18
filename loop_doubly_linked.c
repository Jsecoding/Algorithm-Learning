#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;

typedef struct node
{
    ElemType data;
    struct node* prev;
    struct node* next;
}Node;

Node* linked_init()
{
    Node* L = (Node*)malloc(sizeof(Node));
    L->data = -1;
    L->prev = L;
    L->next = L;
}

//Node* get_tail(Node* L)
//{
//    Node* head = L;
//    while(L->next != head)
//    {
//        L = L->next;
//    }
//    return L;
//}

void insert_head(Node* L, ElemType data)
{
    Node* p = linked_init();
    p->data = data;
    p->prev = L;
    p->next = L->next;

    if (L->next != NULL)
    {
        L->next->prev = p;
    }
    else if (L->next == NULL)
    {
        L->prev = p;
    }

    L->next = p;
}

void insert_tail(Node* L, ElemType data)
{
    Node* p = linked_init();
    p->data = data;
    p->prev = L->prev;
    p->next = L;
    L->prev->next = p;   // 修正前尾节点指向
    L->prev = p;
}

void read_node(Node* L)
{
    L = L->next;
    while(L->data != -1)
    {
        printf("%d\n", L->data);
        L = L->next;
    }
    
}

int main()
{
    Node* head = linked_init();
    insert_head(head, 99);
    insert_head(head, 88);
    read_node(head);  // output 88 99
    insert_tail(head, 66);
    insert_tail(head, 11);
    printf("---------\n");
    read_node(head);  // 88 99 后面的每输出大概率在节点连接上出了问题 66 11  
    return 0;
}
