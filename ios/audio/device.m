// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// Core Audio's devices for bridges/audio/engine.cpp, on iOS, which has none to list: the one device here is wherever the
// system plays the app's sound, by its output unit (RemoteIO). The unit takes 48000 Hz and two channels whatever the
// speaker's are, so the device never changes. There is no microphone yet: that needs the person's permission.

#include <AudioToolbox/AudioToolbox.h>
#include <CoreMIDI/MIDIServices.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

enum { DEVICE = 2, RATE = 48000, CHANNELS = 2 };

@interface NSString : NSObject
@end
@interface AVAudioSession : NSObject
+ (AVAudioSession *)sharedInstance;
- (signed char)setCategory:(NSString *)category error:(id *)error;
- (signed char)setActive:(signed char)on error:(id *)error;
- (signed char)setPreferredIOBufferDuration:(double)seconds error:(id *)error;
- (double)IOBufferDuration;
- (double)outputLatency;
@end
@interface NSNumber : NSObject
- (unsigned long)unsignedIntegerValue;
@end
@interface NSDictionary : NSObject
- (id)objectForKey:(id)key;
@end
@interface NSNotification : NSObject
- (NSDictionary *)userInfo;
@end
@interface NSNotificationCenter : NSObject
+ (NSNotificationCenter *)defaultCenter;
- (void)removeObserver:(id)observer;
- (id)addObserverForName:(NSString *)name object:(id)object queue:(id)queue usingBlock:(void (^)(NSNotification *))block;
@end
extern NSString *const AVAudioSessionCategoryPlayback, *const AVAudioSessionInterruptionNotification, *const AVAudioSessionInterruptionTypeKey;
extern Class objc_getClass(const char *name);
#define named(name) ((Class)objc_getClass(#name))

struct MastSound {
    struct MastSound *next;
    AudioUnit unit;
    AudioDeviceIOProc proc;
    void *client;
    int playing;
};
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static struct MastSound *sounds;
static int over;                        // the program has ended
static const void *observer, *back;     // of what interrupts all sound, and of the app's coming back
static MIDIClientRef midi;
static UInt32 turn = RATE / 100;

static AVAudioSession *session(void) { return [named(AVAudioSession) sharedInstance]; }
// Those that play, after something stopped them all.
static void go_on(void) {
    [session() setActive:1 error:0];
    pthread_mutex_lock(&lock);
    for (struct MastSound *s = sounds; s; s = s->next) if (s->playing) AudioOutputUnitStart(s->unit);
    pthread_mutex_unlock(&lock);
}
static void prepare(void) {
    // Heard with the switch at silent too, as a player's or a game's.
    [session() setCategory:AVAudioSessionCategoryPlayback error:0];
    [session() setActive:1 error:0];
    // A call or an alarm stops the units, and says so when it ends. An app that iOS had put to sleep isn't told of an end.
    id center = [named(NSNotificationCenter) defaultCenter];
    observer = (const void *)[center addObserverForName:AVAudioSessionInterruptionNotification object:0 queue:0 usingBlock:^(NSNotification *n) {
        if (![(NSNumber *)[[n userInfo] objectForKey:AVAudioSessionInterruptionTypeKey] unsignedIntegerValue]) go_on();
    }];
    back = (const void *)[center addObserverForName:(NSString *)CFSTR("MastIsBack") object:0 queue:0 usingBlock:^(NSNotification *n) { go_on(); }];
    if (back) CFRetain(back);
    if (observer) CFRetain(observer);
}
static void ready(void) { static pthread_once_t once = PTHREAD_ONCE_INIT; pthread_once(&once, prepare); }

