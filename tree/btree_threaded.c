#include <stdio.h>
#include <stdlib.h>

typedef char ElemType;

typedef struct tree_node{
    ElemType data;
    struct tree_node *lchild;
    struct tree_node *rchild;
    int ltag, rtag;        // tag = 0 represents left/right child node,rather than a threaded clue.
}TreeNode;
typedef TreeNode* BiTree;

TreeNode *pre;   // 线索化时表示上一个结点

void create_tree(BiTree *T, ElemType **data)
{
    if (**data == '\0')
        return;
    if (**data == '#')
    {
        // (*T)->data = -1;  空指针解引用
        *T = NULL;  
        (*data)++;
        return;
    }
    *T = (BiTree)malloc(sizeof(TreeNode));
    (*T)->lchild = NULL;
    (*T)->rchild = NULL;
    (*T)->ltag = 0;  // 防止垃圾值
    (*T)->rtag = 0;

    (*T)->data = **data;
    (*data)++;

    create_tree(&((*T)->lchild), data);
    // if ((*T)->lchild != NULL)   冗余
      //  (*T)->ltag = 0;
    create_tree(&((*T)->rchild), data);
    // if ((*T)->rchild != NULL)
       // (*T)->rtag = 0;
}

void threading(BiTree T)    // 思路最难，最不清晰
{   
    if (T != NULL)
    {
        threading(T->lchild);
        if (T->lchild == NULL)
        {
            T->ltag = 1;
            T->lchild = pre;
        }
        // pre is not NULL  pre->rchild == NULL  then pre->rchild = T
        if (pre != NULL && pre->rchild == NULL)
        {
            pre->rtag = 1;
            pre->rchild = T;
        }
        pre = T;
        threading(T->rchild);
    }
}

void in_order_threaded(BiTree T)
{
    if (T == NULL)
    {
        return;
    }
    else
    {
        pre = NULL;
        // pre = T;
        threading(T);  // 我要修改的是成员变量，所以不需要二层指针
        // pre->rchild = T;
    }
    
    
}

void traverse(BiTree T)
{   BiTree cur = T;
    while (cur->lchild != NULL && cur->ltag == 0)
    {
        cur = cur->lchild;
    }

    while (cur != NULL)
    {
        printf("%c ", cur->data);
        if (cur->rtag == 1)
        {
            cur = cur->rchild;
        }
        else
        {
            cur = cur->rchild;
            while (cur != NULL && cur->ltag == 0)
            {
                cur = cur->lchild;   // cur --> T(root)
            }
        }
    }
}


int main()
{
    // ElemType str[] = "ABDH##I##EJ###CF##G##";substantially is char ElemType 纯运气撞上去了 
    char str[] = "ABDH##I##EJ###CF##G##";
    ElemType *data = str;
    BiTree T = NULL;
    create_tree(&T, &data);
    in_order_threaded(T);
    traverse(T);
    return 0;
}
