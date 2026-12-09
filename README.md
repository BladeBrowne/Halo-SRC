# Halo SRC

Offline mastering conversion utility for macOS. Preserve finished audio without normalization, saturation or limiting.

## Initial implementation
C++20 command-line core, double-precision r8brain and libsoxr backends, WAV input/output through libsndfile, explicit TPDF quantization. JUCE interface and AU/VST3 metering/dither are later milestones.

## Pipeline
Decode to double → selected SRC → peak inspection → optional integer quantization with independent channel dither → file output. Float output bypasses dither. No automatic gain changes. Reject integer overload rather than silently clipping.

## Validation targets
Impulse response, passband ripple, stopband rejection, output length, channel alignment, dither statistics, true peak and round-trip file verification. No mastering-grade performance claims until measured.

## Licensing
Review dependency licenses before distribution. No project license selected yet.
