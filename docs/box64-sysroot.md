# The box64 sysroot

The guest root that every box64 step uses, passed as `GUEST_BOX64_SYSROOT`. It
has to be on a case-sensitive volume. A field marked *pending* is not known yet.

## How it is built

`tests/box64/build-sysroot.sh <dir>` builds it on macOS, with no Linux. The
script downloads the packages that `tests/box64/sysroot.lock` lists from
snapshot.debian.org, all at one timestamp, checks each against its SHA-256 and
unpacks it with `ar` and `tar`. No package script runs. In their place the
script writes `/etc/passwd`, `/etc/group` and `/etc/hosts`, links `awk` to
`mawk` and makes `/dev/shm`. `/usr/bin/box64` is then our own build, pinned in
the same file; `--debian-box64` keeps the one of the Debian package.

| Field | Value |
|---|---|
| snapshot.debian.org timestamp | `20261201T205452Z`, Debian sid |
| gcc major version | 16 (gcc-16 16.2.0-6) |
| Packages | 194: 111 amd64, 67 arm64, 16 for all architectures |
| Two runs on empty directories pass the same `sysroot.lock` checks | yes, on 2026-12-30: both exit 0, and the two trees are identical |

The amd64 packages are the programs of the [survey](box64-survey.md), the arm64
ones are box64 and the libraries it hands over to: `libvulkan1`,
`libsdl2-2.0-0`, `libasound2t64` and `libssl3t64`. The others are what these
depend on. The arm64 `libssl3t64` is needed because SDL2 brings the arm64
`libzstd1`: box64 then uses that one, the amd64 `libcrypto.so.3` does not find
all of its symbols there, and `sha256sum` and python's `ssl` fail (run
2026-12-30, with both box64 versions).

## Packages

