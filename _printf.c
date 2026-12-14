#include "main.h"

/**
 * print_unknown - prints an unknown conversion as written, without the
 * length modifier, the way the standard printf does
 * @b: output buffer
 * @spec: the specification, starting at the %
 * @used: number of characters after the %
 * @sp: parsed specification
 */
static void print_unknown(buffer_t *b, const char *spec, int used,
		spec_t *sp)
{
	int k;

	for (k = 0; k <= used; k++)
	{
		if (sp->len && k == used - 1)
			continue;
		buf_putc(b, spec[k]);
	}
}

/**
 * _printf - produces output according to a format
 * @format: character string with zero or more directives
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	buffer_t b;
	spec_t sp;
	va_list ap;
	int i = 0, used;

	if (format == NULL)
		return (-1);
	b.len = 0;
	b.total = 0;
	va_start(ap, format);
	while (format[i])
	{
		if (format[i] != '%')
		{
			buf_putc(&b, format[i++]);
			continue;
		}
		used = parse_spec(format + i + 1, &ap, &sp);
		if (used < 0)
		{
			buf_flush(&b);
			va_end(ap);
			return (-1);
		}
		if (!convert(&b, &sp, &ap))
			print_unknown(&b, format + i, used, &sp);
		i += used + 1;
	}
	buf_flush(&b);
	va_end(ap);
	return (b.total);
}
