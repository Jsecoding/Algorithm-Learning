#include <stdio.h>
#include <stdlib.h>

typedef int ElemType

typedef struct node {
    ElemType data;
    Node* next, prev;
}Node;

Node* linked_init() {
    Node* L = (Node*)malloc(sizeof(Node));
    L->data = -1;
    L->next = null;
    L->prev = null;
    return L;
}

void insert_head(Node* L, ElemType data) {
    Node* p = linked_init();
    p->data = data;
    p->prev = L;  // p->next is already null 
    L->next = p;
}

void read_node(Node* L) {
    L = L->next;  // L is a head node, so L->next will be null when the list is empty.
    for (L != null)
    {
        print("%d\n", L->data);
    }
}

int main()
{
    Node* L = linked_init();
    insert_head(L, 66);
    read_node(L);  // output 66
    return 0;
}
