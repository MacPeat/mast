// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// host/draw.c on iOS, where the app goes on after the program: ios/build.sh calls its mast_gdi mast_mac_gdi. And the lists of fonts, which
// the Mac's Core Text has functions for and iOS's hasn't.

#include "ios/desktop.h"
#include "ios/held.h"

#include <CoreText/CoreText.h>
#include <stdlib.h>
#include <string.h>

extern uint64_t mast_mac_gdi(uint64_t what, uint64_t a, uint64_t b, uint64_t c, uint64_t d, uint64_t e, uint64_t f);

// host/draw.c's numbers, and the size of its points.
enum { DECODE = 12, PATH_MAKE = 18, TEXT_PATH = 21, FONT_ADD = 23, FONT_REMOVE = 24, FONT_DATA = 28, PROFILE = 33, POINT = 24 };

// What it makes with malloc is the runtime's from then on, and that gives it back with mast_ios_free: so it gets a copy from there.
static void hand_over(uint64_t *at, size_t size) {
    void *from = (void *)*at, *to = from ? mast_ios_malloc(size ? size : 1) : 0;
    if (to) memcpy(to, from, size);
    free(from);
    *at = (uint64_t)to;
}

// The fonts that the program added: by their number, or by the name that takes them away and the flags.
typedef struct Added { struct Added *next; uint64_t id, flags; uint16_t name[]; } Added;
static Added *added;
static size_t length(const uint16_t *name) { size_t n = 0; while (name && name[n]) n++; return n; }
static void note(uint64_t id, const uint16_t *name, uint64_t flags) {
    size_t size = 2 * length(name);
    Added *a = id ? calloc(1, sizeof *a + size + 2) : 0;
    if (!a) return;
    *a = (Added){added, name ? 0 : id, flags};
    if (name) memcpy(a->name, name, size);
    added = a;
}
// It is known by both once more if the program took it away itself, and then there is nothing to do.
void mast_ios_forget_fonts(void) {
    while (added) {
        Added *a = added;
        added = a->next;
        mast_mac_gdi(FONT_REMOVE, a->id, a->id ? 0 : (uint64_t)a->name, a->flags, 0, 0, 0);
        free(a);
    }
}

// Called with the runtime's lock. A thread isn't stopped in here, as it may have locks of Core Text's.
uint64_t mast_gdi(uint64_t what, uint64_t a, uint64_t b, uint64_t c, uint64_t d, uint64_t e, uint64_t f) {
    mast_ios_busy();
    uint64_t r = mast_mac_gdi(what, a, b, c, d, e, f), *out = (uint64_t *)(what == PATH_MAKE || what == TEXT_PATH ? b : c);
    if (what == FONT_ADD) note(r, (const uint16_t *)f, c);
    if (r) switch (what) {
    case DECODE: hand_over(out, 4 * out[1] * out[2]); r = *out != 0; break;
    case PATH_MAKE: case TEXT_PATH: hand_over(out, POINT * out[1]); if (!*out) out[1] = 0; break;
    case FONT_DATA: case PROFILE: hand_over(out, r); if (!*out) r = 0; break;
    }
    mast_ios_free_to_stop();
    return r;
}

static CFArrayRef of_all(CFStringRef attribute) {
    CFMutableArrayRef found = CFArrayCreateMutable(0, 0, &kCFTypeArrayCallBacks);
    CTFontCollectionRef all = CTFontCollectionCreateFromAvailableFonts(0);
    CFArrayRef faces = all ? CTFontCollectionCreateMatchingFontDescriptors(all) : 0;
    CFIndex n = faces ? CFArrayGetCount(faces) : 0;
    CFTypeRef last = 0;
    for (CFIndex i = 0; i < n; i++) {
        CFTypeRef v = CTFontDescriptorCopyAttribute(CFArrayGetValueAtIndex(faces, i), attribute);
        if (!v) continue;
        // A family's faces follow each other, and so do those of a file.
        if (!last || !CFEqual(v, last)) CFArrayAppendValue(found, v);
        if (last) CFRelease(last);
        last = v;
    }
    if (last) CFRelease(last);
    if (faces) CFRelease(faces);
    if (all) CFRelease(all);
    return found;
}
CFArrayRef mast_ios_font_families(void) { return of_all(kCTFontFamilyNameAttribute); }
CFArrayRef mast_ios_font_files(void) { return of_all(kCTFontURLAttribute); }
