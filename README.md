_This project has been created as part of the 42 curriculum by crmatas-_

## About

`get_next_line` is a project from the 42 curriculum whose objective is to create a function capable of reading a file descriptor line by line.

The function must return one line at a time each time it is called, handling buffering internally and preserving unread content between calls using static memory.

This project introduces important low-level programming concepts such as:

* File descriptors
* Static variables
* Dynamic memory allocation
* Buffer management
* Reading from files using `read()`
* String manipulation
* Memory leak prevention

---

# Prototype

```c
char *get_next_line(int fd);
```

---

# How it works

`get_next_line()` reads from a file descriptor until it encounters:

* a newline character (`\n`)
* or the end of the file (EOF)

The function stores partial reads inside a static buffer called `stash`, allowing the program to continue reading correctly between calls.

---

# Project Structure

```bash
.
├── get_next_line.c
├── get_next_line_utils.c
├── get_next_line.h
└── README.md
```

---

# Compilation

Compile with:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 *.c
```

You can change `BUFFER_SIZE` to test different behaviors:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 *.c
```

---

#  Usage

Example `main.c`:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);

	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

---

## Static Variables

```c
static char *stash;
```

A static variable preserves its value between function calls, making it possible to store leftover content from previous reads.

---

## File Descriptors

A file descriptor (`fd`) is an integer used by the operating system to identify an open file.

Common descriptors:

| FD | Meaning |
| -- | ------- |
| 0  | stdin   |
| 1  | stdout  |
| 2  | stderr  |

---

## read()

The `read()` function reads bytes from a file descriptor into a buffer.

```c
read(fd, buffer, BUFFER_SIZE);
```

Returns:

* number of bytes read
* `0` on EOF
* `-1` on error

---

## Buffering

Because files may be larger than the buffer size, the function reads incrementally and concatenates partial data until a full line is found.

---

# Main Challenges

* Managing memory correctly
* Avoiding leaks
* Handling EOF correctly
* Supporting different BUFFER_SIZE values
* Preserving unread data
* Splitting lines correctly
* Handling invalid file descriptors

---

# Edge Cases Tested

* Empty files
* Files ending without `\n`
* Very large lines
* BUFFER_SIZE = 1
* BUFFER_SIZE > file size
* Multiple consecutive newlines
* Invalid file descriptors

---

# Mandatory Requirements

The project must:

* Return one line at a time
* Work with any valid file descriptor
* Handle any BUFFER_SIZE value greater than 0
* Use only allowed functions:

  * `read`
  * `malloc`
  * `free`
* Be leak-free
* Compile with:

  * `-Wall -Wextra -Werror`

---

# Bonus

Bonus requirements include:

* Handling multiple file descriptors simultaneously
* Maintaining independent static buffers for each fd

Example:

```c
static char *stash[1024];
```

---

#  Usage

Example `main_bonus.c`:

```c

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include "get_next_line.h"


int main(void)
{
	char	*line;
	int		fd1;
	int		fd2;
	int 	fd3;
	int		i;
	
	fd1 = open("text.txt", O_RDONLY);
	fd2 = open("text2.txt", O_RDONLY);
	fd3 = open("text3.txt", O_RDONLY);
	i = 1;
	while (i < 7)
	{
		line = get_next_line(fd1);
		if (line)
		{
			printf("%s\n", line);
		}
		printf("%s\n", line);
		free(line);
		line = get_next_line(fd2);
		printf("line [%02d]: %s\n", i, line);
		free(line);
		line = get_next_line(fd3);
		printf("line [%02d]: %s\n", i, line);
		free(line);
		i++;
	}
	close(fd1);
	close(fd2);
	close(fd3);
}
```
#  Resources

https://www.it.uc3m.es/pbasanta/asng/PRJ/Description/ASStyleGuide_es.html 

## File Descriptors & read()

* Linux manual for `read()`:
  https://man7.org/linux/man-pages/man2/read.2.html

* File descriptors explained:
  https://www.geeksforgeeks.org/input-output-system-calls-c-create-open-close-read-write/

---

## Static Variables

* Static variables in C:
  https://www.geeksforgeeks.org/static-variables-in-c/

---

## Dynamic Memory

* malloc & free:
  https://man7.org/linux/man-pages/man3/malloc.3.html

---

## String Manipulation

* C string handling:
  https://cplusplus.com/reference/cstring/

---

# Memory Management

Every returned line must be freed after use:

```c
free(line);
```

Failure to do so causes memory leaks.

You can check leaks using:

```bash
valgrind ./a.out
```

---
