#include <lib/queue.h>
#include <mem/heap.h>

/**
 * @brief   Push a new element to the queue
 * @param   q       The queue
 * @param   data    The data to push
 * @return  0 if the data was pushed
 *         -1 if the data could not be pushed
*/
int queue_push(queue_t **q, void *data)
{
    queue_t *new = malloc(sizeof(queue_t));

    if (new == NULL)
        return -1;
    *new = (queue_t) { .data = data, .next = NULL };
    if (*q == NULL) {
        *q = new;
        return 0;
    }

    queue_t *tmp = *q;

    while (tmp->next != NULL)
        tmp = tmp->next;
     tmp->next = new;
    return 0;
}
