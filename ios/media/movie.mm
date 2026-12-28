// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// In place of bridges/media/movie.mm, which writes films by AVFoundation: no program can write one on iOS yet.

#include "../../bridges/media/movie.hpp"

namespace movie {
std::unique_ptr<Movie> Movie::make(const std::string &) { return nullptr; }
}
