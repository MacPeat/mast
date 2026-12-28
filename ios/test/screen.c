// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// For ios/test/run.c: as much of Apple's Core Foundation, Core Graphics, Core Text and queues as a program with a window needs, on
// Linux. There is one font, whose every letter is a box, and no file of it. Nothing that Core Foundation made is freed.

#define _GNU_SOURCE
#include <ImageIO/ImageIO.h>
#include <CoreText/CoreText.h>

#include <math.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void *__CFConstantStringClassReference[4];
struct Constant { void *class; int flags; const void *text; long length; };
static void *make(size_t size) { return calloc(1, size); }
CFTypeRef CFRetain(CFTypeRef o) { return o; }
void CFRelease(CFTypeRef o) {}
Boolean CFEqual(CFTypeRef a, CFTypeRef b) { return a == b; }
typedef struct { void *class; CFIndex count; const void *items[1024]; } Array;
CFMutableArrayRef CFArrayCreateMutable(CFAllocatorRef a, CFIndex n, const CFArrayCallBacks *c) { return make(sizeof(Array)); }
void CFArrayAppendValue(CFMutableArrayRef a, const void *v) { Array *l = (Array *)a; if (l->count < 1024) l->items[l->count++] = v; }
CFIndex CFArrayGetCount(CFArrayRef a) { return ((Array *)a)->count; }
const void *CFArrayGetValueAtIndex(CFArrayRef a, CFIndex i) { return ((Array *)a)->items[i]; }

typedef struct { void *class; CFIndex length; UniChar text[]; } String;
CFIndex CFStringGetLength(CFStringRef s) {
    const struct Constant *c = (const void *)s;
    return c->class == __CFConstantStringClassReference ? c->length : ((const String *)s)->length;
}
UniChar CFStringGetCharacterAtIndex(CFStringRef s, CFIndex i) {
    const struct Constant *c = (const void *)s;
    if (c->class != __CFConstantStringClassReference) return ((const String *)s)->text[i];
    return c->flags == 0x7D0 ? ((const UniChar *)c->text)[i] : ((const uint8_t *)c->text)[i];
}
void CFStringGetCharacters(CFStringRef s, CFRange r, UniChar *to) { for (CFIndex i = 0; i < r.length; i++) to[i] = CFStringGetCharacterAtIndex(s, r.location + i); }
CFStringRef CFStringCreateWithCharacters(CFAllocatorRef a, const UniChar *from, CFIndex n) {
    String *s = make(sizeof *s + 2 * (size_t)n);
    s->length = n;
    memcpy(s->text, from, 2 * (size_t)n);
    return (CFStringRef)s;
}
CFStringRef CFStringCreateWithBytes(CFAllocatorRef a, const UInt8 *from, CFIndex n, CFStringEncoding e, Boolean mark) {
    int wide = e == kCFStringEncodingUTF16BE;
    String *s = make(sizeof *s + 2 * (size_t)n);
    s->length = wide ? n / 2 : n;
    for (CFIndex i = 0; i < s->length; i++) s->text[i] = wide ? (UniChar)(from[2 * i] << 8 | from[2 * i + 1]) : from[i];
    return (CFStringRef)s;
}
CFStringRef CFStringCreateWithCString(CFAllocatorRef a, const char *from, CFStringEncoding e) { return CFStringCreateWithBytes(a, (const UInt8 *)from, (CFIndex)strlen(from), e, 0); }
CFStringRef CFStringCreateCopy(CFAllocatorRef a, CFStringRef s) { return s; }
CFStringRef CFStringCreateWithSubstring(CFAllocatorRef a, CFStringRef s, CFRange r) {
    String *t = make(sizeof *t + 2 * (size_t)r.length);
    t->length = r.length;
    CFStringGetCharacters(s, r, t->text);
    return (CFStringRef)t;
}
static int low(UniChar c, CFOptionFlags how) { return how & kCFCompareCaseInsensitive && c >= 'A' && c <= 'Z' ? c + 32 : c; }
static int same(CFStringRef a, CFIndex i, CFStringRef b, CFIndex n, CFOptionFlags how) {
    for (CFIndex k = 0; k < n; k++) if (low(CFStringGetCharacterAtIndex(a, i + k), how) != low(CFStringGetCharacterAtIndex(b, k), how)) return 0;
    return 1;
}
CFRange CFStringFind(CFStringRef s, CFStringRef what, CFOptionFlags how) {
    CFIndex n = CFStringGetLength(s), m = CFStringGetLength(what);
    for (CFIndex i = 0; i + m <= n; i++) if (same(s, i, what, m, how)) return (CFRange){i, m};
    return (CFRange){kCFNotFound, 0};
}
Boolean CFStringHasPrefix(CFStringRef s, CFStringRef what) { return CFStringGetLength(s) >= CFStringGetLength(what) && same(s, 0, what, CFStringGetLength(what), 0); }
CFComparisonResult CFStringCompare(CFStringRef a, CFStringRef b, CFOptionFlags how) {
    CFIndex n = CFStringGetLength(a), m = CFStringGetLength(b);
    for (CFIndex i = 0; i < n && i < m; i++) {
        int d = low(CFStringGetCharacterAtIndex(a, i), how) - low(CFStringGetCharacterAtIndex(b, i), how);
        if (d) return d < 0 ? -1 : 1;
    }
    return n < m ? -1 : n > m;
}
CFNotificationCenterRef CFNotificationCenterGetLocalCenter(void) { return 0; }

