/*
	Minimal double-click example.
*/
#include <stdio.h>
#include <stdint.h>

#include <raylib.h>

#define GENBTN_IMPLEMENTATION
#include "genbtn.h"

int main(void)
{
	InitWindow(800, 600, "GenericButton doubleclick minimal test");
	SetTargetFPS(60);

	genbtn_t btn = {
		.doubleclick_delay = 250, // ms
	};

	while (!WindowShouldClose()) {
		genbtn_update_with_state(&btn, (int64_t)(GetTime() * 1000), IsKeyDown(KEY_D));

		if (btn.was_doubleclick_triggered)
			printf("Doubleclick triggered!\n");

		BeginDrawing();
			ClearBackground(VIOLET);
		EndDrawing();
	}

	CloseWindow();
	printf("\nDone.\n");
	return 0;
}