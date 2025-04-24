#ifndef __APEOS_LIB_STRING_H__
#define __APEOS_LIB_STRING_H__

typedef unsigned int size_t;

size_t strlen(const char *str);
void strrev(char *str);
int strcmp(const char *s1, const char *s2);
int strncmp(const char *s1, const char *s2, int n);


#endif