#define T CGAffineTransform
const T CGAffineTransformIdentity = {1, 0, 0, 1, 0, 0};
const CGRect CGRectZero;
T CGAffineTransformConcat(T a, T b) {
    return (T){a.a * b.a + a.b * b.c, a.a * b.b + a.b * b.d, a.c * b.a + a.d * b.c, a.c * b.b + a.d * b.d, a.tx * b.a + a.ty * b.c + b.tx, a.tx * b.b + a.ty * b.d + b.ty};
}
T CGAffineTransformMakeScale(CGFloat x, CGFloat y) { return (T){x, 0, 0, y, 0, 0}; }
T CGAffineTransformMakeTranslation(CGFloat x, CGFloat y) { return (T){1, 0, 0, 1, x, y}; }
CGPoint CGPointApplyAffineTransform(CGPoint p, T t) { return (CGPoint){t.a * p.x + t.c * p.y + t.tx, t.b * p.x + t.d * p.y + t.ty}; }
CGFloat CGRectGetMinX(CGRect r) { return r.origin.x; }
CGFloat CGRectGetMinY(CGRect r) { return r.origin.y; }
CGFloat CGRectGetMaxX(CGRect r) { return r.origin.x + r.size.width; }
CGFloat CGRectGetMaxY(CGRect r) { return r.origin.y + r.size.height; }
bool CGRectIsNull(CGRect r) { return isinf(r.origin.x); }
CGRect CGRectInset(CGRect r, CGFloat x, CGFloat y) { return CGRectMake(r.origin.x + x, r.origin.y + y, r.size.width - 2 * x, r.size.height - 2 * y); }
static CGRect around(double l, double b, double r, double t) { return CGRectMake(l, b, r - l, t - b); }
CGRect CGRectUnion(CGRect a, CGRect b) {
    return around(fmin(CGRectGetMinX(a), CGRectGetMinX(b)), fmin(CGRectGetMinY(a), CGRectGetMinY(b)), fmax(CGRectGetMaxX(a), CGRectGetMaxX(b)), fmax(CGRectGetMaxY(a), CGRectGetMaxY(b)));
}
CGRect CGRectApplyAffineTransform(CGRect r, T t) {
    CGPoint a = CGPointApplyAffineTransform(r.origin, t), b = CGPointApplyAffineTransform((CGPoint){CGRectGetMaxX(r), CGRectGetMaxY(r)}, t);
    return around(fmin(a.x, b.x), fmin(a.y, b.y), fmax(a.x, b.x), fmax(a.y, b.y));
}

