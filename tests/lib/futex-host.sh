# futex-host.sh -- Tell test-futex-cross-process whether the host can carry a
# futex wake across processes.
#
# Copyright 2026 elfuse contributors
# SPDX-License-Identifier: Apache-2.0
# shellcheck shell=bash
# elfuse carries such a wake with Darwin's wait-on-address, which macOS 14.4
# added. On an older host, or when the elfuse binary does not import the call
# (built against an SDK without it, or with -DELFUSE_FUTEX_NO_SHARED_PARK), the
# test skips those cases and runs the rest; Linux never sees the variable.
# Sourced by tests/test-matrix.sh and tests/driver.sh once $ELFUSE is set.

macos_version="$(sw_vers -productVersion 2> /dev/null || echo 99)"
macos_major="${macos_version%%.*}"
macos_minor="$(printf '%s' "${macos_version#"$macos_major"}" | cut -d. -f2)"
if [ "$macos_major" -lt 14 ] \
    || { [ "$macos_major" -eq 14 ] && [ "${macos_minor:-0}" -lt 4 ]; }; then
    export ELFUSE_NO_CROSS_PROCESS_FUTEX=1
fi

# The callers run under pipefail, where a grep -q that quits early could kill nm
# with SIGPIPE and fail the pipe, so the symbols are read first.
if [ -f "${ELFUSE:-}" ] && command -v nm > /dev/null; then
    elfuse_imports="$(nm -u "$ELFUSE" 2> /dev/null || true)"
    case "$elfuse_imports" in
        *_os_sync_wait_on_address_with_timeout*) ;;
        *) export ELFUSE_NO_CROSS_PROCESS_FUTEX=1 ;;
    esac
fi
unset macos_version macos_major macos_minor elfuse_imports
