<div align="center">

  <!-- / 01. HERO BANNER / -->
  <a href="https://github.com/joolibar/ft_printf">
    <img src=".github/assets/ft_printf-banner.png" alt="ft_printf - Formatted Output Engine" width="100%" style="border-radius: 10px;">
  </a>

  &#8203;

  <!-- / 02. HERO BADGES / -->
  <a href="#-the-context"><img src="https://img.shields.io/badge/Language-C-F1EAE0?style=for-the-badge&labelColor=0D0D0D" alt="Language"></a>&nbsp;<a href="#-the-context"><img src="https://img.shields.io/badge/Norminette-Passing-97C459?style=for-the-badge&labelColor=0D0D0D" alt="Norminette"></a>&nbsp;<a href="#-the-context"><img src="https://img.shields.io/badge/Bonus-Building-A8A29A?style=for-the-badge&labelColor=0D0D0D" alt="Bonus"></a>

  <!-- / 03. SUBTITLE & CONCEPT / -->
  <p align="center">
    <b>printf() has been called from every shell, every language, every terminal you've ever opened.</b><br>
    <sub><i>This is what happens when I stop treating it like magic.</i></sub>
  </p>

  <!-- / 04. PROJECT MENU / -->
  <p align="center">
    <a href="#-the-context"><b>📜 Context</b></a> &nbsp;•&nbsp;
    <a href="#-the-modules"><b>🧩 Modules</b></a> &nbsp;•&nbsp;
    <a href="#-system-architecture"><b>🏗️ Architecture</b></a> &nbsp;•&nbsp;
    <a href="#-testing--validation"><b>🧪 Testing</b></a> &nbsp;•&nbsp;
    <a href="#-compilation--usage"><b>💻 Usage</b></a>
  </p>

</div>

---

<!-- / 05. ABOUT SECTION / -->
## 📜 The Context

> *"printf() looks like one function. Underneath, it's a dispatcher pretending to be simple."*

**ft_printf** picks up where libft's fixed-parameter functions stop. Every call can carry a different number of arguments, of different types, in an order only the format string knows — and it's the parser's job to make sense of that at runtime, one `%` at a time.

The mission: rebuild `printf` from the format string up — with `malloc`, `free`, `write`, and the `va_` macros as the only libc functions on the table. Every digit converted, every hex value formatted, every pointer address printed in hexadecimal: built from raw arithmetic, because there's nothing else to borrow it from.

<!-- / 06. CURRICULUM / -->
## 🧩 The Modules

Two phases, two different problems to solve:
1. **Specifier Resolution (Mandatory):** Parsing the format string and handling the nine standard conversion specifiers — the baseline every `printf` call assumes works.
2. **Flag & Precision Handling (Bonus):** Turning the parser into a state machine that handles field width, precision, and layout flags (`-0. # +`) without breaking on conflicting combinations.

Click on each module below to view conversion catalogs and technical specifications.

---

<details>
<summary><b>🔹 Module I — Specifier Resolution (Mandatory)</b></summary>

<br>

> *Nine specifiers, one dispatcher — no format string breaks the loop.*

#### ⚙️ Type Conversions
Each conversion specifier extracts its argument from the variadic list via `va_arg` and passes it to a dedicated rendering handler — enforcing single-responsibility design and preventing cross-type side effects.

Detection order is critical: while `%i` and `%d` share output behavior, they represent distinct specifiers in the POSIX formatting standard. Furthermore, `%%` requires no argument extraction — misinterpreting it would advance the variadic pointer into undefined memory.

<details>
<summary><b>📂 View Specifier Catalog</b></summary>

<br>

| Specifier | Technical Description | Expected Data Type |
| :---: | :--- | :--- |
| `%c` | Prints a single ASCII character. | `int` (promoted from `char`) |
| `%s` | Prints a null-terminated string. | `char *` |
| `%p` | Prints a memory address (pointer) in hexadecimal format. | `void *` |
| `%d` | Prints a signed decimal (base 10) integer. | `int` |
| `%i` | Prints a signed integer (same behavior as `%d` in this context). | `int` |
| `%u` | Prints an unsigned decimal (base 10) integer. | `unsigned int` |
| `%x` | Prints an unsigned number in lowercase hexadecimal (base 16). | `unsigned int` |
| `%X` | Prints an unsigned number in uppercase hexadecimal (base 16). | `unsigned int` |
| `%%` | Prints a literal percent sign. | *None* |

</details>

</details>

---

<details>
<summary><b>🔸 Module II — Flag & Precision Handling (Bonus)</b></summary>

<br>

<sub>🚧 Currently in development — and by 42's own rules, it can't even be graded until the mandatory build is flawless.</sub>

> *Field width and precision look like formatting details. They're actually where the state machine either holds or breaks.*

While mandatory conversion resolves baseline data types, this module transitions the parser into a robust finite-state machine capable of resolving intricate format combinations.

**Current engineering focus:**
* 🛠️ **Flag parsing:** Buffering modifier flags (`-`, `0`, `.`, `#`, `+`, ` `) prior to specifier resolution.
* 📏 **Field width & precision:** Dynamically computing padding, truncation, and zero-fill boundaries.
* 🧠 **Flag precedence & conflict resolution:** Gracefully handling conflicting flags (e.g., `-` overriding `0`) according to POSIX standards.

*Full flag routing tables land once this module compiles clean.*

</details>

---

<!-- / 07. SYSTEM ARCHITECTURE / -->
## 🏗️ System Architecture

The project separates string parsing from data conversion on purpose — the parser never needs to know how a hex number gets built, and the conversion functions never need to know where in the string they were called from.

