#ifndef PlayPosition_h
#define PlayPosition_h

#include <stdint.h>

/*
 * Playback position arithmetic, kept free of Arduino and Audio library code so it can be
 * tested on a computer.
 *
 * Positions are byte offsets into a file's audio data. They always land on a whole frame
 * (one sample for every channel), so stereo files keep their channel order. Products use
 * 64-bit maths: a 10-bit START value times a large file size doesn't fit in 32 bits.
 */
namespace PlayPosition {

// Round a byte offset down to a whole frame inside the file, wrapping offsets past the end.
inline uint32_t toFrame(uint32_t pos, uint32_t size, uint32_t frameBytes) {
	uint32_t frames = size / frameBytes;
	if(frames == 0) return 0;
	return ((pos / frameBytes) % frames) * frameBytes;
}

// Offset for a START value (0 - knobRange) spread over the whole file. The top of the knob
// gives the end of the file rather than wrapping round to the start.
inline uint32_t fromKnob(uint32_t knob, uint32_t knobRange, uint32_t size, uint32_t frameBytes) {
	uint32_t frames = size / frameBytes;
	if(frames == 0 || knobRange == 0) return 0;
	if(knob >= knobRange) knob = knobRange - 1;
	uint32_t frame = (uint32_t)(((uint64_t)knob * frames) / knobRange);
	return frame * frameBytes;
}

// Radio mode: where a station is now if it was at anchorPos elapsedMs ago and has kept
// playing (and looping) at sampleRate frames per second since.
inline uint32_t radio(uint32_t anchorPos, uint32_t elapsedMs, uint32_t sampleRate,
		uint32_t size, uint32_t frameBytes) {
	uint32_t frames = size / frameBytes;
	if(frames == 0) return 0;
	uint64_t frame = anchorPos / frameBytes + ((uint64_t)elapsedMs * sampleRate) / 1000;
	return (uint32_t)(frame % frames) * frameBytes;
}

}

#endif
