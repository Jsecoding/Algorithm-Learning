#include <stdio.h>
#include <stdlib.h>

// 栈是一种限制插入和删除操作，只在栈顶进行的线性表

#define MAXSIZE 1
// #define NUM_TYPE int  没有类型检查，这样定义不好用
typedef int ElemType;

typedef struct {
    ElemType data[MAXSIZE];
    int top;
}Stack;

void stack_init(Stack* stack)
{
//    stack->top = 0;
    stack->top = -1;   // 很多都直接通透了
}

void push(Stack* stack, ElemType data)
{
    if (stack->top >= MAXSIZE - 1)
    {
        printf("栈满了\n");
        return;
    }
    stack->top++;
    stack->data[stack->top] = data;
}

void pop(Stack* stack, ElemType* data)
{
    if (stack->top == -1)
    {
        printf("栈已空\n");
        return;
    }
    *data = stack->data[stack->top];
    printf("删除的数据是：%d\n", *data);
    stack->top--;      //  因为push先++了，pop后再--
}

void read_data(Stack* stack)
{
    if (stack->top == -1)
    {
        printf("栈已空\n");
        return;
    }
    for (int i = stack->top; i >= 0; i--)
    {
        printf("%d\n", stack->data[i]);

    }
}

int main() 
{
    Stack stack;
    stack_init(&stack);
    push(&stack, 66);
    push(&stack, 78);
    push(&stack, 91);
    push(&stack, 52);

    read_data(&stack);
    //ElemType data;
    //pop(&stack, &data);
    //pop(&stack, &data);
    //pop(&stack, &data);
    //pop(&stack, &data);
    //pop(&stack, &data);
    // read_data(&stack);
    return 0;
}
