*This project has been created as part of the 42 curriculum by edevinas.*

# get_next_line

## Description

`get_next_line(int fd)` returns the next line read from a file descriptor, one
line per call. The line includes its terminating `\n`, except for the last line
of a file that does not end with one. It works on regular files as well as on
standard input.

The project teaches how static variables keep a state between calls, and how to
manage heap memory without leaks or double frees. The size of the chunks read
with `read` is set at compile time with `BUFFER_SIZE`.

### Behavior

| Situation | Return value |
|---|---|
| A line is available | The line, with its terminating `\n` |
| Last line of a file that does not end with `\n` | The line, without `\n` |
| Nothing left to read | `NULL` |
| Invalid `fd`, `BUFFER_SIZE <= 0`, `read` error, allocation failure | `NULL` |

Allowed external functions: `read`, `malloc`, `free`. The libft, `lseek` and
global variables are forbidden.

### Project structure

```
.
├── get_next_line.c         			# get_next_line and its static helper functions
├── get_next_line_utils.c   			# string helper functions
├── get_next_line.h         			# prototypes and default BUFFER_SIZE
├── get_next_line_bonus.c				# get_next_line and its static helper functions
├── get_next_line_utils_bonus.c			# string helper functions for bonus
├── get_next_line_bonus.h				# prototypes and default BUFFER_SIZE and FD_LIMIT for bonus
└── README.md
```

## Instructions

### Compilation

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Without the flag, the default value defined in `get_next_line.h` is 42.
`main.c` is a test program that is not part of the submission: it calls
`get_next_line` in a loop until it returns `NULL`, and frees each line.

### Testing

The output was compared byte for byte with the source files for
`BUFFER_SIZE` = 1, 3, 42, 9999 and 10000000, on files with and without a final
`\n`, empty files, files with only newlines, very long lines, standard input,
and a directory (a failing `read`). The tests were run with AddressSanitizer
and with Tripouille's tester. See the known limitation in the Algorithm
section.

### Norm check

```sh
norminette get_next_line.c get_next_line_utils.c get_next_line.h
```

## Algorithm

### State kept between calls

`get_next_line` owns a single `static char *`, called the rest: the characters
already read from the file descriptor but not yet returned. A local variable is
destroyed when the function returns, so everything read after a newline would
be lost. A static variable lives for the whole program and is zero-initialized,
so the rest is `NULL` on the first call.

It is declared only inside `get_next_line`: it is not a global variable, which
the subject forbids. The helper functions receive the rest as a parameter and
return the new one, which `get_next_line` stores back. A `static` in each helper
would create several independent copies that never see each other.

### What one call does

1. **Check the arguments**: `fd < 0` or `BUFFER_SIZE <= 0` returns `NULL`.
2. **Read** (`fill_stash`): read chunks of at most `BUFFER_SIZE` bytes and append
   them to the rest, until the rest contains a `\n` or `read` returns 0.
3. **Extract** (`extract_line`): copy the rest from its start up to and
   including the first `\n`, or the whole rest if there is none. An empty rest
   means end of file and gives `NULL`, which tells it apart from an empty line
   (a lone `\n`).
4. **Update** (`update_stash`): the new rest is what follows the newline. If
   there was no newline, it was the last line: the rest is freed and becomes
   `NULL`.
5. **Return** the line. If no line could be extracted (end of file, read error,
   allocation failure), the rest is freed and reset to `NULL`, then `NULL` is
   returned.

### Why reading stops at the first newline

The subject asks to read as little as possible and not to read the whole file.
The condition of the reading loop is `bytes > 0 && my_strchr(rest, '\n') == NULL`,
and it is tested before each `read`. If the rest already holds a newline,
because the previous call read more than one line, the loop does not run and no
`read` is made. Otherwise the loop stops as soon as a newline has arrived, or
when `read` returns 0 (end of file).

### Memory ownership

Every function that replaces a string frees the old one, so the caller only has
to store the result:

- `my_strjoin` always frees its first argument, even when its own `malloc` fails.
- `update_stash` frees the rest it receives and returns the new one.
- `extract_line` never frees: the rest still belongs to `get_next_line`.
- `fill_stash` frees its buffer on every exit. On a `read` error it also frees
  the rest. When `my_strjoin` fails, the rest is already freed, so only the
  buffer is freed there (freeing it again would be a double free).
- `get_next_line` frees the rest and resets it to `NULL` when no line can be
  returned, so a call made after the end of the file is safe.

### Cost and known limitation

