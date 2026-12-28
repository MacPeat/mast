// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// bridges/audio/midiin.cpp, whose client is let go of with the engine: see ios/audio/device.m.

#define MIDIClientCreateWithBlock mast_midi_client
#include "../../bridges/audio/midiin.cpp"
