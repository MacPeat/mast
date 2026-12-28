// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once
#include <stdint.h>

// The screen that Windows programs see on iOS, one picture for the app to show: see ios/desktop.c.

// The size of the screen for the programs that start from now on, in points.
void mast_ios_screen(int width, int height);
// The picture, rows of 0xFFRRGGBB with no gaps, if it changed since the last call, else 0. It stays as it is until
// the next call. One thread of the app's calls this.
const uint32_t *mast_ios_frame(int *width, int *height);
// How many windows are on the screen.
int mast_ios_windows(void);
// A finger or a pointer at a point of the screen. what: 0 it moves, 1 a button goes down, 2 it goes up. The buttons are
// 1 left, 2 right and 3 middle.
void mast_ios_pointer(int what, int button, double x, double y);
// A mouse, which only knows how far it went, in its own counts. Its buttons are as above, then 4 and 5; of its wheel 120 is a notch.
void mast_ios_mouse(int right, int down);
void mast_ios_mouse_button(int button, int down);
void mast_ios_mouse_wheel(int right, int up);
// The pointer that a mouse moves: 1 if it is to be seen, where it is, and which one. `number` is what the last call left there: its
// pixels, premultiplied and with their hot spot, are given only when it is another one, and stay until the next call.
typedef struct { int number, x, y, width, height, hot_x, hot_y; const uint32_t *pixels; } MastCursor;
int mast_ios_cursor(MastCursor *to);

// A key of a keyboard's, by its USB usage, with the character it makes, or 0. modifiers: 1 shift, 2 control, 4 alt. again:
// it is held down.
void mast_ios_key(int usage, int down, int again, uint16_t character, int modifiers);
// A character without a key, as a keyboard on the screen gives. 8 is its backspace and 10 its return.
void mast_ios_type(uint16_t character);

// A message box that waits for an answer: its number, or 0 without one. The texts are UTF-16 with their lengths, and
// stay until it is answered. Its buttons are in Windows' order.
typedef struct { const uint16_t *title, *text; long title_length, text_length; int buttons, normal; const char *names[3]; } MastQuestion;
int mast_ios_question(MastQuestion *to);
void mast_ios_answer(int number, int button);

// For the rest of ios/. What the person did goes to the program as this, with host/ui.m's numbers.
typedef struct MastEvent { uint64_t kind, id, a, b, c, d; } MastEvent;
void mast_ios_take_event(const MastEvent *event);
uint64_t mast_ios_ui(int owner, uint64_t what, uint64_t a, uint64_t b, uint64_t c, uint64_t d);
void mast_ios_clear_desktop(void);  // the program has ended, and nothing of it runs any more
void mast_ios_forget_fonts(void);   // ios/drawing.c: the fonts that it added go
