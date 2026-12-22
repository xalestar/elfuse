# Burrow patches

[Burrow](https://github.com/thevermin/VRmin) carries eight patches against
elfuse `76f03f814bc0400aa99af62b6f537c945bc9e3ed`. This file records, for each
patch, whether elfuse `main` already has the behavior or which pull request adds
it.

## Result

A row is final when `status` is `covered` or `pull request`. *Pending* means
that neither holds yet.

| patch | status | evidence | pull_request | license |
|---|---|---|---|---|
| `0001-itimer-during-poll` | *pending* | *pending* | | *pending* |
| `0002-virtio-gpu-render-node` | *pending* | *pending* | | *pending* |
| `0003-semtimedop` | *pending* | *pending* | | *pending* |
| `0004-futex-monotonic` | *pending* | *pending* | | *pending* |
| `0005-stage2-retry` | *pending* | *pending* | | *pending* |
| `0006-affinity-and-file-handles` | *pending* | *pending* | | *pending* |
| `0007-capset-empty` | *pending* | *pending*; does not apply to the base alone, see below | | *pending* |
| `0008-shared-futex-across-processes` | pull request | `tests/test-shared-futex-wake.c`: 15 checks fail on `main`; 42 of 42 pass with the change and on Linux 6.18.67. Base-commit checks *pending*; does not apply to the base alone, see below | [#608](https://github.com/sysprog21/elfuse/pull/608), open; also closes [#568](https://github.com/sysprog21/elfuse/issues/568) | *pending*: the pull request does not state it yet |

`evidence` names the covering commit that `git bisect run` found, or the failing
test. For a test with no counterpart in the QEMU lane it also says whether the
test is in `QEMU_SKIP` or `tests/manifest.txt`.

`license` is a link to the author's written agreement to Apache 2.0, or the
statement that the change was reimplemented from the Linux behavior test. The
author is the committer of the patch file in VRmin, which is `thevermin` for all
eight.

## Does each patch apply to the base commit?

`git apply --check` of each file alone, on a clean tree of the base commit, with
the patch files of VRmin `1d6be6a7799f8b5980091cd89cbdfc65704c47ca`. All eight
apply when they are applied in order.

| patch | alone on the base |
|---|---|
| 0001 to 0006 | applies |
| 0007 | `error: patch failed: src/syscall/syscall.c:803`, `error: src/syscall/syscall.c: patch does not apply` |
| 0008 | `error: patch failed: src/runtime/futex.c:1902`, `error: src/runtime/futex.c: patch does not apply` |

## What is known about each behavior

Measured with small C programs on elfuse `75e4a21` and on Linux 6.18.66, except
where a row names another revision. These programs are not the tests that the
result table asks for.

| patch | Linux | elfuse | issue |
|---|---|---|---|
| 0001 | An expired `ITIMER_REAL` ends a wait with `EINTR` | The wait goes on. Measured again on `f97be36` for `select`, `pselect`, `poll`, `nanosleep` and `epoll_wait`, against Linux 6.18.67 | [#477](https://github.com/sysprog21/elfuse/issues/477) |
| 0002 | A virtio-gpu render node, `/dev/dri/renderD128`, answers Mesa's Venus driver | No such device. Not compared: the reference VM has no GPU device | none |
| 0003 | `semtimedop` gives up with `EAGAIN` at its timeout | `ENOSYS` | none of its own |
| 0004 | `FUTEX_WAIT_BITSET` reads its deadline on `CLOCK_MONOTONIC` unless `FUTEX_CLOCK_REALTIME` is set | A monotonic deadline 300 ms ahead times out at once | [#417](https://github.com/sysprog21/elfuse/issues/417) |
| 0005 | No thread loses its memory while another thread maps a file | Not reproduced by this program. The issue reproduces it with a Go workload | [#495](https://github.com/sysprog21/elfuse/issues/495) |
| 0006, affinity | `sched_setaffinity` takes a mask without CPU 0 | `EINVAL` | none |
| 0006, handles | `name_to_handle_at` returns a handle for `/tmp`, and `EOPNOTSUPP` for `/proc` | `ENOSYS` for every path | none |
| 0007 | `capset` with every set empty returns 0 | `EPERM` | [#581](https://github.com/sysprog21/elfuse/issues/581) |
| 0008 | `FUTEX_WAKE` wakes a waiter in another process | The waiter sleeps on and the wake returns 0 | [#568](https://github.com/sysprog21/elfuse/issues/568) |

## Commits that later stages build on

One line for each pull request of this file that is not merged yet.

| pull request | commit |
|---|---|
| [#608](https://github.com/sysprog21/elfuse/pull/608) | `6b391cb83f6932ae38edc29b5db5802e66e4c472` (2026-12-22, still in review) |
