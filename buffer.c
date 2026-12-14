#include <unistd.h>
#include "main.h"

/**
 * buf_flush - writes the buffered characters to standard output
 * @b: the buffer
 */
void buf_flush(buffer_t *b)
{
	if (b->len > 0)
		write(1, b->data, b->len);
	b->len = 0;
}

/**
 * buf_putc - adds one character to the buffer, writing it out when full
 * @b: the buffer
 * @c: the character to add
 */
void buf_putc(buffer_t *b, char c)
{
	if (b->len == BUFF_SIZE)
		buf_flush(b);
	b->data[b->len++] = c;
	b->total++;
}

/**
 * buf_puts - adds n characters of a string to the buffer
 * @b: the buffer
 * @s: the string
 * @n: number of characters to add
 */
void buf_puts(buffer_t *b, const char *s, int n)
{
	int i;

	for (i = 0; i < n; i++)
		buf_putc(b, s[i]);
}

/**
 * buf_pad - adds n copies of a character to the buffer
 * @b: the buffer
 * @c: the padding character
 * @n: number of copies, nothing is added when n is not positive
 */
void buf_pad(buffer_t *b, char c, int n)
{
	while (n-- > 0)
		buf_putc(b, c);
}

/**
 * str_len - returns the length of a string
 * @s: the string
 *
 * Return: number of characters before the terminating null byte
 */
int str_len(const char *s)
{
	int n = 0;

	while (s[n])
		n++;
	return (n);
}
