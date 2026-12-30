# Audio and input

How guest sound reaches Core Audio, and how a controller on the Mac reaches the
guest. The sound device is built and measured, and is not on elfuse `main` yet
([#700](https://github.com/sysprog21/elfuse/pull/700) is open).
The controller device is not built. A field marked *pending* is not known yet.

## Audio

| Field | Value |
|---|---|
| Guest interface | ALSA: `/dev/snd/controlC0` and `/dev/snd/pcmC0D0p`, one card with one playback device (`hw:0,0`) |
| Host source files | `src/syscall/sound.c` (the two device nodes), `src/runtime/sound-output.c` (Core Audio's default output unit) |
| Formats | interleaved S16, S32 or float samples, 1 or 2 channels, 8 to 192 kHz |
| Not offered | capture, a mixer, `mmap` of the sample buffer |

A guest program plays through an unmodified alsa-lib. Its writes go into a ring
buffer, and Core Audio's render callback takes them from there. alsa-lib's
`plug` layer converts any other format.

| Parameter | Default | Used |
|---|---|---|
| `aplay --buffer-time` | 40000 (40 ms) | 40000 |
| `aplay --period-time` | 10000 (10 ms) | 10000 |
| Time between clicks | 500 ms | 500 ms |
| Latency limit | 100 ms, changed only with the instructor | 100 ms |

| Result | Log | Value |
|---|---|---|
| `underrun` lines, 60-second 440 Hz tone | `results/audio/aplay.log` | 0, exit status 0 |
| `underrun` lines, 100 clicks | `results/audio/aplay-clicks.log` | 0, exit status 0 |
| Median latency over 100 clicks | `results/audio/latency.csv` | 42.61 ms |
| Maximum latency over 100 clicks | `results/audio/latency.csv` | 42.67 ms |
| Rows with `guest_write_ns` <= `host_write_ns` <= `host_render_ns` | `results/audio/latency.csv` | 100 of 100 |

Measured on 2026-12-24 on an Apple M5 Pro with macOS 27.3 and Debian's arm64
`aplay` (alsa-utils 1.2.16).

- The runs were muted (`ELFUSE_SOUND=mute`): Core Audio's callback runs at its
  normal pace and its samples are replaced by silence. The latency ends at that
  callback, so the time from there to the speaker is not in it.
- The standard error of `aplay` goes through a pipe to `cat`, which writes the
  log. With `-vv`, `aplay` writes to it all the time, and when it writes
  straight to a file, a stall of the Mac's disk makes it late with the next
  samples. Of 15 tone runs with the log written straight to a file, 10 had 1 to
  10 underruns. The 5 tone runs through the pipe had none.
- The order check needs a clock fix, on `main` since `c5089d52`
  ([#657](https://github.com/sysprog21/elfuse/pull/657)). Without it, the
  guest's `CLOCK_MONOTONIC` ran up to 4.7 microseconds ahead of the host's, and
  33 of 100 rows failed the check.

## Controllers

| Field | Value |
|---|---|
| Host controller API | *pending* |
| Host source files | *pending* |
| Guest device | `/dev/input/event<N>`, *pending* |
| Press, release and axis events in `evtest` (`results/input/evtest.log`) | *pending* |
