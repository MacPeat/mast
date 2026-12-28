// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// In place of bridges/input/sdl.cpp: SDL's own drivers need the HID devices, which an app on iOS has no way to. All of the
// controllers are the system's.

#include "../../bridges/input/sdl.hpp"

namespace sdl {
void start(const Events &) {}
void rumble(uint32_t, uint16_t, uint16_t) {}
bool serves(uint16_t, uint16_t) { return false; }
void leave() {}
}
