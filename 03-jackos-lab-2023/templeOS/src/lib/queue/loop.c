#include <lib/queue.h>
#include <types.h>

/**
 * @brief   Loop throught the queue and call the callback for each element
 * @param   q           The queue
 * @param   callback    The callback to be called
*/
void queue_loop(queue_t **q, void (*callback)(void *))
{
    if (q == NULL || *q == NULL)
        return;

    queue_t *tmp = *q;

    while (tmp != NULL) {
        callback(tmp->data);
        tmp = tmp->next;
    }
}
