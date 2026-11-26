#ifndef QUEUE_H
#define QUEUE_H

/* Antrean permintaan pertemanan (FIFO), linked list */
typedef struct {
    int fromId;
    int toId;
} FriendRequest;

typedef struct QueueNode {
    FriendRequest request;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
    int        size;
} Queue;

void queueInit(Queue *queue);
int  enqueue(Queue *queue, FriendRequest request);   /* 1 = berhasil */
int  dequeue(Queue *queue, FriendRequest *out);      /* 1 = berhasil, 0 = kosong */
int  queueIsEmpty(const Queue *queue);
int  queueContains(const Queue *queue, int fromId, int toId);
void queueFree(Queue *queue);

#endif
