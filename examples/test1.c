/*
	Example showcasing how to use generic buttons WITHOUT any callbacks or adapters.
	Callbacks can be freely mixed with non-callback-based assignments and checks.
*/
#include <stdio.h>
#include <stdint.h>

#include <raylib.h>

#define GENBTN_IMPLEMENTATION
#include "genbtn.h"

int main(void)
{
	InitWindow(800, 600, "GenericButton test");
	SetTargetFPS(120);

	genbtn_t btn = {0};

	while (!WindowShouldClose()) {

		// Toggle double-click using D, and long-press using L
		// We are using milliseconds (GetTime * 1000) so these delays have the same units.
		if (IsKeyPressed(KEY_D))
			btn.doubleclick_delay = btn.doubleclick_delay > 0 ? 0 : 250;
		if (IsKeyPressed(KEY_L))
			btn.longpress_delay = btn.longpress_delay > 0 ? 0 : 1000;

		btn.current_state = IsKeyDown(KEY_K);
		btn.current_time = (int64_t)(GetTime() * 1000);
		genbtn_update(&btn);
		// ...or...
		// genbtn_update_with_state(&btn, (int64_t)(GetTime() * 1000), IsKeyDown(KEY_K));

		if (btn.was_singleclick_triggered)
			printf("[S]ingle-click triggered!\n");
		if (btn.was_doubleclick_triggered)
			printf("[D]ouble-click triggered!\n");
		if (btn.was_longpress_triggered)
			printf("[L]ongpress triggered!\n");

		BeginDrawing();
			ClearBackground(VIOLET);
		EndDrawing();
	}

	CloseWindow();
	printf("\nDone.\n");
	return 0;
}