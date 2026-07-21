#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 4

typedef int ElemType;

typedef struct {
    // *data是指向ElemType类型的指针
    ElemType *data;    // 这才是C语言的风格，之前都写错了
    int front, rear;
}Queue;

Queue* queue_init()
{
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->data = (ElemType*)malloc(sizeof(ElemType) * MAXSIZE);
    q->front = q->rear = 0;
}

void enqueue(Queue *q, ElemType data)
{
    if ((q->rear+1) % MAXSIZE == 0)
    {
        printf("queue is full\n");
        return;
    }
    q->data[q->rear] = data;
    q->rear++;
}

void dequeue(Queue *q, ElemType *data)
{
    if (q->front == q->rear)
    {
        printf("queue is empty\n");
        return;
    }
    *data = q->data[q->front];
    q->front++;
}

int main()
{
    Queue *q = queue_init();
    enqueue(q, 66);
    enqueue(q, 91);
    enqueue(q, 78);
    enqueue(q, 11);    // 牺牲一个空间，判断是否队满
    ElemType data;
    dequeue(q, &data);
    printf("出队数据为：%d\n", data);
    dequeue(q, &data);
    printf("出队数据为：%d\n", data);
    dequeue(q, &data);
    printf("出队数据为：%d\n", data);
    dequeue(q, &data);
    printf("出队数据为：%d\n", data);
    return 0;
}