| package | version | architecture |
|---|---|---|
| base-files | 14.2 | amd64 |
| bash | 5.3-4+b1 | amd64 |
| binutils | 2.47.50.20261120-1 | amd64 |
| binutils-common | 2.47.50.20261120-1 | amd64 |
| binutils-x86-64-linux-gnu | 2.47.50.20261120-1 | amd64 |
| box64 | 0.4.3-3+dfsg-1 | arm64 |
| coreutils | 9.12-0.3 | amd64 |
| cpp | 4:16.2.0-1 | amd64 |
| cpp-16 | 16.2.0-6 | amd64 |
| cpp-16-x86-64-linux-gnu | 16.2.0-6 | amd64 |
| cpp-x86-64-linux-gnu | 4:16.2.0-1 | amd64 |
| dash | 0.5.12-13 | amd64 |
| debconf | 1.5.92 | all |
| debianutils | 5.24 | amd64 |
| findutils | 4.11.0-3 | amd64 |
| gcc | 4:16.2.0-1 | amd64 |
| gcc-16 | 16.2.0-6 | amd64 |
| gcc-16-base | 16.2.0-6 | amd64 |
| gcc-16-base | 16.2.0-6 | arm64 |
| gcc-16-x86-64-linux-gnu | 16.2.0-6 | amd64 |
| gcc-x86-64-linux-gnu | 4:16.2.0-1 | amd64 |
| git | 1:2.55.0-1 | amd64 |
| git-man | 1:2.55.0-1 | all |
| grep | 3.12-1 | amd64 |
| gzip | 1.14-1 | amd64 |
| libacl1 | 2.4.0-1 | amd64 |
| libasan8 | 16.2.0-6 | amd64 |
| libasound2-data | 1.2.16.1-2 | all |
| libasound2t64 | 1.2.16.1-2 | arm64 |
| libasyncns0 | 0.8-8 | arm64 |
| libatomic1 | 16.2.0-6 | amd64 |
| libattr1 | 1:2.6.0-1 | amd64 |
| libbinutils | 2.47.50.20261120-1 | amd64 |
| libbrotli1 | 1.2.1-1 | amd64 |
| libbsd0 | 0.12.2-3 | arm64 |
| libbz2-1.0 | 1.0.8-7 | amd64 |
| libc-dev-bin | 2.43-8 | amd64 |
| libc-gconv-modules-extra | 2.43-8 | amd64 |
| libc-gconv-modules-extra | 2.43-8 | arm64 |
| libc6 | 2.43-8 | amd64 |
| libc6 | 2.43-8 | arm64 |
| libc6-dev | 2.43-8 | amd64 |
| libcap2 | 1:2.78-1+b2 | amd64 |
| libcc1-0 | 16.2.0-6 | amd64 |
| libcom-err2 | 1.47.4-1+b3 | amd64 |
| libcrypt1 | 1:4.5.2+20251210-1 | amd64 |
| libctf-nobfd0 | 2.47.50.20261120-1 | amd64 |
| libctf0 | 2.47.50.20261120-1 | amd64 |
| libcurl4-gnutls | 8.24.0~rc2-1 | amd64 |
| libdb5.3t64 | 5.3.28+dfsg2-12 | amd64 |
| libdbus-1-3 | 1.16.4-1 | arm64 |
| libdecor-0-0 | 0.2.5-1+b1 | arm64 |
| libdrm-amdgpu1 | 2.4.134-3 | arm64 |
| libdrm-common | 2.4.134-3 | all |
| libdrm2 | 2.4.134-3 | arm64 |
| libedit2 | 3.1-20260512-1 | arm64 |
| libelf1t64 | 0.197-1 | arm64 |
| liberror-perl | 0.17031-1 | all |
| libexpat1 | 2.11.0-2 | amd64 |
| libexpat1 | 2.11.0-2 | arm64 |
| libffi8 | 3.8.2-1 | amd64 |
| libffi8 | 3.8.2-1 | arm64 |
| libflac14 | 1.5.0+ds-5+b1 | arm64 |
| libfribidi0 | 1.0.16-5+b1 | arm64 |
| libgbm1 | 26.2.8-1 | arm64 |
| libgcc-16-dev | 16.2.0-6 | amd64 |
| libgcc-s1 | 16.2.0-6 | amd64 |
| libgcc-s1 | 16.2.0-6 | arm64 |
| libgdbm-compat4t64 | 1.26-1+b2 | amd64 |
| libgdbm6t64 | 1.26-1+b2 | amd64 |
| libgmp10 | 2:6.3.0+dfsg-5+b2 | amd64 |
| libgnutls30t64 | 3.8.14-2 | amd64 |
| libgomp1 | 16.2.0-6 | amd64 |
| libgprofng0 | 2.47.50.20261120-1 | amd64 |
| libgssapi-krb5-2 | 1.22.3-1 | amd64 |
| libhogweed6t64 | 3.10.2-1+b1 | amd64 |
| libhwasan0 | 16.2.0-6 | amd64 |
| libidn2-0 | 2.3.8-5 | amd64 |
| libisl23 | 0.28-1 | amd64 |
| libitm1 | 16.2.0-6 | amd64 |
| libjansson4 | 2.15.1-1 | amd64 |
| libk5crypto3 | 1.22.3-1 | amd64 |
| libkeyutils1 | 1.6.3-6+b2 | amd64 |
| libkrb5-3 | 1.22.3-1 | amd64 |
| libkrb5support0 | 1.22.3-1 | amd64 |
| libldap2 | 2.6.14+dfsg-2+b1 | amd64 |
| libllvm22 | 1:22.1.8-4 | arm64 |
| liblmdb0 | 0.9.35-1 | amd64 |
| liblsan0 | 16.2.0-6 | amd64 |
| liblzma5 | 5.8.4-1 | amd64 |
| libmd0 | 1.3.0-1 | arm64 |
| libmp3lame0 | 4.0-1 | arm64 |
| libmpc3 | 1.3.1-3 | amd64 |
| libmpfr6 | 4.2.2-3 | amd64 |
| libmpg123-0t64 | 1.33.7-1 | arm64 |
| libncursesw6 | 6.6+20260608-2 | amd64 |
| libnettle8t64 | 3.10.2-1+b1 | amd64 |
| libnghttp2-14 | 1.71.0-1 | amd64 |
| libnghttp3-9 | 1.17.0-1 | amd64 |
| libngtcp2-16 | 1.24.0-1 | amd64 |
| libngtcp2-crypto-gnutls8 | 1.24.0-1 | amd64 |
| libogg0 | 1.3.6-2+b1 | arm64 |
| libopus0 | 1.6.1-1+b1 | arm64 |
| libp11-kit0 | 0.26.6-2 | amd64 |
| libpcre2-8-0 | 10.49-1 | amd64 |
| libperl5.44 | 5.44.0-3 | amd64 |
| libpsl5t64 | 0.23.3-1 | amd64 |
| libpulse0 | 17.0+dfsg1-3 | arm64 |
| libpython3-stdlib | 3.14.8-1 | amd64 |
| libpython3.14-minimal | 3.14.10-1 | amd64 |
| libpython3.14-stdlib | 3.14.10-1 | amd64 |
| libquadmath0 | 16.2.0-6 | amd64 |
| libreadline8t64 | 8.3-4 | amd64 |
| libsasl2-2 | 2.1.28+dfsg1-13 | amd64 |
| libsasl2-modules-db | 2.1.28+dfsg1-13 | amd64 |
| libsdl2-2.0-0 | 2.32.74+ds-1 | arm64 |
| libsdl3-0 | 3.4.22+ds-1 | arm64 |
| libselinux1 | 3.11-2.1+b1 | amd64 |
| libsensors-config | 1:3.6.2-2 | all |
| libsensors5 | 1:3.6.2-2+b2 | arm64 |
| libsframe3 | 2.47.50.20261120-1 | amd64 |
| libsndfile1 | 1.2.2-4+b1 | arm64 |
| libsqlite3-0 | 3.54.1-2 | amd64 |
| libssh2-1t64 | 1.11.1-6 | amd64 |
| libssl3t64 | 3.6.5-1 | amd64 |
| libssl3t64 | 3.6.5-1 | arm64 |
| libstdc++6 | 16.2.0-6 | amd64 |
| libstdc++6 | 16.2.0-6 | arm64 |
| libsystemd0 | 263~rc1-1 | amd64 |
| libsystemd0 | 263~rc1-1 | arm64 |
| libtasn1-6 | 4.21.0-2+b1 | amd64 |
| libtinfo6 | 6.6+20260608-2 | amd64 |
| libtinfo6 | 6.6+20260608-2 | arm64 |
| libtsan2 | 16.2.0-6 | amd64 |
| libubsan1 | 16.2.0-6 | amd64 |
| libunistring5 | 1.4.2-1 | amd64 |
| libuuid1 | 2.42.4-1 | amd64 |
| libvorbis0a | 1.3.7-3+b2 | arm64 |
| libvorbisenc2 | 1.3.7-3+b2 | arm64 |
| libvulkan1 | 1.4.363.0-1 | arm64 |
| libwayland-client0 | 1.26.0-1 | arm64 |
| libwayland-cursor0 | 1.26.0-1 | arm64 |
| libwayland-egl1 | 1.26.0-1 | arm64 |
| libx11-6 | 2:1.8.14-1 | arm64 |
| libx11-data | 2:1.8.14-1 | all |
| libx11-xcb1 | 2:1.8.14-1 | arm64 |
| libxau6 | 1:1.0.11-1+b2 | arm64 |
| libxcb-dri3-0 | 1.17.0-2+b2 | arm64 |
| libxcb-present0 | 1.17.0-2+b2 | arm64 |
| libxcb-randr0 | 1.17.0-2+b2 | arm64 |
| libxcb-sync1 | 1.17.0-2+b2 | arm64 |
| libxcb-xfixes0 | 1.17.0-2+b2 | arm64 |
| libxcb1 | 1.17.0-2+b2 | arm64 |
| libxcursor1 | 1:1.2.3-1+b2 | arm64 |
| libxdmcp6 | 1:1.1.5-2+b1 | arm64 |
| libxext6 | 2:1.3.4-1+b4 | arm64 |
| libxfixes3 | 1:6.0.0-2+b5 | arm64 |
| libxi6 | 2:1.8.4-1 | arm64 |
| libxkbcommon0 | 1.13.1-1 | arm64 |
| libxml2-16 | 2.15.4+dfsg-1+b1 | arm64 |
| libxrandr2 | 2:1.5.4-1+b4 | arm64 |
| libxrender1 | 1:0.9.13-1 | arm64 |
| libxshmfence1 | 1.3.3-1+b2 | arm64 |
| libxss1 | 1:1.2.3-1+b4 | arm64 |
| libxtst6 | 2:1.2.6-1 | arm64 |
| libz3-4 | 4.13.3-1.1 | arm64 |
| libzstd1 | 1.5.7+dfsg-4 | amd64 |
| libzstd1 | 1.5.7+dfsg-4 | arm64 |
| linux-libc-dev | 7.3.6-1 | all |
| lsb-base | 11.6 | all |
| mawk | 1.3.4.20260302-2 | amd64 |
| media-types | 14.0.0 | all |
| mesa-libgallium | 26.2.8-1 | arm64 |
| netbase | 6.6 | all |
| openssl-provider-legacy | 3.6.5-1 | amd64 |
| openssl-provider-legacy | 3.6.5-1 | arm64 |
| perl | 5.44.0-3 | amd64 |
| perl-base | 5.44.0-3 | amd64 |
| perl-modules-5.44 | 5.44.0-3 | all |
| python3 | 3.14.8-1 | amd64 |
| python3-minimal | 3.14.8-1 | amd64 |
| python3.14 | 3.14.10-1 | amd64 |
| python3.14-minimal | 3.14.10-1 | amd64 |
| readline-common | 8.3-4 | all |
| sed | 4.9-3 | amd64 |
| sqlite3 | 3.54.1-2 | amd64 |
| sysvinit-utils | 3.18-2 | arm64 |
| tar | 1.35+dfsg-7 | amd64 |
| tzdata | 2026f-1 | all |
| x11-common | 1:7.7+26 | all |
| xkb-data | 2.48-1 | all |
| xz-utils | 5.8.4-1 | amd64 |
| zlib1g | 1:1.3.dfsg+really1.3.2-4 | amd64 |
| zlib1g | 1:1.3.dfsg+really1.3.2-4 | arm64 |

