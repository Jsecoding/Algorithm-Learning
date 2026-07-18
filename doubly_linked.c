#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;

typedef struct node {
    ElemType data;
    // Node* next, prev;
    // struct node *next, *prev;  // firstly,use "stract node*" for pointer definition.
    // 上面的太杂糅
    struct node* next;
    struct node* prev;
}Node;

Node* linked_init() {
    Node* L = (Node*)malloc(sizeof(Node));
    L->data = -1;
    L->next = NULL;
    L->prev = NULL;
    return L;
}

void insert_head(Node* L, ElemType data) {
    Node* p = linked_init();
    p->data = data;
    p->next = L->next;  // inherit L->next
    p->prev = L;  // p->next is already null 
    if (L->next != NULL)
    {
        L->next->prev = p;  // 不写这个双向链表就断了一向
    }
    L->next = p;
}

void insert_tail(Node* L, ElemType data)
{
    while(L->next != NULL)
    {
        L = L->next;  // find tail node
    }
    Node* p = linked_init();
    p->data = data;
    p->prev = L;
    L->next = p;
}


void read_node(Node* L) {
    L = L->next;  // L is a head node, so L->next will be null when the list is empty.
    //for (L != NULL)  记错for循环写法

    while (L != NULL)
    {
        printf("%d\n", L->data);
        L = L->next;
    }
}

int insert_node(Node* L, int pos, ElemType data)
{
    // find position
    for (int i = 0; i < pos-1; i++)
    {   
        L = L->next;
        if (L == NULL)
        {   
            return 0;
        }
    }

    Node* p = linked_init();
    p->data = data;
    p->prev = L;
    p->next = L->next;
    if (L->next != NULL)  // L != NUll 在上面已经判断过了
    {
        // p->next = L->next;  L->next == NULL 这个照样可以写，所以写外面
        L->next->prev = p;
    }
    L->next = p;

}


int main()
{
    Node* L = linked_init();
    insert_head(L, 66);
    read_node(L);  // output 66
    insert_head(L, 99);
    insert_tail(L, 11);
    insert_node(L, 2, 77);
    insert_node(L, 3, 88);
    read_node(L);  // output 99 77 88 66 11
    return 0;
}