Appending a chunk to the rest allocates a new string and copies the whole rest
into it. For a line of `L` characters read `BUFFER_SIZE` bytes at a time, that
is `L / BUFFER_SIZE` reads, each copying up to `L` bytes (and scanning the rest
again for a newline): the cost grows like `L² / BUFFER_SIZE`.

| File (one line, no newline) | `BUFFER_SIZE=1` | `BUFFER_SIZE=42` |
|---|---|---|
| 50,000 characters | 5.43 s | 0.131 s |
| 100,000 characters | 21.58 s | 0.519 s |

Doubling the line multiplies the time by about 4, which shows the quadratic
growth. The ratio between the two columns is about 42, the number of reads that
disappear. Tripouille's tester gives 218 passed out of 220, with no wrong
result. The two remaining tests time out on very long lines
(`big_line_no_nl` and `big_line_with_nl`) with `BUFFER_SIZE=1` only.

I kept this design because it is simple and correct on every case tested. A
linear design would keep the rest in a buffer whose capacity doubles when it is
full (so it is copied rarely), let `read` write directly after the data already
stored, and search for the newline only in the bytes just read.

## Technical choices

- **Heap buffer**: the read buffer is allocated with `malloc` (`BUFFER_SIZE + 1`
  bytes), not declared as a local array. A local array lives on the stack,
  which is only a few megabytes, so `BUFFER_SIZE=10000000` would overflow it.
  The extra byte holds the `'\0'` that `read` does not write.
- **Static helpers**: `free_both`, `fill_stash`, `extract_line` and
  `update_stash` are `static`, so `get_next_line` is the only function exported
  by `get_next_line.c`. Each function does one thing, which keeps them under 25
  lines and each file under 5 functions, as the Norm requires.
- **Invalid arguments**: `fd < 0` and `BUFFER_SIZE <= 0` return `NULL` before any
  allocation. A valid number that is not open makes `read` return -1, which
  follows the error path.
- **Last line without newline**: `extract_line` returns the whole rest, and
  `update_stash` frees it and sets it to `NULL`, so the next call returns `NULL`.
- **Empty rest means end of file**: `extract_line` returns `NULL` on an empty
  rest. A lone `\n` is a non-empty rest and gives an empty line.
- **Helpers that consume their input**: `my_strjoin` and `update_stash` free what
  they replace, so the callers have no `free` to forget.
- **Reset after free**: the static pointer is set to `NULL` after being freed,
  so a call after the end of the file does not use a dangling pointer.
- **No libft**: the subject forbids it, so the string helpers are written in
  `get_next_line_utils.c` under the `my_` prefix.

## Bonus

`get_next_line_bonus.c`, `get_next_line_utils_bonus.c` and
`get_next_line_bonus.h` handle several file descriptors at once with a single
static variable: an array of `FD_LIMIT` (1024) pointers holding one rest per
file descriptor, indexed by `fd`. Calls on different descriptors can be
interleaved without losing the reading state of any of them. The helper
functions are identical to the mandatory part.

Known limit: a descriptor greater than or equal to `FD_LIMIT` returns `NULL`,
because the array has a fixed size.

## Resources

### References

- `man 2 read`, `man 3 malloc`, `man 3 free`
- Kernighan & Ritchie, *The C Programming Language*, 2nd ed., chapter 4
  (static variables)
- The 42 `get_next_line` subject

### Use of AI

AI (Claude) was used as a tutor during this project. It was used for:

- **Explaining concepts**: static variables, what `read` returns, heap versus
  stack for the buffer and why it matters for `BUFFER_SIZE=10000000`, `const`
  and casts.
- **Planning**: splitting the project into steps and giving step-by-step
  pseudocode for each function, which I then translated into C.
- **Reviewing my code**: pointing out bugs in code I had written (the header
  guard and the `BUFFER_SIZE` default, the index used to test an empty rest, the
  loops of `my_substr` and `my_strjoin`, the static pointer not reset after a
  free), so that I could fix them.
- **Understanding tool output**: `norminette`, AddressSanitizer and Tripouille's
  tester, including the diagnosis of the quadratic cost with `BUFFER_SIZE=1`.
- **Code given directly**: the final shorter version of `my_substr`, the test
  program `main.c` and the test commands. `main.c` is not part of the
  submission.
- **This README**: it was written with AI and reviewed by me.

I wrote the other functions of the project myself, following the plans above and
fixing the bugs the reviews found. I can explain every function and every line
of the project.
