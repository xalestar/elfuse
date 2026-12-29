# Games

Which games are measured, on which Mac, and how each one is started. A field
marked *pending* is not known yet. No value here is an estimate.

## Machine

| Field | Value |
|---|---|
| `mac_model` | `Mac17,9` (Apple M5 Pro, 15 CPU cores) |
| `mem_bytes` | `25769803776` (24 GiB) |
| `macos_build` | `26C62` (macOS 27.3) when this was written; each run records its own in `env.txt` |

## Games

The games are SuperTuxKart 1.5 (Arm64 and x86-64) and vkQuake 1.34.1 (x86-64).
*Pending: their rows in the table.* The set needs at least one native Linux Arm64
game and at least one Linux x86-64 game.

| game | architecture | distribution | app_id | build_id | graphics_api | launch_command | scene | steam_client | container | frame_cap |
|---|---|---|---|---|---|---|---|---|---|---|
| *pending* | | | | | | | | | | |

- `app_id`, `build_id`: a game outside Steam has `N/A` and its release
  identifier.
- `scene`: a scripted scene of 120 seconds, with the location of the saved game
  or timed demo and its replay command.
- `steam_client`: `arm64`, `x86-64 under box64`, or `N/A`.
- `container`: has to be `none`, because elfuse implements no namespaces.
- `frame_cap`: the cap that is left with vertical sync and the in-game limiter
  off, or `none`.

A game may be started straight into its scene, without showing its main menu.
Its `menu_ns` marker is then the start of the scene, so its startup time ends at
the first frame of the scene and includes loading. This differs from the
requirements, which end the startup time at the main menu. The reason: startup
time and frame rate then come from the same 10 runs, and every configuration is
treated the same way.

### Checks before a game is accepted

| Check | Result |
|---|---|
| The x86-64 games together load `libvulkan.so.1`, `libSDL2-2.0.so.0` and `libasound.so.2` from their own x86-64 code | *pending* |
| Starts and replays its scene in the `vm` configuration (`results/games/<game>/vm-launch.log`) | *pending* |
| First failing system call under elfuse (`results/games/<game>/elfuse-launch.log`), and no need for `CLONE_NEW*`, `unshare` or `pivot_root` | *pending* |

## The `vm` configuration

*Pending: not final.* The middle column is what a first test of the VM used on
2026-12-22, with a test scene and not a chosen game.

| Field | First test | For the measurements |
|---|---|---|
| krunkit | 1.3.2 | *pending* |
| guest kernel | 7.3.7 | *pending* |
| guest Mesa | Debian 26.2.8-2 | *pending* |
| vCPUs | 8 | *pending* |
| memory | 8192 MiB | *pending* |

Mesa, virglrenderer and the host Vulkan driver have to be the revisions in
[graphics-stack.md](graphics-stack.md).

## Changes to the frame-rate targets

None.
