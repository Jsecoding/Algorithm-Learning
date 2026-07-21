#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100

typedef int ElemType;

typedef struct {
    ElemType* data;
    int front;
    int rear;
}Queue;

Queue* queue_init()
{
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->data = (ElemType*)malloc(sizeof(ElemType) * MAXSIZE); // data是指针，指向连续的堆内存，语法上可以像数组一样用data[i]读写
    // data[i] == *(data + i);  这里的i是offset
    q->front = q->rear = 0;
    return q;
}

void enqueue(Queue* q, ElemType data)
{
    if (q->rear >= MAXSIZE)
    {
        printf("queue is full\n");
    }
    q->data[q->rear] = data;
    q->rear++;
}

void dequeue(Queue* q)
{
    if(q->front == q->rear)
    {
        printf("queue is empty\n");
        return;
    }
    printf("出队数据：%d\n", q->data[q->front]);
    q->front++;
}


int main()
{
    Queue* q = queue_init();
    enqueue(q, 66);    
    enqueue(q, 78);    
    enqueue(q, 91);    
    enqueue(q, 45);
    printf("--------\n");    
    dequeue(q);
    dequeue(q);
    dequeue(q);
    dequeue(q);
    return 0;
}
