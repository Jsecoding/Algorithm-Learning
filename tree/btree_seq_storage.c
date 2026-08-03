#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100
typedef char ElemType;

typedef struct {
    ElemType data;
}Node;
typedef struct {
    Node node[MAXSIZE];
    int length;
}SqBiTree;        // BiTree 专用于链式存储， 数组存储用SqBitree 防止思维混乱

int get_length(ElemType str[])
{
    int i = 0;
    while (str[i] != '\0')
    {
        i++;
    }
    return i;
}

void create_tree(SqBiTree *T, ElemType str[])
{
    // (*T)->length = get_length(str);   不需要 (*T)了
    T->length = get_length(str);
    for (int i = 0; i < T->length; i++)\
    {
        T->node[i + 1].data = str[i];      // 直接一股脑全写进去就行了
        // T->node[i].data  连续访问，多个struct的方式
    }
    
}
// 思维定式了，不要无脑照搬，命名答案近在咫尺
// void create_tree(SqBiTree *T, ElemType *data)
// {
//     if (*data == '\0')
//     {
//         return;
//     }
//     if (*data == '#')
//     {
//         data++;
//         return;
//     }
//     else 
//     {
//         *T = (SqBiTree*)malloc(sizeof(TreeNode));
//         (*T)->length = 1;
//         (*T)->data[(*T)->length] = *data;
//         (*T)->length++;
//         data++;
//         create_tree();
//         create_tree();
//     
//     }
// }

void in_order_traverse(SqBiTree *T, int idx)   // idx assure begin from index 1 
{
//    if (T->data[idx] == '\0')            在访问左、右子树时，算法自动跳过了 ‘#’，所以不用判断了
//        return;
    if (idx > T->length || T->node[idx].data == '#')
    {
        // idx++;     完全不需要
        return;
    }
    else
    {
        in_order_traverse(T, 2*idx);   // 访问左子树
        printf("%c ", T->node[idx].data);
        in_order_traverse(T, 2*idx + 1);   // 访问右子树
    }
    
}

int main()
{
    // 数组存放树，要以层序遍历的顺序来存放，不能以前、中、后序来存放
    ElemType str[] = "ABDH#K###E##CFI###G#J##";
    // TreeNode *T;   这里是堆动态分配内存
    // TreeNode T;  后面 &T    这里是栈上实体，栈上开辟空间，没问题
    SqBiTree T;
    create_tree(&T, str);
    in_order_traverse(&T, 1);   // 下标从 1 开始遍历   这里T也需要 &T ，因为实质上SqBiTree 还是【完整结构体类型】
    return 0;
}
