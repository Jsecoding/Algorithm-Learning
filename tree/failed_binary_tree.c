#include <stdio.h>
#include <stdlib.h>
// To summarize the attempt
//  You need to clarify whether you intend to modify the content pointed to
//  by the pointer, or the pointer itself, so as to determine whether to use 
//  a single-level pointer or a double-level pointer.

typedef char ElemType;

typedef struct treenode
{
    ElemType data;
    struct treenode *lchild;
    struct treenode *rchild;
}TreeNode;

TreeNode *tree_init()
{
    TreeNode *T = (TreeNode*)malloc(sizeof(TreeNode));
    T->data = '\0';
    T->lchild = NULL;
    T->rchild = NULL;
    return T;
}

// 逻辑混乱
void creat_tree(TreeNode *T, ElemType *c)
{   
    if (*c == '\0')
    {
        return;
    }
    TreeNode *t = tree_init();
    if (*c == '#')
    {
        T->data = '#';
        c++;
    }
    else
    {   
        T->data = *c;
        c++;            // 第一个结点没创建
        creat_tree(T->lchild, c);
        creat_tree(T->rchild, c);
    }
}

int main()
{
    ELemType arr[] = "ABDH#K###E##CFI###G#J##";
    TreeNode *T = tree_init();
    creat_tree(T, arr);
}

