#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;

typedef struct node {
    ElemType data;
    struct node* next;
}Node;

Node* linked_init()
{
    Node* p = (Node*)malloc(sizeof(Node));
    p->data = -1;
    p->next = NULL;
    return p;
}

void insert_head(Node* head, ElemType data)
{
    Node* p = linked_init();
    p->data = data;
    p->next = head->next;
    head->next = p;
}

Node* get_tail(Node* head)
{
    while (head->next != NULL)
    {
        head = head->next;
    }
    return head;
}

void insert_tail(Node* head, ElemType data)
{
    Node* p = linked_init();
    Node* tail = get_tail(head);
    p->data = data;
    tail->next = p;
}

void read_nodes(Node* head)
{
    head = head->next;
    while(head != NULL)
    {
        printf("%d\n", head->data);
        head = head->next;
    }

}

void insert_node(Node* head, int pos, ElemType data)
{
    Node* p = linked_init();
    for (int i = 0; i < pos - 1; i++)
    {
        head = head->next;
    }
    p->data = data;
    p->next = head->next;
    head->next = p;
}

void insert_nodes(Node* head, int pos, ElemType data)
{
    for (int i = 0; i < pos - 1; i++)
    {
        head = head->next;
    }
    insert_head(head, data);
}

void free_node(Node** head)
{
    Node* p = *head;
    Node* cur = p;
    Node* temp;
    while(cur != NULL)
    {
        temp = cur;
        cur = cur->next;
        free(temp);
    }
    p = NULL;
}

int main()
{
    Node* L = linked_init();
    insert_head(L, 66);
    insert_head(L, 77);
    read_nodes(L);  // output 77 66
    printf("--------\n");
    insert_tail(L, 99);
    insert_tail(L, 11);
    read_nodes(L);  // output 77 66 99 11
    printf("--------\n");
    insert_node(L, 2, 12);
    insert_node(L, 2, 45);
    read_nodes(L);  // output 77 45 12 66 99 11
    printf("--------\n");
    insert_nodes(L, 5, 78); 
    insert_nodes(L, 5, 91); 
    read_nodes(L);  // output 77 45 12 66 91 78 99 11
    free_node(&L);
    return 0;
}
