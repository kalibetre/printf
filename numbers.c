#include "main.h"

/**
 * utoa_base - writes the digits of a number in a base
 * @n: the number
 * @base: the base, from 2 to 16
 * @upper: use upper case letters when not 0
 * @out: where the digits are written, at least 65 bytes
 *
 * Return: number of digits written
 */
int utoa_base(unsigned long n, unsigned int base, int upper, char *out)
{
	char tmp[65];
	const char *set = upper ? "0123456789ABCDEF" : "0123456789abcdef";
	int i = 0, j;

	do {
		tmp[i++] = set[n % base];
		n /= base;
	} while (n);
	for (j = 0; j < i; j++)
		out[j] = tmp[i - 1 - j];
	out[i] = '\0';
	return (i);
}

/**
 * put_number - prints digits with prefix, precision, width and flags
 * @b: output buffer
 * @sp: parsed specification
 * @digits: the digits, without sign or prefix
 * @nd: number of digits to print
 * @prefix: sign or base prefix, may be empty
 */
void put_number(buffer_t *b, spec_t *sp, const char *digits, int nd,
		const char *prefix)
{
	int np = str_len(prefix), zeros = 0, pad;

	if (sp->prec > nd)
		zeros = sp->prec - nd;
	pad = sp->width - (np + zeros + nd);
	if (sp->minus)
	{
		buf_puts(b, prefix, np);
		buf_pad(b, '0', zeros);
		buf_puts(b, digits, nd);
		buf_pad(b, ' ', pad);
		return;
	}
	if (sp->zero && sp->prec < 0)
	{
		buf_puts(b, prefix, np);
		buf_pad(b, '0', pad);
	}
	else
	{
		buf_pad(b, ' ', pad);
		buf_puts(b, prefix, np);
	}
	buf_pad(b, '0', zeros);
	buf_puts(b, digits, nd);
}

/**
 * print_int - prints a signed decimal number (d and i)
 * @b: output buffer
 * @sp: parsed specification
 * @ap: argument list
 */
void print_int(buffer_t *b, spec_t *sp, va_list *ap)
{
	long v;
	unsigned long u;
	char digits[65];
	int nd;
	char *prefix = "";

	if (sp->len == 'l')
		v = va_arg(*ap, long);
	else if (sp->len == 'h')
		v = (short)va_arg(*ap, int);
	else
		v = va_arg(*ap, int);
	u = v < 0 ? -(unsigned long)v : (unsigned long)v;
	nd = utoa_base(u, 10, 0, digits);
	if (sp->prec == 0 && u == 0)
		nd = 0;
	if (v < 0)
		prefix = "-";
	else if (sp->plus)
		prefix = "+";
	else if (sp->space)
		prefix = " ";
	put_number(b, sp, digits, nd, prefix);
}

/**
 * print_uint - prints an unsigned number (u, o, x, X and b)
 * @b: output buffer
 * @sp: parsed specification
 * @ap: argument list
 */
void print_uint(buffer_t *b, spec_t *sp, va_list *ap)
{
	unsigned long u;
	char digits[65];
	unsigned int base = 10;
	int nd;
	char *prefix = "";

	if (sp->len == 'l')
		u = va_arg(*ap, unsigned long);
	else if (sp->len == 'h')
		u = (unsigned short)va_arg(*ap, unsigned int);
	else
		u = va_arg(*ap, unsigned int);
	if (sp->conv == 'o')
		base = 8;
	else if (sp->conv == 'x' || sp->conv == 'X')
		base = 16;
	else if (sp->conv == 'b')
		base = 2;
	nd = utoa_base(u, base, sp->conv == 'X', digits);
	if (sp->prec == 0 && u == 0)
		nd = 0;
	if (sp->hash && base == 8 && sp->prec <= nd && (nd == 0 || digits[0] != '0'))
		prefix = "0";
	else if (sp->hash && base == 16 && u != 0)
		prefix = sp->conv == 'X' ? "0X" : "0x";
	put_number(b, sp, digits, nd, prefix);
}

/**
 * print_pointer - prints a pointer address in hexadecimal
 * @b: output buffer
 * @sp: parsed specification
 * @ap: argument list
 */
void print_pointer(buffer_t *b, spec_t *sp, va_list *ap)
{
	void *p = va_arg(*ap, void *);
	char digits[65];
	int nd;
	char *prefix = "0x";

	if (p == NULL)
	{
		sp->prec = -1;
		sp->zero = 0;
		put_number(b, sp, "(nil)", 5, "");
		return;
	}
	nd = utoa_base((unsigned long)p, 16, 0, digits);
	if (sp->plus)
		prefix = "+0x";
	else if (sp->space)
		prefix = " 0x";
	put_number(b, sp, digits, nd, prefix);
}
