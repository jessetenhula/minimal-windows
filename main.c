#include <stdio.h>
#include "ui.h"

int main(void)
{
	InitWindow(800, 600, "ui");

	// Create windows
	enum { WIN_MAIN, WIN_OPTS, WIN_COUNT };

	AddWindow(WIN_MAIN, (Rectangle) { 200, 100, 320, 240 });
	AddWindow(WIN_OPTS, (Rectangle) { 300, 300, 120, 80 });

	SetTargetFPS(60);
	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);

		// Update UI state for each frame
		BeginUI();

		// Process the windows
		int id = 0;
		Rectangle bounds = { 0 };

		while (NextWindow(&id, &bounds))
		{
			switch (id)
			{
				case WIN_MAIN:
					if (Button((Rectangle) { bounds.x, bounds.y, 32, 32 }, "main"))
						printf("hi!\n");
					break;

				case WIN_OPTS:
					if (Button((Rectangle) { bounds.x, bounds.y, 64, 24 }, "opts"))
						printf("hello!\n");
					break;
			}
		}

		EndDrawing();
	}

	CloseWindow();
}

