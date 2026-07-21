#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 4

typedef int ElemType;

typedef struct {
    ElemType data[MAXSIZE];
    int front;
    int rear;
}Queue;

void queue_init(Queue* q)
{
    q->front = q->rear = 0;
}

int is_full(Queue* q)
{
    if (q->front > 0)
    {
        int temp = q->front;
        for (int i = q->front; i < q->rear; i++)
        {
            q->data[i - temp] = q->data[i];
        }
        q->front = 0;
        q->rear = q->rear - temp;
        printf("moving...\n");
        return 0;
    }
    else 
    {
        printf("queue is full\n");
        return 1;
    }

}

void enqueue(Queue* q, ElemType data)
{
    if (q->rear >= MAXSIZE)
    {
        if (is_full(q))
        {
            return;
        }
    }
    q->data[q->rear] = data;
    q->rear++;
}

void dequeue(Queue* q)
{
    if (q->front == q->rear)
    {
        printf("queue is empty\n");
        return;
    }
    printf("出队数据：%d\n", q->data[q->front]);
    q->front++;
}

int main()
{
    Queue q;
    queue_init(&q);
    enqueue(&q, 66);
    enqueue(&q, 34);
    enqueue(&q, 91);
    printf("-------\n");
    dequeue(&q);
    printf("-------\n");
    enqueue(&q, 56);
    enqueue(&q, 11);
    enqueue(&q, 749);
    dequeue(&q);
    dequeue(&q);
    dequeue(&q);
    dequeue(&q);
    return 0;
}
