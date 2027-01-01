#pragma once
#include <stddef.h>
extern int scenario49;
extern double velocity49[3];
void observe49(void);
void reset49(int id);
int advance49(int sequence,const double position[3],double reply[20]);
