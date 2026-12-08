# Mix Aura Auto-Tune 007 — Artist-inspired preset profiles

These are original Mix Aura starting points inspired by the requested broad
genres and production goals. They are not official artist settings and do not
claim to reproduce any artist's voice. No public source located specifies
verified per-artist retune, transition, Humanize, or Flex-Tune values; the
numbers below were selected as Mix Aura profiles and checked with DSP tests.

## What the plugin can actually set

- **Correction** is an on/off parameter, not a percentage. Every named tuning
  profile enables it. There is no separate correction-depth control.
- **Formants** are preserved by the existing shifter; there is no per-preset
  formant control. The profiles leave that processing unchanged.
- **Vocal Range / tracking** remains the user's current selection. Presets do
  not guess an artist's range or overwrite the host's range setting.
- **Key, scale, and allowed notes** also remain the user's selection. This
  keeps each profile usable in the session's actual song key.
- Profile differences use only existing parameters: Speed, Note Transition,
  Tolerance Cents/Time, Vibrato, Humanize, and Flex-Tune.

## Profiles

| Preset | Retune Speed | Note Transition | Correction | Humanize | Flex-Tune | Vibrato | Tolerance | Intended use |
|---|---:|---:|---|---:|---:|---|---|---|
| AUTO-TUNE MATUÊ | 12 ms | 32 ms | On (binary) | 18% | 15% | On, 85% depth | Off | Firm melodic trap correction with some expression |
| AUTO-TUNE TETO | 7 ms | 24 ms | On (binary) | 12% | 10% | On, 95% depth | Off | Fast melodic phrases while retaining most vibrato |
| AUTO-TUNE WILL (REF. PENDENTE) | 38 ms | 85 ms | On (binary) | 35% | 30% | On, 100% depth | 5 cents / 20 ms | Neutral, restrained placeholder; artist identity unresolved |
| AUTO-TUNE MC KEVIN | 16 ms | 45 ms | On (binary) | 22% | 20% | On, 80% depth | Off | Firm melodic/funk phrases with natural movement |
| AUTO-TUNE WIU | 18 ms | 55 ms | On (binary) | 24% | 22% | On, 105% depth | Off | Modern melodic trap with preserved expression |
| AUTO-TUNE TRAVIS SCOTT | 1 ms | 1 ms | On (binary) | 0% | 0% | On, 15% depth | Off | Fast, strongly flattened, synthetic melodic effect |
| AUTO-TUNE VEIGH | 25 ms | 70 ms | On (binary) | 30% | 28% | On, 100% depth | 3 cents / 20 ms | Controlled melodic correction with softer transitions |
| AUTO-TUNE FUNK BR | 8 ms | 18 ms | On (binary) | 8% | 8% | On, 70% depth | Off | Firm response for short rhythmic phrases |
| AUTO-TUNE TRAP ROBOTIC | 0.1 ms | 0.1 ms | On (binary) | 0% | 0% | Off | Off | Minimum-time, hard-quantized robotic effect |
| AUTO-TUNE NATURAL ARTIST | 55 ms | 140 ms | On (binary) | 62% | 65% | On, 115% depth | 8 cents / 35 ms | Softer correction with expressive variation |

“Correction on” does not mean the same audible response: retune, transition,
Flex-Tune, Humanize, tolerance, and vibrato behavior differ by profile. This
plugin does not expose a continuous correction-intensity or formant-shift
setting, so neither is fabricated here.

## Reference and identity notes

The broad genre context was checked against public artist biographies:
[Matuê](https://pt.wikipedia.org/wiki/Matu%C3%AA),
[Teto](https://pt.wikipedia.org/wiki/Teto_(rapper)),
[WIU](https://pt.wikipedia.org/wiki/WIU),
[Veigh](https://pt.wikipedia.org/wiki/Veigh),
[MC Kevin](https://pt.wikipedia.org/wiki/MC_Kevin), and
[Travis Scott](https://pt.wikipedia.org/wiki/Travis_Scott). These biographies
support broad artist/genre identification only; they do not establish technical
settings or the precise sound of any vocal chain. The production goals in the
brief were used as the practical design targets.

“Will” is ambiguous without a surname, project, or link. The preset is visibly
marked **REF. PENDENTE**, uses a neutral original profile, and is not attributed
to or modeled on a guessed artist.

## Validation performed

- Automated profile test: 10 distinct parameter sets, all ten processed a
  two-note vocal-like signal at 48 kHz, with note tracking and finite/peak
  checks. The robotic profile corrected faster than the natural profile in the
  early-response comparison.
- Audio quality battery: both user-supplied WAVs were processed through all ten
  profiles, with detected target frames, finite-sample and peak checks. The
  source WAVs were copied to a temporary test directory and were not committed
  or modified.
- Standard DSP/PSOLA tests: pass at 44.1, 48, 88.2, and 96 kHz; block sizes
  64/128/256/512/1024 are covered by the quality and profile tests.
- Windows VST3 build and pluginval are run by the repository's Windows Actions
  workflow. A host/FL Studio listening session is not part of automated tests.
