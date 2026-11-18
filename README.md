*This project has been created as part of the 42 curriculum by davinguy.*

# get_next_line

## Description

`get_next_line` is a function that reads from a file descriptor and returns one line at a time. A line ends with `\n`, or at the end of the input if there is no final `\n`. The function takes an `fd` (file descriptor) parameter to decide which file or input source to read from.

In this project, I learned new concepts such as I/O (input/output), especially how data is transferred between a program and a file using `read()`. Static variables were also new to me. They allow me to keep data between function calls instead of recreating it each time.

## Instructions

### How to use `get_next_line`

Include `get_next_line.h` in your C program. Create a `test.txt` file with some text and open it using `open()` with the `O_RDONLY` flag.

Pass the returned file descriptor to `get_next_line()`. Each call returns the next line from the file, including the `\n` if there is one. When there is nothing left to read, or if a read error occurs, the function returns `NULL`.

For example, create a separate `main.c` for testing:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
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

Compile and run it with:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o test
./test
```

`BUFFER_SIZE` controls how many bytes `read()` can read at once. You can change the value to test different buffer sizes. The subject also requires compilation without the `-D BUFFER_SIZE` flag, so the code needs to provide a default value.

## Algorithm and Data Structure

My basic idea is still the same: **read data, return one line, and keep the unread rest for the next call**. However, I changed how I store that rest after learning more about stack, heap, and static storage.

### How it works now

I use two separate areas of memory:

- `static char rest[BUFFER_SIZE]` holds the characters **after the first `\n`** that were already read but not yet returned. Its contents survive between calls to `get_next_line()`.
- A dynamically allocated `str` collects the current line. It starts as a heap-allocated copy of `rest`, grows through `ft_strjoin()` when more bytes are read, and is freed or transferred to the caller as appropriate.

On each call, I first check whether the saved rest already contains a complete line. If so, I can return it without another `read()`. Otherwise, I read more chunks into a temporary heap-allocated buffer and append each **whole chunk** to `str` until I encounter `\n` or reach EOF.

If I find `\n`, I create a separate line containing the newline, save any characters after it in `rest`, and free the temporary `str`. If EOF is reached without a final newline, the remaining dynamically allocated `str` becomes the last returned line. An empty string at EOF results in `NULL`.

### Why I switched from a static pointer to a static array

My earlier design kept the unread rest in heap-allocated memory referenced by a static pointer:

```c
static char *rest;
```

The pointer itself survives between calls, but its allocated characters still live on the **heap**. If a call returned a line with unread characters left and the caller never called `get_next_line()` again, I would have no later opportunity to free that rest. Valgrind could report the allocation as `still reachable`. This is **not the same as `definitely lost`**, because the pointer is still accessible, but I wanted to avoid keeping that heap allocation until program exit.

I also considered a regular local array:

```c
char rest[BUFFER_SIZE];
```

A local array of this kind generally uses **stack** storage. With a very large `BUFFER_SIZE` (for example, around 10 MB), this can exceed the available stack space and cause a stack overflow.

I therefore chose:

```c
static char rest[BUFFER_SIZE];
```

Here, **the characters themselves have static storage duration**. The array exists for the lifetime of the program, rather than being allocated on the stack or with `malloc()`. It does not need `free()`. Even if the caller stops after one line, the rest does not leave behind a heap allocation.

This works because `rest` only holds the unread suffix of **one read chunk**, not an arbitrarily long line. When a chunk of `BUFFER_SIZE` bytes contains a newline, at most `BUFFER_SIZE - 1` bytes can follow that newline, leaving room for the terminating `\0` inside `rest[BUFFER_SIZE]`. Longer lines are accumulated separately in the dynamically allocated `str`.

### Trade-offs

Neither approach is free of costs:

- **Local array (stack):** no manual cleanup, but a very large array risks exhausting stack space.
- **Heap allocation (`malloc`):** flexible size, but the owner must free it at the right time. A static pointer does not automatically manage that memory.
- **Static array:** no stack overflow from this array and no heap allocation for the persistent rest, but `BUFFER_SIZE` bytes remain reserved for the program's lifetime, even when the actual rest is short. Extremely large values can still consume substantial memory.

I kept the temporary **read buffer on the heap** and free it within each call. The static array is only for the persistent rest. Other dynamically allocated strings still require correct cleanup, and the caller must `free()` each returned line.

I chose this design because it makes the lifetime and ownership of the unread rest explicit. I tested the idea by tracing what gets returned, what remains, and what happens when there is no next call.

## Testing

I tested different input cases, including a single line, a line without a final `\n`, and whether the function returned `NULL` when there was nothing left to read. I also changed `BUFFER_SIZE` to see how the function behaved when reading the same file in different-sized chunks.

## Resources

- [Basic Input and Output in C — GeeksforGeeks](https://www.geeksforgeeks.org/c/basic-input-and-output-in-c/)
- [I/O Functions in C Programming — Medium](https://medium.com/@danielmbedobe/i-o-functions-in-c-programming-28efc765e1e7)
- [`read(2)` — Linux manual page](https://man7.org/linux/man-pages/man2/read.2.html)
- [`open(2)` — Linux manual page](https://man7.org/linux/man-pages/man2/open.2.html)

### AI Usage

I used ChatGPT mainly to help me find blind spots in my tests. I was already testing the function myself, but I realized that testing a few buffer sizes, like 5, 10, 100, and 1000, doesn't guarantee that everything works. A different value, like 48, could still reveal a bug. I can't realistically test every possible combination of buffer size and input by hand, so I used ChatGPT to suggest cases I might have missed.

I also used ChatGPT to discuss the trade-offs between stack, heap, and static storage, review memory ownership and cleanup paths, and examine possible changes to my function structure. It helped me understand why `still reachable` can occur with a heap-allocated static pointer and how a static array changes that trade-off.

I used these explanations, reviews, and suggested code patterns while working on the implementation. I remain responsible for understanding the design, checking it against the subject, and testing the final code.
