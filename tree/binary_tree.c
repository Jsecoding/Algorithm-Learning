#include <stdio.h>
#include <stdlib.h>

typedef char ElemType;

typedef struct treeNode {
    // ElemType *data;  // If you only need to store a single element, declare the member as ElemType data rather than ElemType *data
    ElemType data;
    struct treeNode *lchild;
    struct treeNode *rchild;
}TreeNode;

typedef TreeNode* BiTree;

void create_tree(BiTree *T, ElemType **data)   // data++只能改变当前栈帧里的数，因而在的确能将当前栈帧里的data++修改后穿入下一个栈帧
                                              // 但是函数返回，栈帧销毁时，被销毁的栈帧中的 新data并没有被传回来，导致无限递归循环
                                              // 所以 data也要是 **data
                                              // 另一种方案是： 让函数返回修改后的data, ElemType *create_tree(); [This is a pointer function 指针函数（返回值是指针的函数）]
{
    if (**data == '\0')
    {
        *T = NULL;
        return;         // 这里就是要停在这
    }
    if (**data == '#')
    {
        *T = NULL;
        (*data)++;  // 不能让data停在这
        return;
    }
    else
    {
        // *T->data   (*T)->data  completely different
        *T = (BiTree)malloc(sizeof(TreeNode)); // initialize TreeNode *T
        (*T)->data = **data; 
        (*data)++;   // priority: ++ > *
        // 只须 + 1次
        create_tree(&((*T)->lchild), data);
        create_tree(&((*T)->rchild), data);
        // create_tree(&((*T)->lchild), data++);  // 两个递归调用，不能用同一个值
        //create_tree(&((*T)->rchild), data++);  // data++是后置自增，表达式结束后才自增
    }
}
// 需要**data， 否则 *data， data++后至改变了这一层的data,下一层还是从data最开始哪里开始
// **data, (*data)++ 修改**data指向的值

void preorder_traversal(BiTree T)  // 只需要一级指针即可
{
    if (T == NULL)
    {
        return;
    }
    printf("%c ", T->data);
    preorder_traversal(T->lchild);
    preorder_traversal(T->rchild);
}

int main()
{
    ElemType str[] = "ABDH#K###E##CFI###G#J##";
    ElemType *data = str;  // 还是一级指针，但可以用来规避“指针类型不兼容”  原数组的实际类型是 char (*)[];
    BiTree T = NULL;   // BiTree *T = NULL, 会出现空指针解引用错误
    create_tree(&T, &data);   // if data[] = "aaa"; then &data is array pointer
    preorder_traversal(T);
    return 0;
}
