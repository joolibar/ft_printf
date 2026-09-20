/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_printf.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joolibar <joolibar@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/18 02:07:00 by joolibar          #+#    #+#             */
/*   Updated: 2026/08/18 02:12:00 by joolibar         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/ft_printf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <unistd.h>
#include <fcntl.h>

/* ========================================================================== */
/* COLOR DEFINITIONS                                                          */
/* ========================================================================== */
#define C_CYAN    "\033[38;5;75m"
#define C_GREEN   "\033[38;5;114m"
#define C_RED     "\033[38;5;167m"
#define C_GRAY    "\033[38;5;243m"
#define C_RESET   "\033[0m"

/* ========================================================================== */
/* GLOBAL TRACKERS & LOGGING                                                  */
/* ========================================================================== */
static int	g_total_errors = 0;

static void	print_test_result(const char *test_name, int errors)
{
	printf("    %s%-22s%s : ", C_CYAN, test_name, C_RESET);
	if (errors == 0)
		printf("%s✓ Passed%s\n", C_GREEN, C_RESET);
	else if (errors == 1)
		printf("%s✗ Failed%s (1 error)\n", C_RED, C_RESET);
	else
		printf("%s✗ Failed%s (%d errors)\n", C_RED, C_RESET, errors);
	g_total_errors += errors;
}

static void	log_failure(const char *test_desc)
{
	printf("      %s↳ [FAIL] %s%s\n", C_RED, test_desc, C_RESET);
}

/* ========================================================================== */
/* STDOUT CAPTURE ENGINE                                                      */
/* ========================================================================== */
typedef struct s_capture
{
	int		pipe_fd[2];
	int		saved_stdout;
	char	buffer[8192];
	int		bytes_read;
	int		ret_val;
}	t_capture;

static void	start_capture(t_capture *cap)
{
	memset(cap->buffer, 0, sizeof(cap->buffer));
	cap->bytes_read = 0;
	cap->ret_val = 0;
	fflush(stdout);
	cap->saved_stdout = dup(STDOUT_FILENO);
	if (pipe(cap->pipe_fd) == -1)
		return ;
	dup2(cap->pipe_fd[1], STDOUT_FILENO);
	close(cap->pipe_fd[1]);
}

static void	end_capture(t_capture *cap)
{
	fflush(stdout);
	dup2(cap->saved_stdout, STDOUT_FILENO);
	close(cap->saved_stdout);
	cap->bytes_read = read(cap->pipe_fd[0], cap->buffer, sizeof(cap->buffer) - 1);
	if (cap->bytes_read < 0)
		cap->bytes_read = 0;
	cap->buffer[cap->bytes_read] = '\0';
	close(cap->pipe_fd[0]);
}

/* ========================================================================== */
/* SPECIFIER TEST ENGINES                                                     */
/* ========================================================================== */

/* 1. %c - CHARACTER TESTS */
static void	test_specifier_c(void)
{
	t_capture	orig;
	t_capture	mine;
	int			e;

	e = 0;
	/* Test 'a' */
	start_capture(&orig);
	orig.ret_val = printf("%c", 'a');
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%c", 'a');
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || orig.bytes_read != mine.bytes_read || memcmp(orig.buffer, mine.buffer, orig.bytes_read) != 0)
	{
		log_failure("%%c with printable char 'a'");
		e++;
	}

	/* Test '0' */
	start_capture(&orig);
	orig.ret_val = printf("%c", '0');
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%c", '0');
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || orig.bytes_read != mine.bytes_read || memcmp(orig.buffer, mine.buffer, orig.bytes_read) != 0)
	{
		log_failure("%%c with digit '0'");
		e++;
	}

	/* Test Null Byte '\0' */
	start_capture(&orig);
	orig.ret_val = printf("%c", '\0');
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%c", '\0');
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || orig.bytes_read != mine.bytes_read || memcmp(orig.buffer, mine.buffer, orig.bytes_read) != 0)
	{
		log_failure("%%c with null byte '\\0'");
		e++;
	}

	/* Test special characters & tabs */
	start_capture(&orig);
	orig.ret_val = printf("%c - %c - %c", '\n', '\t', '~');
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%c - %c - %c", '\n', '\t', '~');
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || orig.bytes_read != mine.bytes_read || memcmp(orig.buffer, mine.buffer, orig.bytes_read) != 0)
	{
		log_failure("%%c multiple special chars");
		e++;
	}

	/* Test consecutive characters without spaces */
	start_capture(&orig);
	orig.ret_val = printf("%c%c%c%c", '4', '2', 'B', 'C');
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%c%c%c%c", '4', '2', 'B', 'C');
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || orig.bytes_read != mine.bytes_read || memcmp(orig.buffer, mine.buffer, orig.bytes_read) != 0)
	{
		log_failure("%%c consecutive characters without spaces");
		e++;
	}

	/* Test null byte embedded between characters */
	start_capture(&orig);
	orig.ret_val = printf("%c %c %c", 'A', 0, 'Z');
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%c %c %c", 'A', 0, 'Z');
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || orig.bytes_read != mine.bytes_read || memcmp(orig.buffer, mine.buffer, orig.bytes_read) != 0)
	{
		log_failure("%%c null byte embedded between characters");
		e++;
	}

	print_test_result("ft_printf (%c)", e);
}

