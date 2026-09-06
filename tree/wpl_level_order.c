#include <stdio.h>
#include <stdlib.h>
// First, define a queue, define the tree, construct it, and calculate WPL by/via traversal.

#define MAXSIZE 17   // 2^(d-1) + 1  d is depth. +1 is +empty position.

typedef int ElemType;

typedef struct tree_node
{
    ElemType data;
    struct tree_node *lchild;
    struct tree_node *rchild;
}TreeNode;

typedef struct queue
{
    TreeNode **data;   // **data 存储TreeNode的地址
    int front;
    int rear;
}Queue;

int idx = 0;
int wpl = 0;

Queue* queue_init()
{
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (TreeNode**)malloc(sizeof(TreeNode*) * MAXSIZE);
    queue->front = 0;
    queue->rear = 0;
    return queue;
}

void enqueue(Queue *queue, TreeNode *data)
{
    if ((queue->rear + 1) % MAXSIZE == queue->front)
    {
        printf("Queue is full.\n");
        return;
    }
    queue->data[queue->rear] = data;
    queue->rear = (queue->rear + 1) % MAXSIZE;
}

void dequeue(Queue *queue, TreeNode **data)
{
    if (queue->front == queue->rear)
    {
        printf("Queue is empty.\n");
        return;
    }
    *data = queue->data[queue->front];
    printf("dequeue data is %d\n", queue->data[queue->front]->data);
    queue->front = (queue->front + 1) % MAXSIZE;
}

void create_tree(TreeNode **T, ElemType *data)
{
    int weight = data[idx++];  // 先赋值，后自增
    // 每个分支必然遇到 -1,这也是递归的终止条件
    if (weight == -1)
    {
        *T = NULL;
        // return;  函数栈帧自然结束，无需return
    }
    else
    {
        *T = (TreeNode*)malloc(sizeof(TreeNode));
        (*T)->data = weight;
        (*T)->lchild = NULL;
        (*T)->rchild = NULL;
        
        create_tree(&(*T)->lchild, data);  // 这里已经是自增后的data了
        create_tree(&(*T)->rchild, data);
    }    
}

int is_empty(Queue *queue)
{
    if (queue->front == queue->rear)
        return 1;
    else
        return 0;
    
}

int queue_size(Queue *queue)
{
   return  (queue->rear - queue->front + MAXSIZE) % MAXSIZE;
}

void level_order_traverse(TreeNode *T, Queue *queue)
{
    if (T == NULL)
        return;
    int depth = 0;
    TreeNode *curr = T;
    enqueue(queue, T);
    while (!is_empty(queue))
    {
        int record = queue_size(queue);
        while(record != 0)
        {
            dequeue(queue, &curr);   // update curr node
            if (curr->lchild == NULL && curr->rchild == NULL)
                wpl += curr->data * depth;
            if (curr->lchild != NULL)
                enqueue(queue, curr->lchild);
            if (curr->rchild != NULL)
                enqueue(queue, curr->rchild);
            record--;
        }
        depth++;
    }
}

int  main()
{
    ElemType arr[] = {100, 42, 15, -1, -1, 27, -1, -1, 58, 28, 13, 5, -1, -1, 8, -1, -1, 15, -1, -1, 30, -1, -1};
    ElemType *data = arr;
    TreeNode *T = NULL;
    Queue *queue = queue_init();
    create_tree(&T, data);
    level_order_traverse(T, queue);
    printf("result:%d\n", wpl);
    return 0;
}
