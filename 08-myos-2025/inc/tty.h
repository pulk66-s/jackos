#ifndef __APEOS_TTY_H__
#define __APEOS_TTY_H__

struct tty {
    int x, y;
};

void init_tty(struct tty *tty);

#endif