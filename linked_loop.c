#include <stdio.h>
#include <stdlib.h>

#define NUM_TYPE int

typedef struct Node {
    struct Node *next;  // 指针指代整个结构体
    NUM_TYPE data;    
} Node;

Node* initialize_node() {
    Node *node = (Node *)malloc(sizeof(Node)); // 前面的类型需要括号
    node->next = NULL;
    node->data = 0;
    return node;
}

void append_linked(Node *node, NUM_TYPE new_data) {
    Node *new_node = initialize_node();
    node->next = new_node;
    new_node->data = new_data;
}

void print_linked(Node *node) {
    node = node->next;  // skipping head pointer
    while (node != NULL)
    {
        printf("%d", node->data);
        node = node->next;
        printf("\n");
    }
}

void head_insert(Node *node, NUM_TYPE new_data) {
    Node *new_node = initialize_node();
    new_node->next = node->next;  // 新节点直接指向node->next即可
    node->next = new_node;
    new_node->data = new_data;
}



int main() {
    Node *node = initialize_node();
    append_linked(node, 11);
    head_insert(node, 66);
    print_linked(node);
    return 0;
}
