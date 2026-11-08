#include <Python.h>

PyMODINIT_FUNC
PyInit_analysis(void)
{
    PyObject *tmp;
    if (!(tmp = PyImport_ImportModule("9f2397d6071bc66567c8__mypyc"))) return NULL;
    PyObject *capsule = PyObject_GetAttrString(tmp, "init_tandem___analysis");
    Py_DECREF(tmp);
    if (capsule == NULL) return NULL;
    void *init_func = PyCapsule_GetPointer(capsule, "9f2397d6071bc66567c8__mypyc.init_tandem___analysis");
    Py_DECREF(capsule);
    if (!init_func) {
        return NULL;
    }
    return ((PyObject *(*)(void))init_func)();
}

// distutils sometimes spuriously tells cl to export CPyInit___init__,
// so provide that so it chills out
PyMODINIT_FUNC PyInit___init__(void) { return PyInit_analysis(); }