/* 2. %s - STRING TESTS */
static void	test_specifier_s(void)
{
	t_capture	orig;
	t_capture	mine;
	int			e;

	e = 0;
	/* Simple String */
	start_capture(&orig);
	orig.ret_val = printf("%s", "Hello 42 Barcelona!");
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%s", "Hello 42 Barcelona!");
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%s simple string");
		e++;
	}

	/* Empty String */
	start_capture(&orig);
	orig.ret_val = printf("%s", "");
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%s", "");
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%s empty string \"\"");
		e++;
	}

	/* NULL String */
	start_capture(&orig);
	orig.ret_val = printf("%s", (char *)NULL);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%s", (char *)NULL);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%s NULL string pointer");
		e++;
	}

	/* NULL String embedded with text */
	start_capture(&orig);
	orig.ret_val = printf("Prefix %s Suffix", (char *)NULL);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("Prefix %s Suffix", (char *)NULL);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%s NULL string embedded inside text");
		e++;
	}

	/* Consecutive strings */
	start_capture(&orig);
	orig.ret_val = printf("%s%s%s", "42", "Barcelona", "2026");
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%s%s%s", "42", "Barcelona", "2026");
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%s consecutive strings without spaces");
		e++;
	}

	/* Long String */
	start_capture(&orig);
	orig.ret_val = printf("%s", "The functions you've called a thousand times without asking how they work. This time, I wrote them myself.");
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%s", "The functions you've called a thousand times without asking how they work. This time, I wrote them myself.");
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%s long paragraph");
		e++;
	}

	print_test_result("ft_printf (%s)", e);
}

/* 3. %p - POINTER TESTS */
static void	test_specifier_p(void)
{
	t_capture	orig;
	t_capture	mine;
	int			e;
	int			val;
	void		*heap_ptr;

	e = 0;
	val = 42;
	/* Stack Pointer */
	start_capture(&orig);
	orig.ret_val = printf("%p", &val);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%p", &val);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%p stack pointer address");
		e++;
	}

	/* Heap Pointer */
	heap_ptr = malloc(16);
	start_capture(&orig);
	orig.ret_val = printf("%p", heap_ptr);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%p", heap_ptr);
	end_capture(&mine);
	free(heap_ptr);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%p dynamic heap pointer");
		e++;
	}

	/* NULL Pointer */
	start_capture(&orig);
	orig.ret_val = printf("%p", (void *)0);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%p", (void *)0);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		if (strcmp(mine.buffer, "(nil)") != 0 && strcmp(mine.buffer, "0x0") != 0)
		{
			log_failure("%%p NULL pointer address format");
			e++;
		}
	}

	/* Small pointer addresses (1, 15, 16) */
	start_capture(&orig);
	orig.ret_val = printf("%p | %p | %p", (void *)1, (void *)15, (void *)16);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%p | %p | %p", (void *)1, (void *)15, (void *)16);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%p small numeric addresses (1, 15, 16)");
		e++;
	}

	/* High pointer address (ULONG_MAX) */
	start_capture(&orig);
	orig.ret_val = printf("%p", (void *)ULONG_MAX);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%p", (void *)ULONG_MAX);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%p ULONG_MAX address boundary");
		e++;
	}

	print_test_result("ft_printf (%p)", e);
}