### 🔄 The Execution Flow

1. **Parse:** Scans the format string character by character.
2. **Detect:** Intercepts `%` tokens and dispatches to the specifier resolver.
3. **Extract & Render:** Retrieves the variadic argument via `va_arg` and formats the representation.
4. **Output & Count:** Writes buffered bytes to `stdout` while tracking total character count for the return value.

### 📂 Project Structure

```
ft_printf/
├── inc/
│   └── ft_printf.h            # Single header, every prototype declared once
├── src/
│   ├── ft_printf.c            # Entry point and parsing loop
│   ├── ft_check_specifier.c
│   ├── ft_c.c                 # One file per specifier — no exceptions
│   ├── ft_s.c
│   ├── ft_p.c
│   ├── ft_d.c
│   ├── ft_i.c
│   ├── ft_u.c
│   ├── ft_x.c
│   └── ft_x_upper.c
├── config/
│   ├── colors.mk              # Same ANSI Makefile styling as libft
│   └── banners.mk
├── tests/
└── Makefile
```

### 🔩 Design Decisions

- **One specifier per file:** Each conversion handler (`ft_c.c`, `ft_d.c`, `ft_x.c`, etc.) is isolated in its own compilation unit, adhering to the Single Responsibility Principle and keeping codebase modifications localized.
- **Decoupled detection and rendering:** `ft_check_specifier.c` purely routes conversion tokens without performing formatting, ensuring parsing logic remains modular and independently testable.
- **Unified tooling with libft:** Shared `config/colors.mk` and `config/banners.mk` establish a consistent build pipeline and visual interface across projects.
- **Strict return-value contract:** Accurately matching `printf` return values is just as critical as displaying characters. Each handler tracks byte emissions to guarantee exact return-value parity.
- **Native archive generation:** Built strictly using `ar rcs` rather than high-level tooling, adhering to standard static library construction.

---

<!-- / 08. TESTING & VALIDATION / -->
## 🧪 Testing & Validation

> *A `printf` clone that "looks right" isn't the same as one that returns the right byte count.*

Beyond Norminette compliance, this project ships with a dedicated test suite validating output against the real `printf` — same input, same format string, byte-for-byte comparison.

```
tests/
└── test_printf.c   # Validates every mandatory specifier against libc's printf
```

<sub>🚧 Bonus flag coverage isn't in the suite yet — it lands alongside Module II.</sub>


### Running the tests

```bash
make test
```

The suite prints color-coded (ANSI) pass/fail output per specifier, checking output and return value against the real `printf` side by side.

* **Static Analysis:** Validated by **Norminette** (42's internal linter).
* **Compiler Flags:** Compiled strictly with `-Wall -Wextra -Werror`.

---

<!-- / 09. COMPILATION & USAGE / -->
## 💻 Compilation & Usage

### ⚡ Installation

Make sure you have a C compiler (`gcc` or `clang`) and `make` installed, then clone the repository:

```bash
git clone https://github.com/joolibar/ft_printf.git
cd ft_printf
```

Compile the library:

```bash
make
```

### 🛠️ Usage

Compiling generates `libftprintf.a`. Include the header in your `.c` files:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("System boot: %s\n", "OK");
    ft_printf("Memory address: %p\n", &main);
    return (0);
}
```

Link the archive when compiling your project, pointing the compiler to `inc/`:

```bash
gcc -Wall -Wextra -Werror your_file.c -Ift_printf/inc -Lft_printf -lftprintf -o your_program
```

---

<br>

<!-- / 10. FOOTER & CONTACT / -->
<div align="center">

  <!-- 1. The Quote (The Message) -->
  <i>"Variadic parsing behind a simple interface —<br>
  dispatching types one format specifier at a time."</i>&nbsp;🖨️✨

  <br>

  <a href="https://github.com/joolibar"><img src="https://media4.giphy.com/media/v1.Y2lkPTc5MGI3NjExMGJjZnM1NTFnNHQ4emxiaWdoNGxzNjMwNTQ1eXY2NmVvcTVndXV6ZiZlcD12MV9pbnRlcm5hbF9naWZfYnlfaWQmY3Q9cw/2z956IUc3J0noEOXUL/giphy.gif" width="35" alt="Capybara"></a><br>
  <span>Crafted by <b>joolibar</b></span><br>
  <small><samp>Creative Developer building digital experiences at 42</samp></small><br><br>

  <a href="https://github.com/joolibar"><img src="https://img.shields.io/badge/joolibar-151515?style=for-the-badge&logo=github&logoColor=white" height="25" alt="joolibar GitHub"></a>&nbsp;<a href="https://www.linkedin.com/in/jon-olibares-arana/"><img src="https://img.shields.io/badge/LinkedIn-0077B5?style=for-the-badge&logo=linkedin&logoColor=white" height="25" alt="LinkedIn"></a>&nbsp;<a href="https://github.com/joolibar/42-journey"><img src="https://img.shields.io/badge/Journey-Return-FF5A00?labelColor=151515&style=for-the-badge&logo=42&logoColor=white" height="25" alt="Return"></a>

  <sub>© 2026 joolibar &nbsp;•&nbsp; Validated by Moulinette 🤖, crafted by Humans 🧠.</sub>

  <br>

</div>

<!-- / 11. FINAL ANCHOR / -->
<a href="https://github.com/joolibar/42-journey">
  <img src=".github/assets/ft_printf-footer.png" alt="42 ft_printf Footer" width="100%" style="border-radius: 10px;">
</a>
