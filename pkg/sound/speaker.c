// The end of the sound that runs on the Mac's audio thread. That thread must never wait, so all it does is take samples
// out of a ring that the window's thread fills. Everything else is in sound.blood.
#include <AudioToolbox/AudioToolbox.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum {
    SAMPLES_PER_SECOND = 48000,
    ROOM = 16384, // A power of two, so that the counters may overflow.
    // How much has to be waiting before it begins. The window fills the ring once a frame, which is never quite even.
    LEAD = SAMPLES_PER_SECOND / 20,
    // With more than this waiting, the sound would lag behind what is on screen, so some of it is skipped.
    MOST = SAMPLES_PER_SECOND / 6,
};

struct breadbox_speaker {
    AudioComponentInstance unit;
    float ring[ROOM];
    _Atomic uint32_t written, taken;
    // For how many samples there has been nothing to play.
    _Atomic uint32_t idle;
    // Only for the audio thread, or while that is stopped.
    bool flowing;
    float last;
};

void breadbox_speaker_pull(struct breadbox_speaker *s, float *out, size_t count) {
    uint32_t taken = atomic_load_explicit(&s->taken, memory_order_relaxed);
    uint32_t waiting = atomic_load_explicit(&s->written, memory_order_acquire) - taken;
    if (waiting >= LEAD) s->flowing = true;
    if (waiting > MOST) {
        taken += waiting - LEAD;
        waiting = LEAD;
    }
    bool played = s->flowing && waiting > 0;
    for (size_t i = 0; i < count; i++) {
        if (s->flowing && waiting > 0) {
            s->last = s->ring[taken++ % ROOM];
            waiting--;
        } else {
            // It dies away instead of breaking off, which would be heard as a click.
            s->flowing = false;
            s->last = s->last > 1e-5f || s->last < -1e-5f ? s->last * 0.95f : 0.0f;
        }
        out[i] = s->last;
    }
    atomic_store_explicit(&s->taken, taken, memory_order_release);
    uint32_t idle = atomic_load_explicit(&s->idle, memory_order_relaxed);
    atomic_store_explicit(&s->idle, played ? 0 : idle + (uint32_t)count, memory_order_relaxed);
}

static OSStatus render(void *data, AudioUnitRenderActionFlags *flags, const AudioTimeStamp *time, UInt32 bus, UInt32 count, AudioBufferList *to) {
    (void)flags, (void)time, (void)bus;
    breadbox_speaker_pull(data, to->mBuffers[0].mData, count);
    for (UInt32 i = 1; i < to->mNumberBuffers; i++) memcpy(to->mBuffers[i].mData, to->mBuffers[0].mData, count * sizeof(float));
    return noErr;
}

struct breadbox_speaker *breadbox_speaker_new(void) { return calloc(1, sizeof(struct breadbox_speaker)); }

void breadbox_speaker_stop(struct breadbox_speaker *s) {
    if (!s->unit) return;
    AudioOutputUnitStop(s->unit);
    AudioUnitUninitialize(s->unit);
    AudioComponentInstanceDispose(s->unit);
    s->unit = NULL;
}

// Opens the Mac's sound output, whichever that is at the moment. It starts out empty.
bool breadbox_speaker_start(struct breadbox_speaker *s) {
    if (s->unit) return true;
    atomic_store(&s->written, 0);
    atomic_store(&s->taken, 0);
    atomic_store(&s->idle, 0);
    s->flowing = false;
    s->last = 0.0f;
    AudioComponentDescription wanted = {
        .componentType = kAudioUnitType_Output,
        .componentSubType = kAudioUnitSubType_DefaultOutput,
        .componentManufacturer = kAudioUnitManufacturer_Apple,
    };
    AudioComponent found = AudioComponentFindNext(NULL, &wanted);
    if (!found || AudioComponentInstanceNew(found, &s->unit) != noErr) {
        s->unit = NULL;
        return false;
    }
    AudioStreamBasicDescription format = {
        .mSampleRate = SAMPLES_PER_SECOND,
        .mFormatID = kAudioFormatLinearPCM,
        .mFormatFlags = kAudioFormatFlagsNativeFloatPacked | kAudioFormatFlagIsNonInterleaved,
        .mBytesPerPacket = sizeof(float),
        .mFramesPerPacket = 1,
        .mBytesPerFrame = sizeof(float),
        .mChannelsPerFrame = 2,
        .mBitsPerChannel = 32,
    };
    AURenderCallbackStruct callback = {.inputProc = render, .inputProcRefCon = s};
    bool ready = AudioUnitSetProperty(s->unit, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, 0, &format, sizeof format) == noErr
        && AudioUnitSetProperty(s->unit, kAudioUnitProperty_SetRenderCallback, kAudioUnitScope_Input, 0, &callback, sizeof callback) == noErr
        && AudioUnitInitialize(s->unit) == noErr
        && AudioOutputUnitStart(s->unit) == noErr;
    if (!ready) breadbox_speaker_stop(s);
    return ready;
}

void breadbox_speaker_free(struct breadbox_speaker *s) {
    breadbox_speaker_stop(s);
    free(s);
}

// Adds to what is waiting. What doesn't fit is left out.
void breadbox_speaker_push(struct breadbox_speaker *s, const float *samples, size_t count) {
    uint32_t written = atomic_load_explicit(&s->written, memory_order_relaxed);
    uint32_t room = ROOM - (written - atomic_load_explicit(&s->taken, memory_order_acquire));
    if (count > room) count = room;
    for (size_t i = 0; i < count; i++) s->ring[written++ % ROOM] = samples[i];
    atomic_store_explicit(&s->written, written, memory_order_release);
}

uint32_t breadbox_speaker_idle(struct breadbox_speaker *s) { return atomic_load_explicit(&s->idle, memory_order_relaxed); }
