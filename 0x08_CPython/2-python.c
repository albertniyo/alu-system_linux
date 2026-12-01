#include <Python.h>
#include <stdio.h>

void print_python_bytes(PyObject *p);

/**
 * print_python_list - prints basic info about a Python list
 * @p: pointer to the Python object
 */
void print_python_list(PyObject *p)
{
	PyListObject *list = (PyListObject *)p;
	Py_ssize_t size, i;
	PyObject *item;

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
	}
	fflush(stdout);
}

/**
 * print_python_bytes - prints basic info about a Python bytes object
 * @p: pointer to the Python object
 */
void print_python_bytes(PyObject *p)
{
	Py_ssize_t size, i, limit;
	char *str;

	printf("[.] bytes object info\n");
	if (!PyBytes_Check(p))
	{
		printf("  [ERROR] Invalid Bytes Object\n");
		fflush(stdout);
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
	fflush(stdout);
}
