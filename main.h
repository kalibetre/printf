#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>
#include <stddef.h>

#define BUFF_SIZE 1024

/**
 * struct buffer_s - output buffer written with a single write when full
 * @data: characters waiting to be written
 * @len: number of characters stored in data
 * @total: number of characters printed so far
 */
typedef struct buffer_s
{
	char data[BUFF_SIZE];
	int len;
	int total;
} buffer_t;

/**
 * struct spec_s - one parsed conversion specification
 * @plus: the + flag is set
 * @space: the space flag is set
 * @hash: the # flag is set
 * @zero: the 0 flag is set
 * @minus: the - flag is set
 * @width: minimum field width
 * @prec: precision, or -1 when no precision is given
 * @len: length modifier: 0, 'l' or 'h'
 * @conv: conversion character
 */
typedef struct spec_s
{
	int plus;
	int space;
	int hash;
	int zero;
	int minus;
	int width;
	int prec;
	int len;
	char conv;
} spec_t;

int _printf(const char *format, ...);

void buf_putc(buffer_t *b, char c);
void buf_puts(buffer_t *b, const char *s, int n);
void buf_pad(buffer_t *b, char c, int n);
void buf_flush(buffer_t *b);

int parse_spec(const char *fmt, va_list *ap, spec_t *sp);
int convert(buffer_t *b, spec_t *sp, va_list *ap);

void print_char(buffer_t *b, spec_t *sp, va_list *ap);
void print_str(buffer_t *b, spec_t *sp, va_list *ap);
void print_int(buffer_t *b, spec_t *sp, va_list *ap);
void print_uint(buffer_t *b, spec_t *sp, va_list *ap);
void print_pointer(buffer_t *b, spec_t *sp, va_list *ap);
void print_nonprint(buffer_t *b, spec_t *sp, va_list *ap);
void print_rev(buffer_t *b, spec_t *sp, va_list *ap);
void print_rot13(buffer_t *b, spec_t *sp, va_list *ap);

int utoa_base(unsigned long n, unsigned int base, int upper, char *out);
void put_number(buffer_t *b, spec_t *sp, const char *digits, int nd,
		const char *prefix);
int str_len(const char *s);

#endif
