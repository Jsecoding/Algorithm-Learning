#include <stdio.h>
#include <stdlib.h>
// tree
// weight lchild rchild
// can use pre-order traversal, other order traversals or level traversal
typedef int ElemType;

typedef struct tree_node {
    ElemType data;
    struct tree_node *lchild;
    struct tree_node *rchild; 
}TreeNode;
typedef TreeNode* BiTree;

// int get_len(int *arr/arr[])  数组传入函数退化为指针，sizeof 变为8B

int idx = 0;
int wpl = 0;

void create_tree(BiTree *T, ElemType *arr)
{
    ElemType weight = arr[idx++];  // 先赋值，再++
    // idx++只是变量值，arr[idx++]才是访问，才会越界
    // 所有分支都碰到 -1，自然就结束了
    if (weight == -1)
    {
        *T = NULL;
    }
    else
    {
        *T = (BiTree)malloc(sizeof(TreeNode));
        (*T)->data = weight;   // -> priority 更大 *
        (*T)->lchild = NULL;                   // (*T)->data;
        (*T)->rchild = NULL;
        
        create_tree(&(*T)->lchild, arr);
        create_tree(&(*T)->rchild, arr);
    }
}

void pre_order(BiTree T, int depth)
{
    if (T == NULL) 
        return;
    BiTree curr = T;
    if (curr->lchild == NULL && curr->rchild ==NULL)
    {
        wpl += curr->data * depth;   //if wpl变量写在main函数里，不算全局变量看不到wpl
        return;
    }
    else
    {
        depth++;
        pre_order(curr->lchild, depth);
        pre_order(curr->rchild, depth);
    }
}

int main()
    // main 函数本身也是函数，局部变量
{
    int arr[] = {100, 42, 15, -1, -1, 27, -1, -1, 58, 28, 13, 5, -1, -1, 8, -1, -1, 15, -1, -1, 30, -1, -1};
    // int len = sizeof(arr) / sizeof(arr[0]);
    ElemType *data = arr;
    BiTree T = NULL;
    // int index = 0;  传不到pre-order里面
    create_tree(&T, data);
    pre_order(T, 0);
    printf("%d\n", wpl);
    return 0;
}
