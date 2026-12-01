#include <Python.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_python_bytes(PyObject *p);
void print_python_float(PyObject *p);

/**
 * print_python_list - prints basic info about a Python list
 * @p: pointer to the Python object
 */
void print_python_list(PyObject *p)
{
	PyListObject *list = (PyListObject *)p;
	Py_ssize_t size, i;
	PyObject *item;

	setbuf(stdout, NULL);
	if (!PyList_Check(p))
	{
		printf("  [ERROR] Invalid List Object\n");
		return;
	}
	size = ((PyVarObject *)p)->ob_size;
	printf("[*] Python list info\n");
	printf("[*] Size of the Python List = %ld\n", (long)size);
	printf("[*] Allocated = %ld\n", (long)list->allocated);
	for (i = 0; i < size; i++)
	{
		item = list->ob_item[i];
		printf("Element %ld: %s\n", (long)i, item->ob_type->tp_name);
		if (PyBytes_Check(item))
			print_python_bytes(item);
		else if (PyFloat_Check(item))
			print_python_float(item);
	}
}

/**
 * print_python_bytes - prints basic info about a Python bytes object
 * @p: pointer to the Python object
 */
void print_python_bytes(PyObject *p)
{
	Py_ssize_t size, i, limit;
	char *str;

	setbuf(stdout, NULL);
	printf("[.] bytes object info\n");
	if (!PyBytes_Check(p))
	{
		printf("  [ERROR] Invalid Bytes Object\n");
		return;
	}
	size = ((PyVarObject *)p)->ob_size;
	str = ((PyBytesObject *)p)->ob_sval;
	limit = size + 1 > 10 ? 10 : size + 1;
	printf("  size: %ld\n", (long)size);
	printf("  trying string: %s\n", str);
	printf("  first %ld bytes:", (long)limit);
	for (i = 0; i < limit; i++)
		printf(" %02x", (unsigned char)str[i]);
	printf("\n");
}

/**
 * print_python_float - prints basic info about a Python float object
 * @p: pointer to the Python object
 */
void print_python_float(PyObject *p)
{
	char buf[64];
	double value;
	int prec, exp;

	setbuf(stdout, NULL);
	printf("[.] float object info\n");
	if (!PyFloat_Check(p))
	{
		printf("  [ERROR] Invalid Float Object\n");
		return;
	}
	value = ((PyFloatObject *)p)->ob_fval;
	if (value != value || value - value != 0)
	{
		printf("  value: %s\n", value != value ? "nan" :
		       (value > 0 ? "inf" : "-inf"));
		return;
	}
	for (prec = 1; prec < 17; prec++)
	{
		snprintf(buf, sizeof(buf), "%.*e", prec - 1, value);
		if (strtod(buf, NULL) == value)
			break;
	}
	snprintf(buf, sizeof(buf), "%.*e", prec - 1, value);
	exp = atoi(strchr(buf, 'e') + 1);
	if (exp < -4 || exp >= 16)
		printf("  value: %s\n", buf);
	else if (prec - 1 - exp > 0)
		printf("  value: %.*f\n", prec - 1 - exp, value);
	else
		printf("  value: %.0f.0\n", value);
}
