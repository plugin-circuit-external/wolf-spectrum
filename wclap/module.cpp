// Answers the page's questions for new samples, see src/SampleTap.hpp
#include "WolfSpectrumPlugin.hpp"
#include "plugin.h"
#include "samples.h"

#include <cstring>
#include <vector>

namespace
{
class Samples : public wclap_dpf::PageExtension
{
public:
    explicit Samples(DISTRHO_NAMESPACE::Plugin &p)
        : plugin(static_cast<DISTRHO_NAMESPACE::WolfSpectrumPlugin &>(p))
    {
    }

    void receive(uint8_t type, const uint8_t *, size_t, const Send &send) override
    {
        if (type != samplesWanted)
            return;

        const double sampleRate = plugin.getSampleRate();
        answer.resize(sizeof(sampleRate));
        std::memcpy(answer.data(), &sampleRate, sizeof(sampleRate));

        // Two seconds: a page can be slow
        plugin.sampleTap.read(static_cast<uint32_t>(sampleRate * 2), [this](float sample) {
            const auto *bytes = reinterpret_cast<const uint8_t *>(&sample);
            answer.insert(answer.end(), bytes, bytes + sizeof(sample));
        });

        send(samplesFrame, answer.data(), answer.size());
    }

private:
    DISTRHO_NAMESPACE::WolfSpectrumPlugin &plugin;
    std::vector<uint8_t> answer;
};
} // namespace

std::unique_ptr<wclap_dpf::PageExtension> wclap_dpf::createPageExtension(DISTRHO_NAMESPACE::Plugin &plugin)
{
    return std::make_unique<Samples>(plugin);
}
