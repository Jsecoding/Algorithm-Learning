#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100

typedef int ElemType;

typedef struct stack {
    ElemType *data;
    int top;
}Stack;

typedef enum {
LEFT_PARE, RIGHT_PARE,
ADD, SUB, MUL, DIV, MOD,
EOS, NUM
}Symbol;

Stack *stack_init()
{
    Stack *s = (Stack*)malloc(sizeof(Stack));
    s->data = (ElemType*)malloc(sizeof(ElemType) * MAXSIZE);
    s->top = -1;
}

void push(Stack *s, ElemType data)
{
    if (s->top >= MAXSIZE)
    {
        printf("stack is full.\n");
        return;
    }
    s->top++;
    s->data[s->top] = data;
}

void pop(Stack *s, ElemType *data)
{
    if (s->top == -1)
    {
        printf("stack is empty.\n");
        return;
    }
    *data = s->data[s->top];
    s->top--;
}

Symbol get_token(char *c)
{
    char token = *c;
    switch (token)
    {
        case '(':
            return LEFT_PARE;
        case ')':
            return RIGHT_PARE;
        case '+':
            return ADD;
        case '-':
            return SUB;
        case '*':
            return MUL;
        case '/':
            return DIV;
        case '%':
            return MOD;
        case '\0':
            return EOS;
        default:
            return NUM;
    }
}

// 利用enueration 和 int之间的转换关系
void print_token(ElemType token)
{
   switch (token)
   {
        case ADD:
            printf("+");
            break;
        case SUB:
            printf("-");
            break;
        case MUL:
            printf("*");
            break;
        case DIV:
            printf("/");
            break;
        case MOD:
            printf("%");
            break;
   }
}

void clean_stack(Stack *s)
{
    ElemType e;
    while(s->data[s->top] != EOS)
    {
        pop(s, &e);
        print_token(e);
    }
}

void covert(Stack *s, char *c)
{
    int in_stack[8] = {0, 19, 12, 12, 13, 13, 13, 0};
    int out_stack[8] = {20, 19, 12, 12, 13, 13, 13, 0};
    ElemType e;
    Symbol token = get_token(c);
    while(token != EOS)
    {
        char temp = *c;
        if (token == NUM)
        {
            printf("%d", temp - '0');
        }
        else if (token == RIGHT_PARE)
        {
            while (s->data[s->top] != LEFT_PARE)
            {
                pop(s, &e);
                print_token(e);
            }
            pop(s, &e);  // pop left pare
            //  括号是不用输出的，因为后缀表达式已经排好了优先级了
        }
        else
        { // >= clean stack until <
            while (in_stack[s->data[s->top]] >= out_stack[token])          // 注意栈的特性，栈顶是很重要的思路  
            {
                pop(s, &e);
                print_token(e);
            }
            push(s, token);
        }
        c++;
        token = get_token(c);
    }
    clean_stack(s);
}

int main()
{
    Stack *s = stack_init();
    push(s, EOS);
    // char c[] = "3+4*2/4";
    char c[] = "3*(2+3)/4";
    covert(s, c);
    return 0;
}
