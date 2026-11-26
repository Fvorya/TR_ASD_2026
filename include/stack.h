#ifndef STACK_H
#define STACK_H

/* Riwayat aktivitas untuk fitur undo (LIFO), linked list */
typedef enum {
    ACTION_ADD_FRIEND,
    ACTION_REMOVE_FRIEND
} ActionType;

typedef struct {
    ActionType type;
    int actorId;
    int targetId;
} Action;

typedef struct StackNode {
    Action action;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
    int        size;
} Stack;

void stackInit(Stack *stack);
int  push(Stack *stack, Action action);   /* 1 = berhasil */
int  pop(Stack *stack, Action *out);      /* 1 = berhasil, 0 = kosong */
int  stackIsEmpty(const Stack *stack);
void stackFree(Stack *stack);

#endif
