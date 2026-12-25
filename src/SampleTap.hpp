// SPDX-FileCopyrightText: © 2026 the authors of the WebCLAP port of Wolf Spectrum
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef SAMPLE_TAP_HPP_INCLUDED
#define SAMPLE_TAP_HPP_INCLUDED

#include "DistrhoPluginInfo.h"
#include "readerwriterqueue.h"
#include "src/DistrhoDefines.h"

#include <atomic>
#include <cstdint>

#if !DISTRHO_PLUGIN_WANT_DIRECT_ACCESS

START_NAMESPACE_DISTRHO

/**
 * For an editor in another process. It asks for new samples again and again; whoever carries them calls read().
 * The plugin only collects samples for a while after each read(), so nothing is collected without an editor.
 */
struct SampleTap
{
    explicit SampleTap(size_t size)
        : samples(size)
    {
    }

    /** Reader's thread. Collecting goes on for the given number of samples. */
    template <class Callback>
    void read(uint32_t samplesToCollect, Callback &&callback)
    {
        // Samples from before a pause are out of date
        const bool upToDate = fRemaining.exchange(samplesToCollect) > 0;

        // No more than there is now: the other thread goes on writing
        float sample;
        for (size_t count = samples.size_approx(); count > 0 && samples.try_dequeue(sample); --count)
        {
            if (upToDate)
                callback(sample);
        }
    }

    /** Audio thread, once for each block: whether to collect it. Never waits. */
    bool countDown(uint32_t frames)
    {
        uint32_t remaining = fRemaining.load();

        if (remaining == 0)
            return false;

        // If this fails, the reader has just set a new number
        fRemaining.compare_exchange_strong(remaining, remaining > frames ? remaining - frames : 0);
        return true;
    }

    moodycamel::ReaderWriterQueue<float> samples;

private:
    std::atomic<uint32_t> fRemaining{0};
};

/** The editor's end: asks for new samples and returns those that have arrived. Defined by whoever builds the editor. */
moodycamel::ReaderWriterQueue<float> *getRemoteSamples(double &sampleRate);

END_NAMESPACE_DISTRHO

#endif

#endif
