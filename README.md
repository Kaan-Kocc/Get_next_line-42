*This project has been created as part of the 42 curriculum by kkoc.*

<p align="center">
  <img src="assets/logo.png" alt="get_next_line logo" width="320">
</p>

# Get Next Line

## Description

Get Next Line is a project that I created as part of the 42 curriculum. The main goal of the project is to write a function that reads a file line by line and returns one line each time the function is called.

The function reads from a given file descriptor and returns the next line, including the newline character (`\n`) if it exists.

The project helped me practice file descriptors, memory allocation, pointers, static variables and file reading operations.

The main function prototype is:

```c
char *get_next_line(int fd);
```

The function returns `NULL` when there is nothing left to read or when an error occurs.

---

## Algorithm

The main idea of Get Next Line is to read data in small chunks and store the remaining content between function calls.

I used a static variable to keep the data that has been read but has not yet been returned. This allows the function to continue from where it stopped during the next call.

The algorithm works as follows:

1. **Reading:** The `read()` function reads a number of bytes determined by `BUFFER_SIZE` from the given file descriptor.

2. **Storing:** The data read from the file is added to a static variable. This variable keeps its value between function calls.

3. **Checking for a newline:** The function checks whether the stored data contains a newline character (`\n`). If not, it continues reading until a newline is found or the end of the file is reached.

4. **Extracting a line:** When a newline is found, the function extracts the first complete line and returns it.

5. **Keeping the remaining data:** After returning a line, the remaining content is kept in the static variable for the next function call.

6. **End of file:** If the end of the file is reached and there is still data remaining, that data is returned as the final line. If there is no remaining data, the function returns `NULL`.

### Why I Chose This Algorithm

I used this algorithm because it allows the file to be read line by line without loading the entire file into memory.

Using a static variable makes it possible to preserve unread data between function calls. Reading data in chunks with `BUFFER_SIZE` also makes the function work with different buffer sizes.

---

## Functions

| Function | Description |
| -------- | ----------- |
| `get_next_line` | Reads from a file descriptor and returns the next line. |
| `read` | Reads data from a file descriptor. |
| `malloc` | Allocates memory dynamically. |
| `free` | Releases dynamically allocated memory. |

The project also uses helper functions to manage strings and memory:

| Function | Description |
| -------- | ----------- |
| `ft_strlen` | Calculates the length of a string. |
| `ft_strjoin` | Joins two strings together. |
| `ft_strchr` | Searches for a character in a string. |
| `ft_substr` | Creates a substring from a given string. |

---

## Compilation

The project can be compiled using `cc` with the following flags:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

`BUFFER_SIZE` determines how many bytes are read in each `read()` call.

It can be changed during compilation. For example:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c
```

---

## Instructions

To use Get Next Line in another C project, include the header:

```c
#include "get_next_line.h"
```

Then compile your program together with the Get Next Line source files:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
```

To read a file, use the function with a file descriptor:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }

    close(fd);
    return (0);
}
```

## Resources

I used the 42 Get Next Line subject, `man` pages and C documentation while working on the project.

Some of the functions can be checked with commands such as:

```bash
man read
man open
man close
man malloc
man free
```

I also used the following resources:

- [Linux Manual - read()](https://man7.org/linux/man-pages/man2/read.2.html)
- [Linux Manual - malloc()](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [C Documentation - Static Variables](https://en.cppreference.com/w/c/language/storage_duration.html)

## AI USAGE

I used AI tools as an additional resource during development, mainly to understand the Get Next Line algorithm, learn how static variables work, organize the project documentation, and understand file reading and memory management concepts. The implementation was reviewed and tested by me to make sure I understood how it worked and that it followed the requirements of the Get Next Line project.