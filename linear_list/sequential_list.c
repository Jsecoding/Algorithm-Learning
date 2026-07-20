#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100

typedef int ElemType;

typedef struct {
    ElemType data[MAXSIZE];
    int length;
}SeqList;

void list_init(SeqList* L)
{
    L->length = 0;
}

// use malloc to initialize ElemType data.

//typedef struct {
//    ElemType *data;
//    int length;
//}SeqList;
//
//SeqList* list_init()
//{
//    SeqList* L = (SeqList*)malloc(sizeof(SeqList));
//    L->data = (ElemType*)malloc(sizeof(ElemType) * MAXSIZE);
//    L->length = 0;
//    return L;
//}

int insert_head(SeqList* L, ElemType data)
{
    if (L->length + 1 >= MAXSIZE)
    {
        printf("顺序表已满\n");
        return 0;
    }
    for (int i = L->length; i > 0; i--)  // L->length ||| array from 0
    {
        L->data[i] = L->data[i - 1];
    }
    L->data[0] = data;
    L->length++;
    return 1;
}

int append_elem(SeqList* L, ElemType data)
{
    if (L->length >= MAXSIZE)
    {
        printf("Sequential list is already full\n");
        return 0;
    }
    L->data[L->length] = data;
    L->length++;  // 因为数组本来就是L->length - 1，所以应该先赋值，再自增
    return 1;
}

void read_node(SeqList* L)
{
    for (int i = 0; i < L->length; i++)
    {
        printf("%d\n", L->data[i]);
    }
}

void insert_elem(SeqList* L, int pos, ElemType data)
{
    for (int i = L->length; i > pos - 1; i--) // pos - 1 才是pos真正的位置，因为数组下标从0开始
    {
        L->data[i] = L->data[i - 1];
        
    }
    L->data[pos-1] = data;
    L->length++;
}


void delete_elem(SeqList* L, int pos, ElemType* data)
{
    *data = L->data[pos-1];
    for (int i = pos-1; i < L->length; i++)
    {
        L->data[i] = L->data[i+1];
    }
    L->length--;
    printf("删除的数据是：%d\n", *data);
}

int main()
{
//    SeqList* L = list_init(); 
    SeqList L;       // 开辟栈内存,先有鸡还是先有蛋的问题
    list_init(&L);

    append_elem(&L, 11);
    append_elem(&L, 22);
    append_elem(&L, 33);
    read_node(&L);  // output 11, 22, 33
    printf("------\n");
    insert_head(&L, 99);
    insert_head(&L, 78);
    read_node(&L);  // output 78 99 11 22 33
    insert_elem(&L, 2, 66);
    insert_elem(&L, 5, 91);
    printf("------\n");
    read_node(&L);  // output 78 66 99 11 91 22 33
    printf("------\n");
    ElemType data;
    delete_elem(&L, 2, &data);  // 78 99 11 91 22 33
    read_node(&L);
    printf("------\n");
    delete_elem(&L, 5, &data);  // 78 99 11 91 33
    read_node(&L);
    return 0;
}
