// The page's end of src/SampleTap.hpp
#include "SampleTap.hpp"
#include "editor.h"
#include "samples.h"

#include <emscripten/emscripten.h>

#include <cstring>

namespace
{
moodycamel::ReaderWriterQueue<float> samples(16384);
double rate = 0;
double askedAt = 0; // 0: no answer is due
} // namespace

moodycamel::ReaderWriterQueue<float> *DISTRHO_NAMESPACE::getRemoteSamples(double &sampleRate)
{
    // One question at a time, so nothing piles up when the host is slow. An answer can get lost
    const double now = emscripten_get_now();
    if (askedAt == 0 || now - askedAt > 1000)
    {
        askedAt = now;
        wclap_dpf::sendToPlugin(samplesWanted, nullptr, 0);
    }

    if (rate > 0)
        sampleRate = rate;
    return &samples;
}

void wclap_dpf::receiveFromPlugin(uint8_t type, const uint8_t *data, size_t size)
{
    if (type != samplesFrame || size < sizeof(rate))
        return;

    askedAt = 0;
    std::memcpy(&rate, data, sizeof(rate));

    for (size_t at = sizeof(rate); at + sizeof(float) <= size; at += sizeof(float))
    {
        float sample;
        std::memcpy(&sample, data + at, sizeof(sample));
        samples.enqueue(sample);
    }
}
