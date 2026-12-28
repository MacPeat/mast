// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What FFmpeg's libavcodec/audiotoolboxdec.c uses of Audio Toolbox, declared after Apple's documentation, so that building
// it needs no SDK.

#include <CoreAudio/CoreAudio.h>

typedef const void *AudioFormatReference;
typedef UInt32 AudioChannelLabel, AudioChannelLayoutTag, AudioFormatPropertyID, AudioConverterPropertyID;
typedef struct AudioChannelDescription { AudioChannelLabel mChannelLabel; UInt32 mChannelFlags; Float32 mCoordinates[3]; } AudioChannelDescription;
typedef struct AudioChannelLayout { AudioChannelLayoutTag mChannelLayoutTag; UInt32 mChannelBitmap, mNumberChannelDescriptions; AudioChannelDescription mChannelDescriptions[1]; } AudioChannelLayout;
typedef struct AudioStreamPacketDescription { SInt64 mStartOffset; UInt32 mVariableFramesInPacket, mDataByteSize; } AudioStreamPacketDescription;
typedef struct OpaqueAudioConverter *AudioConverterRef;
typedef OSStatus (*AudioConverterComplexInputDataProc)(AudioConverterRef, UInt32 *packets, AudioBufferList *data, AudioStreamPacketDescription **each, void *client);

enum {
    kAudioFormatAC3 = 'ac-3', kAudioFormatEnhancedAC3 = 'ec-3', kAudioFormatAppleIMA4 = 'ima4', kAudioFormatMPEG4AAC = 'aac ', kAudioFormatULaw = 'ulaw', kAudioFormatALaw = 'alaw',
    kAudioFormatMPEGLayer1 = '.mp1', kAudioFormatMPEGLayer2 = '.mp2', kAudioFormatMPEGLayer3 = '.mp3', kAudioFormatAppleLossless = 'alac', kAudioFormatQDesign = 'QDMC', kAudioFormatQDesign2 = 'QDM2',
    kAudioFormatAMR = 'samr', kAudioFormatiLBC = 'ilbc', kAudioFormatMicrosoftGSM = 0x6D730031,
};
enum { kAudioFormatProperty_FormatInfo = 'fmti', kAudioFormatProperty_ChannelLayoutForTag = 'cmpl', kAudioFormatProperty_ChannelLayoutForBitmap = 'cmpb' };
enum {
    kAudioConverterCurrentOutputStreamDescription = 'acod', kAudioConverterCurrentInputStreamDescription = 'acid', kAudioConverterDecompressionMagicCookie = 'dmgc',
    kAudioConverterOutputChannelLayout = 'ocl ',
};
enum { kAudioChannelLayoutTag_UseChannelDescriptions = 0, kAudioChannelLayoutTag_UseChannelBitmap = 1 << 16 };
enum {
    kAudioChannelLabel_Left = 1, kAudioChannelLabel_Right, kAudioChannelLabel_Center, kAudioChannelLabel_LFEScreen, kAudioChannelLabel_LeftSurround, kAudioChannelLabel_RightSurround,
    kAudioChannelLabel_LeftCenter, kAudioChannelLabel_RightCenter, kAudioChannelLabel_CenterSurround, kAudioChannelLabel_LeftSurroundDirect, kAudioChannelLabel_RightSurroundDirect,
    kAudioChannelLabel_TopCenterSurround, kAudioChannelLabel_VerticalHeightLeft, kAudioChannelLabel_VerticalHeightCenter, kAudioChannelLabel_VerticalHeightRight, kAudioChannelLabel_TopBackLeft,
    kAudioChannelLabel_TopBackCenter, kAudioChannelLabel_TopBackRight,
    kAudioChannelLabel_RearSurroundLeft = 33, kAudioChannelLabel_RearSurroundRight, kAudioChannelLabel_LeftWide, kAudioChannelLabel_RightWide, kAudioChannelLabel_LFE2, kAudioChannelLabel_Mono = 42,
};

__BEGIN_DECLS
OSStatus AudioFormatGetPropertyInfo(AudioFormatPropertyID, UInt32 size_of_what, const void *what, UInt32 *size);
OSStatus AudioFormatGetProperty(AudioFormatPropertyID, UInt32 size_of_what, const void *what, UInt32 *size, void *to);
OSStatus AudioConverterNew(const AudioStreamBasicDescription *from, const AudioStreamBasicDescription *to, AudioConverterRef *);
OSStatus AudioConverterDispose(AudioConverterRef);
OSStatus AudioConverterReset(AudioConverterRef);
OSStatus AudioConverterGetPropertyInfo(AudioConverterRef, AudioConverterPropertyID, UInt32 *size, Boolean *writable);
OSStatus AudioConverterGetProperty(AudioConverterRef, AudioConverterPropertyID, UInt32 *size, void *to);
OSStatus AudioConverterSetProperty(AudioConverterRef, AudioConverterPropertyID, UInt32 size, const void *from);
OSStatus AudioConverterFillComplexBuffer(AudioConverterRef, AudioConverterComplexInputDataProc, void *client, UInt32 *packets, AudioBufferList *to, AudioStreamPacketDescription *each);
__END_DECLS
