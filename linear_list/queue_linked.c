#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;

typedef struct node {
    ElemType data;     // 保持和linked list一致
    struct node* next;
}Node;

// 思路打开：两个结构体

typedef struct queue {
    //struct queue* front;
    //struct queue* rear;    
    // front、rear指针要指向Node,所以肯定是Node类型的指针！
    Node* front;
    Node* rear;
}Queue;

Queue* queue_init()
{
    Queue* q = (Queue*)malloc(sizeof(Queue));
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = 0;
    node->next = NULL;
    q->front = node;
    q->rear = node;
    return q;
}

void enqueue(Queue* q, ElemType data)
{
    Node* node = (Node*)malloc(sizeof(Node));
    node->data  = data;
    q->rear->next = node;   // 连接两个node
    q->rear = node; // rear pointer move
}

void dequeue(Queue* q)    // 链式queue的出队和链式stack的弹出很像
{
    if (q->rear == q->front)
    {
        printf("queue is empty\n");
        return; 
    }
    printf("出队的数据是：%d\n", q->front->next->data);
    Node* temp = q->front->next;
    q->front->next = q->front->next->next;
    if (q->front->next == NULL)
    {
        printf("queue is empty\n");
        q->rear = q->front;       // 甚妙
        // return;    return 早了
    }
    free(temp);
}

// 更优版本：
void dequeue(Queue* q)
{
    if (q == NULL || q->front == q->near)
    {
        printf("q is NULL or queue is empty");
        return;
    }
    Node* temp = q->front->next;
    q->front->next = q->front->next->next;
    if (temp == q->rear)
        q->rear = q->front;
    free(temp);
}

int main()
{
    Queue* q = queue_init();
    enqueue(q, 66);
    enqueue(q, 78);
    enqueue(q, 11);
    enqueue(q, 95);
    dequeue(q);
    dequeue(q);
    dequeue(q);
    dequeue(q);
    dequeue(q);
    return 0;
}
