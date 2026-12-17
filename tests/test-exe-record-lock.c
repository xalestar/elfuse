/*
 * A record lock on the running image survives elfuse's own use of the image
 *
 * Copyright 2026 elfuse contributors
 * SPDX-License-Identifier: Apache-2.0
 *
 * Closing any descriptor of a file drops every POSIX record lock the process
 * holds on it, so a runtime that duplicates the image's descriptor and closes
 * the duplicate takes the guest's lock away. The program read-locks its own
 * image through /proc/self/exe, then opens /proc/self/exe again, forks, fails
 * to run itself through /proc/self/exe, does run itself that way, and runs
 * another file, closing no descriptor of the image (a close drops the lock on
 * Linux too). A checker forked before the lock asks with F_GETLK after each
 * step whether the lock is still there, as Linux keeps it through all five.
 *
 * Last, it runs its own file by path many times while it holds a descriptor of
 * it, which has to keep working.
 *
 * Usage: test-exe-record-lock
 *   It runs from a copy of its own in /tmp, whose mode it can change; the copy
 *   and the later steps get internal arguments.
 */

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "test-harness.h"

int passes = 0, fails = 0;

static int req_w = -1, rep_r = -1;

/* Answers each request byte with the lock it sees on the image: R, W, U, or E
 * on an error.
 */
static void checker(int req_r, int rep_w)
{
    int fd = open("/proc/self/exe", O_RDONLY | O_CLOEXEC);
    char c;
    while (read(req_r, &c, 1) == 1) {
        struct flock fl = {.l_type = F_WRLCK, .l_whence = SEEK_SET};
        char r = 'E';
        if (fd >= 0 && fcntl(fd, F_GETLK, &fl) == 0)
            r = fl.l_type == F_UNLCK ? 'U' : fl.l_type == F_RDLCK ? 'R' : 'W';
        if (write(rep_w, &r, 1) != 1)
            break;
    }
    _exit(0);
}

static char lock_seen(void)
{
    char c = 'q', r = '?';
    if (write(req_w, &c, 1) != 1 || read(rep_r, &r, 1) != 1)
        return '?';
    return r;
}

static void expect_locked(const char *what)
{
    TEST(what);
    char r = lock_seen();
    if (r != 'R')
        printf("(checker sees %c) ", r);
    EXPECT_TRUE(r == 'R', "the lock is gone");
}

static void copy_name(char *out, size_t outsz, const char *step)
{
    snprintf(out, outsz, "/tmp/test-exe-record-lock.%d.%s", (int) getpid(),
             step);
}

/* Copy the program to a file of its own. The descriptor it is read from stays
 * open: a close of it would drop the lock on Linux too.
 */
static int copy_self(const char *copy)
{
    int in = open("/proc/self/exe", O_RDONLY);
    int out = open(copy, O_CREAT | O_WRONLY | O_TRUNC, 0755);
    char buf[65536];
    ssize_t n = 0;
    while (in >= 0 && out >= 0 && (n = read(in, buf, sizeof(buf))) > 0)
        if (write(out, buf, (size_t) n) != n)
            n = -1;
    if (out >= 0)
        close(out);
    return in >= 0 && out >= 0 && n == 0;
}

/* Run @program as @step, with the lock and the checker's pipes still open and
 * the counts so far.
 *
 * Returns only when the exec fails.
 */
static void exec_step(const char *program, const char *step)
{
    char args[4][16];
    const int vals[4] = {req_w, rep_r, passes, fails};
    for (int i = 0; i < 4; i++)
        snprintf(args[i], sizeof(args[i]), "%d", vals[i]);
    execl(program, "test-exe-record-lock", step, args[0], args[1], args[2],
          args[3], (char *) NULL);
}

