#include <stdlib.h>
#include "stack.h"

void stackInit(Stack *stack)
{
    stack->top = NULL;
    stack->size = 0;
}

/* Taruh aksi di puncak stack */
int push(Stack *stack, Action action)
{
    StackNode *node = (StackNode *)malloc(sizeof(StackNode));

    if (node == NULL) {
        return 0;
    }
    node->action = action;
    node->next = stack->top;
    stack->top = node;
    stack->size++;
    return 1;
}

/* Ambil aksi dari puncak stack (yang terakhir dimasukkan) */
int pop(Stack *stack, Action *out)
{
    StackNode *node = stack->top;

    if (node == NULL) {
        return 0;
    }
    *out = node->action;
    stack->top = node->next;
    free(node);
    stack->size--;
    return 1;
}

int stackIsEmpty(const Stack *stack)
{
    return stack->top == NULL;
}

void stackFree(Stack *stack)
{
    Action unused;

    while (pop(stack, &unused)) {
        /* pop sudah mem-free setiap node */
    }
}
