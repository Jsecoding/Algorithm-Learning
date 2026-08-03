#include <stdio.h>
#include <stdlib.h>

typedef char ElemType;

typedef struct thread_node {
    ElemType data;
    struct thread_node *lchild;
    struct thread_node *rchild;
    // int lflag = 0;  C89 不允许直接赋值
    int lflag;
    int rflag;
}ThreadNode;
typedef ThreadNode* ThreadTree;

ThreadTree prev;  // record a previous node

void create_tree(ThreadTree *T, ElemType **data)
{
    if (**data == '\0')
    {
        *T = NULL;
        return;
    }
    if (**data == '#')
    {
        *T = NULL;
        (*data)++;
        return;
    }
    else
    {
        *T = (ThreadTree)malloc(sizeof(ThreadNode));
        (*T)->data = **data;
        (*T)->lflag = 0;
        (*T)->rflag = 0;
        (*data)++;
        create_tree(&((*T)->lchild), data);
        if ((*T)->lchild != NULL)
        {
            (*T)->lflag = 0;
        }
        create_tree(&((*T)->rchild), data);
        if ((*T)->rchild != NULL)
        {
            (*T)->rflag = 0;
        }
    }
}
    
void threading(ThreadTree curr)
{
    if (curr != NULL)
    {
        threading(curr->lchild);
        if (curr->lchild == NULL)
        {
            curr->lflag = 1;
            curr->lchild = prev;  // finish 第一个结点的前驱指向头节点
        }
        if (prev->rchild == NULL)   // 对prev相关结点进行线索化
        {
            prev->rflag = 1;
            prev->rchild = curr;  
        }
        prev = curr;  // prev记录上一个中序遍历的结点
        threading(curr->rchild);
    }
}

void in_order_threading(ThreadTree *head, ThreadTree T)
{
    *head = (ThreadTree)malloc(sizeof(ThreadNode));
    (*head)->lflag = 0;  // 当子树看
    (*head)->rflag = 1;  // 当线索看
    if (T == NULL)
    {
        (*head)->lchild = *head;
    }
    else
    {
        (*head)->lchild = T;   // 头节点的左孩子指向 根结点T
        prev = (*head);   // 保存上一个节点
        
        // 完成线索化
        threading((*head)->lchild);  // 传入 根结点 
        // 第一个结点指向head 在这里面完成
        // 最后一个节点，指向头结点
        prev->rchild = *head;
        // 头节点的右孩子指向最后一个结点
        (*head)->rchild = prev;
    }
}

void in_order_traverse(ThreadTree T)
{
    if (T == NULL)
    {
        return;
    }
    else
    {
        in_order_traverse(T->lchild);
        printf("%c ", T->data);
        in_order_traverse(T->rchild);
    }

}

void traverse(ThreadTree head)
{
    ThreadTree p = head->lchild;
    while (p != head)
    {
        while (p->lflag == 0)
            p = p->lchild;

        printf("%c ", p->data);

        while (p->rflag == 1 && p->rchild != head)
        {
            p = p->rchild;
            printf("%c ", p->data);
        }
        p = p->rchild;  // p = head;
    }

}

int main()
{
    ElemType str[] = "ABDH##I##EJ###CF##G##";
    ElemType *data = str; 
    ThreadTree T = NULL;
    ThreadTree head;
    create_tree(&T, &data);   
    in_order_traverse(T);
    in_order_threading(&head, T);
    printf("\n");
    traverse(head);
    return 0;
}