// A bitmap, whose rows go up in Core Graphics' coordinates. Its clip is one set of rectangles.
struct CGContext { uint8_t *pixels; size_t width, height, stride, clips; T at, text; uint32_t color; CGRect clip[64]; };
CGColorSpaceRef CGColorSpaceCreateDeviceRGB(void) { return make(1); }
CGColorSpaceRef CGColorSpaceCreateWithName(CFStringRef n) { return make(1); }
void CGColorSpaceRelease(CGColorSpaceRef s) {}
CGContextRef CGBitmapContextCreate(void *to, size_t w, size_t h, size_t bits, size_t stride, CGColorSpaceRef s, uint32_t how) {
    CGContextRef c = make(sizeof *c);
    *c = (struct CGContext){to, w, h, stride, 0, CGAffineTransformIdentity, CGAffineTransformIdentity, 0xFF000000};
    return c;
}
void CGContextRelease(CGContextRef c) { free(c); }
void CGContextClipToRects(CGContextRef c, const CGRect *r, size_t n) { for (c->clips = 0; c->clips < n && c->clips < 64; c->clips++) c->clip[c->clips] = CGRectApplyAffineTransform(r[c->clips], c->at); }
void CGContextClipToRect(CGContextRef c, CGRect r) { CGContextClipToRects(c, &r, 1); }
void CGContextFillRect(CGContextRef c, CGRect given) {
    CGRect r = CGRectApplyAffineTransform(given, c->at);
    for (long y = 0; y < (long)c->height; y++) for (long x = 0; x < (long)c->width; x++) {
        #define IN(r) (x + .5 >= CGRectGetMinX(r) && x + .5 < CGRectGetMaxX(r) && y + .5 >= CGRectGetMinY(r) && y + .5 < CGRectGetMaxY(r))
        int in = !c->clips;
        for (size_t i = 0; i < c->clips && !in; i++) in = IN(c->clip[i]);
        if (in && IN(r)) memcpy(c->pixels + (c->height - 1 - (size_t)y) * c->stride + 4 * (size_t)x, &c->color, 4);
    }
}
void CGContextConcatCTM(CGContextRef c, T t) { c->at = CGAffineTransformConcat(t, c->at); }
void CGContextScaleCTM(CGContextRef c, CGFloat x, CGFloat y) { CGContextConcatCTM(c, CGAffineTransformMakeScale(x, y)); }
void CGContextTranslateCTM(CGContextRef c, CGFloat x, CGFloat y) { CGContextConcatCTM(c, CGAffineTransformMakeTranslation(x, y)); }
void CGContextSetTextMatrix(CGContextRef c, T t) { c->text = t; }
void CGContextSetRGBFillColor(CGContextRef c, CGFloat r, CGFloat g, CGFloat b, CGFloat a) {
    c->color = (uint32_t)lround(a * 255) << 24 | (uint32_t)lround(r * 255) << 16 | (uint32_t)lround(g * 255) << 8 | (uint32_t)lround(b * 255);
}
void CGContextSetShouldAntialias(CGContextRef c, bool on) {}
void CGContextSetShouldSmoothFonts(CGContextRef c, bool on) {}
void CGContextSetShouldSubpixelPositionFonts(CGContextRef c, bool on) {}
void CGContextSetShouldSubpixelQuantizeFonts(CGContextRef c, bool on) {}

struct __CTFont { CFStringRef name; double size; T matrix; CTFontSymbolicTraits traits; };
static CTFontRef font(CFStringRef name, double size, const T *m, CTFontSymbolicTraits traits) {
    struct __CTFont *f = make(sizeof *f);
    *f = (struct __CTFont){name, size ? size : 12, m ? *m : CGAffineTransformIdentity, traits};
    return f;
}
CTFontRef CTFontCreateWithName(CFStringRef n, CGFloat s, const T *m) { return font(n, s, m, 0); }
CTFontRef CTFontCreateCopyWithAttributes(CTFontRef f, CGFloat s, const T *m, CTFontDescriptorRef d) { return font(f->name, s ? s : f->size, m ? m : &f->matrix, f->traits); }
CTFontRef CTFontCreateCopyWithSymbolicTraits(CTFontRef f, CGFloat s, const T *m, CTFontSymbolicTraits v, CTFontSymbolicTraits mask) {
    return font(f->name, s ? s : f->size, m ? m : &f->matrix, (f->traits & ~mask) | (v & mask));
}
CTFontRef CTFontCreateForString(CTFontRef f, CFStringRef s, CFRange r) { return f; }
CFTypeRef CTFontCopyAttribute(CTFontRef f, CFStringRef k) { return 0; }
CFStringRef CTFontCopyFamilyName(CTFontRef f) { return f->name; }
CFStringRef CTFontCopyFullName(CTFontRef f) { return f->name; }
CFStringRef CTFontCopyName(CTFontRef f, CFStringRef k) { return f->name; }
CFStringRef CTFontCopyPostScriptName(CTFontRef f) { return f->name; }
CFDataRef CTFontCopyTable(CTFontRef f, CTFontTableTag t, CTFontTableOptions o) { return 0; }
CGFloat CTFontGetAscent(CTFontRef f) { return .9 * f->size; }
CGFloat CTFontGetDescent(CTFontRef f) { return .2 * f->size; }
CGFloat CTFontGetLeading(CTFontRef f) { return 0; }
CGFloat CTFontGetCapHeight(CTFontRef f) { return .7 * f->size; }
CGFloat CTFontGetXHeight(CTFontRef f) { return .5 * f->size; }
CGFloat CTFontGetSize(CTFontRef f) { return f->size; }
CFIndex CTFontGetGlyphCount(CTFontRef f) { return 65535; }
T CTFontGetMatrix(CTFontRef f) { return f->matrix; }
CTFontSymbolicTraits CTFontGetSymbolicTraits(CTFontRef f) { return f->traits; }
unsigned CTFontGetUnitsPerEm(CTFontRef f) { return 1000; }
bool CTFontGetGlyphsForCharacters(CTFontRef f, const UniChar *c, CGGlyph *g, CFIndex n) { memcpy(g, c, 2 * (size_t)n); return 1; }
double CTFontGetAdvancesForGlyphs(CTFontRef f, CTFontOrientation o, const CGGlyph *g, CGSize *to, CFIndex n) {
    for (CFIndex i = 0; to && i < n; i++) to[i] = (CGSize){.5 * f->size, 0};
    return .5 * f->size * (double)n;
}
CGRect CTFontGetBoundingRectsForGlyphs(CTFontRef f, CTFontOrientation o, const CGGlyph *g, CGRect *to, CFIndex n) {
    CGRect one = CGRectMake(.05 * f->size, 0, .4 * f->size, .7 * f->size);
    for (CFIndex i = 0; to && i < n; i++) to[i] = one;
    return one;
}
void CTFontDrawGlyphs(CTFontRef f, const CGGlyph *g, const CGPoint *at, size_t n, CGContextRef c) {
    T was = c->at;
    c->at = CGAffineTransformConcat(CGAffineTransformConcat(f->matrix, c->text), was);
    for (size_t i = 0; i < n; i++) if (g[i] > ' ') CGContextFillRect(c, CGRectMake(at[i].x + .05 * f->size, at[i].y, .4 * f->size, .7 * f->size));
    c->at = was;
}
CTFontCollectionRef CTFontCollectionCreateFromAvailableFonts(CFDictionaryRef o) { return 0; }

