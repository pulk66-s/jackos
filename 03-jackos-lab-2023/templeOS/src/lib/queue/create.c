#include <lib/queue.h>
#include <mem/heap.h>

queue_t *queue_create(void)
{
    queue_t *q = malloc(sizeof(queue_t));

    if (q == NULL)
        return NULL;
    *q = (queue_t) { .data = NULL, .next = NULL };
    return q;
}
