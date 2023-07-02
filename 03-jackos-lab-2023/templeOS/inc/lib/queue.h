#ifndef __JL_INC_LIB_QUEUE_H__
#define __JL_INC_LIB_QUEUE_H__

typedef struct queue {
    void *data;
    struct queue *next;
} queue_t;

/**
 * @brief   Create a new queue
 * @return  A pointer to the new queue
 *          NULL if the queue could not be created
*/
queue_t *queue_create(void);

/**
 * @brief   Push a new element to the queue
 * @param   q       The queue
 * @param   data    The data to push
 * @return  0 if the data was pushed
 *         -1 if the data could not be pushed
*/
int queue_push(queue_t **q, void *data);

/**
 * @brief   Loop throught the queue and call the callback for each element
 * @param   q           The queue
 * @param   callback    The callback to be called
*/
void queue_loop(queue_t **q, void (*callback)(void *));

#endif
