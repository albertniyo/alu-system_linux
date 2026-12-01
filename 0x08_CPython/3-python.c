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
	printf("[*] Python list info\n");
	if (!PyList_Check(p))
	{
		printf("  [ERROR] Invalid List Object\n");
		return;
	}
	size = ((PyVarObject *)p)->ob_size;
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
	double value;
	char *str;
	PyGILState_STATE state;

	setbuf(stdout, NULL);
	printf("[.] float object info\n");
	if (!PyFloat_Check(p))
	{
		printf("  [ERROR] Invalid Float Object\n");
		return;
	}
	value = ((PyFloatObject *)p)->ob_fval;
	state = PyGILState_Ensure();
	str = PyOS_double_to_string(value, 'g', 16, 0, NULL);
	if (strchr(str, '.') == NULL && strchr(str, 'e') == NULL &&
	    strchr(str, 'E') == NULL)
		printf("  value: %s.0\n", str);
	else
		printf("  value: %s\n", str);
	PyMem_Free(str);
	PyGILState_Release(state);
}
