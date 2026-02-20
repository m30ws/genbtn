#ifndef _GENBTN_H_
#define _GENBTN_H_

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void    (*genbtn_on_press_t)(void*);
typedef int64_t (*genbtn_current_time_fn_t)(void*);
typedef bool    (*genbtn_current_state_fn_t)(void*);

typedef struct {

	// Delays in the same units as current_time and other times
	int64_t longpress_delay;
	int64_t doubleclick_delay;

	// If any of these callbacks is not defined, the corresponding flag will be used to
	// indicate the event. The flags will be cleared the next time update() is called.
	genbtn_on_press_t singleclick_cb;
	void*             singleclick_userdata;

	genbtn_on_press_t doubleclick_cb;
	void*             doubleclick_userdata;
	
	genbtn_on_press_t longpress_cb;
	void*             longpress_userdata;

	/*
		If these two functions are provided they will automatically be called
		to retrieve the current button state (up/down) and current time.
		Otherwise, you should update those values yourself by setting .current_time
		and .current_state every time before calling update().
		Alternatively, call update_with_state() directly with those values.
	*/
	genbtn_current_time_fn_t retrieve_time_func;
	void*                    retrieve_time_userdata;
	// .Current_state is interpreted as the "stable state", so if you need debouncing
	// implement in through this function (or when updating state manually)
	genbtn_current_state_fn_t retrieve_state_func;
	void*                     retrieve_state_userdata;

	// ALTERNATIVES to callbacks that can be checked to receive events instead.
	// [!] If callbacks are provided for these events, the corresponding flag will not be set!
	// These flags are always cleared the next time update() is called.
	bool was_singleclick_triggered;
	bool was_doubleclick_triggered;
	bool was_longpress_triggered;

	// States that will be consumed by the update() function.
	// -> Set these either manually before update() or through retrieve_time_func & retrieve_state_func functions.
	int64_t current_time;
	bool    current_state;


	// Impl. state //
	bool    _previous_state;
	int64_t _last_pressed_time;
	int64_t _last_released_time;
	bool    _is_double_eligible;
	bool    _may_be_longpress;

} genbtn_t;


genbtn_t* genbtn_init(genbtn_t* btn);

// This is the main "tick" function
void genbtn_update(genbtn_t* btn);
void genbtn_update_with_state(genbtn_t* btn, int64_t current_time, bool current_state);
// Same as single-button-versions but for `count` buttons in an array
void genbtn_update_all(genbtn_t* btn, size_t count);
void genbtn_update_all_with_state(genbtn_t* btn, size_t count, int64_t current_time, bool current_state);

// void genbtn_set_singleclick_callback(genbtn_t* btn, genbtn_on_press_t cb, void* userdata);
// void genbtn_set_doubleclick_callback(genbtn_t* btn, genbtn_on_press_t cb, void* userdata);
// void genbtn_set_longpress_callback(genbtn_t* btn, genbtn_on_press_t cb, void* userdata);
// void genbtn_set_longpress_delay(genbtn_t* btn, int64_t delay);
// void genbtn_set_doubleclick_delay(genbtn_t* btn, int64_t delay);

#ifdef __cplusplus
}
#endif
#endif // _GENBTN_H_


#ifdef GENBTN_IMPLEMENTATION
#ifdef GENBTN_IMPLEMENTATION_DONE
#warning "GENBTN_IMPLEMENTATION already defined somewhere! Skipping..."
#else
#define GENBTN_IMPLEMENTATION_DONE
#undef GENBTN_IMPLEMENTATION


genbtn_t* genbtn_init(genbtn_t* btn)
{
	if (!btn) return NULL;
	*btn = (genbtn_t){ 0 };
	return btn;
}


void genbtn_update(genbtn_t* btn)
{
	// Longpress is detected on press,
	// single & double click are detected on release.

	// If these are not provided you are expected to update those states elsewhere before calling update()
	if (btn->retrieve_time_func)
		btn->current_time = btn->retrieve_time_func(btn->retrieve_time_userdata);
	if (btn->retrieve_state_func)
		btn->current_state = btn->retrieve_state_func(btn->retrieve_state_userdata);

	bool press_occurred   = btn->current_state   && !btn->_previous_state;
	bool release_occurred = btn->_previous_state && !btn->current_state;

	if (press_occurred)
		btn->_last_pressed_time = btn->current_time;

	btn->was_singleclick_triggered = false;
	btn->was_doubleclick_triggered = false;
	btn->was_longpress_triggered = false;

	/**************************
		LONG-PRESS DETECTION
	**************************/
	if (!btn->_may_be_longpress &&
	    btn->current_state &&
	    btn->longpress_delay > 0 && (btn->current_time - btn->_last_pressed_time) >= btn->longpress_delay
	) {
		btn->_may_be_longpress = true;

		if (btn->longpress_cb) btn->longpress_cb(btn->longpress_userdata);
		else                   btn->was_longpress_triggered = true;
		
		btn->_last_pressed_time = 0;
		goto finish_update;
	}

	/****************************
		SINGLE-CLICK DETECTION
	****************************/
	if (btn->_is_double_eligible &&
	    (btn->doubleclick_delay == 0 || (btn->current_time - btn->_last_released_time) >= btn->doubleclick_delay)
	) {
		if (btn->singleclick_cb) btn->singleclick_cb(btn->singleclick_userdata);
		else                     btn->was_singleclick_triggered = true;
		
		btn->_is_double_eligible = false;
		goto finish_update;
	}

	/****************************
		DOUBLE-CLICK DETECTION
	****************************/
	if (release_occurred) {
		if (btn->_may_be_longpress) {
			btn->_may_be_longpress = false;
			goto finish_update;
		}

		if (!btn->_is_double_eligible) {
			btn->_last_released_time = btn->current_time;
			btn->_is_double_eligible = true;
			goto finish_update;
		}

		// Button is eligible for double-click:
		if (btn->_last_pressed_time - btn->_last_released_time <= btn->doubleclick_delay) {
			if (btn->doubleclick_cb) btn->doubleclick_cb(btn->doubleclick_userdata);
			else                     btn->was_doubleclick_triggered = true;
		}
		btn->_is_double_eligible = false;
		btn->_last_released_time = 0;
		btn->_last_pressed_time = 0;
	}

finish_update:
	btn->_previous_state = btn->current_state;
}


void genbtn_update_with_state(genbtn_t* btn, int64_t current_time, bool current_state)
{
	if (!btn) return;
	btn->current_time = current_time;
	btn->current_state = current_state;
	genbtn_update(btn);
}


void genbtn_update_all(genbtn_t* btn, size_t count)
{
	if (!btn) return;
	for (size_t i = 0; i < count; btn++, i++)
		genbtn_update(btn);
}


void genbtn_update_all_with_state(genbtn_t* btn, size_t count, int64_t current_time, bool current_state)
{
	if (!btn) return;
	for (size_t i = 0; i < count; btn++, i++)
		genbtn_update_with_state(btn, current_time, current_state);
}


#endif // GENBTN_IMPLEMENTATION_DONE
#endif // GENBTN_IMPLEMENTATION
