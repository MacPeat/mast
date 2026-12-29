// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// Whose turn it is with the controllers that the Mac gives to one process alone: those with a cable that need libusb. A launcher that
// asked for controllers first would keep them from the game that it starts. All programs of the user's share one file, and whoever has
// it locked has the controllers. The one in front gets them, and so does one that begins, which has no window yet: games look for
// controllers then, and some never again. It keeps them for a moment while the launcher is still in front.
#pragma once
#include <dispatch/dispatch.h>
#include <atomic>
#include <cstdint>
#include <string>

namespace turn {

// `file` is what they share, `front` whether this program is the one that the person uses. Without a file each has a turn at all times.
void start(const std::string &file, bool (*front)());
// To be asked again and again on one thread, a few times in a second at least. When it no longer says yes, the controllers have to be
// closed, and then `over` lets the next one have them.
bool ours();
void over();
// Waits so long, or until another program did something that matters to `ours`.
void wait(uint32_t milliseconds);
// Whether this program could have had them by now: it has, or it asked and got none in the time that another one takes to close them.
bool settled();

} // namespace turn
