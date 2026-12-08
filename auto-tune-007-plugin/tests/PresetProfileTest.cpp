#include "../Source/DSP/TuneEngine.h"
#include "../Source/PresetProfiles.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>
#include <vector>

using namespace aura;

namespace
{
constexpr double sampleRate = 48000.0;
constexpr int blockSizes[] { 64, 128, 256, 512, 1024 };

std::vector<float> makeVoice()
{
    constexpr double seconds = 1.8;
    std::vector<float> samples ((size_t) (sampleRate * seconds));
    double phase = 0.0;
    for (size_t i = 0; i < samples.size(); ++i)
    {
        const double time = (double) i / sampleRate;
        const double hz = time < 0.8 ? 228.0 : 261.63;
        phase += 2.0 * kPi * hz / sampleRate;
        double value = 0.0;
        for (int harmonic = 1; harmonic <= 12; ++harmonic)
        {
            const double frequency = hz * harmonic;
            const double formant = std::exp (-std::pow ((frequency - 750.0) / 420.0, 2.0))
                                 + 0.4 * std::exp (-std::pow ((frequency - 1500.0) / 700.0, 2.0)) + 0.1;
            value += formant * std::sin (phase * harmonic) / harmonic;
        }
        samples[i] = (float) (0.18 * value);
    }
    return samples;
}

float measurePitch (const std::vector<float>& audio, size_t start, size_t end)
{
    YinPitchDetector detector;
    detector.prepare (sampleRate);
    std::vector<float> frequencies;
    for (size_t i = 0; i < audio.size(); ++i)
        if (detector.pushSample (audio[i]) && i >= start && i < end && detector.getFrequency() > 0.0f)
            frequencies.push_back (detector.getFrequency());

    if (frequencies.empty()) return 0.0f;
    const auto middle = frequencies.begin() + (long) frequencies.size() / 2;
    std::nth_element (frequencies.begin(), middle, frequencies.end());
    return *middle;
}
}

int main()
{
    using mixAuraPresets::profiles;
    int failures = 0;
    std::set<std::string> names;
    std::set<std::string> settings;
    std::array<float, profiles.size()> earlyPitchError {};

    for (size_t index = 0; index < profiles.size(); ++index)
    {
        const auto& preset = profiles[index];
        names.insert (preset.name);
        char signature[160];
        std::snprintf (signature, sizeof signature, "%.1f/%.1f/%.1f/%.1f/%.1f/%.1f/%.1f/%.1f/%.1f",
                       preset.speedMs, preset.transitionMs, preset.toleranceCents, preset.toleranceMs,
                       preset.correctionEnabled, preset.vibratoEnabled, preset.vibratoDepth, preset.humanize, preset.flexTune);
        settings.insert (signature);

        TuneSettings tune;
        tune.scale = 13;
        tune.manualNotes.fill (true);
        tune.retuneMs = preset.speedMs;
        tune.transitionMs = preset.transitionMs;
        tune.toleranceCents = preset.toleranceCents;
        tune.toleranceMs = preset.toleranceMs;
        tune.correction = preset.correctionEnabled > 0.5f;
        tune.vibratoOn = preset.vibratoEnabled > 0.5f;
        tune.vibrato = preset.vibratoDepth;
        tune.humanize = preset.humanize;
        tune.flexTune = preset.flexTune;

        TuneEngine engine;
        engine.prepare (sampleRate, 1);
        engine.setSettings (tune);
        auto audio = makeVoice();
        bool finite = true;
        float peak = 0.0f;
        const int block = blockSizes[index % (sizeof (blockSizes) / sizeof (blockSizes[0]))];
        for (size_t offset = 0; offset < audio.size(); offset += (size_t) block)
        {
            const int count = (int) std::min<size_t> ((size_t) block, audio.size() - offset);
            float* channels[] { audio.data() + offset };
            engine.process (channels, 1, count);
            for (int i = 0; i < count; ++i)
            {
                const float value = audio[offset + (size_t) i];
                finite = finite && std::isfinite (value);
                peak = std::max (peak, std::abs (value));
            }
        }

        const auto telemetry = engine.getTelemetry();
        const float firstNote = measurePitch (audio, (size_t) (sampleRate * 0.35), (size_t) (sampleRate * 0.72));
        const float secondNote = measurePitch (audio, (size_t) (sampleRate * 1.25), (size_t) (sampleRate * 1.65));
        const auto cents = [] (float hz, float expected)
        {
            return hz > 0.0f ? 1200.0f * std::log2 (hz / expected) : 9999.0f;
        };
        earlyPitchError[index] = cents (firstNote, 233.08f);
        const bool ok = finite && peak < 2.0f && telemetry.targetMidi == 60
                     && std::abs (cents (firstNote, 233.08f)) < 30.0f
                     && std::abs (cents (secondNote, 261.63f)) < 30.0f;
        if (! ok) ++failures;
        std::printf ("[%s] %s | speed=%.1f ms | block=%d | first=%+.1fc | next=%+.1fc | peak=%.3f\n",
                     ok ? "PASS" : "FAIL", preset.name, preset.speedMs, block,
                     cents (firstNote, 233.08f), cents (secondNote, 261.63f), peak);
    }

    const bool tableOk = names.size() == profiles.size() && settings.size() == profiles.size();
    if (! tableOk) ++failures;
    std::printf ("[%s] %zu unique preset names and %zu distinct parameter sets\n",
                 tableOk ? "PASS" : "FAIL", names.size(), settings.size());
    const bool speedResponse = std::abs (earlyPitchError[8]) + 5.0f < std::abs (earlyPitchError[9]);
    if (! speedResponse) ++failures;
    std::printf ("[%s] Fast robotic profile responds faster than natural profile at 350 ms (%.1fc vs %.1fc)\n",
                 speedResponse ? "PASS" : "FAIL", earlyPitchError[8], earlyPitchError[9]);
    std::printf (failures == 0 ? "\nALL PRESET PROFILE TESTS PASSED\n" : "\n%d PRESET PROFILE TEST(S) FAILED\n", failures);
    return failures == 0 ? 0 : 1;
}