/* 4. %d & %i - INTEGER TESTS */
static void	test_specifier_di(void)
{
	t_capture	orig;
	t_capture	mine;
	int			e;

	e = 0;
	/* Zero */
	start_capture(&orig);
	orig.ret_val = printf("%d - %i", 0, 0);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%d - %i", 0, 0);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%d and %%i with zero (0)");
		e++;
	}

	/* Positive Numbers */
	start_capture(&orig);
	orig.ret_val = printf("%d | %i", 42, 1337);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%d | %i", 42, 1337);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%d and %%i positive numbers");
		e++;
	}

	/* Negative Numbers */
	start_capture(&orig);
	orig.ret_val = printf("%d | %i", -42, -9999);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%d | %i", -42, -9999);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%d and %%i negative numbers");
		e++;
	}

	/* Boundary Transitions (9, 10, -9, -10) */
	start_capture(&orig);
	orig.ret_val = printf("%d %d %d %d", 9, 10, -9, -10);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%d %d %d %d", 9, 10, -9, -10);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%d boundary transitions (9, 10, -9, -10)");
		e++;
	}

	/* INT_MAX */
	start_capture(&orig);
	orig.ret_val = printf("%d", INT_MAX);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%d", INT_MAX);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%d INT_MAX boundary (2147483647)");
		e++;
	}

	/* INT_MIN */
	start_capture(&orig);
	orig.ret_val = printf("%d", INT_MIN);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%d", INT_MIN);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%d INT_MIN boundary (-2147483648)");
		e++;
	}

	/* INT_MIN + 1 & INT_MAX - 1 */
	start_capture(&orig);
	orig.ret_val = printf("%d %d", INT_MIN + 1, INT_MAX - 1);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%d %d", INT_MIN + 1, INT_MAX - 1);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%d INT_MIN + 1 and INT_MAX - 1");
		e++;
	}

	/* Consecutive numbers without spaces */
	start_capture(&orig);
	orig.ret_val = printf("%d%i%d", 1, -2, 3);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%d%i%d", 1, -2, 3);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%d & %%i consecutive numbers without spaces");
		e++;
	}

	print_test_result("ft_printf (%d & %i)", e);
}

/* 5. %u - UNSIGNED INTEGER TESTS */
static void	test_specifier_u(void)
{
	t_capture	orig;
	t_capture	mine;
	int			e;

	e = 0;
	/* Zero */
	start_capture(&orig);
	orig.ret_val = printf("%u", 0);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%u", 0);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%u zero (0)");
		e++;
	}

	/* Standard Positive */
	start_capture(&orig);
	orig.ret_val = printf("%u", 42000);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%u", 42000);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%u standard integer 42000");
		e++;
	}

	/* UINT_MAX */
	start_capture(&orig);
	orig.ret_val = printf("%u", UINT_MAX);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%u", UINT_MAX);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%u UINT_MAX boundary (4294967295)");
		e++;
	}

	/* UINT_MAX - 1 */
	start_capture(&orig);
	orig.ret_val = printf("%u", UINT_MAX - 1);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%u", UINT_MAX - 1);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%u UINT_MAX - 1 (4294967294)");
		e++;
	}

	/* Cast Negative into Unsigned */
	start_capture(&orig);
	orig.ret_val = printf("%u", (unsigned int)-1);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%u", (unsigned int)-1);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%u negative cast to unsigned (-1)");
		e++;
	}

	/* INT_MIN cast into Unsigned */
	start_capture(&orig);
	orig.ret_val = printf("%u", (unsigned int)INT_MIN);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%u", (unsigned int)INT_MIN);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%u INT_MIN cast to unsigned");
		e++;
	}

	print_test_result("ft_printf (%u)", e);
}

