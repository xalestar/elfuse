# Burrow patches

[Burrow](https://github.com/thevermin/VRmin) carries eight patches against
elfuse `76f03f814bc0400aa99af62b6f537c945bc9e3ed`. This file records, for each
patch, whether elfuse `main` already has the behavior or which pull request adds
it.

## Result

`status` is `covered` or `pull request`; *pending* means that neither holds yet.
A row is final when nothing in it is *pending*, its base-commit checks are done
and, for a pull request, its CI is green.

| patch | status | evidence | pull_request | license |
|---|---|---|---|---|
| `0001-itimer-during-poll` | pull request | `tests/test-itimer-real.c`: 11 of 14 cases fail on `main` `b72d0279`; 14 of 14 pass with the change and on Linux 6.18.71. It also runs in the QEMU lane. Base-commit checks *pending* | [#664](https://github.com/sysprog21/elfuse/pull/664), open; will also close [#477](https://github.com/sysprog21/elfuse/issues/477) and [#663](https://github.com/sysprog21/elfuse/issues/663) | *pending*: the pull request does not state it yet |
| `0002-virtio-gpu-render-node` | pull request | `tests/test-render-node.c`: fails on `main`, which has no such device; 182 of 182 checks pass with the change, over a modelled renderer; the 126 checks that need no model pass on Linux 7.3.7. In `QEMU_SKIP`, because the reference VM has no GPU device. Base-commit checks *pending* | [#649](https://github.com/sysprog21/elfuse/pull/649), open; will also close [#648](https://github.com/sysprog21/elfuse/issues/648) and [#669](https://github.com/sysprog21/elfuse/issues/669) | *pending*: the pull request says that no code is copied, but not that the change was written from the Linux behavior test |
| `0003-semtimedop` | *pending* | *pending* | | *pending* |
| `0004-futex-monotonic` | *pending* | *pending* | | *pending* |
| `0005-stage2-retry` | *pending* | *pending* | | *pending* |
| `0006-affinity-and-file-handles` | *pending* | *pending* | | *pending* |
| `0007-capset-empty` | *pending* | *pending*; does not apply to the base alone, see below | | *pending* |
| `0008-shared-futex-across-processes` | pull request | `tests/test-shared-futex-wake.c`: 20 checks fail on `main` before the change; 47 of 47 pass with it and on Linux 6.18.67. Two cases are *pending*: one wake that ends the wait of exactly one of two waiters ([#623](https://github.com/sysprog21/elfuse/issues/623)), and the second test for the base-commit checks. Does not apply to the base alone, see below | [#608](https://github.com/sysprog21/elfuse/pull/608), merged 2026-12-24 as `b72d0279`; also closed [#568](https://github.com/sysprog21/elfuse/issues/568) | *pending*: the pull request does not state it yet |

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
| 0002 | A virtio-gpu render node, `/dev/dri/renderD128`, answers Mesa's Venus driver | No such device. This program did not compare it, because the reference VM has no GPU device | [#648](https://github.com/sysprog21/elfuse/issues/648) |
| 0003 | `semtimedop` gives up with `EAGAIN` at its timeout | `ENOSYS` | none of its own |
| 0004 | `FUTEX_WAIT_BITSET` reads its deadline on `CLOCK_MONOTONIC` unless `FUTEX_CLOCK_REALTIME` is set | A monotonic deadline 300 ms ahead times out at once | [#417](https://github.com/sysprog21/elfuse/issues/417) |
| 0005 | No thread loses its memory while another thread maps a file | Not reproduced by this program. The issue reproduces it with a Go workload | [#495](https://github.com/sysprog21/elfuse/issues/495) |
| 0006, affinity | `sched_setaffinity` takes a mask without CPU 0 | `EINVAL` | none |
| 0006, handles | `name_to_handle_at` returns a handle for `/tmp`, and `EOPNOTSUPP` for `/proc` | `ENOSYS` for every path | none |
| 0007 | `capset` with every set empty returns 0 | `EPERM` | [#581](https://github.com/sysprog21/elfuse/issues/581) |
| 0008 | `FUTEX_WAKE` wakes a waiter in another process | The waiter sleeps on and the wake returns 0. Fixed on `main` since `b72d0279` | [#568](https://github.com/sysprog21/elfuse/issues/568) |

## Commits that later stages build on

One line for each pull request of this file that is not merged yet.

| pull request | commit |
|---|---|
| [#649](https://github.com/sysprog21/elfuse/pull/649) | `1e6d44885f19ce6e6d60d2a7e516c06a1d87d351` (2026-12-27, still in review) |
| [#664](https://github.com/sysprog21/elfuse/pull/664) | `2eca0fa5be07995f8b31d5a242ccd62182b16312` (2026-12-25, still in review) |
