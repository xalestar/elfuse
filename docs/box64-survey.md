# The box64 survey

The programs that show whether x86-64 command-line software runs on elfuse
through box64, step by step, with the output each step has to give. The steps
come from the author of
[#561](https://github.com/sysprog21/elfuse/issues/561), which also records the
first results.

A step passes when its command exits 0 and prints the expected output. A
failure counts against elfuse only when the same step passes under box64 on
Linux with the same sysroot. The sysroot is described in
[box64-sysroot.md](box64-sysroot.md).

| Program | Steps | Script |
|---|---|---|
| bash | 10 | `tests/box64/bash.sh`, in [#640](https://github.com/sysprog21/elfuse/pull/640) |
| coreutils, grep, sed, tar, xz | 11 | `tests/box64/coreutils.sh`, in #640 |
| perl | 10 | `tests/box64/perl.sh`, in #640 |
| sqlite3 | 6 | `tests/box64/sqlite3.sh`, in #640 |
| python | 14 | `tests/box64/python.sh`, *pending* |
| git | 8 | `tests/box64/git.sh`, *pending* |
| gcc | 6 | none; its output goes in `results/box64/gcc.log`, *pending* |

In the lists below, `->` marks the expected output, `\n` in it is a newline, and
`$tmp` is an empty directory that the script makes.

## bash

```
arith       echo $((100 * (100 + 1) / 2))
            -> 5050
cmdsub      l=$(seq 1 5 | tr "\n" " ") && printf "%s\n" "$l"
            -> 1 2 3 4 5, and a space at the end
trap        trap "echo got-usr1" USR1; kill -USR1 $$; echo after
            -> got-usr1\nafter
subshell    ( exit 7 ); echo sub=$?
            -> sub=7
bgwait      sleep 0.2 & p=$!; (sleep 0.1 || exit 1; exit 3) & q=$!
            wait $p; a=$?; wait $q; echo bg=$a,$?
            -> bg=0,3
heredoc     wc -c, reading a here document that holds "heredoc text"
            -> 13
arrays      a=(a b c); declare -A m=([k]=v); echo "${a[*]} ${#a[@]} ${m[k]}"
            -> a b c 3 v
pipesort    printf "b\na\nc\n" | sort
            -> a\nb\nc
procsub     awk "{s+=\$1} END {print s}" <(seq 1 1000) && wait $!
            -> 500500
readfile    IFS= read -r l < "$tmp/version" && echo "$l"
            -> forky/sid, which the script wrote to the file
```

## coreutils, grep, sed, tar, xz

`$tmp/f` holds `a/1.py` (`one`), `a/b/2.py` (`two`) and `3.txt` (`three`).

```
sort-par    seq 1 200000 | sort -rn --parallel=4 -S 10M | sha256sum
            -> 12cfec6250663624bdfc26025b460fe07f76b69eafae19e444a9a5ac1c6691c3  -
sha256      seq 1 50000 | sha256sum
            -> 44969d026ed4164dbe77d48d4d359e98ac4057008cafd61723be72bff83e5fd4  -
find        cd "$tmp/f" && find . -name "*.py" | sort
            -> ./a/1.py\n./a/b/2.py
tar-xz      mkdir "$tmp/x" && tar -C "$tmp" -cf - f | xz -c | xz -dc |
            tar -C "$tmp/x" -xf - && cd "$tmp/x" && grep -r . f | sort
            -> f/3.txt:three\nf/a/1.py:one\nf/a/b/2.py:two
gzip        echo hello | gzip | gzip -d
            -> hello
sed         echo banana | sed s/a/o/g
            -> bonono
grep        printf "tcp a\nudp b\ntcp c\n" | grep -c tcp
            -> 2
date        date -u -d @86400 +%F
            -> 1970-01-02
stat        printf 0123456789 > "$tmp/s" && stat -c %s "$tmp/s"
            -> 10
xargs       seq 1 20 | xargs -P4 -n5 echo | sort -n
            -> 1 2 3 4 5\n6 7 8 9 10\n11 12 13 14 15\n16 17 18 19 20
split       cd "$tmp" && seq 1 1000 > s && split -l 100 s p_, check that the
            pieces join to s, then sed -ns 1p p_* | tr "\n" " "
            -> 1 101 201 301 401 501 601 701 801 901
```

## perl

```
hash        join ",", map { "$_=$h{$_}" } sort keys %h, with %h = (a => 1, b => 2)
            -> a=1,b=2
regex       ("abc123def" =~ /(\d+)/)[0]
            -> 123
fork        fork, POSIX::_exit(5) in the child, waitpid, "child=" . ($? >> 8)
            -> child=5
pipe_open   open(my $fh, "-|", "echo", "piped"), read all of it, close
            -> piped
system      "true=" . system("true")
            -> true=0
posix       POSIX::floor(3.7) . " " . POSIX::strftime("%Y", gmtime(0))
            -> 3 1970
alarm       alarm 1, then select for 2 seconds; the handler, set with
            sigaction, ran after at least 0.9 seconds, and the select ended
            before 1.9 seconds
            -> alarm=1
socketpair  write "sp" to one end of a Unix socket pair, read it from the other
            -> sp
sort_big    sort the 200000 numbers ($_ * 7919) % 100003, print the first, the
            last and the count, and check the order
            -> 0 100002 200000 sorted
tcp_lo      listen on 127.0.0.1, connect, accept, send "hi"
            -> hi
```

## sqlite3

```
count-sum   insert 1 to 10000 with a recursive query; select count(*), sum(x)
            -> 10000|50005000
group-by    insert 'a', 'b', 'a'; select k, count(*) from t group by k order by k
            -> a|2\nb|1
file-db     insert 1, 2, 3 into a database file; a second sqlite3 reads it
            -> 1\n2\n3
rollback    in that file: begin; insert 4; count; rollback; count
            -> 4\n3
wal         pragma journal_mode=wal, insert 1, 2 and keep the file open; a
            second sqlite3 prints the rows and inserts 3; the first one counts
            -> wal open\n1\n2\ncount 3
json        select json_extract('{"a":[1,2]}', '$.a[1]')
            -> 2
```

## python

The `pipeline` step replaces the first survey's `subprocess`, which ran one
`echo`.

```
json         json.dumps({"a": [1, 2]})
             -> {"a": [1, 2]}
hashlib      hashlib.sha256(b"x" * 1000).hexdigest()[:16]
             -> 44f8354494a5ba03
zlib         len(zlib.compress(b"a" * 100000))
             -> 121
sqlite3      insert 0 to 999 into a table in memory; select sum(x)
             -> 499500
threads      8 threads, each adds 1 to a counter 20000 times under a lock
             -> 160000
pipeline     Popen(["seq", "1", "1000"]) into Popen(["sort", "-rn"]); the first
             line, the last line, the line count and both exit statuses
             -> ('1000', '1', 1000, 0, 0)
fork         os.fork, os._exit(9) in the child, os.waitpid
             -> 9
mp-pool      multiprocessing.Pool(4), sum(p.map(abs, range(-100, 100)))
             -> 10000
asyncio-tcp  an asyncio server on 127.0.0.1 echoes 5 bytes
             -> hello
sigalrm      signal.setitimer(signal.ITIMER_REAL, 0.1), time.sleep(0.5); the
             signals that the handler received
             -> [14]
mmap         write b"abcde" at offset 100 of a 1 MiB anonymous mapping, read it
             -> abcde
decimal      str(Decimal(1) / Decimal(7))[:10]
             -> 0.14285714
ssl-ctx      ssl.create_default_context().protocol.name
             -> PROTOCOL_TLS_CLIENT
socketpair   send b"x" through socket.socketpair()
             -> b'x'
```

## git

Run without `--user`, in a new repository in `/tmp/repo`.

The `checkout` step replaces the first survey's `log-pipe`, which sorted the
commit subjects; `commit2` still pipes `git log`. `f1` holds `1` in the first
commit and `1\nx` in the second.

```
init        git init -q .
            -> (nothing)
commit1     create f1 to f30; git add -A && git commit -qm c1 &&
            git rev-list --count HEAD
            -> 1
commit2     echo x >> f1 && git commit -qam c2 && git log --oneline | wc -l
            -> 2
diff        git diff --stat HEAD~1 | tail -1
            -> 1 file changed, 1 insertion(+)
status      echo new > g && git status --short | wc -l
            -> 1
gc          git gc -q && git count-objects -v | grep -c "^count"
            -> 1
clone       git clone -q /tmp/repo /tmp/repo2 && ls /tmp/repo2 | wc -l
            -> 30
checkout    git checkout -q -b old HEAD~1 && cat f1 && git checkout -q - &&
            cat f1
            -> 1\n1\nx
```

## gcc

```
version     gcc --version | head -1
            -> gcc (Debian 16.2.0-6) 16.2.0
hello       gcc -O2 -o h h.c && ./h
            -> hello from gcc
pthread     gcc -O2 -pthread -o th th.c && ./th
            -> 3999996
static      gcc -static -o hs h.c && ./hs
            -> hello from gcc
preprocess  gcc -E h.c | wc -l
            -> 840, with the headers of the sysroot in box64-sysroot.md
objdump     objdump -d h | grep -c "<main>:"
            -> 1
```

`static` fails with box64 0.4.3 on Linux too; see
[box64-sysroot.md](box64-sysroot.md#box64-version). The other five steps pass
with 0.4.3.

`h.c`:

```c
#include <stdio.h>
int main(void){puts("hello from gcc");return 0;}
```

`th.c`:

```c
#include <pthread.h>
#include <stdio.h>
static long sum[4];
static void *w(void *a){ long i=(long)a; for(long k=0;k<1000000;k++) sum[i]+=k%3; return 0; }
int main(void){ pthread_t t[4]; for(long i=0;i<4;i++) pthread_create(&t[i],0,w,(void*)i); long s=0; for(int i=0;i<4;i++){ pthread_join(t[i],0); s+=sum[i]; } printf("%ld\n",s); return 0; }
```
