*This project has been created as part of the 42 curriculum by gucakmak.*

# get_next_line

## Description

`get_next_line` is a C function that reads a file descriptor **one line at a time**.
Each call returns the next line, including the terminating `\n` (except for the last
line of a file that does not end with `\n`). When there is nothing left to read, or an
error occurs, it returns `NULL`.

```c
char	*get_next_line(int fd);
```

The main goal of the project is to learn how **static variables** work in C: the
function has to remember data between calls without using global variables.

It works with regular files, the standard input, and any other readable file descriptor.
Only the mandatory part is implemented (no bonus).

## Instructions

### Files

`get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h`

### Compilation

The project has no `main`. Write your own test program and compile it together with
the source files:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

`-D BUFFER_SIZE=n` sets how many bytes `read()` reads at a time. If it is not given,
the default value defined in `get_next_line.h` is `42`.

### Usage example

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	if (fd == -1)
		return (1);
	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Every returned line is allocated with `malloc`, so the caller must `free` it.

## Algorithm

### Idea

`read()` does not know about lines: it returns blocks of `BUFFER_SIZE` bytes. A block
can contain part of a line, exactly one line, or several lines. So the function needs a
place to keep the bytes that were read but not returned yet. This place is a
**static pointer** called `stash`, declared inside `get_next_line`. It keeps its value
between calls (it is `NULL` before the first call). `stash` is only a pointer: the text
itself lives on the heap, allocated by `malloc`.

### Functions

| Function | Role |
|----------|------|
| `get_next_line` | Entry point. Owns the static `stash` and calls the three steps below in order. |
| `gnl_read` | Reads from `fd` into a heap buffer and appends to `stash` until `stash` contains `\n` or `read()` returns `0`. |
| `gnl_first_part` | Copies the first line of `stash` (up to and including `\n`, or the whole `stash` if there is no `\n`) into a new string. |
| `gnl_second_part` | Builds the new `stash`: what remains after the line that was just extracted. |
| `ft_strlen`, `ft_strchr`, `cpy_str`, `ft_strjoin`, `ft_free` | Helpers in `get_next_line_utils.c`. They accept `NULL` safely where needed. |

### Steps

Each call to `get_next_line(fd)` does the following:

1. **Check the input.** If `fd < 0` or `BUFFER_SIZE <= 0`, return `NULL`.

2. **Fill `stash`** (`gnl_read`). While `stash` has no `\n` and the last `read()` returned
   more than `0`: read up to `BUFFER_SIZE` bytes into a heap buffer of `BUFFER_SIZE + 1`
   bytes, put `'\0'` after the bytes that were read, and join the buffer to the end of
   `stash` with `ft_strjoin`. If `stash` already contains a `\n` from a previous call,
   no `read()` is done. If `read()` returns `-1`, or a `malloc` fails, everything is
   freed and the function returns `NULL`.

3. **Check for end of data.** If `stash` is `NULL` or empty, there is nothing left:
   `stash` is freed and set to `NULL`, and `NULL` is returned.

4. **Extract the line** (`gnl_first_part`). The first line is copied into a new string.

5. **Update `stash`** (`gnl_second_part`). The text after the line is copied into a new
   string that becomes the new `stash`. If nothing remains, `stash` becomes `NULL`.

6. **Return the line.**

### Memory ownership rule

`ft_strjoin` and `gnl_second_part` free their first argument (the old `stash`) on
every exit path: success, `malloc` failure, or empty result. The caller only assigns
the returned value to `stash`, so there is exactly one owner of the old memory at any time.

If `malloc` fails inside `gnl_second_part`, the function returns `NULL` and the text
after the line would be lost silently. `get_next_line` detects this case: it computes
how many characters should remain **before** calling `gnl_second_part`, and if the new
`stash` is `NULL` while characters were expected, it frees the line and returns `NULL`.

### Why this approach

- **It reads as little as possible.** Reading stops as soon as one full line is
  available. The whole file is never read in advance.
- **It works with any `BUFFER_SIZE`.** The buffer is allocated on the **heap** with
  `malloc`, not declared as a local array on the stack. A local array of 10,000,000
  bytes would exceed the usual stack limit (8 MB) and crash. With `BUFFER_SIZE=1`
  the function calls `read()` once per character: slow, but correct. With a very large
  `BUFFER_SIZE`, one `read()` can return many lines: the extra lines stay in `stash`.
- **It works with any line length.** `stash` grows with `ft_strjoin`, so there is no
  fixed maximum line length.
- **The three jobs are separated** (fill, extract, update), so each function is short
  and can be reasoned about on its own.
- **No memory leaks** when the file is read until the end: every `malloc` has a matching
  `free`, including on error paths.

### Limits

- If the caller stops calling `get_next_line` before the end of the file, the data in
  `stash` is not freed.
- There is a single static `stash`: reading from several file descriptors in turn
  would mix their data (this is what the bonus part solves; it is not implemented here).
- As stated in the subject, the behavior is undefined when reading a binary file, or
  when the file is modified between two calls.

### Resources

- `man 2 read`: return values of `read()` (`0` at end of file, `-1` on error)
- `man 3 malloc`, `man 3 free`: dynamic memory, and the fact that `free(NULL)` does nothing
- [Valgrind Quick Start Guide](https://valgrind.org/docs/manual/quick-start.html): checking for memory leaks and invalid memory access
- [cppreference: Storage-class specifiers](https://en.cppreference.com/w/c/language/storage_duration): `static` and storage duration in C

### AI Usage

- **Explanations:** static variables, stack vs heap memory, pointers to pointers
  (`char **`), the return values of `read()`, and why a freed pointer should be set
  to `NULL`.
- **Review and testing:** finding problems in the code (for example, the first bonus
  version still used a single `stored`), testing with different `BUFFER_SIZE` values
  and different file descriptors (files, standard input, pipes, invalid fds), and
  reading Valgrind output.
- **This README:** drafted with AI, then reviewed and edited by me.