static OSStatus give(void *to, UInt32 *size, const void *from, UInt32 n) {
    if (to) { if (*size < n) return -50; memcpy(to, from, n); }
    *size = n;
    return 0;
}
static OSStatus get(AudioObjectID object, const AudioObjectPropertyAddress *a, UInt32 *size, void *to) {
#define GIVE(type, ...) do { type v_ = __VA_ARGS__; return give(to, size, &v_, sizeof v_); } while (0)
    int input = a->mScope == kAudioObjectPropertyScopeInput;
    if (object == kAudioObjectSystemObject) switch (a->mSelector) {
        case kAudioHardwarePropertyDevices: case kAudioHardwarePropertyDefaultOutputDevice: GIVE(AudioObjectID, DEVICE);
        case kAudioHardwarePropertyDefaultInputDevice: GIVE(AudioObjectID, 0);
        default: return -50;
    }
    if (object != DEVICE) return -50;
    switch (a->mSelector) {
    case kAudioObjectPropertyName: GIVE(CFStringRef, CFSTR("Speakers"));
    case kAudioObjectPropertyManufacturer: GIVE(CFStringRef, CFSTR("Apple"));
    case kAudioDevicePropertyDeviceUID: GIVE(CFStringRef, CFSTR("mast-ios-output"));
    case kAudioDevicePropertyStreamConfiguration: GIVE(AudioBufferList, { 1, { { input ? 0 : CHANNELS, 0, 0 } } });
    case kAudioDevicePropertyIsHidden: GIVE(UInt32, 0);
    case kAudioDevicePropertyDeviceIsAlive: GIVE(UInt32, 1);
    case kAudioDevicePropertyTransportType: GIVE(UInt32, kAudioDeviceTransportTypeBuiltIn);
    case kAudioDevicePropertyNominalSampleRate: GIVE(Float64, RATE);
    case kAudioDevicePropertyBufferFrameSizeRange: GIVE(AudioValueRange, { 256, 4096 });
    case kAudioDevicePropertyBufferFrameSize: GIVE(UInt32, turn);
    case kAudioDevicePropertyLatency: ready(); GIVE(UInt32, (UInt32)([session() outputLatency] * RATE));
    case kAudioDevicePropertySafetyOffset: GIVE(UInt32, 0);
    }
    return -50;
}
OSStatus AudioObjectGetPropertyDataSize(AudioObjectID o, const AudioObjectPropertyAddress *a, UInt32 n, const void *with, UInt32 *size) { return get(o, a, size, 0); }
OSStatus AudioObjectGetPropertyData(AudioObjectID o, const AudioObjectPropertyAddress *a, UInt32 n, const void *with, UInt32 *size, void *to) { return get(o, a, size, to); }
OSStatus AudioObjectSetPropertyData(AudioObjectID o, const AudioObjectPropertyAddress *a, UInt32 n, const void *with, UInt32 size, const void *from) {
    if (o != DEVICE || a->mSelector != kAudioDevicePropertyBufferFrameSize || size != 4) return -50;
    ready();
    // The system has the last word on it.
    [session() setPreferredIOBufferDuration:(double)*(const UInt32 *)from / RATE error:0];
    double got = [session() IOBufferDuration] * RATE;
    turn = got >= 64 && got <= 4096 ? (UInt32)(got + 0.5) : *(const UInt32 *)from;
    return 0;
}
OSStatus AudioObjectAddPropertyListenerBlock(AudioObjectID o, const AudioObjectPropertyAddress *a, dispatch_queue_t q, AudioObjectPropertyListenerBlock b) { return 0; }
OSStatus AudioObjectRemovePropertyListenerBlock(AudioObjectID o, const AudioObjectPropertyAddress *a, dispatch_queue_t q, AudioObjectPropertyListenerBlock b) { return 0; }

