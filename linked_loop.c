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
    while (node->next != NULL) {
        node = node->next;
    }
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

void create_loop(Node *node, NUM_TYPE select_data) {
    //Node *p = initialize_node();
    //Node *p1 = initialize_node();
    Node *p = NULL;
    Node *p1 = NULL;
    while (node != NULL) {
        if (node->next == NULL)
            // Node *p = node;    // Node out of scope
            p = node;
        if (node->data == select_data)
            p1 = node;
        node = node->next;
    }
    p->next = p1;
}
// void is_loop() == find_loop
// 0 null link or only one node
// 1 there is  a loop
// 2 there is no loop / normal link
Node* find_loop(Node *node) {
    Node *fast = node;
    Node *slow = node;
    // while (p != q) {   // If the link is not a loop,instead lead to a dead loop?
    int num = 0;
    while (fast != NULL && fast->next != NULL) {
        num++;
        slow = slow->next;
        fast = fast->next->next;
        if (fast == slow)
            break;
    }

    fast = node;
    slow = node;
    for (int i = 0; i < num; i++)
    {
        fast = fast->next;
    }
    while(fast != slow)
    {
        fast = fast->next;
        slow = slow->next;
    }    
    return slow;
}

//void loop_entry(Node *node) {



int main() {
    Node *node = initialize_node();  // node is head pointer
    append_linked(node, 11);
    head_insert(node, 66);
    // creat a loop link
    append_linked(node, 33);
    append_linked(node, 44);
    append_linked(node, 55);
    append_linked(node, 101);
    // null -> 33
    print_linked(node);
    create_loop(node,33);
    printf("................\n");
    // print_linked(node);
    Node *signal = find_loop(node);
    printf("%d", signal->data);
    return 0;
}
