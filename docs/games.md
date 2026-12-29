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

| game | architecture | distribution | app_id | build_id | graphics_api | launch_command | scene | steam_client | container | frame_cap |
|---|---|---|---|---|---|---|---|---|---|---|
| SuperTuxKart | arm64 | the project's own release archive | N/A | 1.5, `SuperTuxKart-1.5-linux-arm64.tar.gz`, SHA-256 `961b4b691b44547cdcada7ba39dad1561a6e7e766c90b22ca2df1fa18aa2e477` | Vulkan | `run_game.sh --render-driver=vulkan --screensize=1920x1080 --log=0 --benchmark` | the game's own replay `data/replay/standard_supertux_black_forest.replay` (2 laps, 146 s), copied over `data/replay/benchmark_black_forest.replay`, which `--benchmark` plays | N/A | none | none |
| SuperTuxKart | x86-64 | the project's own release archive | N/A | 1.5, `SuperTuxKart-1.5-linux-x86_64.tar.gz`, SHA-256 `57090b6c2163eb691f20104ae9712204acbb4e8341059dee0a5ff5315efc401b` | Vulkan | `box64 bin/supertuxkart --render-driver=vulkan --screensize=1920x1080 --log=0 --benchmark` | the same | N/A | none | none |
| vkQuake | x86-64 | the project's own release archive | N/A | 1.34.1, `vkQuake-1.34.1_linux_x64.tar.gz`, SHA-256 `671a1daa30d8555037b86d40f2c09bc7cca685f1e7f3cd9c2862eb98d7b70975` | Vulkan | `box64 vkquake -basedir <data> -width 1920 -height 1080 -window -condebug` | `demo1` and `demo2` of the Quake 1.06 shareware data, one after the other (144 s), started by `playdemo` in `id1/autoexec.cfg` | N/A | none | none |

- `app_id`, `build_id`: a game outside Steam has `N/A` and its release
  identifier.
- `scene`: a scripted scene of 120 seconds, with the location of the saved game
  or timed demo and its replay command.
- `steam_client`: `arm64`, `x86-64 under box64`, or `N/A`.
- `container`: has to be `none`, because elfuse implements no namespaces.
- `frame_cap`: the cap that is left with vertical sync and the in-game limiter
  off, or `none`.

### Settings

Every run draws at 1920x1080 with the lowest graphics settings, without
vertical sync and without the in-game limiter. The launch scripts write the
settings before each start, so a run does not depend on the one before it.

SuperTuxKart has seven graphics levels; level 1 is the lowest. In `config.xml`:

| Setting | Value |
|---|---|
| `enable_dynamic_lights`, `enable_bloom`, `enable_glow`, `enable_light_shaft`, `enable_dof`, `ssr`, `hq_mipmap` | `false` |
| `motionblur_enabled`, `mlaa`, `ssao`, `light_scatter`, `pcss`, `animated-characters` | `false` |
| `shadows_resolution`, `geometry-level` | `0` |
| `particles-effecs` (the game's spelling) | `1` |
| `anisotropic`, `enable_high_definition_textures`, `Degraded_IBL` | `4`, `2` (off), `true` |
| `swap-interval-vsync` | `0`. `--benchmark` turns the limiter `max_fps` off |
| `christmas-mode`, `easter-ear-mode` | `2` (off). By default the date decides whether the karts wear hats, which would change the scene |

vkQuake has no presets. "Lowest" is therefore every quality option of its
Graphics menu at its lowest value, in `id1/autoexec.cfg`:

| Setting | Value |
|---|---|
| `vid_fsaa`, `vid_fsaamode`, `vid_anisotropic`, `r_waterwarp`, `r_particles`, `r_rtshadows` | `0` |
| `r_enhancedmodels`, `r_lerpmodels`, `r_lerpmove`, `r_lerpturn` | `0` |
| `vid_filter` | `1` (classic textures) |
| `r_scale` | `1` (off): a higher value draws below 1920x1080 |
| `vid_palettize` | `0`: the 8-bit look is an extra pass, not a saving |
| `vid_vsync`, `host_maxfps` | `0`, `0` |

Environment of the games: `SDL_VIDEODRIVER=wayland` and
`SDL_VIDEO_WAYLAND_SCALE_TO_DISPLAY=1`. The Arm64 SuperTuxKart loads the
system's SDL2 with `LD_PRELOAD`, because the SDL2 in its archive has no Wayland
support. The x86-64 SuperTuxKart runs with `BOX64_EMULATED_LIBS=libz.so.1`,
because it crashes in the native zlib.

A game may be started straight into its scene, without showing its main menu.
Its `menu_ns` marker is then the start of the scene, so its startup time ends at
the first frame of the scene and includes loading. This differs from the
requirements, which end the startup time at the main menu. The reason: startup
time and frame rate then come from the same 10 runs, and every configuration is
treated the same way.

The scene starts at a line that the game writes. For SuperTuxKart it is
`Replay: Reading replay file`; the first frame of the race follows 0.2 to 0.4 s
later. For vkQuake it is `SCENE_START`, which an `echo` command prints; the
command is added to the first message of the copied `demo1` that shows the
level. `-condebug` makes vkQuake write its console line by line to
`qconsole.log`.

### Checks before a game is accepted

| Check | Result |
|---|---|
| The x86-64 games together load `libvulkan.so.1`, `libSDL2-2.0.so.0` and `libasound.so.2` from their own x86-64 code | Yes, in the box64 traces of the `vm` runs. SuperTuxKart loads `libSDL2-2.0.so.0` and `libasound.so.2`; vkQuake loads `libvulkan.so.1` and `libSDL2-2.0.so.0` |
| Starts and replays its scene in the `vm` configuration (`results/games/<game>/vm-launch.log`) | Yes, all three, exit status 0 (2026-12-22, krunkit 1.3.2, guest Mesa 26.2.8-2). These launches used the games' default graphics settings |
| First failing system call under elfuse (`results/games/<game>/elfuse-launch.log`), and no need for `CLONE_NEW*`, `unshare` or `pivot_root` | All three replay the whole scene, exit status 0. One of the first three vkQuake runs crashed; [#650](https://github.com/sysprog21/elfuse/pull/650), merged on 2026-12-27, fixes the cause. The first failing call opens the optional file `/etc/ld.so.preload` (`ENOENT`). The first one that is about elfuse is `madvise` with `MADV_GUARD_INSTALL` (`EINVAL`); the C library then uses `mprotect`. No call to `unshare` or `pivot_root`, and no `CLONE_NEW*` flag in the traced `clone` calls. The trace does not print the flags of `clone3`, but no `clone3` call was refused |
| Frame cap with vertical sync and the in-game limiter off, under elfuse, in a visible window on a 120 Hz screen | None. Frames in each second of a scene part of 22 to 25 s (2026-12-30): SuperTuxKart arm64 810 to 1370, SuperTuxKart x86-64 545 to 905, vkQuake 1328 to 1505. The median is within 3% of the same part in a hidden window, and no game's frame times stay at one value |
| The x86-64 games under Rosetta instead of box64 (`results/games/<game>/elfuse-launch-rosetta.log`) | Neither runs. `vkCreateInstance` fails, because `mmap` of the render node gives `ENOMEM`; this is a known limit. Both x86-64 games are therefore measured under box64 |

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
