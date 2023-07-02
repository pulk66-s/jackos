#include <drivers/keyboard.h>
#include <types.h>
#include <lib/queue.h>

static queue_t *keyboard_queue = NULL;

/**
 * @brief   Add a callback to be called when a key is pressed
 * @param   callback    The callback to be called
 * @return  0 if the callback was added successfully, -1 otherwise
*/
int keyboard_drive_add_callback(void (*callback)(char))
{
    return queue_push(&keyboard_queue, callback);
}

/**
 * @brief   Pass a char to all the callbacks
 * @param   c   The char to be passed
 * @return  0 if the char was passed successfully
*/
int keyboard_drive_pass_char(char c)
{
    queue_t *tmp = keyboard_queue;

    while (tmp != NULL) {
        void (*callback)(char) = tmp->data;
        callback(c);
        tmp = tmp->next;
    }
    return 0;
}
