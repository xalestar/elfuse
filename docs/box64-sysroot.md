# The box64 sysroot

The guest root that every box64 step uses, passed as `GUEST_BOX64_SYSROOT`. It
has to be on a case-sensitive volume. A field marked *pending* is not known yet.

## How it is built

*Pending: `tests/box64/build-sysroot.sh` and `tests/box64/sysroot.lock` are not
written yet.* The values below that are not pending come from the sysroot of the
[survey](box64-survey.md), which was put together by hand from Debian sid
(`forky/sid`). They are replaced when the script exists.

| Field | Value |
|---|---|
| snapshot.debian.org timestamp | *pending* |
| gcc major version | 16 |
| Two runs on empty directories pass the same `sysroot.lock` checks | *pending* |

## Packages

*Pending: the full list comes from `sysroot.lock`.* The survey sysroot has no
package database, so its versions cannot be listed from it.

| package | version | architecture |
|---|---|---|
| *pending* | | |

## box64 version

The default is Debian's 0.4.3. The sysroot uses v0.4.4 plus four commits
instead, because 0.4.3 fails a survey step:

| Command | 0.4.3 | v0.4.4 |
|---|---|---|
| `gcc -static -o hs h.c && ./hs` (the survey's gcc `static` step), elfuse `83c338e` | exit status 128 | prints `hello from gcc` |
| The start of the chosen x86-64 game | *pending* | *pending* |

The `static` step gives the same two results on Linux, so it is a fault of box64
0.4.3 and not of elfuse.

| Commit on top of v0.4.4 (`2f130fab1d6e1a4ee8a71dc60cfdfcc839ad192a`) | Why | Upstream |
|---|---|---|
| `5847f2f1933fa5f06c757b13d0f8fb7ad0e649e5` | Adds a missing Vulkan wrapper, without which the x86-64 Godot build crashes, on Linux too | on `main` |
| `4c231eb0872e580a820bd8d03c4a3e2b0ea23253` | Adds thread cleanups, without which a test program for thread-local destructors aborts on Linux | on `main` |
| `c86cbee8b8b7c2efac6e6e0dc1dfa2144fc96a67` | Forwards the two `wl_surface` version 6 events | not sent yet |
| `37741c845d7c4e0a03805f6b165a3a82ddd643ff` | Stops box64 from starting itself without end when it runs `lscpu` in a sysroot whose `/bin/sh` is an x86-64 program | on `main`, [#4914](https://github.com/ptitSeb/box64/pull/4914) |

*Pending:* a build that holds all four. The Godot runs used the first three, and
the first runs of the game candidates used only the last one.

When a box64 release holds all four, the sysroot moves to that release.

## `cc1`

`readelf -lW <sysroot>/usr/libexec/gcc/x86_64-linux-gnu/16/cc1`, from Debian's
gcc-16 16.2.0-6 (amd64), in the survey sysroot. The type is `EXEC`.

| `LOAD` | VirtAddr | MemSiz | Flags |
|---|---|---|---|
| 1 | `0x400000` | `0x2ccd80` | R |
| 2 | `0x6cd000` | `0x1a4ae59` | R E |
| 3 | `0x2118000` | `0xaed28c` | R |
| 4 | `0x2c06858` | `0x1f6c90` | RW |

The first `LOAD` is at `0x400000` and the last ends at `0x2dfd4e8`, a span of
44029160 bytes (42.0 MiB).

Why such an image could not be mapped, with the failing segment and the layout
bounds, goes in `results/box64/layout.txt`: *pending*. The fix is merged as
[#601](https://github.com/sysprog21/elfuse/pull/601).
