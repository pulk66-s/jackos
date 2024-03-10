#ifndef __JL_INC_DRIVERS_KEYBOARD_H__
#define __JL_INC_DRIVERS_KEYBOARD_H__

#define KEYBOARD_DATA_PORT  0x60

void init_keyboard_driver(void);

char keyboard_driver_evaluate_scancode(unsigned char scancode);

/**
 * @brief   Add a callback to be called when a key is pressed
 * @param   callback    The callback to be called
 * @return  0 if the callback was added successfully, -1 otherwise
*/
int keyboard_drive_add_callback(void (*callback)(char));

/**
 * @brief   Pass a char to all the callbacks
 * @param   c   The char to be passed
 * @return  0 if the char was passed successfully
*/
int keyboard_drive_pass_char(char c);

#endif
