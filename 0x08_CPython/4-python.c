#include <Python.h>
#include <stdio.h>

/**
 * print_utf8 - prints a unicode code point encoded in UTF-8
 * @c: code point to print
 */
static void print_utf8(Py_UCS4 c)
{
	if (c < 0x80)
		putchar(c);
	else if (c < 0x800)
	{
		putchar(0xC0 | (c >> 6));
		putchar(0x80 | (c & 0x3F));
	}
	else if (c < 0x10000)
	{
		putchar(0xE0 | (c >> 12));
		putchar(0x80 | ((c >> 6) & 0x3F));
		putchar(0x80 | (c & 0x3F));
	}
	else
	{
		putchar(0xF0 | (c >> 18));
		putchar(0x80 | ((c >> 12) & 0x3F));
		putchar(0x80 | ((c >> 6) & 0x3F));
		putchar(0x80 | (c & 0x3F));
	}
}

/**
 * print_python_string - prints basic info about a Python string
 * @p: pointer to the Python object
 */
void print_python_string(PyObject *p)
{
	Py_ssize_t length, i;
	void *data;
	int kind;

	setbuf(stdout, NULL);
	printf("[.] string object info\n");
	if (!PyUnicode_Check(p))
	{
		printf("  [ERROR] Invalid String Object\n");
		return;
	}
	if (PyUnicode_IS_COMPACT_ASCII(p))
		printf("  type: compact ascii\n");
	else if (PyUnicode_IS_COMPACT(p))
		printf("  type: compact unicode object\n");
	else
		printf("  type: legacy string\n");
	length = PyUnicode_GET_LENGTH(p);
	data = PyUnicode_DATA(p);
	kind = PyUnicode_KIND(p);
	printf("  length: %ld\n", (long)length);
	printf("  value: ");
	for (i = 0; i < length; i++)
		print_utf8(PyUnicode_READ(kind, data, i));
	printf("\n");
}