// Queues: one with a name does its work in order on a thread of its own, and each work of the other kind has one.
extern uint64_t d_mach_absolute_time(void);
typedef struct Work { struct Work *next; void (*run)(void *); void *with; uint64_t when; } Work;
typedef struct { pthread_mutex_t lock; pthread_cond_t changed; Work *first; const void *key, *value; } Queue;
static __thread Queue *own;
static void wait_until(uint64_t when) {
    int64_t left = (int64_t)(when - d_mach_absolute_time());
    if (left > 0) nanosleep(&(struct timespec){left / 1000000000, left % 1000000000}, 0);
}
static void *serve(void *queue) {
    own = queue;
    pthread_mutex_lock(&own->lock);
    for (;;) {
        while (!own->first) pthread_cond_wait(&own->changed, &own->lock);
        Work *w = own->first;
        own->first = w->next;
        pthread_mutex_unlock(&own->lock);
        w->run(w->with);
        free(w);
        pthread_mutex_lock(&own->lock);
    }
}
static void *alone(void *work) { Work *w = work; wait_until(w->when); w->run(w->with); free(w); return 0; }
static void start(void *(*run)(void *), void *with) { pthread_t t; pthread_create(&t, 0, run, with); pthread_detach(t); }
void *d_dispatch_queue_create(const char *name, void *how) {
    Queue *q = make(sizeof *q);
    pthread_mutex_init(&q->lock, 0);
    pthread_cond_init(&q->changed, 0);
    start(serve, q);
    return q;
}
void *d_dispatch_get_global_queue(long level, unsigned long flags) { return 0; }
void d_dispatch_after_f(uint64_t when, Queue *q, void *with, void (*run)(void *)) {
    Work *w = make(sizeof *w), **to;
    *w = (Work){0, run, with, when};
    if (!q) { start(alone, w); return; }
    pthread_mutex_lock(&q->lock);
    for (to = &q->first; *to; to = &(*to)->next) {}
    *to = w;
    pthread_cond_signal(&q->changed);
    pthread_mutex_unlock(&q->lock);
}
void d_dispatch_async_f(Queue *q, void *with, void (*run)(void *)) { d_dispatch_after_f(0, q, with, run); }
void d_dispatch_queue_set_specific(Queue *q, const void *key, void *value, void *gone) { q->key = key; q->value = value; }
const void *d_dispatch_get_specific(const void *key) { return own && own->key == key ? own->value : 0; }
void d_dispatch_release(void *o) {}
void d_dispatch_once_f(long *once, void *with, void (*run)(void *)) {
    static pthread_mutex_t lock = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
    pthread_mutex_lock(&lock);
    if (!*once) { run(with); *once = -1; }
    pthread_mutex_unlock(&lock);
}
uint64_t d_dispatch_time(uint64_t from, int64_t more) { return (from ? from : d_mach_absolute_time()) + (uint64_t)more; }
void *d_dispatch_semaphore_create(long n) { sem_t *s = make(sizeof *s); sem_init(s, 0, (unsigned)n); return s; }
long d_dispatch_semaphore_signal(void *s) { return sem_post(s); }
long d_dispatch_semaphore_wait(void *s, uint64_t until) {
    if (until == ~0ull) return sem_wait(s);
    while (sem_trywait(s)) { if (d_mach_absolute_time() >= until) return 1; nanosleep(&(struct timespec){0, 200000}, 0); }
    return 0;
}
