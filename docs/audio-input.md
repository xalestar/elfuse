# Audio and input

How guest sound reaches Core Audio, and how a controller on the Mac reaches the
guest. *Pending: neither device is built yet*, so this file holds only the
fields to fill in.

## Audio

| Field | Value |
|---|---|
| Guest interface | *pending* |
| Host source files | *pending* |

| Parameter | Default | Used |
|---|---|---|
| `aplay --buffer-time` | 40000 (40 ms) | *pending* |
| `aplay --period-time` | 10000 (10 ms) | *pending* |
| Time between clicks | 500 ms | *pending* |
| Latency limit | 100 ms, changed only with the instructor | *pending* |

| Result | Log | Value |
|---|---|---|
| `underrun` lines, 60-second 440 Hz tone | `results/audio/aplay.log` | *pending* |
| `underrun` lines, 100 clicks | *pending* | *pending* |
| Median latency over 100 clicks | `results/audio/latency.csv` | *pending* |
| Maximum latency over 100 clicks | `results/audio/latency.csv` | *pending* |

## Controllers

| Field | Value |
|---|---|
| Host controller API | *pending* |
| Host source files | *pending* |
| Guest device | `/dev/input/event<N>`, *pending* |
| Press, release and axis events in `evtest` (`results/input/evtest.log`) | *pending* |
