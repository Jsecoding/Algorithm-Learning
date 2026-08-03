#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100

typedef int ElemType;

typedef struct stack {
    ElemType *data;   // 和数组一个意思
    int top;
}Stack;

typedef enum {
ADD, SUB, MUL, DIV, MOD, 
LEFT_PARE, RIGHT_PARE,
EOS, NUM
}Symbol;

Stack *stack_init()
{
    Stack *s = (Stack*)malloc(sizeof(Stack));
    s->data = (ElemType*)malloc(sizeof(ElemType) * MAXSIZE);
    s->top = -1;
    return s;
}

int is_full(Stack *s)
{
    if (s->top >= MAXSIZE - 1)
    {
        return 1;
    }
    else
    {
        return 0;
    }

}

void push(Stack *s, ElemType data)
{
    if (is_full(s))
    {
        printf("Stack is full.\n");
        return;
    }
    s->top++;
    s->data[s->top] = data;
}

void pop(Stack *s, ElemType *data)
{
    if (s->top == -1)
    {
        printf("Stack is empty.\n");
        return;
    }
    *data = s->data[s->top];
    s->top--;
}

Symbol get_token(char *pend)
{
    char symbol = *pend;    // *pend++   ==    *(pend++)   指针先移动，再解引用  
    switch (symbol)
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
ElemType eval(Stack *s, char *pend)  // 这里再次印证*pend 和 pend[]的关系
{
    int op1, op2;
    ElemType result;
    char symbol = *pend;
    Symbol token = get_token(pend); 
    while (token != EOS)
    {
        if (token == NUM)
        {
            push(s, symbol - '0');
        }
        else
        {
            pop(s, &op2);
            pop(s, &op1);
            switch(token)
            {
                case ADD:
                    push(s, op1 + op2);
                    break;
                case SUB:
                    push(s, op1 - op2);
                    break;
                case MUL:
                    push(s, op1 * op2);
                    break;
                case DIV:
                    push(s, op1 / op2);
                    break;
                case MOD:
                    push(s, op1 % op2);
                    break;
            }
        }
        pend++;
        symbol = *pend;
        token = get_token(pend);
    }
    pop(s, &result);
    return result;
}

int main()
{
    // char pend[] = "82/2+56*-";
    char pend[] = "342*4/+";
    Stack *s = stack_init();
    ElemType result = eval(s, pend);
    printf("%d\n", result);
    return 0;
}