## box64 version

The script installs v0.4.4 plus one commit by default, although the spec's
default is Debian's 0.4.3, which `--debian-box64` gives. 0.4.3 blocks none of the
seven work items. The two versions differ in one survey step, and both run both
games:

| Command | 0.4.3 | v0.4.4 |
|---|---|---|
| `gcc -static -o hs h.c && ./hs` (the survey's gcc `static` step), elfuse `b4b89fcb` | exit status 128 | prints `hello from gcc` |
| The start of SuperTuxKart x86-64 | starts, plays its scene, exit status 0 | starts, plays its scene, exit status 0 |
| The start of vkQuake x86-64 | starts, plays its scene, exit status 0 | starts, plays its scene, exit status 0 |

The `static` step gives the same two results on Linux, so it is a fault of box64
0.4.3 and not of elfuse.

The games ran with the commands of [games.md](games.md), off screen and without
sound, in their own guest roots and not in the one of the script: on 0.4.3 on
2026-12-29, with the same binary as the Debian package above, and on v0.4.4 on
2026-12-23, with a local build that has the commit below. SuperTuxKart ran
with `BOX64_EMULATED_LIBS=libz.so.1` on both. One more vkQuake run of 2026-12-23
crashed, which [#650](https://github.com/sysprog21/elfuse/pull/650) fixed in
elfuse.

| Commit on top of v0.4.4 (`2f130fab1d6e1a4ee8a71dc60cfdfcc839ad192a`) | Why | Upstream |
|---|---|---|
| `37741c845d7c4e0a03805f6b165a3a82ddd643ff` | Stops box64 from starting itself without end when x86-64 programs start box64 automatically: box64 runs `lscpu` through `/bin/sh`, here an x86-64 program | on `main`, [#4914](https://github.com/ptitSeb/box64/pull/4914) |

Started by hand, neither version does this. 0.4.3 has the same code, so the
automatic start needs this commit on either version. When a box64 release holds
it, the sysroot moves to that release.

The build is the release
[v0.4.4-elfuse1](https://github.com/xalestar/box64/releases/tag/v0.4.4-elfuse1)
of a box64 fork. GitHub Actions builds it on an Arm64 Linux runner from that tag,
with `.github/workflows/elfuse-build.yml` in it, and `sysroot.lock` pins its
SHA-256. A new build gets a new tag, so the file behind a tag does not change. A
rebuild of the same tag gives another SHA-256, because box64 stores its build
date in the binary.

## `cc1`

`readelf -lW <sysroot>/usr/libexec/gcc/x86_64-linux-gnu/16/cc1`, from Debian's
gcc-16 16.2.0-6 (package cpp-16-x86-64-linux-gnu, amd64), in the sysroot of the
script. The type is `EXEC`.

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
