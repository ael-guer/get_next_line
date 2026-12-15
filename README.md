*This project has been created as part of the 42 curriculum by ael-guer.*

# get_next_line:

## Description:

> **`get_next_line(int fd)`** returns the **next line** read from a file descriptor, **one line at a time**.

| | |
|---|---|
| **The line** | keeps its **`\n`** (except the **last line** if the file does not end with `\n`). |
| **`NULL`** | when there is **nothing left to read** or when **an error** happens. |
| **The goal** | learn **static variables**, **file descriptors** and more. |

---

## Instructions:

### Mandatory:

**1.** Create a file **`file.txt`** to test `get_next_line` on it:

```sh
printf 'aaa\nbbb\nccc\n' > file.txt
```

**2.** Create **`main.c`**:

```sh
cat > main.c <<'EOF'
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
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
EOF
```

**3.** Compile and run:

BUFFER_SIZE is optional, the default is 42.

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c && ./a.out
```

---

### Bonus:

**1.** Create the two test files:

```sh
printf '11\n22\n33\n' > a.txt
printf 'aa\nbb\ncc\n' > b.txt
```

**2.** Create **main_bonus.c**:

```sh
cat > main_bonus.c <<'EOF'
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line_bonus.h"

int	main(void)
{
	int		a;
	int		b;
	char	*line;
	int		i;

	a = open("a.txt", O_RDONLY);
	b = open("b.txt", O_RDONLY);
	i = 0;
	while (i++ < 3)
	{
		line = get_next_line(a);
		printf("a.txt: %s", line);
		free(line);
		line = get_next_line(b);
		printf("b.txt: %s", line);
		free(line);
	}
	close(a);
	close(b);
	return (0);
}
EOF
```

**3.** Compile and run:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main_bonus.c && ./a.out
```

## Algorithm:

> A **`static char *chunk`** keeps the text that was **read but not returned yet**. It **stays alive between calls**.

| Step | What happens |
|:---:|---|
| **1. Read** | While `chunk` has **no `\n`** and `read()` does **not return 0**, read **`BUFFER_SIZE`** bytes and **join** them to `chunk`. |
| **2. Take the line** | Copy everything **up to and including the first `\n`** into a new string (**`to_new`**). |
| **3. Keep the rest** | Save what comes **after the `\n`** as the new `chunk` and **free the old one** (**`after_new`**). |
| **4. End** | When `read()` returns **0** and `chunk` is **empty** → free everything and return **`NULL`**.<br>If `read()` returns **-1** → free everything and return **`NULL`**. |

### Why this algorithm:

- It reads **only what is needed** to find the next line, it does **not** read the whole file at once.
- It works with **any `BUFFER_SIZE`** (`1` or `10000000`).
- The **static variable** remembers the extra bytes of leftover text for the **next call**.

### Bonus:

`chunk` becomes an array `static char *chunk[1024]` **one slot per file descriptor**, so every fd keeps **its own leftover text**. It is still **one static variable**.

## Resources:

- [read(2)](https://man7.org/linux/man-pages/man2/read.2.html): `man 2 read`
- [open(2)](https://man7.org/linux/man-pages/man2/open.2.html): `man 2 open`
- [close(2)](https://man7.org/linux/man-pages/man2/close.2.html): `man 2 close`
- [from this image i understood the fd tables](https://imgs.search.brave.com/FF9riNe_gQ-50305qZbpyIKxXah35ve9GGnoGU5YSrA/rs:fit:860:0:0:0/g:ce/aHR0cHM6Ly93d3cu/dXNuYS5lZHUvVXNl/cnMvY3Mvd2Nicm93/bi9jb3Vyc2VzL0lD/MjIxL2NsYXNzZXMv/TDA5L2ZpbGVpbzEu/cG5n).
- [static variable.](https://www.codecademy.com/resources/docs/c/static-variables)
> **AI usage:** AI was used to explain **file descriptors**, the **kernel tables** and to explain the how static variable works.