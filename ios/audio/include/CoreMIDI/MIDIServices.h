// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What bridges/audio uses of Core MIDI, declared after Apple's documentation.

#include <CoreFoundation/CoreFoundation.h>
#include <stdint.h>

typedef int32_t OSStatus;
typedef uint32_t UInt32, MIDIObjectRef;
typedef MIDIObjectRef MIDIClientRef, MIDIPortRef, MIDIEndpointRef;
typedef unsigned long ItemCount;
typedef uint64_t MIDITimeStamp;
typedef int32_t MIDIProtocolID;
enum { kMIDIProtocol_1_0 = 1 };
#pragma pack(push, 4)
typedef struct MIDIEventPacket { MIDITimeStamp timeStamp; UInt32 wordCount, words[64]; } MIDIEventPacket;
typedef struct MIDIEventList { MIDIProtocolID protocol; UInt32 numPackets; MIDIEventPacket packet[1]; } MIDIEventList;
#pragma pack(pop)
static inline const MIDIEventPacket *MIDIEventPacketNext(const MIDIEventPacket *p) { return (const MIDIEventPacket *)&p->words[p->wordCount]; }
typedef void (^MIDINotifyBlock)(const void *message);
typedef void (^MIDIReceiveBlock)(const MIDIEventList *list, void *source);

__BEGIN_DECLS
extern const CFStringRef kMIDIPropertyDisplayName;
OSStatus MIDIClientDispose(MIDIClientRef);
OSStatus MIDIClientCreateWithBlock(CFStringRef name, MIDIClientRef *, MIDINotifyBlock);
OSStatus MIDIInputPortCreateWithProtocol(MIDIClientRef, CFStringRef name, MIDIProtocolID, MIDIPortRef *, MIDIReceiveBlock);
OSStatus MIDIPortConnectSource(MIDIPortRef, MIDIEndpointRef, void *source);
OSStatus MIDIPortDispose(MIDIPortRef);
ItemCount MIDIGetNumberOfSources(void);
MIDIEndpointRef MIDIGetSource(ItemCount);
OSStatus MIDIObjectGetStringProperty(MIDIObjectRef, CFStringRef, CFStringRef *);
__END_DECLS
