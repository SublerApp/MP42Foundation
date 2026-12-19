//
//  MP42AudioConverter.h
//  Subler
//
//  Created by Damiano Galassi on 16/09/10.
//  Copyright 2022 Damiano Galassi. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "MP42ConverterProtocol.h"

NS_ASSUME_NONNULL_BEGIN

@class MP42SampleBuffer;
@class MP42AudioTrack;
@class MP42AudioConversionSettings;

@interface MP42AudioConverter : NSObject <MP42ConverterProtocol>

- (instancetype)initWithTrack:(MP42AudioTrack *)track settings:(MP42AudioConversionSettings *)settings error:(NSError * __autoreleasing *)error;

- (void)addSample:(MP42SampleBuffer *)sample;
- (nullable MP42SampleBuffer *)copyEncodedSample;

@property (nonatomic, readonly, nullable) NSData *magicCookie;
@property (nonatomic, readonly) double sampleRate;

/// YES if the output is encoded by the AAC encoder, which adds priming
/// frames that the edit list has to skip. NO for AAC sources that do not
/// signal their delay.
@property (nonatomic, readonly) BOOL encodesAAC;

/// Set when the converted track has been muxed and its edit list still
/// has to be mapped to the converted media.
@property (nonatomic, readwrite) BOOL needsEditListMapping;

/// Number of priming frames the encoder added at the start of the output.
/// Valid after the end of the stream has been encoded; 0 for encoders
/// that do not report it.
@property (nonatomic, readonly) UInt32 encoderDelay;

/// Number of padding frames the encoder added at the end of the output.
/// Valid after the end of the stream has been encoded.
@property (nonatomic, readonly) UInt32 encoderPadding;

/// Number of frames the decoder drops at the start of the source, in the
/// output sample rate: the assumed codec delay of sources that do not
/// signal it and the frames libavcodec drops itself (Opus pre-skip,
/// first Vorbis packet).
@property (nonatomic, readonly) UInt32 decoderDelay;

NS_ASSUME_NONNULL_END

@end
