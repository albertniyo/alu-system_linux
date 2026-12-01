#include <Python.h>
#include <stdio.h>
#include <limits.h>

/**
 * print_python_int - prints a Python integer as a C unsigned long int
 * @p: pointer to the Python object
 */
void print_python_int(PyObject *p)
{
	PyLongObject *num = (PyLongObject *)p;
	Py_ssize_t size, ndigits, i;
	unsigned long int value = 0;

	setbuf(stdout, NULL);
	if (!PyLong_Check(p))
	{
		printf("Invalid Int Object\n");
		return;
	}
	size = ((PyVarObject *)p)->ob_size;
	ndigits = size < 0 ? -size : size;
	for (i = ndigits - 1; i >= 0; i--)
	{
		if (value > (ULONG_MAX >> PyLong_SHIFT))
		{
			printf("C unsigned long int overflow\n");
			return;
		}
		value = (value << PyLong_SHIFT) | num->ob_digit[i];
	}
	if (size < 0)
		printf("-");
	printf("%lu\n", value);
}
