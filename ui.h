#ifndef UI_H
#define UI_H

#include "raylib.h"

#define MAX_WINDOWS 32

typedef struct UI UI;
typedef struct Window Window;

struct Window
{
	int id;
	Rectangle bounds;
};

struct UI
{
	int hover;
	int focus;
	int next_hover;
	int next_focus;

	struct {
		Window list[MAX_WINDOWS];
		int count;
		int index;
	} window;
};

void BeginUI();

void AddWindow(int id, Rectangle bounds);
bool NextWindow(int *id, Rectangle *bounds);

bool Button(Rectangle bounds, const char *name);

#endif

