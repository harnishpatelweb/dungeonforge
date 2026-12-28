import math
import random
import wave
import array
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RATE = 22050
TAU = 2 * math.pi

random.seed(42)

MUSIC = ROOT / "assets/audio/music"
SFX = ROOT / "assets/audio/sfx"

MUSIC.mkdir(parents=True, exist_ok=True)
SFX.mkdir(parents=True, exist_ok=True)


def tone(frequency, t):
    return math.sin(TAU * frequency * t)


def envelope(t, duration, attack=0.02, release=0.08):
    return max(
        0.0,
        min(
            1.0,
            t / attack,
            (duration - t) / release
        )
    )


def write_audio(path, duration, generator):
    samples = array.array("h")

    for i in range(int(RATE * duration)):
        t = i / RATE

        value = generator(t)
        value = max(-1.0, min(1.0, value))

        samples.append(int(value * 32767))

    if sys.byteorder != "little":
        samples.byteswap()

    with wave.open(str(path), "wb") as file:
        file.setnchannels(1)
        file.setsampwidth(2)
        file.setframerate(RATE)
        file.writeframes(samples.tobytes())

    print(f"Generated: {path.relative_to(ROOT)}")


def chime(notes, duration):
    def generate(t):
        result = 0.0

        for start, frequency in notes:
            age = t - start

            if age >= 0:
                result += (
                    tone(frequency, age) * 0.24 +
                    tone(frequency * 2, age) * 0.06
                ) * math.exp(-age * 7) * min(
                    1, age / 0.008
                )

        return result * envelope(
            t, duration, 0.005, 0.12
        )

    return generate


def impact(t, duration, frequency):
    return (
        random.uniform(-1, 1) * 0.30 +
        tone(frequency, t) * 0.35 +
        tone(frequency * 2.7, t) * 0.12
    ) * math.exp(-t * 12) * envelope(
        t, duration, 0.005, 0.05
    )


def sword(t):
    sweep = math.sin(
        TAU * (700 * t - 900 * t * t)
    )

    return (
        random.uniform(-1, 1) * 0.35 +
        sweep * 0.20
    ) * envelope(t, 0.28, 0.045, 0.16)


def music_track(path, chords, bar, boss=False):
    duration = bar * len(chords)

    def generate(t):
        index = min(
            int(t / bar),
            len(chords) - 1
        )

        age = t % bar
        chord = chords[index]

        pad = 0.0

        for frequency in chord:
            pad += (
                tone(frequency, t) * 0.045 +
                tone(frequency * 2, t) * 0.012 +
                tone(frequency * 1.003, t) * 0.018
            )

        pad *= envelope(
            age, bar, 0.4, 0.5
        )

        beat_length = bar / 8
        beat_age = age % beat_length
        beat = int(age / beat_length)

        frequency = chord[
            beat % len(chord)
        ] * 4

        melody = (
            tone(frequency, beat_age) *
            0.055 *
            math.exp(-beat_age * 5) *
            min(1, beat_age / 0.025)
        )

        bass = (
            tone(chord[0] / 2, t) *
            0.085 *
            envelope(age, bar, 0.3, 0.5)
        )

        drum = 0.0

        if boss:
            drum = (
                math.sin(
                    TAU * (
                        55 * beat_age +
                        2 * (1 - math.exp(-beat_age * 20))
                    )
                ) * 0.20 *
                math.exp(-beat_age * 15) *
                min(1, beat_age / 0.005)
            )

        return (
            pad + melody + bass + drum
        ) * envelope(
            t, duration, 0.15, 0.2
        )

    write_audio(path, duration, generate)


# Original minor-key musical patterns.

music_track(
    MUSIC / "menu.wav",
    [
        (110, 130.81, 164.81),
        (87.31, 110, 130.81),
        (98, 123.47, 146.83),
        (82.41, 103.83, 123.47)
    ],
    6
)

music_track(
    MUSIC / "dungeon.wav",
    [
        (73.42, 87.31, 110),
        (65.41, 82.41, 98),
        (58.27, 73.42, 87.31),
        (55, 69.30, 82.41)
    ],
    6
)

music_track(
    MUSIC / "boss.wav",
    [
        (73.42, 87.31, 110),
        (77.78, 92.50, 116.54),
        (58.27, 73.42, 87.31),
        (55, 69.30, 82.41)
    ],
    3,
    boss=True
)

write_audio(
    SFX / "menu.wav", 0.12,
    chime([(0, 660)], 0.12)
)

write_audio(
    SFX / "sword.wav", 0.28, sword
)

write_audio(
    SFX / "hit.wav", 0.22,
    lambda t: impact(t, 0.22, 150)
)

write_audio(
    SFX / "hurt.wav", 0.35,
    lambda t: impact(t, 0.35, 80)
)

write_audio(
    SFX / "enemy_defeat.wav", 0.55,
    chime([(0, 330), (0.12, 220)], 0.55)
)

write_audio(
    SFX / "coin.wav", 0.45,
    chime([(0, 1046.5), (0.08, 1568)], 0.45)
)

write_audio(
    SFX / "heal.wav", 0.8,
    chime(
        [(0, 523.25), (0.12, 659.25),
         (0.24, 783.99), (0.36, 1046.5)],
        0.8
    )
)

write_audio(
    SFX / "chest.wav", 0.7,
    chime([(0, 220), (0.15, 660),
           (0.30, 880)], 0.7)
)

write_audio(
    SFX / "unlock.wav", 0.9,
    chime([(0, 196), (0.15, 293.66),
           (0.3, 392)], 0.9)
)

write_audio(
    SFX / "purchase.wav", 0.6,
    chime([(0, 783.99), (0.10, 1046.5),
           (0.20, 1318.51)], 0.6)
)

write_audio(
    SFX / "boss_impact.wav", 0.65,
    lambda t: impact(t, 0.65, 45)
)

write_audio(
    SFX / "victory.wav", 2.8,
    chime([(0, 392), (0.25, 523.25),
           (0.5, 659.25), (0.75, 783.99),
           (1.0, 1046.5), (1.5, 1046.5),
           (1.5, 783.99), (1.5, 659.25)],
          2.8)
)

write_audio(
    SFX / "defeat.wav", 1.8,
    chime([(0, 329.63), (0.3, 261.63),
           (0.6, 164.81), (0.9, 110)],
          1.8)
)

print("\nAll DungeonForge audio assets generated.")
