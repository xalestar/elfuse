# Games report

*Pending: no chosen game has been measured.* The games, their scenes and the Mac
are in [games.md](games.md).

## Method

- 10 runs for each game and configuration, of the same scripted 120-second
  scene, on the same Mac.
- Vertical sync and the in-game frame limiter are off, and the presenter does
  not wait for the display.
- Each value is the median over the 10 runs of its per-run value.
- Relative to `vm`: the median average frame rate of the configuration divided by
  that of `vm`.
- Average frame rate: the frames presented in the 120-second scene, divided by
  120.
- 1% low: 1000 divided by the 99th percentile frame time in milliseconds.
- Startup time: the first presented frame at or after the main menu is shown,
  minus the process start. For a game that is started straight into its scene,
  it ends at the first frame of the scene and includes loading; see
  [games.md](games.md).
- CPU and resident memory: one sample per second.
- A run with fewer than 100 frames in the scene is discarded and run again.

| Configuration | Games | Runs on |
|---|---|---|
| `elfuse` | Arm64 | elfuse |
| `elfuse-box64` | x86-64 | elfuse with box64 |
| `elfuse-rosetta` | x86-64 | elfuse with Rosetta, for comparison only |
| `vm` | both | an Arm64 Linux VM in krunkit |

## Frame rate

| game | configuration | average | 1% low | relative to `vm` | median `cpu_percent` | discarded runs |
|---|---|---|---|---|---|---|
| *pending* | | | | | | |

## Frame time

| game | configuration | median | 99th percentile | maximum |
|---|---|---|---|---|
| *pending* | | | | |

## Startup, CPU and memory

| game | configuration | startup time | CPU | resident memory |
|---|---|---|---|---|
| *pending* | | | | |
