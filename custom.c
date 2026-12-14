#include "main.h"

/**
 * print_nonprint - prints a string, non printable characters as \x and
 * two upper case hexadecimal digits (S)
 * @b: output buffer
 * @sp: parsed specification
 * @ap: argument list
 */
void print_nonprint(buffer_t *b, spec_t *sp, va_list *ap)
{
	char *s = va_arg(*ap, char *);
	char *hex = "0123456789ABCDEF";
	unsigned char c;
	int i;

	(void)sp;
	if (s == NULL)
		s = "(null)";
	for (i = 0; s[i]; i++)
	{
		c = (unsigned char)s[i];
		if (c < 32 || c >= 127)
		{
			buf_puts(b, "\\x", 2);
			buf_putc(b, hex[c / 16]);
			buf_putc(b, hex[c % 16]);
		}
		else
			buf_putc(b, c);
	}
}

/**
 * print_rev - prints a string in reverse (r)
 * @b: output buffer
 * @sp: parsed specification
 * @ap: argument list
 */
void print_rev(buffer_t *b, spec_t *sp, va_list *ap)
{
	char *s = va_arg(*ap, char *);
	int n;

	(void)sp;
	if (s == NULL)
		s = "(null)";
	n = str_len(s);
	while (n--)
		buf_putc(b, s[n]);
}

/**
 * print_rot13 - prints a string encoded in rot13 (R)
 * @b: output buffer
 * @sp: parsed specification
 * @ap: argument list
 */
void print_rot13(buffer_t *b, spec_t *sp, va_list *ap)
{
	char *s = va_arg(*ap, char *);
	char c;
	int i;

	(void)sp;
	if (s == NULL)
		s = "(null)";
	for (i = 0; s[i]; i++)
	{
		c = s[i];
		if (c >= 'a' && c <= 'z')
			c = 'a' + (c - 'a' + 13) % 26;
		else if (c >= 'A' && c <= 'Z')
			c = 'A' + (c - 'A' + 13) % 26;
		buf_putc(b, c);
	}
}
