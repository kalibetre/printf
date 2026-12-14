#include "main.h"

/**
 * parse_flags - reads the flag characters of a specification
 * @fmt: format string, just after the %
 * @sp: specification to fill
 *
 * Return: number of characters read
 */
static int parse_flags(const char *fmt, spec_t *sp)
{
	int i = 0;

	while (1)
	{
		if (fmt[i] == '+')
			sp->plus = 1;
		else if (fmt[i] == ' ')
			sp->space = 1;
		else if (fmt[i] == '#')
			sp->hash = 1;
		else if (fmt[i] == '0')
			sp->zero = 1;
		else if (fmt[i] == '-')
			sp->minus = 1;
		else
			return (i);
		i++;
	}
}

/**
 * parse_number - reads a decimal number or a * from the format
 * @fmt: format string at the number
 * @ap: argument list, used for *
 * @out: where the number is stored
 *
 * Return: number of characters read
 */
static int parse_number(const char *fmt, va_list *ap, int *out)
{
	int i = 0;

	*out = 0;
	if (fmt[0] == '*')
	{
		*out = va_arg(*ap, int);
		return (1);
	}
	while (fmt[i] >= '0' && fmt[i] <= '9')
	{
		*out = *out * 10 + (fmt[i] - '0');
		i++;
	}
	return (i);
}

/**
 * parse_spec - parses flags, width, precision, length and conversion
 * @fmt: format string, just after the %
 * @ap: argument list, used for * width and precision
 * @sp: specification to fill
 *
 * Return: number of characters used, or -1 if the format ends early
 */
int parse_spec(const char *fmt, va_list *ap, spec_t *sp)
{
	int i, n;

	sp->plus = sp->space = sp->hash = sp->zero = sp->minus = 0;
	sp->prec = -1;
	sp->len = 0;
	i = parse_flags(fmt, sp);
	i += parse_number(fmt + i, ap, &sp->width);
	if (sp->width < 0)
	{
		sp->minus = 1;
		sp->width = -sp->width;
	}
	if (fmt[i] == '.')
	{
		i++;
		i += parse_number(fmt + i, ap, &n);
		sp->prec = n < 0 ? -1 : n;
	}
	if (fmt[i] == 'l' || fmt[i] == 'h')
		sp->len = fmt[i++];
	sp->conv = fmt[i];
	if (sp->conv == '\0')
		return (-1);
	return (i + 1);
}
