#include <stdio.h>
#include <stdlib.h>

typedef char ElemType;

typedef struct treenode{
    ElemType data;
    struct treenode *lchild;
    struct treenode *rchild;
}TreeNode;

typedef TreeNode *BiTree;

void create_tree(BiTree *T, ElemType **data)
{
    if (**data == '\0')
    {
        *T = NULL;  // prevent wild pointer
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
        *T = (BiTree)malloc(sizeof(TreeNode));
        (*T)->data = **data;
        (*data)++;
        create_tree(&((*T)->lchild), data);
        create_tree(&((*T)->rchild), data);
    }
}

void pre_order_traverse(BiTree T)  // traverse v.    traversal n. (comment)
{
    if (T == NULL)
    {
        return;
    }
    else
    {
        printf("%c ", T->data);
        pre_order_traverse(T->lchild);
        pre_order_traverse(T->rchild);
    }
}

void in_order_traverse(BiTree T)   // left root right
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

void post_order_traverse(BiTree T)
{
    if (T == NULL)
    {
        return;
    }
    else
    {
        post_order_traverse(T->lchild);
        post_order_traverse(T->rchild);
        printf("%c ", T->data);
    }
}

int main()
{
    ElemType str[] = "ABDH#K###E##CFI###G#J##";
    BiTree T;
    ElemType *data = str;
    create_tree(&T, &data);
    pre_order_traverse(T);
    printf("\n");
    in_order_traverse(T);
    printf("\n");
    post_order_traverse(T);
    printf("\n");
    return 0;
}
