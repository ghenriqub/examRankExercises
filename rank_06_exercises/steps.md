# mini_serv — Exam Rank 06 Guide

A step-by-step recipe to turn the provided `main.c` into a working `mini_serv`, plus how it works, what usually goes wrong, and how to test it with `nc`.

> Tested: compiles with `gcc -Wall -Wextra -Werror` and passes a 3-client test (arrival, fragmented lines, multiple lines per `recv`, 50 000-byte line, disconnect, fd reuse).

---

## 1. Recipe (from the provided `main.c`)

1. Copy `main.c` into `mini_serv.c`.
2. Remove `#include <errno.h>` and `#include <netdb.h>`.
3. Remove the `extract_message` and `str_join` functions.
4. Make sure `stdio.h`, `stdlib.h` and `sys/select.h` are included (add any that are missing).
5. Add the global variables:

   ```c
   int     sockfd, maxfd, next_id;
   int     ids[FD_SETSIZE], lens[FD_SETSIZE];
   char    lines[FD_SETSIZE][110000];
   char    rbuf[4096], wbuf[110100];
   fd_set  all, rfds, wfds;
   ```

   > ⚠️ `wbuf` **must** be bigger than `lines` (see [section 2](#2-the-size-rule-the-trap)). With `wbuf[10100]` the server crashes on any line longer than ~10 000 bytes.

6. Add `fatal` and `send_all`:

   ```c
   void    fatal(char *s)
   {
       write(2, s, strlen(s));
       exit(1);
   }

   void    send_all(int except, char *s)
   {
       for (int fd = 0; fd <= maxfd; fd++)
           if (FD_ISSET(fd, &wfds) && fd != except)
               send(fd, s, strlen(s), 0);
   }
   ```

7. Adjust `main`:
   - Signature: `int main(int ac, char **av)`
   - First lines:

     ```c
     if (ac != 2)
         fatal("Wrong number of arguments\n");
     ```

8. Replace every `printf(...); exit(0);` error block with `fatal("Fatal error\n");`. Also delete the `else printf("...successfully...")` lines.
9. `htons(8081)` (or whatever port is hardcoded) → `htons(atoi(av[1]))`.
10. `listen(sockfd, 10)` → `listen(sockfd, 128)`.
11. Clean up the leftovers:
    - Delete the whole `int sockfd, connfd, len;` line (`sockfd` is now global; a local copy would shadow it).
    - `struct sockaddr_in servaddr, cli;` → `struct sockaddr_in servaddr;`
    - Delete `len = sizeof(cli);` and the final `accept` block.
12. Add the main loop at the end of `main`:

    ```c
    FD_ZERO(&all); FD_SET(sockfd, &all); maxfd = sockfd;
    while (1)
    {
        rfds = wfds = all;
        if (select(maxfd + 1, &rfds, &wfds, 0, 0) < 0) continue;
        for (int fd = 0; fd <= maxfd; fd++)
        {
            if (!FD_ISSET(fd, &rfds)) continue;
            if (fd == sockfd)
            {
                int c = accept(sockfd, 0, 0);
                if (c < 0) continue;
                if (c > maxfd) maxfd = c;
                ids[c] = next_id++; lens[c] = 0;
                FD_SET(c, &all);
                sprintf(wbuf, "server: client %d just arrived\n", ids[c]);
                send_all(c, wbuf);
                continue;
            }
            int n = recv(fd, rbuf, sizeof(rbuf), 0);
            if (n <= 0)
            {
                sprintf(wbuf, "server: client %d just left\n", ids[fd]);
                send_all(fd, wbuf);
                FD_CLR(fd, &all); close(fd);
                continue;
            }
            for (int i = 0; i < n; i++)
            {
                lines[fd][lens[fd]++] = rbuf[i];
                if (rbuf[i] == '\n' || lens[fd] == 109999)
                {
                    lines[fd][lens[fd]] = 0;
                    sprintf(wbuf, "client %d: %s", ids[fd], lines[fd]);
                    send_all(fd, wbuf);
                    lens[fd] = 0;
                }
            }
        }
    }
    ```

---

## 2. The size rule (the trap)

The grader sends long lines. With a small line buffer, long messages get split in two and the output no longer matches, which is why the line buffer is `110000`.

The three numbers **move together**:

| Item | Value | Why |
|---|---|---|
| `lines[fd]` size | `110000` | max line length + `\0` |
| Cut-off in the loop | `109999` | last free index, reserved for `\0` |
| `wbuf` size | `110100` | the line **plus** the `"client %d: "` prefix (up to ~20 bytes) |

If you only increase `lines`, `sprintf` writes up to 110 020 bytes into `wbuf`: a **buffer overflow**. In testing, a single 50 000-byte line crashed that version immediately. Recent GCC can even refuse to compile it with `-Werror` (`-Wformat-overflow`).

`rbuf` can stay at `4096`: it is just a temporary chunk; bytes are accumulated in `lines`.

> Why globals? They start zeroed (`next_id`, `lens`), and `lines` is ~110 MB. On the stack it would segfault (default limit 8 MB, see `ulimit -s`). As a global it lives in `.bss` and only touched pages use real memory.

---

## 3. How it works

### The globals: think of a party

| Variable | Analogy | Holds |
|---|---|---|
| `sockfd` | the front door | listening socket, only used for `accept` |
| `maxfd` | how far the doorman looks | highest open fd |
| `next_id` | ticket machine | next client id (0, 1, 2… never reused) |
| `ids[fd]` | name badge | fd → client id (fds get reused, ids don't) |
| `lens[fd]` | bookmark | bytes currently in `lines[fd]` |
| `lines[fd]` | each guest's notebook | the line being built |
| `rbuf` | mailbox | bytes from the last `recv` |
| `wbuf` | megaphone | message ready to broadcast |
| `all` | official guest list | every fd being watched |
| `rfds` / `wfds` | photocopies the doorman scribbles on | who sent something / who can receive |

Everything per-client is **indexed by fd**: `ids[fd]`, `lens[fd]`, `lines[fd]`.

### The loop: 4 questions, in order

> **Ready? Door? Gone? Process.**

1. **Ready?** `!FD_ISSET(fd, &rfds)` → skip.
2. **Door?** `fd == sockfd` → new client: `accept`, update `maxfd`, give id, reset `lens`, `FD_SET`, announce, `continue`.
3. **Gone?** `recv` returned `<= 0` (`0` = closed, `-1` = error) → announce, `FD_CLR`, `close`, `continue`.
4. **Process.** Copy bytes one by one into `lines[fd]`; on `\n` (or full buffer): add `\0`, add prefix, broadcast, reset `lens`.

Key ideas:
- `select` **modifies** the sets it receives, so copy `all` every loop (`rfds = wfds = all`).
- `select(maxfd + 1, ...)`: the first argument is a **count**, so `+1`. Loops use `<= maxfd`.
- TCP is a **stream**, not messages: one `recv` can bring half a line or several lines. That is why each client has its own buffer.
- `wfds` in `send_all` keeps a client that never reads from **blocking the whole server**.

---

## 4. Silent mistakes (they compile but fail)

| If you forget… | What happens |
|---|---|
| `rfds = wfds = all` | `all` gets corrupted after the first `select`; clients "disappear" |
| `continue` after the accept block | falls into `recv(sockfd)` → fails → **closes the listening socket** |
| `lens[c] = 0` | a reused fd inherits the previous client's half line |
| `FD_SET(c, &all)` | client connects but is never heard |
| `if (c > maxfd) maxfd = c` | new clients are never scanned |
| `n <= 0` (writing `n < 0`) | disconnects never detected; 100 % CPU loop |
| `sizeof(rbuf)` (writing `strlen(rbuf)`) | reads 0 bytes, then overflows |
| `FD_CLR` / `close` | fd leak; `select` errors in a loop |
| `lines[fd][lens[fd]] = 0` | `%s` prints garbage from the previous line |
| `lens[fd] = 0` after sending | messages pile up |
| `<=` in `send_all` | the client with the highest fd never receives anything |
| `FD_ISSET(fd, &wfds)` | works in simple tests, **freezes** with a lazy client |
| `fd != except` | the author receives their own echo |
| `wbuf` bigger than `lines` | crash on long lines |

Most of these live in the **accept block** and at the **end of the line**. Re-read those two spots before submitting.

---

## 5. Testing with `nc`

```bash
gcc -Wall -Wextra -Werror mini_serv.c -o mini_serv
./mini_serv 8081                  # terminal 1 (prints nothing, by design)
nc -v 127.0.0.1 8081              # terminals 2, 3, 4 = clients A, B, C (ids 0, 1, 2)
```

| Test | How | Expected |
|---|---|---|
| Arrival | open A, then B | A sees `server: client 1 just arrived` (you never see your own arrival) |
| Message | type `hi` + Enter in B | A and C see `client 1: hi`; B sees nothing |
| Fragmented line | in B type `ol`, press **Ctrl+D**, then `a` + Enter | others see **one** line: `client 1: ola` |
| Several lines at once | `printf 'a\nb\nc\n' \| nc -N 127.0.0.1 8081` | 3 separate messages |
| Long line | `python3 -c "print('x'*50000)" \| nc -N 127.0.0.1 8081` | one full message, no crash |
| Leave | Ctrl+C in B | others see `server: client 1 just left` |
| Lazy client | **Ctrl+Z** in A, then `yes spam \| nc 127.0.0.1 8081` | server keeps answering C (then `fg` + Ctrl+C in A) |

Tips:
- To see all terminals at once, use `tmux` (`Ctrl+b %` / `Ctrl+b "` to split).
- `-N` (OpenBSD `nc`, default on Debian/Ubuntu) closes the socket on EOF; with `netcat-traditional` use `-q 1`.
- Don't use `nc -C` (sends `\r\n`).
- Check fd leaks: `ls -l /proc/$(pgrep mini_serv)/fd`.
- `Fatal error` at startup = port in use (`ss -ltnp | grep 8081`). After killing the server with clients connected, `bind` may fail for ~60 s (`TIME_WAIT`, no `SO_REUSEADDR`): just use another port.

---

## 6. Training routine

1. Write the whole file from scratch (blank file, no peeking).
2. Compile with `-Wall -Wextra -Werror`.
3. Run 3 tests: arrival, fragmented line (Ctrl+D), leave.
4. `diff` against the reference and note what you missed.

Repeat until you get 3 clean runs in a row.

---

## References

- `man 2 select`, `man 2 recv`, `man 2 accept`
- `man 7 ip` (`sockaddr_in`), `man 3 htons`
