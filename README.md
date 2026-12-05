# get_next_line

This project has been created as part of the 42 curriculum by kkoc.

## Description

`get_next_line` reads a file descriptor one line at a time. Each call returns the next line, including the terminating `\n` when there is one, and returns `NULL` when there is nothing left to read or an error occurs.

The project practises:

- static variables that keep the unread part of the buffer between calls
- reading with `read()` in chunks of `BUFFER_SIZE` bytes
- dynamic memory management without leaks

## Files

| File | Content |
|---|---|
| `get_next_line.c` | The `get_next_line` function |
| `get_next_line_utils.c` | Helper functions |
| `get_next_line.h` | Prototypes and `BUFFER_SIZE` |

## Usage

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

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```