/* 6. %x & %X - HEXADECIMAL TESTS */
static void	test_specifier_hex(void)
{
	t_capture	orig;
	t_capture	mine;
	int			e;

	e = 0;
	/* Zero */
	start_capture(&orig);
	orig.ret_val = printf("%x | %X", 0, 0);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%x | %X", 0, 0);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%x & %%X zero (0)");
		e++;
	}

	/* Boundary transition: 15 (f/F) to 16 (10/10) */
	start_capture(&orig);
	orig.ret_val = printf("%x %x | %X %X", 15, 16, 15, 16);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%x %x | %X %X", 15, 16, 15, 16);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%x & %%X boundary 15 to 16");
		e++;
	}

	/* Simple Hex */
	start_capture(&orig);
	orig.ret_val = printf("%x vs %X", 255, 255);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%x vs %X", 255, 255);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%x vs %%X byte 255 (ff vs FF)");
		e++;
	}

	/* Letter conversion test (a-f vs A-F) */
	start_capture(&orig);
	orig.ret_val = printf("%x | %X", 3735928559u, 3735928559u); /* 0xDEADBEEF */
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%x | %X", 3735928559u, 3735928559u);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%x vs %%X letters (deadbeef vs DEADBEEF)");
		e++;
	}

	/* UINT_MAX */
	start_capture(&orig);
	orig.ret_val = printf("%x - %X", UINT_MAX, UINT_MAX);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%x - %X", UINT_MAX, UINT_MAX);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%x & %%X UINT_MAX boundary");
		e++;
	}

	/* Multiple Hexadecimal numbers without spaces */
	start_capture(&orig);
	orig.ret_val = printf("%x%X%x", 0, 10, 255);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%x%X%x", 0, 10, 255);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%x & %%X consecutive hex without spaces");
		e++;
	}

	print_test_result("ft_printf (%x & %X)", e);
}

/* 7. %% - PERCENT LITERAL TESTS */
static void	test_specifier_percent(void)
{
	t_capture	orig;
	t_capture	mine;
	int			e;

	e = 0;
	/* Single %% */
	start_capture(&orig);
	orig.ret_val = printf("%%");
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%%");
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%%% literal percent");
		e++;
	}

	/* Multiple %%%% */
	start_capture(&orig);
	orig.ret_val = printf("%%%% %% %%%%");
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%%%% %% %%%%");
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("multiple %%%% signs in sequence");
		e++;
	}

	/* Mixed with text */
	start_capture(&orig);
	orig.ret_val = printf("100%% complete in 42 Barcelona!");
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("100%% complete in 42 Barcelona!");
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%%% percent inside normal string");
		e++;
	}

	/* Tricky: %% followed immediately by specifier letters */
	start_capture(&orig);
	orig.ret_val = printf("%%c %%s %%p %%d %%i %%u %%x %%X %%%%");
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%%c %%s %%p %%d %%i %%u %%x %%X %%%%");
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("%%%% followed by specifier letters (%%c %%s %%d ...)");
		e++;
	}

	/* Odd and Even Sequences of % */
	start_capture(&orig);
	orig.ret_val = printf("%%%%%%");
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("%%%%%%");
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("odd count of percent signs (%%%%%%)");
		e++;
	}

	print_test_result("ft_printf (%%)", e);
}

/* 8. MIXED FORMATS & ADVANCED RETURN VALUE TESTS */
static void	test_mixed_formats(void)
{
	t_capture	orig;
	t_capture	mine;
	int			e;
	int			val;

	e = 0;
	val = 1337;
	/* Combined format string */
	start_capture(&orig);
	orig.ret_val = printf("User: %s | Id: %d | Hex: %x | Char: %c | Ptr: %p | Status: 100%%", "joolibar", -42, 255, 'A', &val);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("User: %s | Id: %d | Hex: %x | Char: %c | Ptr: %p | Status: 100%%", "joolibar", -42, 255, 'A', &val);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("mixed formats in complex string");
		e++;
	}

	/* Empty format string */
	start_capture(&orig);
	orig.ret_val = printf("");
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("");
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("empty format string \"\"");
		e++;
	}

	/* Only text without specifiers */
	start_capture(&orig);
	orig.ret_val = printf("Pure string without any conversion specifiers at all.");
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("Pure string without any conversion specifiers at all.");
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("plain text without specifiers");
		e++;
	}

	/* Mega stress test with 16 chained specifiers */
	start_capture(&orig);
	orig.ret_val = printf("C: %c %c | S: %s %s | P: %p %p | D: %d %i | U: %u %u | X: %x %X | %%: %%%% %%%%",
		'X', '\n', "alpha", "omega", &val, &e, INT_MIN, INT_MAX, 0, UINT_MAX, 255, 3735928559u);
	end_capture(&orig);
	start_capture(&mine);
	mine.ret_val = ft_printf("C: %c %c | S: %s %s | P: %p %p | D: %d %i | U: %u %u | X: %x %X | %%: %%%% %%%%",
		'X', '\n', "alpha", "omega", &val, &e, INT_MIN, INT_MAX, 0, UINT_MAX, 255, 3735928559u);
	end_capture(&mine);
	if (orig.ret_val != mine.ret_val || strcmp(orig.buffer, mine.buffer) != 0)
	{
		log_failure("mega stress test with 16 chained specifiers");
		e++;
	}

	/* NULL format protection */
	if (ft_printf(NULL) != -1)
	{
		log_failure("ft_printf(NULL) must return -1");
		e++;
	}

	print_test_result("ft_printf (mixed)", e);
}

