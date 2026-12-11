#ifndef UI_H
#define UI_H

#include "raylib.h"
 
void BeginUI();

void AddWindow(int id, Rectangle bounds);
bool NextWindow(int *id, Rectangle *bounds);

bool Button(Rectangle bounds, const char *name);

#endif

