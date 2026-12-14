#include "main.h"

/**
 * convert - prints one conversion
 * @b: output buffer
 * @sp: parsed specification
 * @ap: argument list
 *
 * Return: 1 if the conversion is known, 0 otherwise
 */
int convert(buffer_t *b, spec_t *sp, va_list *ap)
{
	char c = sp->conv;

	if (c == '%')
		buf_putc(b, '%');
	else if (c == 'c')
		print_char(b, sp, ap);
	else if (c == 's')
		print_str(b, sp, ap);
	else if (c == 'd' || c == 'i')
		print_int(b, sp, ap);
	else if (c == 'u' || c == 'o' || c == 'x' || c == 'X' || c == 'b')
		print_uint(b, sp, ap);
	else if (c == 'p')
		print_pointer(b, sp, ap);
	else if (c == 'S')
		print_nonprint(b, sp, ap);
	else if (c == 'r')
		print_rev(b, sp, ap);
	else if (c == 'R')
		print_rot13(b, sp, ap);
	else
		return (0);
	return (1);
}

/**
 * print_char - prints a character with the field width
 * @b: output buffer
 * @sp: parsed specification
 * @ap: argument list
 */
void print_char(buffer_t *b, spec_t *sp, va_list *ap)
{
	char c = (char)va_arg(*ap, int);

	if (!sp->minus)
		buf_pad(b, ' ', sp->width - 1);
	buf_putc(b, c);
	if (sp->minus)
		buf_pad(b, ' ', sp->width - 1);
}

/**
 * print_str - prints a string with the field width and precision
 * @b: output buffer
 * @sp: parsed specification
 * @ap: argument list
 */
void print_str(buffer_t *b, spec_t *sp, va_list *ap)
{
	char *s = va_arg(*ap, char *);
	int n;

	if (s == NULL)
		s = (sp->prec >= 0 && sp->prec < 6) ? "" : "(null)";
	n = str_len(s);
	if (sp->prec >= 0 && sp->prec < n)
		n = sp->prec;
	if (!sp->minus)
		buf_pad(b, ' ', sp->width - n);
	buf_puts(b, s, n);
	if (sp->minus)
		buf_pad(b, ' ', sp->width - n);
}
