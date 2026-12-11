#include "ui.h"

#define MAX_WINDOWS 32
#define NO_ID -1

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
		int current;
	} window;
};

static UI ui;

// --------------------------------------------------------------------------------
// Controls
// --------------------------------------------------------------------------------

static int GetID(const char *name)
{
	int hash = 7;
	while (*name) hash = (hash ^ *name++) * 13;

	return hash;
}

static bool ProcessControl(int id, Rectangle bounds)
{
	if (CheckCollisionPointRec(GetMousePosition(), bounds))
	{
		ui.next_hover = id;
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ui.next_focus = id;
	}

	return (id == ui.hover && id == ui.focus && IsMouseButtonReleased(MOUSE_BUTTON_LEFT));
}

bool Button(Rectangle bounds, const char *name)
{
	int id = GetID(name);
	bool clicked = ProcessControl(id, bounds);

	DrawRectangleRec(bounds, BLACK);
	DrawText(name, bounds.x, bounds.y, 10, WHITE);

	return clicked;
}

// --------------------------------------------------------------------------------
// Windows
// --------------------------------------------------------------------------------

void AddWindow(int id, Rectangle bounds)
{
	if (ui.window.count == MAX_WINDOWS) return;

	Window window = { .id = id, .bounds = bounds };
	ui.window.list[ui.window.count++] = window;
}                                                                                                     

bool NextWindow(int *id, Rectangle *bounds)
{
	if (++ui.window.current >= ui.window.count)
	{
		ui.window.current = -1;
		return false;
	}

	Window *window = &ui.window.list[ui.window.current];

	ProcessControl(window->id, window->bounds);

	if (window->id == ui.focus)
	{
		window->bounds.x += GetMouseDelta().x;
		window->bounds.y += GetMouseDelta().y;
	}

	DrawRectangleRec(window->bounds, WHITE);
	DrawRectangleLinesEx(window->bounds, 1, BLACK);

	*id = window->id;
	*bounds = window->bounds;

	return true;
}

static void BringToFront(int i)
{
	Window *windows = ui.window.list;
	int top = ui.window.count - 1;

	for (int j = i; j < top; j++)
	{
		Window temp  = windows[j];
		windows[j]   = windows[j+1];
		windows[j+1] = temp;
	}
}

static void UpdateWindows()
{
	ui.window.current = -1;

	int top = ui.window.count - 1;
	for (int i = top; i >= 0; i--)
	{
		if (CheckCollisionPointRec(GetMousePosition(), ui.window.list[i].bounds))
		{
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) BringToFront(i);
			return;
		}
	}
}

// --------------------------------------------------------------------------------
// UI
// --------------------------------------------------------------------------------

void BeginUI()
{
	ui.hover = ui.next_hover;
	ui.focus = ui.next_focus;

	ui.next_hover = NO_ID;
	if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) ui.next_focus = NO_ID;

	UpdateWindows();
}

