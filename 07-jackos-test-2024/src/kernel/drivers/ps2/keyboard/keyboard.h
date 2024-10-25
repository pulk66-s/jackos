#ifndef __KEYBOARD_H__
    #define __KEYBOARD_H__

    #define LAYOUTS_NUM 2
    #define KEYS_NUM 58

enum keyboard_layout {
    FR,
    US
};

void init_keyboard();

void set_layout(enum keyboard_layout layout);
enum keyboard_layout get_layout();

#endif