static OSStatus render(void *client, AudioUnitRenderActionFlags *flags, const AudioTimeStamp *at, UInt32 bus, UInt32 frames, AudioBufferList *data) {
    struct MastSound *s = client;
    return s->proc(DEVICE, at, 0, at, data, at, s->client);
}
OSStatus AudioDeviceCreateIOProcID(AudioObjectID o, AudioDeviceIOProc proc, void *client, AudioDeviceIOProcID *to) {
    ready();
    AudioComponentDescription what = { kAudioUnitType_Output, kAudioUnitSubType_RemoteIO, kAudioUnitManufacturer_Apple, 0, 0 };
    AudioComponent c = AudioComponentFindNext(0, &what);
    struct MastSound *s = calloc(1, sizeof *s);
    if (!c || !s) { free(s); return -50; }
    s->proc = proc;
    s->client = client;
    AudioStreamBasicDescription f = { RATE, kAudioFormatLinearPCM, kAudioFormatFlagsNativeFloatPacked, 4 * CHANNELS, 1, 4 * CHANNELS, CHANNELS, 32, 0 };
    AURenderCallbackStruct r = { render, s };
    UInt32 most = 4096;
    OSStatus e = AudioComponentInstanceNew(c, &s->unit);
    if (!e) e = AudioUnitSetProperty(s->unit, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, 0, &f, sizeof f);
    if (!e) e = AudioUnitSetProperty(s->unit, kAudioUnitProperty_MaximumFramesPerSlice, kAudioUnitScope_Global, 0, &most, sizeof most);
    if (!e) e = AudioUnitSetProperty(s->unit, kAudioUnitProperty_SetRenderCallback, kAudioUnitScope_Input, 0, &r, sizeof r);
    if (!e) e = AudioUnitInitialize(s->unit);
    if (e) { if (s->unit) AudioComponentInstanceDispose(s->unit); free(s); return e; }
    pthread_mutex_lock(&lock);
    s->next = sounds;
    sounds = s;
    pthread_mutex_unlock(&lock);
    *to = s;
    return 0;
}
OSStatus AudioDeviceDestroyIOProcID(AudioObjectID o, AudioDeviceIOProcID s) {
    pthread_mutex_lock(&lock);
    for (struct MastSound **p = &sounds; *p; p = &(*p)->next) if (*p == s) { *p = s->next; break; }
    pthread_mutex_unlock(&lock);
    AudioOutputUnitStop(s->unit);
    AudioUnitUninitialize(s->unit);
    AudioComponentInstanceDispose(s->unit);
    free(s);
    return 0;
}
static OSStatus play(AudioDeviceIOProcID s, int on) {
    if (!s) return -50;
    pthread_mutex_lock(&lock);
    if (over) on = 0;
    s->playing = on;
    pthread_mutex_unlock(&lock);
    return on ? AudioOutputUnitStart(s->unit) : AudioOutputUnitStop(s->unit);
}
OSStatus AudioDeviceStart(AudioObjectID o, AudioDeviceIOProcID s) { return play(s, 1); }
OSStatus AudioDeviceStop(AudioObjectID o, AudioDeviceIOProcID s) { return play(s, 0); }

// The app lives on when the program ends, and nothing may play what is no more.
void mast_sound_over(void) {
    pthread_mutex_lock(&lock);
    over = 1;
    for (struct MastSound *s = sounds; s; s = s->next) if (s->playing) { s->playing = 0; AudioOutputUnitStop(s->unit); }
    pthread_mutex_unlock(&lock);
}
// With the last thread of the engine gone, what the system would still call: see ios/ends.c.
int mast_engine_over(void) {
    if (observer) { [[named(NSNotificationCenter) defaultCenter] removeObserver:(id)observer]; CFRelease(observer); }
    if (back) { [[named(NSNotificationCenter) defaultCenter] removeObserver:(id)back]; CFRelease(back); }
    // Its ports go with it, and what they call.
    if (midi) MIDIClientDispose(midi);
    while (sounds) AudioDeviceDestroyIOProcID(DEVICE, sounds);
    return 1;
}
OSStatus mast_midi_client(CFStringRef name, MIDIClientRef *to, MIDINotifyBlock block) { OSStatus e = MIDIClientCreateWithBlock(name, to, block); if (!e) midi = *to; return e; }
