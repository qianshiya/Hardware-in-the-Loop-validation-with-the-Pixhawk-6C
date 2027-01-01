#pragma once
#include <stddef.h>
extern int mode410;
extern double vel410[12];
extern const size_t axes410[12];
void observe410(void);
void reset410(int mode);
int step410(int seq,const double input[12],double out[72]);