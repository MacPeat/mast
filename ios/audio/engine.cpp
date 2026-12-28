// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// bridges/audio/engine.cpp, whose end of the program is the device's too: see ios/audio/device.m.

#define leave engine_leave
#include "../../bridges/audio/engine.cpp"
#undef leave

extern "C" void mast_sound_over(void);
namespace audio {
void leave() {
    engine_leave();
    mast_sound_over();
}
}
