#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;

typedef struct stack {
    ElemType data;
    struct stack *top;
}Stack;

Stack* stack_init()
{
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->data = -1;
    stack->top = NULL;
    return stack;
}

void push(Stack* stack, ElemType data)
{
    Stack* p = stack_init();
    p->data = data;
    p->top = stack->top;
    stack->top = p;
}

void pop(Stack* stack)
{
    if (stack->top == NULL)
    {
        printf("栈已空\n");
        return; // 允许空返回，在这种校验代码里很常用
    }
    printf("删除的数据是：%d\n", stack->top->data);
    Stack* temp = stack->top;
    stack->top = stack->top->top;
    free(temp);
}

int main()
{
    Stack* stack = stack_init();
    push(stack, 78);
    push(stack, 61);
    push(stack, 91);
    push(stack, 51);
    pop(stack);
    pop(stack);
    pop(stack);
    pop(stack);
    pop(stack);
    return 0;
}
