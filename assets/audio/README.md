# DungeonForge Audio Assets

All music and sound effects in this directory are
procedurally generated for DungeonForge.

The audio generator uses Python's standard library
and original synthesized musical patterns.

No third-party recordings, samples, or commercial
soundtracks are included.

## Regenerate Assets

From the project root:

    python3 tools/generate_audio.py

## Format

- WAV
- 16-bit PCM
- Mono
- 22050 Hz

## Playback

Audio playback is implemented in C++ using raylib.
AudioManager handles music streaming, sound effects,
volume controls, and resource cleanup.
