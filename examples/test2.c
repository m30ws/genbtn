/*
	Example showcasing how to use generic buttons THROUGH callbacks and adapters.
	Callbacks can be freely mixed with non-callback-based assignments and checks.
*/
#include <stdio.h>
#include <stdint.h>

#include <raylib.h>

#define GENBTN_IMPLEMENTATION
#include "genbtn.h"

// Example functions to be plugged into genbtns (if using callbacks)
void single_trigger(void* userdata);
void double_trigger(void* userdata);
void longpress_trigger(void* userdata);
int64_t current_time_adapter(void* userdata);
bool current_state_adapter(void* userdata);

genbtn_t create_btn_for_key(int raylib_key)
{
	return (genbtn_t){
		.singleclick_cb          = single_trigger,
		.doubleclick_cb          = double_trigger,
		.longpress_cb            = longpress_trigger,

		.singleclick_userdata    = (void*)(intptr_t)raylib_key,
		.doubleclick_userdata    = (void*)(intptr_t)raylib_key,
		.longpress_userdata      = (void*)(intptr_t)raylib_key,

		.retrieve_time_func      = current_time_adapter,
		.retrieve_state_func     = current_state_adapter,
		.retrieve_state_userdata = (void*)(intptr_t)raylib_key,
	};
}

int main(void)
{
	InitWindow(800, 600, "GenericButton(s) test 2");
	SetTargetFPS(120);

	// Create a bunch of keys
	int raykeys[] = {KEY_K, KEY_P, KEY_O};
	size_t n_keys = sizeof(raykeys) / sizeof(raykeys[0]);
	genbtn_t btns[n_keys];
	for (size_t i = 0; i < n_keys; i++)
		btns[i] = create_btn_for_key(raykeys[i]);

	while (!WindowShouldClose()) {

		// Toggle double-click using D, and long-press using L
		// We are using milliseconds (GetTime * 1000) so these delays have the same units.
		if (IsKeyPressed(KEY_D)) {
			for (size_t i = 0; i < n_keys; i++)
				btns[i].doubleclick_delay = btns[i].doubleclick_delay > 0 ? 0 : 250;
		}
		if (IsKeyPressed(KEY_L)) {
			for (size_t i = 0; i < n_keys; i++)
				btns[i].longpress_delay = btns[i].longpress_delay > 0 ? 0 : 1000;
		}

		genbtn_update_all(btns, n_keys);

		BeginDrawing();
			ClearBackground(VIOLET);
		EndDrawing();
	}

	CloseWindow();
	printf("\nDone.\n");
	return 0;
}

void single_trigger(void* userdata) {
	printf("[S]ingle-click for key %c triggered!\n", (int)(intptr_t)userdata);
}
void double_trigger(void* userdata) {
	printf("[D]ouble-click for key %c triggered!\n", (int)(intptr_t)userdata);
}
void longpress_trigger(void* userdata) {
	printf("[L]ongpress for key %c triggered!\n", (int)(intptr_t)userdata);
}
int64_t current_time_adapter(void* userdata) {
	return GetTime() * 1000;
}
bool current_state_adapter(void* userdata) {
	return IsKeyDown((intptr_t)userdata);
}