/* ========================================================================== */
/* MAIN ENTRY POINT                                                           */
/* ========================================================================== */
int	main(void)
{
	printf("\n%s╭──────────────────────────────────────────────────────────────────────────╮%s\n", C_CYAN, C_RESET);
	printf("%s│                         FT_PRINTF UNIT TESTS                             │%s\n", C_CYAN, C_RESET);
	printf("%s│                    %sStrict libc printf Comparison Suite%s                   %s│%s\n", C_CYAN, C_GRAY, C_RESET, C_CYAN, C_RESET);
	printf("%s╰──────────────────────────────────────────────────────────────────────────╯%s\n\n", C_CYAN, C_RESET);

	printf("%s─── 1. CHARACTER SPECIFIER (%%c) ──────────────────────────────────────────%s\n", C_GRAY, C_RESET);
	test_specifier_c();

	printf("\n%s─── 2. STRING SPECIFIER (%%s) ─────────────────────────────────────────────%s\n", C_GRAY, C_RESET);
	test_specifier_s();

	printf("\n%s─── 3. POINTER SPECIFIER (%%p) ────────────────────────────────────────────%s\n", C_GRAY, C_RESET);
	test_specifier_p();

	printf("\n%s─── 4. INTEGER SPECIFIERS (%%d & %%i) ──────────────────────────────────────%s\n", C_GRAY, C_RESET);
	test_specifier_di();

	printf("\n%s─── 5. UNSIGNED SPECIFIER (%%u) ───────────────────────────────────────────%s\n", C_GRAY, C_RESET);
	test_specifier_u();

	printf("\n%s─── 6. HEXADECIMAL SPECIFIERS (%%x & %%X) ──────────────────────────────────%s\n", C_GRAY, C_RESET);
	test_specifier_hex();

	printf("\n%s─── 7. PERCENT LITERAL (%%%%) ──────────────────────────────────────────────%s\n", C_GRAY, C_RESET);
	test_specifier_percent();

	printf("\n%s─── 8. MIXED FORMATS & RETURN VALUES ─────────────────────────────────────%s\n", C_GRAY, C_RESET);
	test_mixed_formats();

	printf("\n");
	if (g_total_errors == 0)
	{
		printf("%s╭──────────────────────────────────────────────────────────────────────────╮%s\n", C_GREEN, C_RESET);
		printf("%s│            ✓  ALL FT_PRINTF TESTS PASSED (100%% SUCCESS)                  │%s\n", C_GREEN, C_RESET);
		printf("%s╰──────────────────────────────────────────────────────────────────────────╯%s\n\n", C_GREEN, C_RESET);
	}
	else
	{
		printf("%s╭──────────────────────────────────────────────────────────────────────────╮%s\n", C_RED, C_RESET);
		if (g_total_errors == 1)
			printf("%s│   ✗  TOTAL: 1 ERROR FOUND • Check failure log above                      │%s\n", C_RED, C_RESET);
		else
			printf("%s│   ✗  TOTAL: %-2d ERRORS FOUND • Check failure log above                    │%s\n", C_RED, g_total_errors, C_RESET);
		printf("%s╰──────────────────────────────────────────────────────────────────────────╯%s\n\n", C_RED, C_RESET);
	}

	return (g_total_errors != 0);
}
