#include <stdlib.h>
#include "queue.h"

void queueInit(Queue *queue)
{
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

/* Tambah di belakang antrean */
int enqueue(Queue *queue, FriendRequest request)
{
    QueueNode *node = (QueueNode *)malloc(sizeof(QueueNode));

    if (node == NULL) {
        return 0;
    }
    node->request = request;
    node->next = NULL;

    if (queue->rear == NULL) {
        queue->front = node;
    } else {
        queue->rear->next = node;
    }
    queue->rear = node;
    queue->size++;
    return 1;
}

/* Ambil dari depan antrean */
int dequeue(Queue *queue, FriendRequest *out)
{
    QueueNode *node = queue->front;

    if (node == NULL) {
        return 0;
    }
    *out = node->request;
    queue->front = node->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(node);
    queue->size--;
    return 1;
}

int queueIsEmpty(const Queue *queue)
{
    return queue->front == NULL;
}

int queueContains(const Queue *queue, int fromId, int toId)
{
    const QueueNode *current = queue->front;

    while (current != NULL) {
        if (current->request.fromId == fromId && current->request.toId == toId) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void queueFree(Queue *queue)
{
    FriendRequest unused;

    while (dequeue(queue, &unused)) {
        /* dequeue sudah mem-free setiap node */
    }
}
