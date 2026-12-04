#include "main.h"

/**
 * print_string - Print a string
 * @s: String to print
 * Return: Number of characters or -1 on error
 */
static int print_string(char *s)
{
	int count = 0;

	if (!s)
		s = "(null)";
	while (*s)
	{
		if (write(1, s++, 1) != 1)
			return (-1);
		count++;
	}
	return (count);
}

/**
 * print_number - Print a signed integer
 * @n: Integer to print
 * Return: Number of characters or -1 on error
 */
static int print_number(int n)
{
	unsigned int num;
	int count = 0, result;
	char digit;

	if (n < 0)
	{
		if (write(1, "-", 1) != 1)
			return (-1);
		count++;
		num = 0U - (unsigned int)n;
	}
	else
		num = (unsigned int)n;
	if (num / 10)
	{
		result = print_number(num / 10);
		if (result < 0)
			return (-1);
		count += result;
	}
	digit = '0' + num % 10;
	if (write(1, &digit, 1) != 1)
		return (-1);
	return (count + 1);
}

/**
 * print_specifier - Handle a format specifier
 * @c: Format specifier
 * @args: Argument list
 * Return: Number of characters or -1 on error
 */
static int print_specifier(char c, va_list *args)
{
	char ch;

	if (c == 'd' || c == 'i')
		return (print_number(va_arg(*args, int)));
	if (c == 'c')
	{
		ch = va_arg(*args, int);
		return (write(1, &ch, 1));
	}
	if (c == 's')
		return (print_string(va_arg(*args, char *)));
	if (c == '%')
		return (write(1, "%", 1));
	if (write(1, "%", 1) != 1)
		return (-1);
	if (write(1, &c, 1) != 1)
		return (-1);
	return (2);
}

/**
 * _printf - Print formatted output
 * @format: Format string
 * Return: Number of characters or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count = 0, result;

	if (!format)
		return (-1);
	va_start(args, format);
	for (i = 0; format[i]; i++)
	{
		if (format[i] == '%')
		{
			if (!format[++i])
			{
				va_end(args);
				return (-1);
			}
			result = print_specifier(format[i], &args);
		}
		else
			result = write(1, &format[i], 1);
		if (result < 0)
		{
			va_end(args);
			return (-1);
		}
		count += result;
	}
	va_end(args);
	return (count);
}
