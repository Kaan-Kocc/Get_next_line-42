*This project has been created as part of the 42 curriculum by kkoc.*

# get_next_line

## Description

`get_next_line` reads a file descriptor one line at a time. Each call returns the next line, including the terminating `\n` when there is one, and returns `NULL` when there is nothing left to read or an error occurs. It works on regular files and on the standard input.

The project practises:

- static variables that keep the unread part of the buffer between calls
- reading with `read()` in chunks of `BUFFER_SIZE` bytes
- dynamic memory management without leaks

The bonus version uses a single static array, so it can read from several file descriptors in turn without mixing up their lines.

### Files

| File | Content |
|---|---|
| `get_next_line.c` | The `get_next_line` function |
| `get_next_line_utils.c` | Helper functions |
| `get_next_line.h` | Prototypes, `BUFFER_SIZE` and `LINE_END` |
| `get_next_line_bonus.c` | Bonus: several file descriptors at once |
| `get_next_line_utils_bonus.c` | Bonus helper functions |
| `get_next_line_bonus.h` | Bonus prototypes, `BUFFER_SIZE`, `FD_MAX` and `LINE_END` |

## Instructions

There is no library to build: compile the files together with your own `main.c`. `BUFFER_SIZE` defaults to 42 when it is not given.

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Bonus:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

Example `main.c`:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int   fd;
    char  *line;

    fd = open("file.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

### Changing the line delimiter

Lines end at `LINE_END`, which is `'\n'` by default. To split on another character, change the one line in `get_next_line.h` (and `get_next_line_bonus.h`):

```c
#  define LINE_END 'a'
```

or set it at compile time without touching the code:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 -D LINE_END="'a'" get_next_line.c get_next_line_utils.c main.c
```

## Algorithm

`get_next_line` keeps one static string, the *stash*, that holds what has been read from the file but not yet returned.

1. **Read until a line is complete.** While the stash does not contain `LINE_END` and `read()` has not reached the end of the file, read `BUFFER_SIZE` bytes into a temporary buffer and append them to the stash. Reading stops as soon as one line is complete, so the function never reads the whole file at once.
2. **Extract the line.** Copy the stash up to and including the first `LINE_END` (or up to the end if the file has no final delimiter). This copy is the returned line.
3. **Keep the rest.** Replace the stash with whatever follows that `LINE_END`, so the next call starts from there. When nothing is left, the stash is freed and set to `NULL`.

When `read()` fails, or when the stash is empty at the end of the file, the stash is freed and `NULL` is returned, so no memory is left behind.

**Why this approach.** A static stash is the simplest way to remember leftover bytes between calls, since `read()` will usually return more than one line or only part of one. Appending chunk by chunk works for any `BUFFER_SIZE`: with 1 it reads byte by byte, and with 10000000 a single read can hold many lines that are then handed out one per call. The temporary buffer is allocated with `malloc` instead of on the stack so that a very large `BUFFER_SIZE` cannot overflow the stack.

**Bonus.** The stash becomes a static array of `FD_MAX` strings indexed by the file descriptor (one static variable in total). Each descriptor keeps its own leftover bytes, so calls on fd 3, 4 and 5 can be mixed freely.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [Static variables in C](https://en.cppreference.com/w/c/language/storage_duration)
- [File descriptors](https://en.wikipedia.org/wiki/File_descriptor)
