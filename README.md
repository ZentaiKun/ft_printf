*This project has been created as part of the 42 curriculum by zzouhri.*

# ft_printf

## Description

`ft_printf` is a custom implementation of the standard C library `printf()` function, built as a static library (`libftprintf.a`). The primary goal of this project is to understand and implement variadic functions in C (`<stdarg.h>`), low-level I/O via the `write(2)` system call, and architecture-aware defensive programming on 64-bit Linux (System V AMD64 ABI).

### Supported Conversions
The library handles the following format specifiers:
* `%c` — Prints a single character.
* `%s` — Prints a string (outputs `(null)` if passed a `NULL` pointer).
* `%p` — Prints a `void *` pointer in lowercase hexadecimal format prefixed with `0x` (outputs `(nil)` if `NULL`).
* `%d` / `%i` — Prints a signed decimal (base 10) integer.
* `%u` — Prints an unsigned decimal (base 10) integer.
* `%x` — Prints a number in lowercase hexadecimal (base 16) format.
* `%X` — Prints a number in uppercase hexadecimal (base 16) format.
* `%%` — Prints a literal percent sign.

---

## Instructions

### Compilation
Compile the static library `libftprintf.a` using the provided `Makefile`:
```bash
make
```

Available Makefile rules:
* `make` / `make all` — Compiles the source files and builds `libftprintf.a`.
* `make clean` — Removes object (`.o`) files.
* `make fclean` — Removes object files and `libftprintf.a`.
* `make re` — Performs a full rebuild (`fclean` followed by `all`).

### Usage & Execution
Include `ft_printf.h` in your C source file and link against `libftprintf.a` during compilation:

```c
#include "ft_printf.h"

int main(void)
{
    int count;

    count = ft_printf("Hello %s! Hex: %x | Ptr: %p\n", "42", 255, &count);
    ft_printf("Printed %d characters.\n", count);
    return (0);
}
```

Compile your program with:
```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o test_printf
./test_printf
```

---

## Algorithm & Data Structure Justification

### 1. Parsing & Dispatching Algorithm
`ft_printf` uses a **single-pass linear scan** ($O(n)$ time complexity, where $n$ is the length of the format string).
* The main loop iterates through `format` character by character.
* Regular characters are written directly to standard output (`fd 1`).
* When a `%` character is encountered, the next character is passed to a dedicated dispatcher (`printformatting`) that extracts the appropriate argument from `va_list` and invokes the corresponding conversion helper.
* This design keeps the codebase modular, Norminette-compliant, and easy to extend without requiring dynamic memory allocation (`malloc`), eliminating memory leak risks.

### 2. Data Structures & Type Choices
* **`va_list` (Variadic Cursor):** Rather than storing arguments itself, `va_list` acts as an opaque cursor managed by `<stdarg.h>`. On 64-bit Linux (System V ABI), it is a struct tracking both the register-save area (for the first 6 integer/pointer arguments) and the stack overflow area (for the 7th+ arguments). Every `va_start` is paired with `va_end`, including on early error returns.
* **`size_t` for Memory Indexing:** String traversal (`ft_putstr`) uses `size_t` instead of `int` to safely index memory without risking signed integer overflow (Undefined Behavior) on very large strings, while adhering to the subject's `int` return prototype.
* **`ssize_t` for I/O Error Propagation:** Every call to `write(2)` and every helper function checks for `-1` using `ssize_t` (avoiding `-Wsign-compare` issues). If a write fails (e.g., closed stdout), `-1` is immediately propagated all the way back to `ft_printf`.
* **`unsigned long` for Hexadecimal & Pointers:** `%p` casts `va_arg(ap, void *)` to `unsigned long` so that full 64-bit memory addresses are preserved without truncation or negative-index sign extension. Reusing the `unsigned long` lowercase hex helper for both `%p` and `%x` (while extracting `va_arg(ap, unsigned int)` for `%x`/`%X`) ensures 32-bit unsigned values are zero-extended cleanly without duplicating logic.
* **Iterative vs. Recursive Output:**
  * Strings (`ft_putstr`) are printed **iteratively** to guarantee $O(1)$ stack space and prevent stack overflow on massive strings.
  * Numbers (`ft_putnbr`, `ft_putnbrhexalower`, `ft_putnbrhexaupper`) use **bounded recursion**, which is safe because a 64-bit integer has at most 20 decimal digits or 16 hexadecimal digits (a negligible, constant stack depth).

---

## Resources

### Classic References
* **Linux Man Pages:** `man 3 printf`, `man 3 stdarg`, `man 2 write`
* **System V Application Binary Interface (AMD64 Architecture Processor Supplement):** Reference for x86-64 calling conventions, register allocation, and `va_list` memory layout.
* **ISO/IEC 9899 (C99/C11 Standard):** Specifications for variadic functions, integer promotions, and default argument promotions.

### AI Usage
AI was used strictly as a learning and review aid for:
* Identifying subtle edge cases (such as `NULL` pointers, negative values passed to `%x`/`%X`, `INT_MIN` handling, and `write()` failure propagation).
* Developing a deeper conceptual understanding of low-level mechanics, specifically CPU registers vs. stack argument passing under the System V AMD64 ABI, how `va_list` interacts with them, and C's type promotion rules (default argument promotions and usual arithmetic conversions).