/* End the test: let the checker go and remove both copies. */
static int finish(void)
{
    char copy[64];
    close(req_w);
    wait(NULL);
    copy_name(copy, sizeof(copy), "start");
    unlink(copy);
    copy_name(copy, sizeof(copy), "other");
    unlink(copy);
    SUMMARY("test-exe-record-lock");
    return fails ? 1 : 0;
}

enum { RUNS = 1500 };

/* Run the program's own file by its path @left more times. The first run opens
 * the file and keeps it open, so a runtime that keeps a descriptor of each
 * image it replaces runs out of them on the way. The count travels in the place
 * of the checker's pipe, which is not asked again.
 */
static int run_own_file(int left)
{
    char file[4096];
    ssize_t n = readlink("/proc/self/exe", file, sizeof(file) - 1);
    file[n > 0 ? n : 0] = '\0';
    if (left == RUNS && open(file, O_RDONLY) < 0)
        left = -1; /* reported below */
    rep_r = left;
    if (left > 0)
        exec_step(file, "loop");
    TEST("1500 runs of its own file with it open");
    EXPECT_TRUE(left == 0, strerror(errno));
    return finish();
}

int main(int argc, char **argv)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    char copy[64];
    if (argc == 6) {
        req_w = atoi(argv[2]);
        rep_r = atoi(argv[3]);
        passes = atoi(argv[4]);
        fails = atoi(argv[5]);
        if (!strcmp(argv[1], "other")) {
            expect_locked("after an exec of another file, the lock stays");
            return run_own_file(RUNS);
        }
        if (!strcmp(argv[1], "loop"))
            return run_own_file(rep_r - 1);
        expect_locked("after an exec of /proc/self/exe, the lock stays");
        copy_name(copy, sizeof(copy), "other");
        if (copy_self(copy))
            exec_step(copy, "other");
        TEST("an exec of a copy of the program runs");
        EXPECT_TRUE(0, "copy or exec failed");
        return finish();
    }
    if (argc == 1) {
        copy_name(copy, sizeof(copy), "start");
        if (copy_self(copy))
            execl(copy, "test-exe-record-lock", "start", (char *) NULL);
        perror("copy and exec");
        unlink(copy);
        return 1;
    }

    printf("test-exe-record-lock\n");
    int req[2], rep[2];
    if (pipe(req) < 0 || pipe(rep) < 0) {
        perror("pipe");
        return 1;
    }
    pid_t ck = fork();
    if (ck == 0) {
        close(req[1]);
        close(rep[0]);
        checker(req[0], rep[1]);
    }
    close(req[0]);
    close(rep[1]);
    req_w = req[1];
    rep_r = rep[0];

    TEST("read-lock the image through /proc/self/exe");
    int fd = open("/proc/self/exe", O_RDONLY);
    struct flock fl = {.l_type = F_RDLCK, .l_whence = SEEK_SET};
    EXPECT_TRUE(fd >= 0 && fcntl(fd, F_SETLK, &fl) == 0, "lock failed");
    expect_locked("the checker sees the lock");

    int again = open("/proc/self/exe", O_RDONLY);
    expect_locked("after a second open of /proc/self/exe, the lock stays");

    pid_t child = fork();
    if (child == 0)
        _exit(0);
    waitpid(child, NULL, 0);
    expect_locked("after a fork, the lock stays");

    /* The image stays open while execve looks at its mode, and is let go of
     * when that refuses it.
     */
    TEST("an exec of /proc/self/exe without an x bit fails");
    copy_name(copy, sizeof(copy), "start");
    int refused =
        chmod(copy, 0600) == 0 &&
        execl("/proc/self/exe", "test-exe-record-lock", (char *) NULL) < 0 &&
        errno == EACCES;
    EXPECT_TRUE(chmod(copy, 0755) == 0 && refused, "not EACCES");
    expect_locked("after that failed exec, the lock stays");

    exec_step("/proc/self/exe", "again");
    TEST("an exec of /proc/self/exe runs");
    EXPECT_TRUE(0, strerror(errno));
    return finish();
}
