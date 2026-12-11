*This project has been created as part of the 42 curriculum by ourhoutt.*

# Get Next Line

## Description

Get Next Line is a 42 School project written in C. Its goal is to create
a function that reads from a file descriptor and returns one line at a
time.

The function is:

``` c
char *get_next_line(int fd);
```

Each call returns the next line, including the newline character (`\n`)
when one is present. When there is nothing left to read, or when an
error occurs, the function returns `NULL`.

The project focuses on file descriptors, the `read()` system call,
dynamic memory allocation, string manipulation, and preserving data
between function calls.

## Instructions

### Compilation

Compile the source files together with your program. For example:

``` bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    main.c get_next_line.c get_next_line_utils.c -o gnl
```

`BUFFER_SIZE` controls how many bytes are requested from `read()` on
each call. You can change it when compiling:

``` bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 \
    main.c get_next_line.c get_next_line_utils.c -o gnl
```

If `BUFFER_SIZE` is not defined by the compiler, the header provides a
default value.

### Using the function

Include the project header in the source file that uses the function:

``` c
#include "get_next_line.h"
```

Call `get_next_line()` repeatedly with a valid file descriptor:

``` c
char *line;

line = get_next_line(fd);
while (line != NULL)
{
    /* Process the line. */
    free(line);
    line = get_next_line(fd);
}
```

The returned line is dynamically allocated, so the caller must free it
after use. The file descriptor should be opened before calling the
function and closed by the caller when it is no longer needed.

For the bonus part, use the bonus source and header files supplied in
the repository when compiling. The bonus implementation is intended to
maintain separate reading state for different file descriptors.

## Algorithm

The implementation uses a persistent **stash** to keep data that has
been read but has not yet been returned to the caller.

1.  **Validate the input.** Check that the file descriptor is valid and
    that `BUFFER_SIZE` is positive.
2.  **Allocate a temporary buffer.** Allocate `BUFFER_SIZE + 1` bytes so
    that the bytes read can be followed by a null terminator.
3.  **Read until a line is available.** Call
    `read(fd, buffer, BUFFER_SIZE)`. After each successful read, add a
    null terminator and append the new bytes to the stash. Stop reading
    when the stash contains a newline or when `read()` reaches
    end-of-file.
4.  **Extract the next line.** Find the first newline in the stash. Copy
    the characters up to and including that newline into a newly
    allocated string. If no newline exists at end-of-file, return the
    remaining characters as the final line.
5.  **Preserve unread data.** Remove the returned line from the stash.
    Keep any characters after the newline so that the next call can
    return them.
6.  **Handle the end of input.** If the stash is empty after reading,
    return `NULL`. Temporary buffers and strings that are no longer
    needed must be freed.

### Why this algorithm?

`read()` does not know about lines; it reads a number of bytes from the
current position of a file descriptor. A single read may contain part of
a line, exactly one line, or several lines. Therefore, the function
needs to store data between calls.

The stash solves this problem: it accumulates chunks until a complete
line is available, while retaining any extra characters for the next
call. This avoids losing data when a read contains more than one line
and avoids using `lseek()` to move backwards in the file. The amount
read at a time is controlled by `BUFFER_SIZE`.

For the bonus part, the same approach is used with a separate stash for
each supported file descriptor. This allows calls using different file
descriptors to keep their unread data independent.

## Resources

-   `read(2)` --- Linux manual page:
    https://man7.org/linux/man-pages/man2/read.2.html
-   `open(2)` --- Linux manual page:
    https://man7.org/linux/man-pages/man2/open.2.html
-   `close(2)` --- Linux manual page:
    https://man7.org/linux/man-pages/man2/close.2.html
-   `malloc(3)` and `free(3)` --- Linux manual page:
    https://man7.org/linux/man-pages/man3/malloc.3.html
-   42 School subject and project guidelines for Get Next Line.

### Use of AI

AI assistance was used as a learning and debugging aid during
the project. It helped explain file descriptors and the `read()` system
call, clarify the purpose of a persistent stash and the line-extraction
process, review selected code sections, identify possible
memory-management and logic errors.

AI-generated explanations and suggestions were treated as support
material. The project code, implementation choices, testing, and final
verification remain my own responsibility.
