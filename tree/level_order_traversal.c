#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 20

typedef char ElemType;

typedef struct tree_node {
    ElemType data;
    struct tree_node *lchild;
    struct tree_node *rchild;
}TreeNode;
typedef TreeNode* BiTree;

typedef struct queue {
    TreeNode **data;  // 在malloc开辟堆内存时，* MAXSIZE
                      // 保存各个树节点的地址，而不是存放树节点的拷贝实体
                      // **data、*data看具体场景来看
    int front;
    int rear;
}Queue;

Queue* queue_init()
{
    Queue *queue = (Queue*)malloc(sizeof(Queue));
    queue->data = (TreeNode**)malloc(sizeof(TreeNode*) * MAXSIZE);  // 开辟一大块堆内存
    queue->front = 0;
    queue->rear = 0;
    return queue;
}

void enqueue(Queue *queue, TreeNode *data)
{
    // if ((queue->rear + 1) % MAXSIZE == 0)  怎么可能是判断 == 0呢？完全错误
    if ((queue->rear + 1) % MAXSIZE == queue->front)
    {
        printf("Queue is full.\n");
        return;
    }
    queue->data[queue->rear] = data;
    // queue->rear++;   循环队列更正确的逻辑写法
    queue->rear = (queue->rear + 1) % MAXSIZE;
}

void dequeue(Queue *queue, TreeNode **data)
{
    if (queue->rear == queue->front)
    {
        printf("Queue is empty.\n");
        return;
    }
    printf("Dequeue data is %c.\n", queue->data[queue->front]->data);
    // queue->front--;
    *data = queue->data[queue->front];
    queue->front = (queue->front + 1) % MAXSIZE;
}

void create_tree(BiTree *T, ElemType **data)
{
    if (**data == '\0')
    {
        return;
    }
    if (**data == '#')
    {
        *T = NULL;  // 防止野指针
        (*data)++;
        return;
    }
    else
    {
    *T = (BiTree)malloc(sizeof(TreeNode));
    (*T)->lchild = NULL;
    (*T)->rchild = NULL;
    
    // 先序序列造树调用顺序：    （不同顺序，不同写法）
    (*T)->data = **data;  // 先处理根节点
    (*data)++;
    create_tree(&((*T)->lchild), data); // 左
    create_tree(&((*T)->rchild), data); // 右
    }
}

int is_empty(Queue *queue)
{
    if (queue->rear == queue->front)
    {
        return 1;  // queue is empty
    }
    return 0;
}

int queue_size(Queue *queue)
{
    return (queue->rear - queue->front + MAXSIZE) % MAXSIZE;
}

int max_depth(Queue *queue, TreeNode *T)
{
    if (T == NULL)
        return 0;
    int depth = 0;
    TreeNode *curr = T;
    enqueue(queue, curr);
    while (!is_empty(queue))
    {
        int record = queue_size(queue);
        while (record != 0)
        {
            dequeue(queue, &curr);
            if (curr->lchild != NULL)
                enqueue(queue, curr->lchild);
            if (curr->rchild != NULL)
                enqueue(queue, curr->rchild);
            record--;
        }
        depth++;
    }
    return depth;
}

void free_tree(BiTree T)
{
    if (T == NULL)
        return;
    free_tree(T->lchild);
    free_tree(T->rchild);
    free(T);
}
// free多少次，取决于当时malloc了多少次  
// free的调用次数，要和malloc的成功返回的调用次数 一一对应
void free_queue(Queue *queue)
{
    if (queue == NULL)
        return;
    free(queue->data);
    free(queue);
}

int main()
{
    char str[] = "ABDH#K###E##CFI###G#J##";  // pre-order sequence.
    ElemType *data = str;
    Queue *queue = queue_init();
    BiTree T = NULL;
    create_tree(&T, &data);
    // level_roder_traverse(queue, T);  在出队时自带的有 while dequeue
    int depth = max_depth(queue, T);
    printf("Depth is %d.\n", depth);
    free_tree(T);
    free_queue(queue);
    return 0;
}
