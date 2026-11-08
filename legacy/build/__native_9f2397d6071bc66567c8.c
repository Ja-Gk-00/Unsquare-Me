#include "init.c"
#include "getargs.c"
#include "getargsfast.c"
#include "int_ops.c"
#include "float_ops.c"
#include "str_ops.c"
#include "bytes_ops.c"
#include "list_ops.c"
#include "dict_ops.c"
#include "set_ops.c"
#include "tuple_ops.c"
#include "exc_ops.c"
#include "misc_ops.c"
#include "generic_ops.c"
#include "pythonsupport.c"
#include "function_wrapper.c"
#include "__native_9f2397d6071bc66567c8.h"
#include "__native_internal_9f2397d6071bc66567c8.h"

static Py_ssize_t CPyDunder___hash__binary___BinaryWord(PyObject *self) {
    CPyTagged retval = CPyDef_binary___BinaryWord_____hash__(self);
    if (retval == CPY_INT_TAG) {
        return -1;
    }
    Py_ssize_t val = CPyTagged_AsSsize_t(retval);
    CPyTagged_DECREF(retval);
    if (PyErr_Occurred()) return -1;
    if (val == -1) return -2;
    return val;
}
static int
binary___BinaryWord_init(PyObject *self, PyObject *args, PyObject *kwds)
{
    return 0;
}
static PyObject *CPyDunder___getitem__binary___BinaryWord(PyObject *obj_self, PyObject *obj_i) {
    PyObject *arg_self;
    if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
        arg_self = obj_self;
    else {
        CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
        return NULL;
    }
    CPyTagged arg_i;
    if (likely(PyLong_Check(obj_i)))
        arg_i = CPyTagged_BorrowFromObject(obj_i);
    else {
        CPy_TypeError("int", obj_i); return NULL;
    }
    CPyTagged retval = CPyDef_binary___BinaryWord_____getitem__(arg_self, arg_i);
    if (retval == CPY_INT_TAG) {
        return NULL;
    }
    PyObject *retbox = CPyTagged_StealAsObject(retval);
    return retbox;
}
static Py_ssize_t CPyDunder___len__binary___BinaryWord(PyObject *self) {
    CPyTagged retval = CPyDef_binary___BinaryWord_____len__(self);
    if (retval == CPY_INT_TAG) {
        return -1;
    }
    Py_ssize_t val = CPyTagged_AsSsize_t(retval);
    CPyTagged_DECREF(retval);
    if (PyErr_Occurred()) return -1;
    return val;
}
static PyMappingMethods binary___BinaryWord_as_mapping = {
    .mp_subscript = CPyDunder___getitem__binary___BinaryWord,
    .mp_length = CPyDunder___len__binary___BinaryWord,
};
static PyObject *CPyDunder___add__binary___BinaryWord(PyObject *obj_left, PyObject *obj_right) {
    PyObject *arg_left;
    if (likely(Py_TYPE(obj_left) == CPyType_binary___BinaryWord))
        arg_left = obj_left;
    else {
        goto typefail;
    }
    PyObject *arg_right;
    if (likely(Py_TYPE(obj_right) == CPyType_binary___BinaryWord))
        arg_right = obj_right;
    else {
        goto typefail;
    }
    return CPyDef_binary___BinaryWord_____add__(arg_left, arg_right);
typefail: ;
    return CPy_CallReverseOpMethod(obj_left, obj_right, "+", mypyc_interned_str.__radd__);
}
static PyNumberMethods binary___BinaryWord_as_number = {
    .nb_add = CPyDunder___add__binary___BinaryWord,
};
static PyObject *CPyDunder__RichCompare_binary___BinaryWord(PyObject *obj_lhs, PyObject *obj_rhs, int op) {
    switch (op) {
        case Py_EQ: {
            PyObject *arg_lhs;
            if (likely(Py_TYPE(obj_lhs) == CPyType_binary___BinaryWord))
                arg_lhs = obj_lhs;
            else {
                CPy_TypeError("tandem.binary.BinaryWord", obj_lhs); 
                return NULL;
            }
            PyObject *arg_rhs = obj_rhs;
            return CPyDef_binary___BinaryWord_____eq__(arg_lhs, arg_rhs);
        }
        case Py_LT: {
            PyObject *arg_lhs;
            if (likely(Py_TYPE(obj_lhs) == CPyType_binary___BinaryWord))
                arg_lhs = obj_lhs;
            else {
                CPy_TypeError("tandem.binary.BinaryWord", obj_lhs); 
                return NULL;
            }
            PyObject *arg_rhs = obj_rhs;
            return CPyDef_binary___BinaryWord_____lt__(arg_lhs, arg_rhs);
        }
        case Py_NE: {
            PyObject *arg_lhs;
            if (likely(Py_TYPE(obj_lhs) == CPyType_binary___BinaryWord))
                arg_lhs = obj_lhs;
            else {
                CPy_TypeError("tandem.binary.BinaryWord", obj_lhs); 
                return NULL;
            }
            PyObject *arg_rhs = obj_rhs;
            return CPyDef_binary___BinaryWord_____ne__(arg_lhs, arg_rhs);
        }
    }
    Py_INCREF(Py_NotImplemented);
    return Py_NotImplemented;
}
PyObject *CPyDef_binary_____mypyc__BinaryWord_setup(PyObject *cpy_r_type);
PyObject *CPyDef_binary___BinaryWord(CPyTagged cpy_r_val, CPyTagged cpy_r_n);

static PyObject *
binary___BinaryWord_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
    if (type != CPyType_binary___BinaryWord) {
        PyErr_SetString(PyExc_TypeError, "interpreted classes cannot inherit from compiled");
        return NULL;
    }
    PyObject *self = CPyDef_binary_____mypyc__BinaryWord_setup((PyObject*)type);
    if (self == NULL)
        return NULL;
    PyObject *ret = CPyPy_binary___BinaryWord_____init__(self, args, kwds);
    if (ret == NULL)
        return NULL;
    return self;
}

static int
binary___BinaryWord_traverse(tandem___binary___BinaryWordObject *self, visitproc visit, void *arg)
{
    if (CPyTagged_CheckLong(self->_val)) {
        Py_VISIT(CPyTagged_LongAsObject(self->_val));
    }
    if (CPyTagged_CheckLong(self->_n)) {
        Py_VISIT(CPyTagged_LongAsObject(self->_n));
    }
    if (CPyTagged_CheckLong(self->__hash)) {
        Py_VISIT(CPyTagged_LongAsObject(self->__hash));
    }
    return 0;
}

static int
binary___BinaryWord_clear(tandem___binary___BinaryWordObject *self)
{
    if (CPyTagged_CheckLong(self->_val)) {
        CPyTagged __tmp = self->_val;
        self->_val = CPY_INT_TAG;
        Py_XDECREF(CPyTagged_LongAsObject(__tmp));
    }
    if (CPyTagged_CheckLong(self->_n)) {
        CPyTagged __tmp = self->_n;
        self->_n = CPY_INT_TAG;
        Py_XDECREF(CPyTagged_LongAsObject(__tmp));
    }
    if (CPyTagged_CheckLong(self->__hash)) {
        CPyTagged __tmp = self->__hash;
        self->__hash = CPY_INT_TAG;
        Py_XDECREF(CPyTagged_LongAsObject(__tmp));
    }
    return 0;
}

static void
binary___BinaryWord_dealloc(tandem___binary___BinaryWordObject *self)
{
    PyObject_GC_UnTrack(self);
    CPy_TRASHCAN_BEGIN(self, binary___BinaryWord_dealloc)
    binary___BinaryWord_clear(self);
    Py_TYPE(self)->tp_free((PyObject *)self);
    CPy_TRASHCAN_END(self)
    done: ;
}

static CPyVTableItem binary___BinaryWord_vtable[44];
static bool
CPyDef_binary___BinaryWord_trait_vtable_setup(void)
{
    CPyVTableItem binary___BinaryWord_vtable_scratch[] = {
        (CPyVTableItem)CPyDef_binary___BinaryWord_____init__,
        (CPyVTableItem)CPyDef_binary___BinaryWord___from_str,
        (CPyVTableItem)CPyDef_binary___BinaryWord___from_seq,
        (CPyVTableItem)CPyDef_binary___BinaryWord___from_key,
        (CPyVTableItem)CPyDef_binary___BinaryWord___key,
        (CPyVTableItem)CPyDef_binary___BinaryWord_____hash__,
        (CPyVTableItem)CPyDef_binary___BinaryWord_____eq__,
        (CPyVTableItem)CPyDef_binary___BinaryWord_____lt__,
        (CPyVTableItem)CPyDef_binary___BinaryWord_____len__,
        (CPyVTableItem)CPyDef_binary___BinaryWord_____repr__,
        (CPyVTableItem)CPyDef_binary___BinaryWord_____str__,
        (CPyVTableItem)CPyDef_binary___BinaryWord_____getitem__,
        (CPyVTableItem)CPyDef_binary___BinaryWord___slice,
        (CPyVTableItem)CPyDef_binary___BinaryWord___subword,
        (CPyVTableItem)CPyDef_binary___BinaryWord___to_list,
        (CPyVTableItem)CPyDef_binary___BinaryWord____check_repeat,
        (CPyVTableItem)CPyDef_binary___BinaryWord___is_square_free,
        (CPyVTableItem)CPyDef_binary___BinaryWord___is_root,
        (CPyVTableItem)CPyDef_binary___BinaryWord___is_binary_root,
        (CPyVTableItem)CPyDef_binary___BinaryWord___tandem_repeats,
        (CPyVTableItem)CPyDef_binary___BinaryWord___deduplicate,
        (CPyVTableItem)CPyDef_binary___BinaryWord___deduplicate_safe,
        (CPyVTableItem)CPyDef_binary___BinaryWord___all_deduplications,
        (CPyVTableItem)CPyDef_binary___BinaryWord___all_dedup_with_ops,
        (CPyVTableItem)CPyDef_binary___BinaryWord___duplicate,
        (CPyVTableItem)CPyDef_binary___BinaryWord___all_duplications,
        (CPyVTableItem)CPyDef_binary___BinaryWord___N_k,
        (CPyVTableItem)CPyDef_binary___BinaryWord___kmer_lower_bound,
        (CPyVTableItem)CPyDef_binary___BinaryWord___best_kmer_lower_bound,
        (CPyVTableItem)CPyDef_binary___BinaryWord___weight,
        (CPyVTableItem)CPyDef_binary___BinaryWord___complement,
        (CPyVTableItem)CPyDef_binary___BinaryWord___reversal,
        (CPyVTableItem)CPyDef_binary___BinaryWord___concatenate,
        (CPyVTableItem)CPyDef_binary___BinaryWord_____add__,
        (CPyVTableItem)CPyDef_binary___BinaryWord___symbol_counts,
        (CPyVTableItem)CPyDef_binary___BinaryWord___is_even,
        (CPyVTableItem)CPyDef_binary___BinaryWord___all_of_length,
        (CPyVTableItem)CPyDef_binary___BinaryWord___all_square_free_of_length,
        (CPyVTableItem)CPyDef_binary___BinaryWord___roots,
        (CPyVTableItem)CPyDef_binary___BinaryWord___de_bruijn,
        (CPyVTableItem)CPyDef_binary___BinaryWord___thue_morse,
        (CPyVTableItem)CPyDef_binary___BinaryWord___fibonacci_word,
        (CPyVTableItem)CPyDef_binary___BinaryWord___highlight_repeats,
        (CPyVTableItem)CPyDef_binary___BinaryWord_____ne__,
    };
    memcpy(binary___BinaryWord_vtable, binary___BinaryWord_vtable_scratch, sizeof(binary___BinaryWord_vtable));
    return 1;
}

static bool
CPyDef_binary___BinaryWord_coroutine_setup(PyObject *type)
{
    return 1;
}

static PyObject *
binary___BinaryWord_get_val(tandem___binary___BinaryWordObject *self, void *closure);
static int
binary___BinaryWord_set_val(tandem___binary___BinaryWordObject *self, PyObject *value, void *closure);
static PyObject *
binary___BinaryWord_get_n(tandem___binary___BinaryWordObject *self, void *closure);
static int
binary___BinaryWord_set_n(tandem___binary___BinaryWordObject *self, PyObject *value, void *closure);
static PyObject *
binary___BinaryWord_get__hash(tandem___binary___BinaryWordObject *self, void *closure);
static int
binary___BinaryWord_set__hash(tandem___binary___BinaryWordObject *self, PyObject *value, void *closure);
static PyObject *
binary___BinaryWord_get_key(tandem___binary___BinaryWordObject *self, void *closure);
static PyObject *
binary___BinaryWord_get_is_square_free(tandem___binary___BinaryWordObject *self, void *closure);
static PyObject *
binary___BinaryWord_get_is_root(tandem___binary___BinaryWordObject *self, void *closure);
static PyObject *
binary___BinaryWord_get_weight(tandem___binary___BinaryWordObject *self, void *closure);
static PyObject *
binary___BinaryWord_get_complement(tandem___binary___BinaryWordObject *self, void *closure);
static PyObject *
binary___BinaryWord_get_reversal(tandem___binary___BinaryWordObject *self, void *closure);
static PyObject *
binary___BinaryWord_get_symbol_counts(tandem___binary___BinaryWordObject *self, void *closure);
static PyObject *
binary___BinaryWord_get_is_even(tandem___binary___BinaryWordObject *self, void *closure);

static PyGetSetDef binary___BinaryWord_getseters[] = {
    {"val",
     (getter)binary___BinaryWord_get_val, (setter)binary___BinaryWord_set_val,
     NULL, NULL},
    {"n",
     (getter)binary___BinaryWord_get_n, (setter)binary___BinaryWord_set_n,
     NULL, NULL},
    {"_hash",
     (getter)binary___BinaryWord_get__hash, (setter)binary___BinaryWord_set__hash,
     NULL, NULL},
    {"key",
     (getter)binary___BinaryWord_get_key,
    NULL, NULL, NULL},
    {"is_square_free",
     (getter)binary___BinaryWord_get_is_square_free,
    NULL, NULL, NULL},
    {"is_root",
     (getter)binary___BinaryWord_get_is_root,
    NULL, NULL, NULL},
    {"weight",
     (getter)binary___BinaryWord_get_weight,
    NULL, NULL, NULL},
    {"complement",
     (getter)binary___BinaryWord_get_complement,
    NULL, NULL, NULL},
    {"reversal",
     (getter)binary___BinaryWord_get_reversal,
    NULL, NULL, NULL},
    {"symbol_counts",
     (getter)binary___BinaryWord_get_symbol_counts,
    NULL, NULL, NULL},
    {"is_even",
     (getter)binary___BinaryWord_get_is_even,
    NULL, NULL, NULL},
    {NULL}  /* Sentinel */
};

static PyMethodDef binary___BinaryWord_methods[] = {
    {"__internal_mypyc_setup", (PyCFunction)CPyDef_binary_____mypyc__BinaryWord_setup, METH_O, NULL},
    {"__init__",
     (PyCFunction)CPyPy_binary___BinaryWord_____init__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__init__($self, val, n)\n--\n\n")},
    {"from_str",
     (PyCFunction)CPyPy_binary___BinaryWord___from_str,
     METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("from_str(s)\n--\n\n")},
    {"from_seq",
     (PyCFunction)CPyPy_binary___BinaryWord___from_seq,
     METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("from_seq(seq)\n--\n\n")},
    {"from_key",
     (PyCFunction)CPyPy_binary___BinaryWord___from_key,
     METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("from_key(key)\n--\n\n")},
    {"__hash__",
     (PyCFunction)CPyPy_binary___BinaryWord_____hash__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__hash__($self)\n--\n\n")},
    {"__eq__",
     (PyCFunction)CPyPy_binary___BinaryWord_____eq__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__eq__($self, other, /)\n--\n\n")},
    {"__lt__",
     (PyCFunction)CPyPy_binary___BinaryWord_____lt__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__lt__($self, other, /)\n--\n\n")},
    {"__len__",
     (PyCFunction)CPyPy_binary___BinaryWord_____len__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__len__($self, /)\n--\n\n")},
    {"__repr__",
     (PyCFunction)CPyPy_binary___BinaryWord_____repr__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__repr__($self, /)\n--\n\n")},
    {"__str__",
     (PyCFunction)CPyPy_binary___BinaryWord_____str__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__str__($self, /)\n--\n\n")},
    {"__getitem__",
     (PyCFunction)CPyPy_binary___BinaryWord_____getitem__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__getitem__($self, i, /)\n--\n\n")},
    {"slice",
     (PyCFunction)CPyPy_binary___BinaryWord___slice,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("slice($self, i, j)\n--\n\n")},
    {"subword",
     (PyCFunction)CPyPy_binary___BinaryWord___subword,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("subword($self, i, j)\n--\n\n")},
    {"to_list",
     (PyCFunction)CPyPy_binary___BinaryWord___to_list,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("to_list($self)\n--\n\n")},
    {"_check_repeat",
     (PyCFunction)CPyPy_binary___BinaryWord____check_repeat,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("_check_repeat($self, i, p)\n--\n\n")},
    {"is_binary_root",
     (PyCFunction)CPyPy_binary___BinaryWord___is_binary_root,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("is_binary_root($self)\n--\n\n")},
    {"tandem_repeats",
     (PyCFunction)CPyPy_binary___BinaryWord___tandem_repeats,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("tandem_repeats($self)\n--\n\n")},
    {"deduplicate",
     (PyCFunction)CPyPy_binary___BinaryWord___deduplicate,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("deduplicate($self, i, p)\n--\n\n")},
    {"deduplicate_safe",
     (PyCFunction)CPyPy_binary___BinaryWord___deduplicate_safe,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("deduplicate_safe($self, i, p)\n--\n\n")},
    {"all_deduplications",
     (PyCFunction)CPyPy_binary___BinaryWord___all_deduplications,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("all_deduplications($self)\n--\n\n")},
    {"all_dedup_with_ops",
     (PyCFunction)CPyPy_binary___BinaryWord___all_dedup_with_ops,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("all_dedup_with_ops($self)\n--\n\n")},
    {"duplicate",
     (PyCFunction)CPyPy_binary___BinaryWord___duplicate,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("duplicate($self, i, p)\n--\n\n")},
    {"all_duplications",
     (PyCFunction)CPyPy_binary___BinaryWord___all_duplications,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("all_duplications($self, max_len=None)\n--\n\n")},
    {"N_k",
     (PyCFunction)CPyPy_binary___BinaryWord___N_k,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("N_k($self, k)\n--\n\n")},
    {"kmer_lower_bound",
     (PyCFunction)CPyPy_binary___BinaryWord___kmer_lower_bound,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("kmer_lower_bound($self, k)\n--\n\n")},
    {"best_kmer_lower_bound",
     (PyCFunction)CPyPy_binary___BinaryWord___best_kmer_lower_bound,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("best_kmer_lower_bound($self)\n--\n\n")},
    {"concatenate",
     (PyCFunction)CPyPy_binary___BinaryWord___concatenate,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("concatenate($self, other)\n--\n\n")},
    {"__add__",
     (PyCFunction)CPyPy_binary___BinaryWord_____add__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__add__($self, other, /)\n--\n\n")},
    {"all_of_length",
     (PyCFunction)CPyPy_binary___BinaryWord___all_of_length,
     METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("all_of_length(n)\n--\n\n")},
    {"all_square_free_of_length",
     (PyCFunction)CPyPy_binary___BinaryWord___all_square_free_of_length,
     METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("all_square_free_of_length(n)\n--\n\n")},
    {"roots",
     (PyCFunction)CPyPy_binary___BinaryWord___roots,
     METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("roots()\n--\n\n")},
    {"de_bruijn",
     (PyCFunction)CPyPy_binary___BinaryWord___de_bruijn,
     METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("de_bruijn(n)\n--\n\n")},
    {"thue_morse",
     (PyCFunction)CPyPy_binary___BinaryWord___thue_morse,
     METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("thue_morse(n)\n--\n\n")},
    {"fibonacci_word",
     (PyCFunction)CPyPy_binary___BinaryWord___fibonacci_word,
     METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("fibonacci_word(n)\n--\n\n")},
    {"highlight_repeats",
     (PyCFunction)CPyPy_binary___BinaryWord___highlight_repeats,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("highlight_repeats($self)\n--\n\n")},
    {"__ne__",
     (PyCFunction)CPyPy_binary___BinaryWord_____ne__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__ne__($rhs)\n--\n\n")},
    {"__setstate__", (PyCFunction)CPyPickle_SetState, METH_O, NULL},
    {"__getstate__", (PyCFunction)CPyPickle_GetState, METH_NOARGS, NULL},
    {NULL}  /* Sentinel */
};

static PyTypeObject CPyType_binary___BinaryWord_template_ = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "BinaryWord",
    .tp_new = binary___BinaryWord_new,
    .tp_dealloc = (destructor)binary___BinaryWord_dealloc,
    .tp_traverse = (traverseproc)binary___BinaryWord_traverse,
    .tp_clear = (inquiry)binary___BinaryWord_clear,
    .tp_getset = binary___BinaryWord_getseters,
    .tp_methods = binary___BinaryWord_methods,
    .tp_hash = CPyDunder___hash__binary___BinaryWord,
    .tp_init = binary___BinaryWord_init,
    .tp_str = CPyDef_binary___BinaryWord_____str__,
    .tp_repr = CPyDef_binary___BinaryWord_____repr__,
    .tp_as_mapping = &binary___BinaryWord_as_mapping,
    .tp_as_number = &binary___BinaryWord_as_number,
    .tp_richcompare = CPyDunder__RichCompare_binary___BinaryWord,
    .tp_basicsize = sizeof(tandem___binary___BinaryWordObject),
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HEAPTYPE | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HAVE_GC,
    .tp_doc = PyDoc_STR("BinaryWord(val, n)\n--\n\n"),
};
static PyTypeObject *CPyType_binary___BinaryWord_template = &CPyType_binary___BinaryWord_template_;

PyObject *CPyDef_binary_____mypyc__BinaryWord_setup(PyObject *cpy_r_type)
{
    PyTypeObject *type = (PyTypeObject*)cpy_r_type;
    tandem___binary___BinaryWordObject *self;
    self = (tandem___binary___BinaryWordObject *)type->tp_alloc(type, 0);
    if (self == NULL)
        return NULL;
    self->vtable = binary___BinaryWord_vtable;
    self->_val = CPY_INT_TAG;
    self->_n = CPY_INT_TAG;
    self->__hash = CPY_INT_TAG;
    return (PyObject *)self;
}

PyObject *CPyDef_binary___BinaryWord(CPyTagged cpy_r_val, CPyTagged cpy_r_n)
{
    PyObject *self = CPyDef_binary_____mypyc__BinaryWord_setup((PyObject *)CPyType_binary___BinaryWord);
    if (self == NULL)
        return NULL;
    char res = CPyDef_binary___BinaryWord_____init__(self, cpy_r_val, cpy_r_n);
    if (res == 2) {
        Py_DECREF(self);
        return NULL;
    }
    return self;
}

static PyObject *
binary___BinaryWord_get_val(tandem___binary___BinaryWordObject *self, void *closure)
{
    if (unlikely(self->_val == CPY_INT_TAG)) {
        PyErr_SetString(PyExc_AttributeError,
            "attribute 'val' of 'BinaryWord' undefined");
        return NULL;
    }
    CPyTagged_INCREF(self->_val);
    PyObject *retval = CPyTagged_StealAsObject(self->_val);
    return retval;
}

static int
binary___BinaryWord_set_val(tandem___binary___BinaryWordObject *self, PyObject *value, void *closure)
{
    if (value == NULL) {
        PyErr_SetString(PyExc_AttributeError,
            "'BinaryWord' object attribute 'val' cannot be deleted");
        return -1;
    }
    if (self->_val != CPY_INT_TAG) {
        CPyTagged_DECREF(self->_val);
    }
    CPyTagged tmp;
    if (likely(PyLong_Check(value)))
        tmp = CPyTagged_FromObject(value);
    else {
        CPy_TypeError("int", value); return -1;
    }
    CPyTagged_INCREF(tmp);
    self->_val = tmp;
    return 0;
}

static PyObject *
binary___BinaryWord_get_n(tandem___binary___BinaryWordObject *self, void *closure)
{
    if (unlikely(self->_n == CPY_INT_TAG)) {
        PyErr_SetString(PyExc_AttributeError,
            "attribute 'n' of 'BinaryWord' undefined");
        return NULL;
    }
    CPyTagged_INCREF(self->_n);
    PyObject *retval = CPyTagged_StealAsObject(self->_n);
    return retval;
}

static int
binary___BinaryWord_set_n(tandem___binary___BinaryWordObject *self, PyObject *value, void *closure)
{
    if (value == NULL) {
        PyErr_SetString(PyExc_AttributeError,
            "'BinaryWord' object attribute 'n' cannot be deleted");
        return -1;
    }
    if (self->_n != CPY_INT_TAG) {
        CPyTagged_DECREF(self->_n);
    }
    CPyTagged tmp;
    if (likely(PyLong_Check(value)))
        tmp = CPyTagged_FromObject(value);
    else {
        CPy_TypeError("int", value); return -1;
    }
    CPyTagged_INCREF(tmp);
    self->_n = tmp;
    return 0;
}

static PyObject *
binary___BinaryWord_get__hash(tandem___binary___BinaryWordObject *self, void *closure)
{
    if (unlikely(self->__hash == CPY_INT_TAG)) {
        PyErr_SetString(PyExc_AttributeError,
            "attribute '_hash' of 'BinaryWord' undefined");
        return NULL;
    }
    CPyTagged_INCREF(self->__hash);
    PyObject *retval = CPyTagged_StealAsObject(self->__hash);
    return retval;
}

static int
binary___BinaryWord_set__hash(tandem___binary___BinaryWordObject *self, PyObject *value, void *closure)
{
    if (value == NULL) {
        PyErr_SetString(PyExc_AttributeError,
            "'BinaryWord' object attribute '_hash' cannot be deleted");
        return -1;
    }
    if (self->__hash != CPY_INT_TAG) {
        CPyTagged_DECREF(self->__hash);
    }
    CPyTagged tmp;
    if (likely(PyLong_Check(value)))
        tmp = CPyTagged_FromObject(value);
    else {
        CPy_TypeError("int", value); return -1;
    }
    CPyTagged_INCREF(tmp);
    self->__hash = tmp;
    return 0;
}

static PyObject *
binary___BinaryWord_get_key(tandem___binary___BinaryWordObject *self, void *closure)
{
    tuple_T2II retval = CPyDef_binary___BinaryWord___key((PyObject *) self);
    if (retval.f0 == CPY_INT_TAG) {
        return NULL;
    }
    PyObject *retbox = PyTuple_New(2);
    if (unlikely(retbox == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp1 = CPyTagged_StealAsObject(retval.f0);
    PyTuple_SET_ITEM(retbox, 0, __tmp1);
    PyObject *__tmp2 = CPyTagged_StealAsObject(retval.f1);
    PyTuple_SET_ITEM(retbox, 1, __tmp2);
    return retbox;
}

static PyObject *
binary___BinaryWord_get_is_square_free(tandem___binary___BinaryWordObject *self, void *closure)
{
    char retval = CPyDef_binary___BinaryWord___is_square_free((PyObject *) self);
    if (retval == 2) {
        return NULL;
    }
    PyObject *retbox = retval ? Py_True : Py_False;
    CPy_INCREF(retbox);
    return retbox;
}

static PyObject *
binary___BinaryWord_get_is_root(tandem___binary___BinaryWordObject *self, void *closure)
{
    char retval = CPyDef_binary___BinaryWord___is_root((PyObject *) self);
    if (retval == 2) {
        return NULL;
    }
    PyObject *retbox = retval ? Py_True : Py_False;
    CPy_INCREF(retbox);
    return retbox;
}

static PyObject *
binary___BinaryWord_get_weight(tandem___binary___BinaryWordObject *self, void *closure)
{
    CPyTagged retval = CPyDef_binary___BinaryWord___weight((PyObject *) self);
    if (retval == CPY_INT_TAG) {
        return NULL;
    }
    PyObject *retbox = CPyTagged_StealAsObject(retval);
    return retbox;
}

static PyObject *
binary___BinaryWord_get_complement(tandem___binary___BinaryWordObject *self, void *closure)
{
    return CPyDef_binary___BinaryWord___complement((PyObject *) self);
}

static PyObject *
binary___BinaryWord_get_reversal(tandem___binary___BinaryWordObject *self, void *closure)
{
    return CPyDef_binary___BinaryWord___reversal((PyObject *) self);
}

static PyObject *
binary___BinaryWord_get_symbol_counts(tandem___binary___BinaryWordObject *self, void *closure)
{
    tuple_T2II retval = CPyDef_binary___BinaryWord___symbol_counts((PyObject *) self);
    if (retval.f0 == CPY_INT_TAG) {
        return NULL;
    }
    PyObject *retbox = PyTuple_New(2);
    if (unlikely(retbox == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp3 = CPyTagged_StealAsObject(retval.f0);
    PyTuple_SET_ITEM(retbox, 0, __tmp3);
    PyObject *__tmp4 = CPyTagged_StealAsObject(retval.f1);
    PyTuple_SET_ITEM(retbox, 1, __tmp4);
    return retbox;
}

static PyObject *
binary___BinaryWord_get_is_even(tandem___binary___BinaryWordObject *self, void *closure)
{
    char retval = CPyDef_binary___BinaryWord___is_even((PyObject *) self);
    if (retval == 2) {
        return NULL;
    }
    PyObject *retbox = retval ? Py_True : Py_False;
    CPy_INCREF(retbox);
    return retbox;
}

PyObject *CPyDef_binary_____mypyc__all_of_length_BinaryWord_env_setup(PyObject *cpy_r_type);
PyObject *CPyDef_binary___all_of_length_BinaryWord_env(void);

static PyObject *
binary___all_of_length_BinaryWord_env_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
    if (type != CPyType_binary___all_of_length_BinaryWord_env) {
        PyErr_SetString(PyExc_TypeError, "interpreted classes cannot inherit from compiled");
        return NULL;
    }
    PyObject *self = CPyDef_binary_____mypyc__all_of_length_BinaryWord_env_setup((PyObject*)type);
    if (self == NULL)
        return NULL;
    return self;
}

static int
binary___all_of_length_BinaryWord_env_traverse(tandem___binary___all_of_length_BinaryWord_envObject *self, visitproc visit, void *arg)
{
    Py_VISIT(self->___mypyc_self__);
    if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__n)) {
        Py_VISIT(CPyTagged_LongAsObject(self->___mypyc_generator_attribute__n));
    }
    Py_VISIT(self->_type);
    Py_VISIT(self->_value);
    Py_VISIT(self->_traceback);
    Py_VISIT(self->_arg);
    if (CPyTagged_CheckLong(self->___mypyc_temp__0)) {
        Py_VISIT(CPyTagged_LongAsObject(self->___mypyc_temp__0));
    }
    if (CPyTagged_CheckLong(self->___mypyc_temp__1)) {
        Py_VISIT(CPyTagged_LongAsObject(self->___mypyc_temp__1));
    }
    if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__v)) {
        Py_VISIT(CPyTagged_LongAsObject(self->___mypyc_generator_attribute__v));
    }
    return 0;
}

static int
binary___all_of_length_BinaryWord_env_clear(tandem___binary___all_of_length_BinaryWord_envObject *self)
{
    Py_CLEAR(self->___mypyc_self__);
    if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__n)) {
        CPyTagged __tmp = self->___mypyc_generator_attribute__n;
        self->___mypyc_generator_attribute__n = CPY_INT_TAG;
        Py_XDECREF(CPyTagged_LongAsObject(__tmp));
    }
    Py_CLEAR(self->_type);
    Py_CLEAR(self->_value);
    Py_CLEAR(self->_traceback);
    Py_CLEAR(self->_arg);
    if (CPyTagged_CheckLong(self->___mypyc_temp__0)) {
        CPyTagged __tmp = self->___mypyc_temp__0;
        self->___mypyc_temp__0 = CPY_INT_TAG;
        Py_XDECREF(CPyTagged_LongAsObject(__tmp));
    }
    if (CPyTagged_CheckLong(self->___mypyc_temp__1)) {
        CPyTagged __tmp = self->___mypyc_temp__1;
        self->___mypyc_temp__1 = CPY_INT_TAG;
        Py_XDECREF(CPyTagged_LongAsObject(__tmp));
    }
    if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__v)) {
        CPyTagged __tmp = self->___mypyc_generator_attribute__v;
        self->___mypyc_generator_attribute__v = CPY_INT_TAG;
        Py_XDECREF(CPyTagged_LongAsObject(__tmp));
    }
    return 0;
}

static void
binary___all_of_length_BinaryWord_env_dealloc(tandem___binary___all_of_length_BinaryWord_envObject *self)
{
    PyObject_GC_UnTrack(self);
    if (binary___all_of_length_BinaryWord_env_free_instance == NULL) {
        binary___all_of_length_BinaryWord_env_free_instance = self;
        Py_CLEAR(self->___mypyc_self__);
        if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__n)) {
            CPyTagged __tmp = self->___mypyc_generator_attribute__n;
            self->___mypyc_generator_attribute__n = CPY_INT_TAG;
            Py_XDECREF(CPyTagged_LongAsObject(__tmp));
        } else {
            self->___mypyc_generator_attribute__n = CPY_INT_TAG;
        }
        Py_CLEAR(self->_type);
        Py_CLEAR(self->_value);
        Py_CLEAR(self->_traceback);
        Py_CLEAR(self->_arg);
        self->_stop_iter_ptr = NULL;
        self->___mypyc_next_label__ = -113;
        if (CPyTagged_CheckLong(self->___mypyc_temp__0)) {
            CPyTagged __tmp = self->___mypyc_temp__0;
            self->___mypyc_temp__0 = CPY_INT_TAG;
            Py_XDECREF(CPyTagged_LongAsObject(__tmp));
        } else {
            self->___mypyc_temp__0 = CPY_INT_TAG;
        }
        if (CPyTagged_CheckLong(self->___mypyc_temp__1)) {
            CPyTagged __tmp = self->___mypyc_temp__1;
            self->___mypyc_temp__1 = CPY_INT_TAG;
            Py_XDECREF(CPyTagged_LongAsObject(__tmp));
        } else {
            self->___mypyc_temp__1 = CPY_INT_TAG;
        }
        if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__v)) {
            CPyTagged __tmp = self->___mypyc_generator_attribute__v;
            self->___mypyc_generator_attribute__v = CPY_INT_TAG;
            Py_XDECREF(CPyTagged_LongAsObject(__tmp));
        } else {
            self->___mypyc_generator_attribute__v = CPY_INT_TAG;
        }
        return;
    }
    CPy_TRASHCAN_BEGIN(self, binary___all_of_length_BinaryWord_env_dealloc)
    binary___all_of_length_BinaryWord_env_clear(self);
    Py_TYPE(self)->tp_free((PyObject *)self);
    CPy_TRASHCAN_END(self)
    done: ;
}

static CPyVTableItem binary___all_of_length_BinaryWord_env_vtable[1];
static bool
CPyDef_binary___all_of_length_BinaryWord_env_trait_vtable_setup(void)
{
    CPyVTableItem binary___all_of_length_BinaryWord_env_vtable_scratch[] = {
        NULL
    };
    memcpy(binary___all_of_length_BinaryWord_env_vtable, binary___all_of_length_BinaryWord_env_vtable_scratch, sizeof(binary___all_of_length_BinaryWord_env_vtable));
    return 1;
}

static bool
CPyDef_binary___all_of_length_BinaryWord_env_coroutine_setup(PyObject *type)
{
    return 1;
}

static PyMethodDef binary___all_of_length_BinaryWord_env_methods[] = {
    {"__internal_mypyc_setup", (PyCFunction)CPyDef_binary_____mypyc__all_of_length_BinaryWord_env_setup, METH_O, NULL},
    {"__setstate__", (PyCFunction)CPyPickle_SetState, METH_O, NULL},
    {"__getstate__", (PyCFunction)CPyPickle_GetState, METH_NOARGS, NULL},
    {NULL}  /* Sentinel */
};

static PyTypeObject CPyType_binary___all_of_length_BinaryWord_env_template_ = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "all_of_length_BinaryWord_env",
    .tp_new = binary___all_of_length_BinaryWord_env_new,
    .tp_dealloc = (destructor)binary___all_of_length_BinaryWord_env_dealloc,
    .tp_traverse = (traverseproc)binary___all_of_length_BinaryWord_env_traverse,
    .tp_clear = (inquiry)binary___all_of_length_BinaryWord_env_clear,
    .tp_methods = binary___all_of_length_BinaryWord_env_methods,
    .tp_basicsize = sizeof(tandem___binary___all_of_length_BinaryWord_envObject),
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HEAPTYPE | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HAVE_GC,
    .tp_doc = PyDoc_STR("all_of_length_BinaryWord_env()\n--\n\n"),
};
static PyTypeObject *CPyType_binary___all_of_length_BinaryWord_env_template = &CPyType_binary___all_of_length_BinaryWord_env_template_;

PyObject *CPyDef_binary_____mypyc__all_of_length_BinaryWord_env_setup(PyObject *cpy_r_type)
{
    PyTypeObject *type = (PyTypeObject*)cpy_r_type;
    tandem___binary___all_of_length_BinaryWord_envObject *self;
    if (binary___all_of_length_BinaryWord_env_free_instance != NULL) {
        self = binary___all_of_length_BinaryWord_env_free_instance;
        binary___all_of_length_BinaryWord_env_free_instance = NULL;
        Py_SET_REFCNT(self, 1);
        PyObject_GC_Track(self);
        return (PyObject *)self;
    }
    self = (tandem___binary___all_of_length_BinaryWord_envObject *)type->tp_alloc(type, 0);
    if (self == NULL)
        return NULL;
    self->vtable = binary___all_of_length_BinaryWord_env_vtable;
    self->___mypyc_generator_attribute__n = CPY_INT_TAG;
    self->___mypyc_next_label__ = -113;
    self->___mypyc_temp__0 = CPY_INT_TAG;
    self->___mypyc_temp__1 = CPY_INT_TAG;
    self->___mypyc_generator_attribute__v = CPY_INT_TAG;
    return (PyObject *)self;
}

PyObject *CPyDef_binary___all_of_length_BinaryWord_env(void)
{
    PyObject *self = CPyDef_binary_____mypyc__all_of_length_BinaryWord_env_setup((PyObject *)CPyType_binary___all_of_length_BinaryWord_env);
    if (self == NULL)
        return NULL;
    return self;
}


PyObject *CPyDef_binary_____mypyc__all_of_length_BinaryWord_gen_setup(PyObject *cpy_r_type);
PyObject *CPyDef_binary___all_of_length_BinaryWord_gen(void);

static PyObject *
binary___all_of_length_BinaryWord_gen_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
    if (type != CPyType_binary___all_of_length_BinaryWord_gen) {
        PyErr_SetString(PyExc_TypeError, "interpreted classes cannot inherit from compiled");
        return NULL;
    }
    PyObject *self = CPyDef_binary_____mypyc__all_of_length_BinaryWord_gen_setup((PyObject*)type);
    if (self == NULL)
        return NULL;
    return self;
}

static int
binary___all_of_length_BinaryWord_gen_traverse(tandem___binary___all_of_length_BinaryWord_genObject *self, visitproc visit, void *arg)
{
    Py_VISIT(self->___mypyc_env__);
    return 0;
}

static int
binary___all_of_length_BinaryWord_gen_clear(tandem___binary___all_of_length_BinaryWord_genObject *self)
{
    Py_CLEAR(self->___mypyc_env__);
    return 0;
}

static void
binary___all_of_length_BinaryWord_gen_dealloc(tandem___binary___all_of_length_BinaryWord_genObject *self)
{
    PyObject_GC_UnTrack(self);
    if (binary___all_of_length_BinaryWord_gen_free_instance == NULL) {
        binary___all_of_length_BinaryWord_gen_free_instance = self;
        Py_CLEAR(self->___mypyc_env__);
        return;
    }
    CPy_TRASHCAN_BEGIN(self, binary___all_of_length_BinaryWord_gen_dealloc)
    binary___all_of_length_BinaryWord_gen_clear(self);
    Py_TYPE(self)->tp_free((PyObject *)self);
    CPy_TRASHCAN_END(self)
    done: ;
}

static CPyVTableItem binary___all_of_length_BinaryWord_gen_vtable[6];
static bool
CPyDef_binary___all_of_length_BinaryWord_gen_trait_vtable_setup(void)
{
    CPyVTableItem binary___all_of_length_BinaryWord_gen_vtable_scratch[] = {
        (CPyVTableItem)CPyDef_binary___all_of_length_BinaryWord_gen_____mypyc_generator_helper__,
        (CPyVTableItem)CPyDef_binary___all_of_length_BinaryWord_gen_____next__,
        (CPyVTableItem)CPyDef_binary___all_of_length_BinaryWord_gen___send,
        (CPyVTableItem)CPyDef_binary___all_of_length_BinaryWord_gen_____iter__,
        (CPyVTableItem)CPyDef_binary___all_of_length_BinaryWord_gen___throw,
        (CPyVTableItem)CPyDef_binary___all_of_length_BinaryWord_gen___close,
    };
    memcpy(binary___all_of_length_BinaryWord_gen_vtable, binary___all_of_length_BinaryWord_gen_vtable_scratch, sizeof(binary___all_of_length_BinaryWord_gen_vtable));
    return 1;
}

static bool
CPyDef_binary___all_of_length_BinaryWord_gen_coroutine_setup(PyObject *type)
{
    return 1;
}

static PyMethodDef binary___all_of_length_BinaryWord_gen_methods[] = {
    {"__internal_mypyc_setup", (PyCFunction)CPyDef_binary_____mypyc__all_of_length_BinaryWord_gen_setup, METH_O, NULL},
    {"__next__",
     (PyCFunction)CPyPy_binary___all_of_length_BinaryWord_gen_____next__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__next__()\n--\n\n")},
    {"send",
     (PyCFunction)CPyPy_binary___all_of_length_BinaryWord_gen___send,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("send($arg)\n--\n\n")},
    {"__iter__",
     (PyCFunction)CPyPy_binary___all_of_length_BinaryWord_gen_____iter__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__iter__()\n--\n\n")},
    {"throw",
     (PyCFunction)CPyPy_binary___all_of_length_BinaryWord_gen___throw,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR(NULL)},
    {"close",
     (PyCFunction)CPyPy_binary___all_of_length_BinaryWord_gen___close,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("close()\n--\n\n")},
    {"__setstate__", (PyCFunction)CPyPickle_SetState, METH_O, NULL},
    {"__getstate__", (PyCFunction)CPyPickle_GetState, METH_NOARGS, NULL},
    {NULL}  /* Sentinel */
};

static PyTypeObject CPyType_binary___all_of_length_BinaryWord_gen_template_ = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "all_of_length_BinaryWord_gen",
    .tp_new = binary___all_of_length_BinaryWord_gen_new,
    .tp_dealloc = (destructor)binary___all_of_length_BinaryWord_gen_dealloc,
    .tp_traverse = (traverseproc)binary___all_of_length_BinaryWord_gen_traverse,
    .tp_clear = (inquiry)binary___all_of_length_BinaryWord_gen_clear,
    .tp_methods = binary___all_of_length_BinaryWord_gen_methods,
    .tp_iter = CPyDef_binary___all_of_length_BinaryWord_gen_____iter__,
    .tp_iternext = CPyDef_binary___all_of_length_BinaryWord_gen_____next__,
    .tp_basicsize = sizeof(tandem___binary___all_of_length_BinaryWord_genObject),
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HEAPTYPE | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HAVE_GC,
    .tp_doc = PyDoc_STR("all_of_length_BinaryWord_gen()\n--\n\n"),
};
static PyTypeObject *CPyType_binary___all_of_length_BinaryWord_gen_template = &CPyType_binary___all_of_length_BinaryWord_gen_template_;

PyObject *CPyDef_binary_____mypyc__all_of_length_BinaryWord_gen_setup(PyObject *cpy_r_type)
{
    PyTypeObject *type = (PyTypeObject*)cpy_r_type;
    tandem___binary___all_of_length_BinaryWord_genObject *self;
    if (binary___all_of_length_BinaryWord_gen_free_instance != NULL) {
        self = binary___all_of_length_BinaryWord_gen_free_instance;
        binary___all_of_length_BinaryWord_gen_free_instance = NULL;
        Py_SET_REFCNT(self, 1);
        PyObject_GC_Track(self);
        return (PyObject *)self;
    }
    self = (tandem___binary___all_of_length_BinaryWord_genObject *)type->tp_alloc(type, 0);
    if (self == NULL)
        return NULL;
    self->vtable = binary___all_of_length_BinaryWord_gen_vtable;
    return (PyObject *)self;
}

PyObject *CPyDef_binary___all_of_length_BinaryWord_gen(void)
{
    PyObject *self = CPyDef_binary_____mypyc__all_of_length_BinaryWord_gen_setup((PyObject *)CPyType_binary___all_of_length_BinaryWord_gen);
    if (self == NULL)
        return NULL;
    return self;
}


PyObject *CPyDef_binary_____mypyc__de_bruijn_BinaryWord_env_setup(PyObject *cpy_r_type);
PyObject *CPyDef_binary___de_bruijn_BinaryWord_env(void);

static PyObject *
binary___de_bruijn_BinaryWord_env_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
    if (type != CPyType_binary___de_bruijn_BinaryWord_env) {
        PyErr_SetString(PyExc_TypeError, "interpreted classes cannot inherit from compiled");
        return NULL;
    }
    PyObject *self = CPyDef_binary_____mypyc__de_bruijn_BinaryWord_env_setup((PyObject*)type);
    if (self == NULL)
        return NULL;
    return self;
}

static int
binary___de_bruijn_BinaryWord_env_traverse(tandem___binary___de_bruijn_BinaryWord_envObject *self, visitproc visit, void *arg)
{
    Py_VISIT(self->___mypyc_self__);
    if (CPyTagged_CheckLong(self->_n)) {
        Py_VISIT(CPyTagged_LongAsObject(self->_n));
    }
    Py_VISIT(self->_a);
    Py_VISIT(self->_seq);
    Py_VISIT(self->__gen);
    return 0;
}

static int
binary___de_bruijn_BinaryWord_env_clear(tandem___binary___de_bruijn_BinaryWord_envObject *self)
{
    Py_CLEAR(self->___mypyc_self__);
    if (CPyTagged_CheckLong(self->_n)) {
        CPyTagged __tmp = self->_n;
        self->_n = CPY_INT_TAG;
        Py_XDECREF(CPyTagged_LongAsObject(__tmp));
    }
    Py_CLEAR(self->_a);
    Py_CLEAR(self->_seq);
    Py_CLEAR(self->__gen);
    return 0;
}

static void
binary___de_bruijn_BinaryWord_env_dealloc(tandem___binary___de_bruijn_BinaryWord_envObject *self)
{
    PyObject_GC_UnTrack(self);
    if (binary___de_bruijn_BinaryWord_env_free_instance == NULL) {
        binary___de_bruijn_BinaryWord_env_free_instance = self;
        Py_CLEAR(self->___mypyc_self__);
        if (CPyTagged_CheckLong(self->_n)) {
            CPyTagged __tmp = self->_n;
            self->_n = CPY_INT_TAG;
            Py_XDECREF(CPyTagged_LongAsObject(__tmp));
        } else {
            self->_n = CPY_INT_TAG;
        }
        Py_CLEAR(self->_a);
        Py_CLEAR(self->_seq);
        Py_CLEAR(self->__gen);
        return;
    }
    CPy_TRASHCAN_BEGIN(self, binary___de_bruijn_BinaryWord_env_dealloc)
    binary___de_bruijn_BinaryWord_env_clear(self);
    Py_TYPE(self)->tp_free((PyObject *)self);
    CPy_TRASHCAN_END(self)
    done: ;
}

static CPyVTableItem binary___de_bruijn_BinaryWord_env_vtable[1];
static bool
CPyDef_binary___de_bruijn_BinaryWord_env_trait_vtable_setup(void)
{
    CPyVTableItem binary___de_bruijn_BinaryWord_env_vtable_scratch[] = {
        NULL
    };
    memcpy(binary___de_bruijn_BinaryWord_env_vtable, binary___de_bruijn_BinaryWord_env_vtable_scratch, sizeof(binary___de_bruijn_BinaryWord_env_vtable));
    return 1;
}

static bool
CPyDef_binary___de_bruijn_BinaryWord_env_coroutine_setup(PyObject *type)
{
    return 1;
}

static PyMethodDef binary___de_bruijn_BinaryWord_env_methods[] = {
    {"__internal_mypyc_setup", (PyCFunction)CPyDef_binary_____mypyc__de_bruijn_BinaryWord_env_setup, METH_O, NULL},
    {"__setstate__", (PyCFunction)CPyPickle_SetState, METH_O, NULL},
    {"__getstate__", (PyCFunction)CPyPickle_GetState, METH_NOARGS, NULL},
    {NULL}  /* Sentinel */
};

static PyTypeObject CPyType_binary___de_bruijn_BinaryWord_env_template_ = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "de_bruijn_BinaryWord_env",
    .tp_new = binary___de_bruijn_BinaryWord_env_new,
    .tp_dealloc = (destructor)binary___de_bruijn_BinaryWord_env_dealloc,
    .tp_traverse = (traverseproc)binary___de_bruijn_BinaryWord_env_traverse,
    .tp_clear = (inquiry)binary___de_bruijn_BinaryWord_env_clear,
    .tp_methods = binary___de_bruijn_BinaryWord_env_methods,
    .tp_basicsize = sizeof(tandem___binary___de_bruijn_BinaryWord_envObject),
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HEAPTYPE | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HAVE_GC,
    .tp_doc = PyDoc_STR("de_bruijn_BinaryWord_env()\n--\n\n"),
};
static PyTypeObject *CPyType_binary___de_bruijn_BinaryWord_env_template = &CPyType_binary___de_bruijn_BinaryWord_env_template_;

PyObject *CPyDef_binary_____mypyc__de_bruijn_BinaryWord_env_setup(PyObject *cpy_r_type)
{
    PyTypeObject *type = (PyTypeObject*)cpy_r_type;
    tandem___binary___de_bruijn_BinaryWord_envObject *self;
    if (binary___de_bruijn_BinaryWord_env_free_instance != NULL) {
        self = binary___de_bruijn_BinaryWord_env_free_instance;
        binary___de_bruijn_BinaryWord_env_free_instance = NULL;
        Py_SET_REFCNT(self, 1);
        PyObject_GC_Track(self);
        return (PyObject *)self;
    }
    self = (tandem___binary___de_bruijn_BinaryWord_envObject *)type->tp_alloc(type, 0);
    if (self == NULL)
        return NULL;
    self->vtable = binary___de_bruijn_BinaryWord_env_vtable;
    self->_n = CPY_INT_TAG;
    return (PyObject *)self;
}

PyObject *CPyDef_binary___de_bruijn_BinaryWord_env(void)
{
    PyObject *self = CPyDef_binary_____mypyc__de_bruijn_BinaryWord_env_setup((PyObject *)CPyType_binary___de_bruijn_BinaryWord_env);
    if (self == NULL)
        return NULL;
    return self;
}


static PyObject *CPyDunder___get__binary____gen_de_bruijn_BinaryWord_obj(PyObject *self, PyObject *instance, PyObject *owner) {
    instance = instance ? instance : Py_None;
    return CPyDef_binary____gen_de_bruijn_BinaryWord_obj_____get__(self, instance, owner);
}
PyObject *CPyDef_binary_____mypyc___3_gen_de_bruijn_BinaryWord_obj_setup(PyObject *cpy_r_type);
PyObject *CPyDef_binary____gen_de_bruijn_BinaryWord_obj(void);

static PyObject *
binary____gen_de_bruijn_BinaryWord_obj_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
{
    if (type != CPyType_binary____gen_de_bruijn_BinaryWord_obj) {
        PyErr_SetString(PyExc_TypeError, "interpreted classes cannot inherit from compiled");
        return NULL;
    }
    PyObject *self = CPyDef_binary_____mypyc___3_gen_de_bruijn_BinaryWord_obj_setup((PyObject*)type);
    if (self == NULL)
        return NULL;
    return self;
}

static int
binary____gen_de_bruijn_BinaryWord_obj_traverse(tandem___binary____gen_de_bruijn_BinaryWord_objObject *self, visitproc visit, void *arg)
{
    Py_VISIT(self->___mypyc_env__);
    PyObject_VisitManagedDict((PyObject *)self, visit, arg);
    return 0;
}

static int
binary____gen_de_bruijn_BinaryWord_obj_clear(tandem___binary____gen_de_bruijn_BinaryWord_objObject *self)
{
    Py_CLEAR(self->___mypyc_env__);
    PyObject_ClearManagedDict((PyObject *)self);
    return 0;
}

static void
binary____gen_de_bruijn_BinaryWord_obj_dealloc(tandem___binary____gen_de_bruijn_BinaryWord_objObject *self)
{
    PyObject_GC_UnTrack(self);
    if (binary____gen_de_bruijn_BinaryWord_obj_free_instance == NULL) {
        binary____gen_de_bruijn_BinaryWord_obj_free_instance = self;
        Py_CLEAR(self->___mypyc_env__);
        return;
    }
    CPy_TRASHCAN_BEGIN(self, binary____gen_de_bruijn_BinaryWord_obj_dealloc)
    binary____gen_de_bruijn_BinaryWord_obj_clear(self);
    Py_TYPE(self)->tp_free((PyObject *)self);
    CPy_TRASHCAN_END(self)
    done: ;
}

static CPyVTableItem binary____gen_de_bruijn_BinaryWord_obj_vtable[2];
static bool
CPyDef_binary____gen_de_bruijn_BinaryWord_obj_trait_vtable_setup(void)
{
    CPyVTableItem binary____gen_de_bruijn_BinaryWord_obj_vtable_scratch[] = {
        (CPyVTableItem)CPyDef_binary____gen_de_bruijn_BinaryWord_obj_____call__,
        (CPyVTableItem)CPyDef_binary____gen_de_bruijn_BinaryWord_obj_____get__,
    };
    memcpy(binary____gen_de_bruijn_BinaryWord_obj_vtable, binary____gen_de_bruijn_BinaryWord_obj_vtable_scratch, sizeof(binary____gen_de_bruijn_BinaryWord_obj_vtable));
    return 1;
}

static bool
CPyDef_binary____gen_de_bruijn_BinaryWord_obj_coroutine_setup(PyObject *type)
{
    return 1;
}

static PyObject *
binary____gen_de_bruijn_BinaryWord_obj_get___3_mypyc_env__(tandem___binary____gen_de_bruijn_BinaryWord_objObject *self, void *closure);
static int
binary____gen_de_bruijn_BinaryWord_obj_set___3_mypyc_env__(tandem___binary____gen_de_bruijn_BinaryWord_objObject *self, PyObject *value, void *closure);

static PyGetSetDef binary____gen_de_bruijn_BinaryWord_obj_getseters[] = {
    {"__mypyc_env__",
     (getter)binary____gen_de_bruijn_BinaryWord_obj_get___3_mypyc_env__, (setter)binary____gen_de_bruijn_BinaryWord_obj_set___3_mypyc_env__,
     NULL, NULL},
    {"__dict__", PyObject_GenericGetDict, PyObject_GenericSetDict},
    {NULL}  /* Sentinel */
};

static PyMethodDef binary____gen_de_bruijn_BinaryWord_obj_methods[] = {
    {"__internal_mypyc_setup", (PyCFunction)CPyDef_binary_____mypyc___3_gen_de_bruijn_BinaryWord_obj_setup, METH_O, NULL},
    {"__call__",
     (PyCFunction)CPyPy_binary____gen_de_bruijn_BinaryWord_obj_____call__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__call__($t, p)\n--\n\n")},
    {"__get__",
     (PyCFunction)CPyPy_binary____gen_de_bruijn_BinaryWord_obj_____get__,
     METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__get__($instance, owner)\n--\n\n")},
    {"__setstate__", (PyCFunction)CPyPickle_SetState, METH_O, NULL},
    {"__getstate__", (PyCFunction)CPyPickle_GetState, METH_NOARGS, NULL},
    {NULL}  /* Sentinel */
};

static PyTypeObject CPyType_binary____gen_de_bruijn_BinaryWord_obj_template_ = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "_gen_de_bruijn_BinaryWord_obj",
    .tp_new = binary____gen_de_bruijn_BinaryWord_obj_new,
    .tp_dealloc = (destructor)binary____gen_de_bruijn_BinaryWord_obj_dealloc,
    .tp_traverse = (traverseproc)binary____gen_de_bruijn_BinaryWord_obj_traverse,
    .tp_clear = (inquiry)binary____gen_de_bruijn_BinaryWord_obj_clear,
    .tp_getset = binary____gen_de_bruijn_BinaryWord_obj_getseters,
    .tp_methods = binary____gen_de_bruijn_BinaryWord_obj_methods,
    .tp_call = PyVectorcall_Call,
    .tp_descr_get = CPyDunder___get__binary____gen_de_bruijn_BinaryWord_obj,
    .tp_basicsize = sizeof(tandem___binary____gen_de_bruijn_BinaryWord_objObject),
    .tp_vectorcall_offset = offsetof(tandem___binary____gen_de_bruijn_BinaryWord_objObject, vectorcall),
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HEAPTYPE | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HAVE_GC | _Py_TPFLAGS_HAVE_VECTORCALL | Py_TPFLAGS_MANAGED_DICT,
    .tp_doc = PyDoc_STR("_gen_de_bruijn_BinaryWord_obj()\n--\n\n"),
};
static PyTypeObject *CPyType_binary____gen_de_bruijn_BinaryWord_obj_template = &CPyType_binary____gen_de_bruijn_BinaryWord_obj_template_;

PyObject *CPyDef_binary_____mypyc___3_gen_de_bruijn_BinaryWord_obj_setup(PyObject *cpy_r_type)
{
    PyTypeObject *type = (PyTypeObject*)cpy_r_type;
    tandem___binary____gen_de_bruijn_BinaryWord_objObject *self;
    if (binary____gen_de_bruijn_BinaryWord_obj_free_instance != NULL) {
        self = binary____gen_de_bruijn_BinaryWord_obj_free_instance;
        binary____gen_de_bruijn_BinaryWord_obj_free_instance = NULL;
        Py_SET_REFCNT(self, 1);
        PyObject_GC_Track(self);
        return (PyObject *)self;
    }
    self = (tandem___binary____gen_de_bruijn_BinaryWord_objObject *)type->tp_alloc(type, 0);
    if (self == NULL)
        return NULL;
    self->vtable = binary____gen_de_bruijn_BinaryWord_obj_vtable;
    self->vectorcall = CPyPy_binary____gen_de_bruijn_BinaryWord_obj_____call__;
    return (PyObject *)self;
}

PyObject *CPyDef_binary____gen_de_bruijn_BinaryWord_obj(void)
{
    PyObject *self = CPyDef_binary_____mypyc___3_gen_de_bruijn_BinaryWord_obj_setup((PyObject *)CPyType_binary____gen_de_bruijn_BinaryWord_obj);
    if (self == NULL)
        return NULL;
    return self;
}

static PyObject *
binary____gen_de_bruijn_BinaryWord_obj_get___3_mypyc_env__(tandem___binary____gen_de_bruijn_BinaryWord_objObject *self, void *closure)
{
    if (unlikely(self->___mypyc_env__ == NULL)) {
        PyErr_SetString(PyExc_AttributeError,
            "attribute '__mypyc_env__' of '_gen_de_bruijn_BinaryWord_obj' undefined");
        return NULL;
    }
    CPy_INCREF_NO_IMM(self->___mypyc_env__);
    PyObject *retval = self->___mypyc_env__;
    return retval;
}

static int
binary____gen_de_bruijn_BinaryWord_obj_set___3_mypyc_env__(tandem___binary____gen_de_bruijn_BinaryWord_objObject *self, PyObject *value, void *closure)
{
    if (value == NULL) {
        PyErr_SetString(PyExc_AttributeError,
            "'_gen_de_bruijn_BinaryWord_obj' object attribute '__mypyc_env__' cannot be deleted");
        return -1;
    }
    if (self->___mypyc_env__ != NULL) {
        CPy_DECREF_NO_IMM(self->___mypyc_env__);
    }
    PyObject *tmp;
    if (likely(Py_TYPE(value) == CPyType_binary___de_bruijn_BinaryWord_env))
        tmp = value;
    else {
        CPy_TypeError("tandem.binary.de_bruijn_BinaryWord_env", value); 
        tmp = NULL;
    }
    if (!tmp)
        return -1;
    CPy_INCREF_NO_IMM(tmp);
    self->___mypyc_env__ = tmp;
    return 0;
}
static PyMethodDef binarymodule_methods[] = {
    {NULL, NULL, 0, NULL}
};

int CPyExec_tandem___binary(PyObject *module)
{
    intern_strings();
    PyObject* modname = NULL;
    modname = PyObject_GetAttrString((PyObject *)CPyModule_tandem___binary__internal, "__name__");
    CPyStatic_binary___globals = PyModule_GetDict(CPyModule_tandem___binary__internal);
    if (unlikely(CPyStatic_binary___globals == NULL))
        goto fail;
    CPyType_binary___all_of_length_BinaryWord_env = (PyTypeObject *)CPyType_FromTemplate((PyObject *)CPyType_binary___all_of_length_BinaryWord_env_template, NULL, modname);
    if (unlikely(!CPyType_binary___all_of_length_BinaryWord_env))
        goto fail;
    CPyDef_binary___all_of_length_BinaryWord_env_trait_vtable_setup();
    CPyType_binary___all_of_length_BinaryWord_gen = (PyTypeObject *)CPyType_FromTemplate((PyObject *)CPyType_binary___all_of_length_BinaryWord_gen_template, NULL, modname);
    if (unlikely(!CPyType_binary___all_of_length_BinaryWord_gen))
        goto fail;
    CPyDef_binary___all_of_length_BinaryWord_gen_trait_vtable_setup();
    CPyType_binary___de_bruijn_BinaryWord_env = (PyTypeObject *)CPyType_FromTemplate((PyObject *)CPyType_binary___de_bruijn_BinaryWord_env_template, NULL, modname);
    if (unlikely(!CPyType_binary___de_bruijn_BinaryWord_env))
        goto fail;
    CPyDef_binary___de_bruijn_BinaryWord_env_trait_vtable_setup();
    CPyType_binary____gen_de_bruijn_BinaryWord_obj = (PyTypeObject *)CPyType_FromTemplate((PyObject *)CPyType_binary____gen_de_bruijn_BinaryWord_obj_template, NULL, modname);
    if (unlikely(!CPyType_binary____gen_de_bruijn_BinaryWord_obj))
        goto fail;
    CPyDef_binary____gen_de_bruijn_BinaryWord_obj_trait_vtable_setup();
    if (CPyGlobalsInit() < 0)
        goto fail;
    char result = CPyDef_binary_____top_level__();
    if (result == 2)
        goto fail;
    Py_DECREF(modname);
    return 0;
    fail:
    Py_CLEAR(CPyModule_tandem___binary__internal);
    Py_CLEAR(modname);
    Py_CLEAR(CPyType_binary___BinaryWord);
    Py_CLEAR(CPyType_binary___all_of_length_BinaryWord_env);
    Py_CLEAR(CPyType_binary___all_of_length_BinaryWord_gen);
    Py_CLEAR(CPyType_binary___de_bruijn_BinaryWord_env);
    Py_CLEAR(CPyType_binary____gen_de_bruijn_BinaryWord_obj);
    return -1;
}
static struct PyModuleDef binarymodule = {
    PyModuleDef_HEAD_INIT,
    "tandem.binary",
    NULL, /* docstring */
    0,       /* size of per-interpreter state of the module */
    binarymodule_methods,
    NULL,
};

PyObject *CPyInitOnly_tandem___binary(void)
{
    if (CPyModule_tandem___binary__internal) {
        Py_INCREF(CPyModule_tandem___binary__internal);
        return CPyModule_tandem___binary__internal;
    }
    CPyModule_tandem___binary__internal = PyModule_Create(&binarymodule);
    return CPyModule_tandem___binary__internal;
}

PyObject *CPyInit_tandem___binary(void)
{
    PyObject* modname = NULL;
    if (CPyModule_tandem___binary__internal) {
        Py_INCREF(CPyModule_tandem___binary__internal);
        return CPyModule_tandem___binary__internal;
    }
    CPyModule_tandem___binary__internal = PyModule_Create(&binarymodule);
    if (unlikely(CPyModule_tandem___binary__internal == NULL))
        goto fail;
    modname = PyUnicode_FromString("tandem.binary");
    if (modname == NULL) CPyError_OutOfMemory();
    if (PyObject_SetItem(PyImport_GetModuleDict(), modname, CPyModule_tandem___binary__internal) < 0)
        goto fail;
    Py_CLEAR(modname);
    if (CPyExec_tandem___binary(CPyModule_tandem___binary__internal) != 0)
        goto fail;
    return CPyModule_tandem___binary__internal;
    fail:
    {
            PyObject *exc_type, *exc_val, *exc_tb;
            PyErr_Fetch(&exc_type, &exc_val, &exc_tb);
            if (modname == NULL) {
                    modname = PyUnicode_FromString("tandem.binary");
                    if (modname == NULL) CPyError_OutOfMemory();
                }
                PyObject_DelItem(PyImport_GetModuleDict(), modname);
                PyErr_Clear();
                Py_DECREF(modname);
                Py_CLEAR(CPyModule_tandem___binary__internal);
                PyErr_Restore(exc_type, exc_val, exc_tb);
        }
        return NULL;
    }
    
char CPyDef_binary___BinaryWord_____init__(PyObject *cpy_r_self, CPyTagged cpy_r_val, CPyTagged cpy_r_n) {
    int64_t cpy_r_r0;
    char cpy_r_r1;
    int64_t cpy_r_r2;
    char cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    CPyTagged cpy_r_r6;
    CPyTagged cpy_r_r7;
    CPyTagged cpy_r_r8;
    CPyTagged cpy_r_r9;
    CPyTagged cpy_r_r10;
    CPyTagged cpy_r_r11;
    tuple_T2II cpy_r_r12;
    PyObject *cpy_r_r13;
    CPyTagged cpy_r_r14;
    char cpy_r_r15;
    cpy_r_r0 = cpy_r_n & 1;
    cpy_r_r1 = cpy_r_r0 != 0;
    if (cpy_r_r1) goto CPyL2;
    cpy_r_r2 = 0 & 1;
    cpy_r_r3 = cpy_r_r2 != 0;
    if (!cpy_r_r3) goto CPyL3;
CPyL2: ;
    cpy_r_r4 = CPyTagged_IsLt_(0, cpy_r_n);
    if (cpy_r_r4) {
        goto CPyL4;
    } else
        goto CPyL6;
CPyL3: ;
    cpy_r_r5 = (Py_ssize_t)cpy_r_n > (Py_ssize_t)0;
    if (!cpy_r_r5) goto CPyL6;
CPyL4: ;
    cpy_r_r6 = CPyTagged_Lshift(2, cpy_r_n);
    if (unlikely(cpy_r_r6 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "__init__", 69, CPyStatic_binary___globals);
        goto CPyL9;
    }
    cpy_r_r7 = CPyTagged_Subtract(cpy_r_r6, 2);
    CPyTagged_DECREF(cpy_r_r6);
    cpy_r_r8 = CPyTagged_And(cpy_r_val, cpy_r_r7);
    CPyTagged_DECREF(cpy_r_r7);
    cpy_r_r9 = cpy_r_r8;
    goto CPyL7;
CPyL6: ;
    cpy_r_r9 = 0;
CPyL7: ;
    ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val = cpy_r_r9;
    CPyTagged_INCREF(cpy_r_n);
    ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n = cpy_r_n;
    cpy_r_r10 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r10);
    cpy_r_r11 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r11);
    cpy_r_r12.f0 = cpy_r_r10;
    cpy_r_r12.f1 = cpy_r_r11;
    cpy_r_r13 = PyTuple_New(2);
    if (unlikely(cpy_r_r13 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp5 = CPyTagged_StealAsObject(cpy_r_r12.f0);
    PyTuple_SET_ITEM(cpy_r_r13, 0, __tmp5);
    PyObject *__tmp6 = CPyTagged_StealAsObject(cpy_r_r12.f1);
    PyTuple_SET_ITEM(cpy_r_r13, 1, __tmp6);
    cpy_r_r14 = CPyObject_Hash(cpy_r_r13);
    CPy_DECREF(cpy_r_r13);
    if (unlikely(cpy_r_r14 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "__init__", 71, CPyStatic_binary___globals);
        goto CPyL9;
    }
    ((tandem___binary___BinaryWordObject *)cpy_r_self)->__hash = cpy_r_r14;
    return 1;
CPyL9: ;
    cpy_r_r15 = 2;
    return cpy_r_r15;
}
    
    PyObject *CPyPy_binary___BinaryWord_____init__(PyObject *self, PyObject *args, PyObject *kw) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"val", "n", 0};
        PyObject *obj_val;
        PyObject *obj_n;
        if (!CPyArg_ParseTupleAndKeywords(args, kw, "OO", "__init__", kwlist, &obj_val, &obj_n)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged arg_val;
        if (likely(PyLong_Check(obj_val)))
            arg_val = CPyTagged_BorrowFromObject(obj_val);
        else {
            CPy_TypeError("int", obj_val); goto fail;
        }
        CPyTagged arg_n;
        if (likely(PyLong_Check(obj_n)))
            arg_n = CPyTagged_BorrowFromObject(obj_n);
        else {
            CPy_TypeError("int", obj_n); goto fail;
        }
        char retval = CPyDef_binary___BinaryWord_____init__(arg_self, arg_val, arg_n);
        if (retval == 2) {
            return NULL;
        }
        PyObject *retbox = Py_None;
        CPy_INCREF(retbox);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__init__", 68, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___from_str(PyObject *cpy_r_s) {
    int64_t cpy_r_r0;
    char cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_n;
    int64_t cpy_r_r3;
    char cpy_r_r4;
    int64_t cpy_r_r5;
    char cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    PyObject *cpy_r_r9;
    CPyTagged cpy_r_r10;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_val;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    cpy_r_r0 = CPyStr_Size_size_t(cpy_r_s);
    cpy_r_r1 = cpy_r_r0 >= 0;
    if (unlikely(!cpy_r_r1)) {
        CPy_AddTraceback("tandem/binary.py", "from_str", 80, CPyStatic_binary___globals);
        goto CPyL11;
    }
    cpy_r_r2 = cpy_r_r0 << 1;
    cpy_r_n = cpy_r_r2;
    cpy_r_r3 = cpy_r_n & 1;
    cpy_r_r4 = cpy_r_r3 != 0;
    if (cpy_r_r4) goto CPyL3;
    cpy_r_r5 = 0 & 1;
    cpy_r_r6 = cpy_r_r5 != 0;
    if (!cpy_r_r6) goto CPyL4;
CPyL3: ;
    cpy_r_r7 = CPyTagged_IsLt_(0, cpy_r_n);
    if (cpy_r_r7) {
        goto CPyL5;
    } else
        goto CPyL8;
CPyL4: ;
    cpy_r_r8 = (Py_ssize_t)cpy_r_n > (Py_ssize_t)0;
    if (!cpy_r_r8) goto CPyL8;
CPyL5: ;
    cpy_r_r9 = CPyLong_FromStrWithBase(cpy_r_s, 4);
    if (unlikely(cpy_r_r9 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "from_str", 81, CPyStatic_binary___globals);
        goto CPyL12;
    }
    if (likely(PyLong_Check(cpy_r_r9)))
        cpy_r_r10 = CPyTagged_FromObject(cpy_r_r9);
    else {
        CPy_TypeError("int", cpy_r_r9); cpy_r_r10 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r9);
    if (unlikely(cpy_r_r10 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "from_str", 81, CPyStatic_binary___globals);
        goto CPyL12;
    }
    cpy_r_r11 = cpy_r_r10;
    goto CPyL9;
CPyL8: ;
    cpy_r_r11 = 0;
CPyL9: ;
    cpy_r_val = cpy_r_r11;
    cpy_r_r12 = CPyDef_binary___BinaryWord(cpy_r_val, cpy_r_n);
    CPyTagged_DECREF(cpy_r_val);
    CPyTagged_DECREF(cpy_r_n);
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "from_str", 82, CPyStatic_binary___globals);
        goto CPyL11;
    }
    return cpy_r_r12;
CPyL11: ;
    cpy_r_r13 = NULL;
    return cpy_r_r13;
CPyL12: ;
    CPyTagged_DecRef(cpy_r_n);
    goto CPyL11;
}
    
    PyObject *CPyPy_binary___BinaryWord___from_str(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        static const char * const kwlist[] = {"s", 0};
        static CPyArg_Parser parser = {"O:from_str", kwlist, 0};
        PyObject *obj_s;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_s)) {
            return NULL;
        }
        PyObject *arg_s;
        if (likely(PyUnicode_Check(obj_s)))
            arg_s = obj_s;
        else {
            CPy_TypeError("str", obj_s); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___from_str(arg_s);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "from_str", 78, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___from_seq(PyObject *cpy_r_seq) {
    PyObject *cpy_r_r0;
    CPyPtr cpy_r_r1;
    int64_t cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_n;
    CPyTagged cpy_r_val;
    int64_t cpy_r_r4;
    CPyPtr cpy_r_r5;
    int64_t cpy_r_r6;
    char cpy_r_r7;
    CPyPtr cpy_r_r8;
    CPyPtr cpy_r_r9;
    int64_t cpy_r_r10;
    CPyPtr cpy_r_r11;
    PyObject *cpy_r_r12;
    CPyTagged cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    CPyTagged cpy_r_r18;
    int64_t cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    cpy_r_r0 = PySequence_List(cpy_r_seq);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "from_seq", 87, CPyStatic_binary___globals);
        goto CPyL11;
    }
    cpy_r_r1 = (CPyPtr)((CPyPtr)cpy_r_r0 + offsetof(PyVarObject, ob_size));
    cpy_r_r2 = *(int64_t *)cpy_r_r1;
    cpy_r_r3 = cpy_r_r2 << 1;
    cpy_r_n = cpy_r_r3;
    cpy_r_val = 0;
    cpy_r_r4 = 0;
CPyL2: ;
    cpy_r_r5 = (CPyPtr)((CPyPtr)cpy_r_r0 + offsetof(PyVarObject, ob_size));
    cpy_r_r6 = *(int64_t *)cpy_r_r5;
    cpy_r_r7 = cpy_r_r4 < cpy_r_r6;
    if (!cpy_r_r7) goto CPyL12;
    cpy_r_r8 = (CPyPtr)((CPyPtr)cpy_r_r0 + offsetof(PyListObject, ob_item));
    cpy_r_r9 = *(CPyPtr *)cpy_r_r8;
    cpy_r_r10 = cpy_r_r4 * 8;
    cpy_r_r11 = cpy_r_r9 + cpy_r_r10;
    cpy_r_r12 = *(PyObject * *)cpy_r_r11;
    CPy_INCREF(cpy_r_r12);
    cpy_r_r13 = CPyTagged_Lshift(cpy_r_val, 2);
    CPyTagged_DECREF(cpy_r_val);
    if (unlikely(cpy_r_r13 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "from_seq", 91, CPyStatic_binary___globals);
        goto CPyL13;
    }
    cpy_r_r14 = CPyStatics[202]; /* 1 */
    cpy_r_r15 = PyNumber_And(cpy_r_r12, cpy_r_r14);
    CPy_DECREF(cpy_r_r12);
    if (unlikely(cpy_r_r15 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "from_seq", 91, CPyStatic_binary___globals);
        goto CPyL14;
    }
    cpy_r_r16 = CPyTagged_StealAsObject(cpy_r_r13);
    cpy_r_r17 = PyNumber_Or(cpy_r_r16, cpy_r_r15);
    CPy_DECREF(cpy_r_r16);
    CPy_DECREF(cpy_r_r15);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "from_seq", 91, CPyStatic_binary___globals);
        goto CPyL15;
    }
    if (likely(PyLong_Check(cpy_r_r17)))
        cpy_r_r18 = CPyTagged_FromObject(cpy_r_r17);
    else {
        CPy_TypeError("int", cpy_r_r17); cpy_r_r18 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r17);
    if (unlikely(cpy_r_r18 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "from_seq", 91, CPyStatic_binary___globals);
        goto CPyL15;
    }
    cpy_r_val = cpy_r_r18;
    cpy_r_r19 = cpy_r_r4 + 1;
    cpy_r_r4 = cpy_r_r19;
    goto CPyL2;
CPyL9: ;
    cpy_r_r20 = CPyDef_binary___BinaryWord(cpy_r_val, cpy_r_n);
    CPyTagged_DECREF(cpy_r_val);
    CPyTagged_DECREF(cpy_r_n);
    if (unlikely(cpy_r_r20 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "from_seq", 92, CPyStatic_binary___globals);
        goto CPyL11;
    }
    return cpy_r_r20;
CPyL11: ;
    cpy_r_r21 = NULL;
    return cpy_r_r21;
CPyL12: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    goto CPyL9;
CPyL13: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_r12);
    goto CPyL11;
CPyL14: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    CPyTagged_DecRef(cpy_r_r13);
    goto CPyL11;
CPyL15: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    goto CPyL11;
}
    
    PyObject *CPyPy_binary___BinaryWord___from_seq(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        static const char * const kwlist[] = {"seq", 0};
        static CPyArg_Parser parser = {"O:from_seq", kwlist, 0};
        PyObject *obj_seq;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_seq)) {
            return NULL;
        }
        PyObject *arg_seq = obj_seq;
        PyObject *retval = CPyDef_binary___BinaryWord___from_seq(arg_seq);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "from_seq", 85, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___from_key(tuple_T2II cpy_r_key) {
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    cpy_r_r0 = cpy_r_key.f0;
    CPyTagged_INCREF(cpy_r_r0);
    cpy_r_r1 = cpy_r_key.f1;
    CPyTagged_INCREF(cpy_r_r1);
    cpy_r_r2 = CPyDef_binary___BinaryWord(cpy_r_r0, cpy_r_r1);
    CPyTagged_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "from_key", 97, CPyStatic_binary___globals);
        goto CPyL2;
    }
    return cpy_r_r2;
CPyL2: ;
    cpy_r_r3 = NULL;
    return cpy_r_r3;
}
    
    PyObject *CPyPy_binary___BinaryWord___from_key(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        static const char * const kwlist[] = {"key", 0};
        static CPyArg_Parser parser = {"O:from_key", kwlist, 0};
        PyObject *obj_key;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_key)) {
            return NULL;
        }
        tuple_T2II arg_key;
        PyObject *__tmp7;
        if (unlikely(!(PyTuple_Check(obj_key) && PyTuple_GET_SIZE(obj_key) == 2))) {
            __tmp7 = NULL;
            goto __LL8;
        }
        if (likely(PyLong_Check(PyTuple_GET_ITEM(obj_key, 0))))
            __tmp7 = PyTuple_GET_ITEM(obj_key, 0);
        else {
            __tmp7 = NULL;
        }
        if (__tmp7 == NULL) goto __LL8;
        if (likely(PyLong_Check(PyTuple_GET_ITEM(obj_key, 1))))
            __tmp7 = PyTuple_GET_ITEM(obj_key, 1);
        else {
            __tmp7 = NULL;
        }
        if (__tmp7 == NULL) goto __LL8;
        __tmp7 = obj_key;
__LL8: ;
        if (unlikely(__tmp7 == NULL)) {
            CPy_TypeError("tuple[int, int]", obj_key); goto fail;
        } else {
            PyObject *__tmp9 = PyTuple_GET_ITEM(obj_key, 0);
            CPyTagged __tmp10;
            if (likely(PyLong_Check(__tmp9)))
                __tmp10 = CPyTagged_BorrowFromObject(__tmp9);
            else {
                CPy_TypeError("int", __tmp9); goto fail;
            }
            arg_key.f0 = __tmp10;
            PyObject *__tmp11 = PyTuple_GET_ITEM(obj_key, 1);
            CPyTagged __tmp12;
            if (likely(PyLong_Check(__tmp11)))
                __tmp12 = CPyTagged_BorrowFromObject(__tmp11);
            else {
                CPy_TypeError("int", __tmp11); goto fail;
            }
            arg_key.f1 = __tmp12;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___from_key(arg_key);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "from_key", 95, CPyStatic_binary___globals);
        return NULL;
    }
    
tuple_T2II CPyDef_binary___BinaryWord___key(PyObject *cpy_r_self) {
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    tuple_T2II cpy_r_r2;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r0);
    cpy_r_r1 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r1);
    cpy_r_r2.f0 = cpy_r_r0;
    cpy_r_r2.f1 = cpy_r_r1;
    return cpy_r_r2;
}
    
    PyObject *CPyPy_binary___BinaryWord___key(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":key", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        tuple_T2II retval = CPyDef_binary___BinaryWord___key(arg_self);
        if (retval.f0 == CPY_INT_TAG) {
            return NULL;
        }
        PyObject *retbox = PyTuple_New(2);
        if (unlikely(retbox == NULL))
            CPyError_OutOfMemory();
        PyObject *__tmp13 = CPyTagged_StealAsObject(retval.f0);
        PyTuple_SET_ITEM(retbox, 0, __tmp13);
        PyObject *__tmp14 = CPyTagged_StealAsObject(retval.f1);
        PyTuple_SET_ITEM(retbox, 1, __tmp14);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "key", 104, CPyStatic_binary___globals);
        return NULL;
    }
    
CPyTagged CPyDef_binary___BinaryWord_____hash__(PyObject *cpy_r_self) {
    CPyTagged cpy_r_r0;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->__hash;
    CPyTagged_INCREF(cpy_r_r0);
    return cpy_r_r0;
}
    
    PyObject *CPyPy_binary___BinaryWord_____hash__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":__hash__", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged retval = CPyDef_binary___BinaryWord_____hash__(arg_self);
        if (retval == CPY_INT_TAG) {
            return NULL;
        }
        PyObject *retbox = CPyTagged_StealAsObject(retval);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__hash__", 108, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord_____eq__(PyObject *cpy_r_self, PyObject *cpy_r_other) {
    PyObject *cpy_r_r0;
    CPyPtr cpy_r_r1;
    PyObject *cpy_r_r2;
    char cpy_r_r3;
    PyObject *cpy_r_r4;
    CPyTagged cpy_r_r5;
    PyObject *cpy_r_r6;
    CPyTagged cpy_r_r7;
    int64_t cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    char cpy_r_r11;
    char cpy_r_r12;
    char cpy_r_r13;
    CPyTagged cpy_r_r14;
    PyObject *cpy_r_r15;
    CPyTagged cpy_r_r16;
    int64_t cpy_r_r17;
    char cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    char cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject *cpy_r_r23;
    cpy_r_r0 = (PyObject *)CPyType_binary___BinaryWord;
    cpy_r_r1 = (CPyPtr)((CPyPtr)cpy_r_other + offsetof(PyObject, ob_type));
    cpy_r_r2 = *(PyObject * *)cpy_r_r1;
    cpy_r_r3 = cpy_r_r2 == cpy_r_r0;
    if (cpy_r_r3) goto CPyL2;
    cpy_r_r4 = (PyObject *)&_Py_NotImplementedStruct;
    CPy_INCREF(cpy_r_r4);
    return cpy_r_r4;
CPyL2: ;
    cpy_r_r5 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    if (likely(Py_TYPE(cpy_r_other) == CPyType_binary___BinaryWord))
        cpy_r_r6 = cpy_r_other;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "__eq__", 114, CPyStatic_binary___globals, "tandem.binary.BinaryWord", cpy_r_other);
        goto CPyL14;
    }
    cpy_r_r7 = ((tandem___binary___BinaryWordObject *)cpy_r_r6)->_val;
    cpy_r_r8 = cpy_r_r5 & 1;
    cpy_r_r9 = cpy_r_r8 != 0;
    if (!cpy_r_r9) goto CPyL5;
    cpy_r_r10 = CPyTagged_IsEq_(cpy_r_r5, cpy_r_r7);
    cpy_r_r11 = cpy_r_r10;
    goto CPyL6;
CPyL5: ;
    cpy_r_r12 = cpy_r_r5 == cpy_r_r7;
    cpy_r_r11 = cpy_r_r12;
CPyL6: ;
    if (cpy_r_r11) goto CPyL8;
    cpy_r_r13 = cpy_r_r11;
    goto CPyL13;
CPyL8: ;
    cpy_r_r14 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    if (likely(Py_TYPE(cpy_r_other) == CPyType_binary___BinaryWord))
        cpy_r_r15 = cpy_r_other;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "__eq__", 114, CPyStatic_binary___globals, "tandem.binary.BinaryWord", cpy_r_other);
        goto CPyL14;
    }
    cpy_r_r16 = ((tandem___binary___BinaryWordObject *)cpy_r_r15)->_n;
    cpy_r_r17 = cpy_r_r14 & 1;
    cpy_r_r18 = cpy_r_r17 != 0;
    if (!cpy_r_r18) goto CPyL11;
    cpy_r_r19 = CPyTagged_IsEq_(cpy_r_r14, cpy_r_r16);
    cpy_r_r20 = cpy_r_r19;
    goto CPyL12;
CPyL11: ;
    cpy_r_r21 = cpy_r_r14 == cpy_r_r16;
    cpy_r_r20 = cpy_r_r21;
CPyL12: ;
    cpy_r_r13 = cpy_r_r20;
CPyL13: ;
    cpy_r_r22 = cpy_r_r13 ? Py_True : Py_False;
    return cpy_r_r22;
CPyL14: ;
    cpy_r_r23 = NULL;
    return cpy_r_r23;
}
    
    PyObject *CPyPy_binary___BinaryWord_____eq__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"other", 0};
        static CPyArg_Parser parser = {"O:__eq__", kwlist, 0};
        PyObject *obj_other;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_other)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *arg_other = obj_other;
        PyObject *retval = CPyDef_binary___BinaryWord_____eq__(arg_self, arg_other);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__eq__", 111, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord_____lt__(PyObject *cpy_r_self, PyObject *cpy_r_other) {
    PyObject *cpy_r_r0;
    CPyPtr cpy_r_r1;
    PyObject *cpy_r_r2;
    char cpy_r_r3;
    PyObject *cpy_r_r4;
    CPyTagged cpy_r_r5;
    CPyTagged cpy_r_r6;
    tuple_T2II cpy_r_r7;
    PyObject *cpy_r_r8;
    CPyTagged cpy_r_r9;
    PyObject *cpy_r_r10;
    CPyTagged cpy_r_r11;
    tuple_T2II cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    char cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    cpy_r_r0 = (PyObject *)CPyType_binary___BinaryWord;
    cpy_r_r1 = (CPyPtr)((CPyPtr)cpy_r_other + offsetof(PyObject, ob_type));
    cpy_r_r2 = *(PyObject * *)cpy_r_r1;
    cpy_r_r3 = cpy_r_r2 == cpy_r_r0;
    if (cpy_r_r3) goto CPyL2;
    cpy_r_r4 = (PyObject *)&_Py_NotImplementedStruct;
    CPy_INCREF(cpy_r_r4);
    return cpy_r_r4;
CPyL2: ;
    cpy_r_r5 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r5);
    cpy_r_r6 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r6);
    cpy_r_r7.f0 = cpy_r_r5;
    cpy_r_r7.f1 = cpy_r_r6;
    if (likely(Py_TYPE(cpy_r_other) == CPyType_binary___BinaryWord))
        cpy_r_r8 = cpy_r_other;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "__lt__", 119, CPyStatic_binary___globals, "tandem.binary.BinaryWord", cpy_r_other);
        goto CPyL8;
    }
    cpy_r_r9 = ((tandem___binary___BinaryWordObject *)cpy_r_r8)->_n;
    CPyTagged_INCREF(cpy_r_r9);
    if (likely(Py_TYPE(cpy_r_other) == CPyType_binary___BinaryWord))
        cpy_r_r10 = cpy_r_other;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "__lt__", 119, CPyStatic_binary___globals, "tandem.binary.BinaryWord", cpy_r_other);
        goto CPyL9;
    }
    cpy_r_r11 = ((tandem___binary___BinaryWordObject *)cpy_r_r10)->_val;
    CPyTagged_INCREF(cpy_r_r11);
    cpy_r_r12.f0 = cpy_r_r9;
    cpy_r_r12.f1 = cpy_r_r11;
    cpy_r_r13 = PyTuple_New(2);
    if (unlikely(cpy_r_r13 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp15 = CPyTagged_StealAsObject(cpy_r_r7.f0);
    PyTuple_SET_ITEM(cpy_r_r13, 0, __tmp15);
    PyObject *__tmp16 = CPyTagged_StealAsObject(cpy_r_r7.f1);
    PyTuple_SET_ITEM(cpy_r_r13, 1, __tmp16);
    cpy_r_r14 = PyTuple_New(2);
    if (unlikely(cpy_r_r14 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp17 = CPyTagged_StealAsObject(cpy_r_r12.f0);
    PyTuple_SET_ITEM(cpy_r_r14, 0, __tmp17);
    PyObject *__tmp18 = CPyTagged_StealAsObject(cpy_r_r12.f1);
    PyTuple_SET_ITEM(cpy_r_r14, 1, __tmp18);
    cpy_r_r15 = PyObject_RichCompare(cpy_r_r13, cpy_r_r14, 0);
    CPy_DECREF(cpy_r_r13);
    CPy_DECREF(cpy_r_r14);
    if (unlikely(cpy_r_r15 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "__lt__", 119, CPyStatic_binary___globals);
        goto CPyL7;
    }
    if (unlikely(!PyBool_Check(cpy_r_r15))) {
        CPy_TypeError("bool", cpy_r_r15); cpy_r_r16 = 2;
    } else
        cpy_r_r16 = cpy_r_r15 == Py_True;
    CPy_DECREF(cpy_r_r15);
    if (unlikely(cpy_r_r16 == 2)) {
        CPy_AddTraceback("tandem/binary.py", "__lt__", 119, CPyStatic_binary___globals);
        goto CPyL7;
    }
    cpy_r_r17 = cpy_r_r16 ? Py_True : Py_False;
    return cpy_r_r17;
CPyL7: ;
    cpy_r_r18 = NULL;
    return cpy_r_r18;
CPyL8: ;
    CPyTagged_DecRef(cpy_r_r7.f0);
    CPyTagged_DecRef(cpy_r_r7.f1);
    goto CPyL7;
CPyL9: ;
    CPyTagged_DecRef(cpy_r_r7.f0);
    CPyTagged_DecRef(cpy_r_r7.f1);
    CPyTagged_DecRef(cpy_r_r9);
    goto CPyL7;
}
    
    PyObject *CPyPy_binary___BinaryWord_____lt__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"other", 0};
        static CPyArg_Parser parser = {"O:__lt__", kwlist, 0};
        PyObject *obj_other;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_other)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *arg_other = obj_other;
        PyObject *retval = CPyDef_binary___BinaryWord_____lt__(arg_self, arg_other);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__lt__", 116, CPyStatic_binary___globals);
        return NULL;
    }
    
CPyTagged CPyDef_binary___BinaryWord_____len__(PyObject *cpy_r_self) {
    CPyTagged cpy_r_r0;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r0);
    return cpy_r_r0;
}
    
    PyObject *CPyPy_binary___BinaryWord_____len__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":__len__", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged retval = CPyDef_binary___BinaryWord_____len__(arg_self);
        if (retval == CPY_INT_TAG) {
            return NULL;
        }
        PyObject *retbox = CPyTagged_StealAsObject(retval);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__len__", 121, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord_____repr__(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    CPyTagged cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    cpy_r_r0 = CPyStatics[3]; /* "BinaryWord('" */
    cpy_r_r1 = PyObject_Str(cpy_r_self);
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "__repr__", 125, CPyStatic_binary___globals);
        goto CPyL4;
    }
    cpy_r_r2 = CPyStatics[4]; /* "', n=" */
    cpy_r_r3 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r3);
    cpy_r_r4 = CPyTagged_Str(cpy_r_r3);
    CPyTagged_DECREF(cpy_r_r3);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "__repr__", 125, CPyStatic_binary___globals);
        goto CPyL5;
    }
    cpy_r_r5 = CPyStatics[5]; /* ')' */
    cpy_r_r6 = CPyStr_Build(5, cpy_r_r0, cpy_r_r1, cpy_r_r2, cpy_r_r4, cpy_r_r5);
    CPy_DECREF(cpy_r_r1);
    CPy_DECREF(cpy_r_r4);
    if (unlikely(cpy_r_r6 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "__repr__", 125, CPyStatic_binary___globals);
        goto CPyL4;
    }
    return cpy_r_r6;
CPyL4: ;
    cpy_r_r7 = NULL;
    return cpy_r_r7;
CPyL5: ;
    CPy_DecRef(cpy_r_r1);
    goto CPyL4;
}
    
    PyObject *CPyPy_binary___BinaryWord_____repr__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":__repr__", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord_____repr__(arg_self);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__repr__", 124, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord_____str__(PyObject *cpy_r_self) {
    CPyTagged cpy_r_r0;
    char cpy_r_r1;
    PyObject *cpy_r_r2;
    CPyTagged cpy_r_r3;
    PyObject *cpy_r_r4;
    CPyTagged cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject **cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r1 = cpy_r_r0 == 0;
    if (!cpy_r_r1) goto CPyL2;
    cpy_r_r2 = CPyStatics[6]; /* '' */
    CPy_INCREF(cpy_r_r2);
    return cpy_r_r2;
CPyL2: ;
    cpy_r_r3 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r3);
    cpy_r_r4 = CPyStatics[7]; /* '0' */
    cpy_r_r5 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r5);
    cpy_r_r6 = CPyTagged_Str(cpy_r_r5);
    CPyTagged_DECREF(cpy_r_r5);
    if (unlikely(cpy_r_r6 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "__str__", 130, CPyStatic_binary___globals);
        goto CPyL9;
    }
    cpy_r_r7 = CPyStatics[8]; /* 'b' */
    cpy_r_r8 = CPyStr_Build(3, cpy_r_r4, cpy_r_r6, cpy_r_r7);
    CPy_DECREF(cpy_r_r6);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "__str__", 130, CPyStatic_binary___globals);
        goto CPyL9;
    }
    cpy_r_r9 = CPyModule_builtins;
    cpy_r_r10 = CPyStatics[9]; /* 'format' */
    cpy_r_r11 = CPyObject_GetAttr(cpy_r_r9, cpy_r_r10);
    if (unlikely(cpy_r_r11 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "__str__", 130, CPyStatic_binary___globals);
        goto CPyL10;
    }
    cpy_r_r12 = CPyTagged_StealAsObject(cpy_r_r3);
    PyObject *cpy_r_r13[2] = {cpy_r_r12, cpy_r_r8};
    cpy_r_r14 = (PyObject **)&cpy_r_r13;
    cpy_r_r15 = PyObject_Vectorcall(cpy_r_r11, cpy_r_r14, 2, 0);
    CPy_DECREF(cpy_r_r11);
    if (unlikely(cpy_r_r15 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "__str__", 130, CPyStatic_binary___globals);
        goto CPyL11;
    }
    CPy_DECREF(cpy_r_r12);
    CPy_DECREF(cpy_r_r8);
    if (likely(PyUnicode_Check(cpy_r_r15)))
        cpy_r_r16 = cpy_r_r15;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "__str__", 130, CPyStatic_binary___globals, "str", cpy_r_r15);
        goto CPyL8;
    }
    return cpy_r_r16;
CPyL8: ;
    cpy_r_r17 = NULL;
    return cpy_r_r17;
CPyL9: ;
    CPyTagged_DecRef(cpy_r_r3);
    goto CPyL8;
CPyL10: ;
    CPyTagged_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r8);
    goto CPyL8;
CPyL11: ;
    CPy_DecRef(cpy_r_r8);
    CPy_DecRef(cpy_r_r12);
    goto CPyL8;
}
    
    PyObject *CPyPy_binary___BinaryWord_____str__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":__str__", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord_____str__(arg_self);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__str__", 127, CPyStatic_binary___globals);
        return NULL;
    }
    
CPyTagged CPyDef_binary___BinaryWord_____getitem__(PyObject *cpy_r_self, CPyTagged cpy_r_i) {
    int64_t cpy_r_r0;
    char cpy_r_r1;
    int64_t cpy_r_r2;
    char cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    CPyTagged cpy_r_r6;
    CPyTagged cpy_r_r7;
    CPyTagged cpy_r_r8;
    CPyTagged cpy_r_r9;
    CPyTagged cpy_r_r10;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    cpy_r_r0 = cpy_r_i & 1;
    cpy_r_r1 = cpy_r_r0 != 0;
    if (cpy_r_r1) goto CPyL2;
    cpy_r_r2 = 0 & 1;
    cpy_r_r3 = cpy_r_r2 != 0;
    if (!cpy_r_r3) goto CPyL3;
CPyL2: ;
    cpy_r_r4 = CPyTagged_IsLt_(cpy_r_i, 0);
    if (cpy_r_r4) {
        goto CPyL4;
    } else
        goto CPyL8;
CPyL3: ;
    cpy_r_r5 = (Py_ssize_t)cpy_r_i < (Py_ssize_t)0;
    if (!cpy_r_r5) goto CPyL8;
CPyL4: ;
    cpy_r_r6 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r7 = CPyTagged_Add(cpy_r_i, cpy_r_r6);
    cpy_r_i = cpy_r_r7;
CPyL5: ;
    cpy_r_r8 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r8);
    cpy_r_r9 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r10 = CPyTagged_Subtract(cpy_r_r9, 2);
    cpy_r_r11 = CPyTagged_Subtract(cpy_r_r10, cpy_r_i);
    CPyTagged_DECREF(cpy_r_r10);
    CPyTagged_DECREF(cpy_r_i);
    cpy_r_r12 = CPyTagged_Rshift(cpy_r_r8, cpy_r_r11);
    CPyTagged_DECREF(cpy_r_r8);
    CPyTagged_DECREF(cpy_r_r11);
    if (unlikely(cpy_r_r12 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "__getitem__", 140, CPyStatic_binary___globals);
        goto CPyL7;
    }
    cpy_r_r13 = CPyTagged_And(cpy_r_r12, 2);
    CPyTagged_DECREF(cpy_r_r12);
    return cpy_r_r13;
CPyL7: ;
    cpy_r_r14 = CPY_INT_TAG;
    return cpy_r_r14;
CPyL8: ;
    CPyTagged_INCREF(cpy_r_i);
    goto CPyL5;
}
    
    PyObject *CPyPy_binary___BinaryWord_____getitem__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"i", 0};
        static CPyArg_Parser parser = {"O:__getitem__", kwlist, 0};
        PyObject *obj_i;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_i)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged arg_i;
        if (likely(PyLong_Check(obj_i)))
            arg_i = CPyTagged_BorrowFromObject(obj_i);
        else {
            CPy_TypeError("int", obj_i); goto fail;
        }
        CPyTagged retval = CPyDef_binary___BinaryWord_____getitem__(arg_self, arg_i);
        if (retval == CPY_INT_TAG) {
            return NULL;
        }
        PyObject *retbox = CPyTagged_StealAsObject(retval);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__getitem__", 136, CPyStatic_binary___globals);
        return NULL;
    }
    
CPyTagged CPyDef_binary___BinaryWord___slice(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_j) {
    CPyTagged cpy_r_r0;
    int64_t cpy_r_r1;
    char cpy_r_r2;
    int64_t cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    char cpy_r_r6;
    char cpy_r_r7;
    CPyTagged cpy_r_r8;
    CPyTagged cpy_r_r9;
    CPyTagged cpy_r_r10;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_r15;
    cpy_r_r0 = CPyTagged_Subtract(cpy_r_j, cpy_r_i);
    cpy_r_r1 = cpy_r_r0 & 1;
    cpy_r_r2 = cpy_r_r1 != 0;
    if (cpy_r_r2) goto CPyL2;
    cpy_r_r3 = 0 & 1;
    cpy_r_r4 = cpy_r_r3 != 0;
    if (!cpy_r_r4) goto CPyL3;
CPyL2: ;
    cpy_r_r5 = CPyTagged_IsLt_(0, cpy_r_r0);
    cpy_r_r6 = cpy_r_r5 ^ 1;
    if (cpy_r_r6) {
        goto CPyL9;
    } else
        goto CPyL5;
CPyL3: ;
    cpy_r_r7 = (Py_ssize_t)cpy_r_r0 <= (Py_ssize_t)0;
    if (cpy_r_r7) {
        goto CPyL9;
    } else
        goto CPyL5;
CPyL4: ;
    return 0;
CPyL5: ;
    cpy_r_r8 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r8);
    cpy_r_r9 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r10 = CPyTagged_Subtract(cpy_r_r9, cpy_r_j);
    cpy_r_r11 = CPyTagged_Rshift(cpy_r_r8, cpy_r_r10);
    CPyTagged_DECREF(cpy_r_r8);
    CPyTagged_DECREF(cpy_r_r10);
    if (unlikely(cpy_r_r11 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "slice", 150, CPyStatic_binary___globals);
        goto CPyL10;
    }
    cpy_r_r12 = CPyTagged_Lshift(2, cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r0);
    if (unlikely(cpy_r_r12 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "slice", 150, CPyStatic_binary___globals);
        goto CPyL11;
    }
    cpy_r_r13 = CPyTagged_Subtract(cpy_r_r12, 2);
    CPyTagged_DECREF(cpy_r_r12);
    cpy_r_r14 = CPyTagged_And(cpy_r_r11, cpy_r_r13);
    CPyTagged_DECREF(cpy_r_r11);
    CPyTagged_DECREF(cpy_r_r13);
    return cpy_r_r14;
CPyL8: ;
    cpy_r_r15 = CPY_INT_TAG;
    return cpy_r_r15;
CPyL9: ;
    CPyTagged_DECREF(cpy_r_r0);
    goto CPyL4;
CPyL10: ;
    CPyTagged_DecRef(cpy_r_r0);
    goto CPyL8;
CPyL11: ;
    CPyTagged_DecRef(cpy_r_r11);
    goto CPyL8;
}
    
    PyObject *CPyPy_binary___BinaryWord___slice(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"i", "j", 0};
        static CPyArg_Parser parser = {"OO:slice", kwlist, 0};
        PyObject *obj_i;
        PyObject *obj_j;
        if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_i, &obj_j)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged arg_i;
        if (likely(PyLong_Check(obj_i)))
            arg_i = CPyTagged_BorrowFromObject(obj_i);
        else {
            CPy_TypeError("int", obj_i); goto fail;
        }
        CPyTagged arg_j;
        if (likely(PyLong_Check(obj_j)))
            arg_j = CPyTagged_BorrowFromObject(obj_j);
        else {
            CPy_TypeError("int", obj_j); goto fail;
        }
        CPyTagged retval = CPyDef_binary___BinaryWord___slice(arg_self, arg_i, arg_j);
        if (retval == CPY_INT_TAG) {
            return NULL;
        }
        PyObject *retbox = CPyTagged_StealAsObject(retval);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "slice", 142, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___subword(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_j) {
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    cpy_r_r0 = CPyDef_binary___BinaryWord___slice(cpy_r_self, cpy_r_i, cpy_r_j);
    if (unlikely(cpy_r_r0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "subword", 154, CPyStatic_binary___globals);
        goto CPyL3;
    }
    cpy_r_r1 = CPyTagged_Subtract(cpy_r_j, cpy_r_i);
    cpy_r_r2 = CPyDef_binary___BinaryWord(cpy_r_r0, cpy_r_r1);
    CPyTagged_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "subword", 154, CPyStatic_binary___globals);
        goto CPyL3;
    }
    return cpy_r_r2;
CPyL3: ;
    cpy_r_r3 = NULL;
    return cpy_r_r3;
}
    
    PyObject *CPyPy_binary___BinaryWord___subword(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"i", "j", 0};
        static CPyArg_Parser parser = {"OO:subword", kwlist, 0};
        PyObject *obj_i;
        PyObject *obj_j;
        if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_i, &obj_j)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged arg_i;
        if (likely(PyLong_Check(obj_i)))
            arg_i = CPyTagged_BorrowFromObject(obj_i);
        else {
            CPy_TypeError("int", obj_i); goto fail;
        }
        CPyTagged arg_j;
        if (likely(PyLong_Check(obj_j)))
            arg_j = CPyTagged_BorrowFromObject(obj_j);
        else {
            CPy_TypeError("int", obj_j); goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___subword(arg_self, arg_i, arg_j);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "subword", 152, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___to_list(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_i;
    int64_t cpy_r_r3;
    char cpy_r_r4;
    int64_t cpy_r_r5;
    char cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    CPyTagged cpy_r_r9;
    PyObject *cpy_r_r10;
    int32_t cpy_r_r11;
    char cpy_r_r12;
    CPyTagged cpy_r_r13;
    PyObject *cpy_r_r14;
    cpy_r_r0 = PyList_New(0);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "to_list", 158, CPyStatic_binary___globals);
        goto CPyL10;
    }
    cpy_r_r1 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r1);
    cpy_r_r2 = 0;
    CPyTagged_INCREF(cpy_r_r2);
    cpy_r_i = cpy_r_r2;
    CPyTagged_DECREF(cpy_r_i);
CPyL2: ;
    cpy_r_r3 = cpy_r_r2 & 1;
    cpy_r_r4 = cpy_r_r3 != 0;
    if (cpy_r_r4) goto CPyL4;
    cpy_r_r5 = cpy_r_r1 & 1;
    cpy_r_r6 = cpy_r_r5 != 0;
    if (!cpy_r_r6) goto CPyL5;
CPyL4: ;
    cpy_r_r7 = CPyTagged_IsLt_(cpy_r_r2, cpy_r_r1);
    if (cpy_r_r7) {
        goto CPyL6;
    } else
        goto CPyL11;
CPyL5: ;
    cpy_r_r8 = (Py_ssize_t)cpy_r_r2 < (Py_ssize_t)cpy_r_r1;
    if (!cpy_r_r8) goto CPyL11;
CPyL6: ;
    CPyTagged_INCREF(cpy_r_r2);
    cpy_r_i = cpy_r_r2;
    cpy_r_r9 = CPyDef_binary___BinaryWord_____getitem__(cpy_r_self, cpy_r_i);
    CPyTagged_DECREF(cpy_r_i);
    if (unlikely(cpy_r_r9 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "to_list", 158, CPyStatic_binary___globals);
        goto CPyL12;
    }
    cpy_r_r10 = CPyTagged_StealAsObject(cpy_r_r9);
    cpy_r_r11 = PyList_Append(cpy_r_r0, cpy_r_r10);
    CPy_DECREF(cpy_r_r10);
    cpy_r_r12 = cpy_r_r11 >= 0;
    if (unlikely(!cpy_r_r12)) {
        CPy_AddTraceback("tandem/binary.py", "to_list", 158, CPyStatic_binary___globals);
        goto CPyL12;
    }
    cpy_r_r13 = CPyTagged_Add(cpy_r_r2, 2);
    CPyTagged_DECREF(cpy_r_r2);
    cpy_r_r2 = cpy_r_r13;
    goto CPyL2;
CPyL9: ;
    return cpy_r_r0;
CPyL10: ;
    cpy_r_r14 = NULL;
    return cpy_r_r14;
CPyL11: ;
    CPyTagged_DECREF(cpy_r_r1);
    CPyTagged_DECREF(cpy_r_r2);
    goto CPyL9;
CPyL12: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    goto CPyL10;
}
    
    PyObject *CPyPy_binary___BinaryWord___to_list(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":to_list", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___to_list(arg_self);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "to_list", 156, CPyStatic_binary___globals);
        return NULL;
    }
    
char CPyDef_binary___BinaryWord____check_repeat(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p) {
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_r5;
    int64_t cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    char cpy_r_r11;
    cpy_r_r0 = CPyTagged_Add(cpy_r_i, cpy_r_p);
    cpy_r_r1 = CPyDef_binary___BinaryWord___slice(cpy_r_self, cpy_r_i, cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r0);
    if (unlikely(cpy_r_r1 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "_check_repeat", 166, CPyStatic_binary___globals);
        goto CPyL6;
    }
    cpy_r_r2 = CPyTagged_Add(cpy_r_i, cpy_r_p);
    cpy_r_r3 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r4 = CPyTagged_Add(cpy_r_i, cpy_r_r3);
    CPyTagged_DECREF(cpy_r_r3);
    cpy_r_r5 = CPyDef_binary___BinaryWord___slice(cpy_r_self, cpy_r_r2, cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r2);
    CPyTagged_DECREF(cpy_r_r4);
    if (unlikely(cpy_r_r5 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "_check_repeat", 167, CPyStatic_binary___globals);
        goto CPyL7;
    }
    cpy_r_r6 = cpy_r_r1 & 1;
    cpy_r_r7 = cpy_r_r6 != 0;
    if (!cpy_r_r7) goto CPyL4;
    cpy_r_r8 = CPyTagged_IsEq_(cpy_r_r1, cpy_r_r5);
    cpy_r_r9 = cpy_r_r8;
    goto CPyL5;
CPyL4: ;
    cpy_r_r10 = cpy_r_r1 == cpy_r_r5;
    cpy_r_r9 = cpy_r_r10;
CPyL5: ;
    CPyTagged_DECREF(cpy_r_r1);
    CPyTagged_DECREF(cpy_r_r5);
    return cpy_r_r9;
CPyL6: ;
    cpy_r_r11 = 2;
    return cpy_r_r11;
CPyL7: ;
    CPyTagged_DecRef(cpy_r_r1);
    goto CPyL6;
}
    
    PyObject *CPyPy_binary___BinaryWord____check_repeat(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"i", "p", 0};
        static CPyArg_Parser parser = {"OO:_check_repeat", kwlist, 0};
        PyObject *obj_i;
        PyObject *obj_p;
        if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_i, &obj_p)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged arg_i;
        if (likely(PyLong_Check(obj_i)))
            arg_i = CPyTagged_BorrowFromObject(obj_i);
        else {
            CPy_TypeError("int", obj_i); goto fail;
        }
        CPyTagged arg_p;
        if (likely(PyLong_Check(obj_p)))
            arg_p = CPyTagged_BorrowFromObject(obj_p);
        else {
            CPy_TypeError("int", obj_p); goto fail;
        }
        char retval = CPyDef_binary___BinaryWord____check_repeat(arg_self, arg_i, arg_p);
        if (retval == 2) {
            return NULL;
        }
        PyObject *retbox = retval ? Py_True : Py_False;
        CPy_INCREF(retbox);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "_check_repeat", 164, CPyStatic_binary___globals);
        return NULL;
    }
    
char CPyDef_binary___BinaryWord___is_square_free(PyObject *cpy_r_self) {
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_p;
    int64_t cpy_r_r4;
    char cpy_r_r5;
    int64_t cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    char cpy_r_r9;
    CPyTagged cpy_r_r10;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_i;
    int64_t cpy_r_r14;
    char cpy_r_r15;
    int64_t cpy_r_r16;
    char cpy_r_r17;
    char cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    CPyTagged cpy_r_r21;
    CPyTagged cpy_r_r22;
    char cpy_r_r23;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r0);
    cpy_r_r1 = CPyTagged_Rshift(cpy_r_r0, 2);
    if (unlikely(cpy_r_r1 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "is_square_free", 174, CPyStatic_binary___globals);
        goto CPyL18;
    }
    cpy_r_r2 = CPyTagged_Add(cpy_r_r1, 2);
    CPyTagged_DECREF(cpy_r_r1);
    cpy_r_r3 = 2;
    CPyTagged_INCREF(cpy_r_r3);
    cpy_r_p = cpy_r_r3;
    CPyTagged_DECREF(cpy_r_p);
CPyL2: ;
    cpy_r_r4 = cpy_r_r3 & 1;
    cpy_r_r5 = cpy_r_r4 != 0;
    if (cpy_r_r5) goto CPyL4;
    cpy_r_r6 = cpy_r_r2 & 1;
    cpy_r_r7 = cpy_r_r6 != 0;
    if (!cpy_r_r7) goto CPyL5;
CPyL4: ;
    cpy_r_r8 = CPyTagged_IsLt_(cpy_r_r3, cpy_r_r2);
    if (cpy_r_r8) {
        goto CPyL6;
    } else
        goto CPyL19;
CPyL5: ;
    cpy_r_r9 = (Py_ssize_t)cpy_r_r3 < (Py_ssize_t)cpy_r_r2;
    if (!cpy_r_r9) goto CPyL19;
CPyL6: ;
    CPyTagged_INCREF(cpy_r_r3);
    cpy_r_p = cpy_r_r3;
    cpy_r_r10 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r11 = CPyTagged_Subtract(cpy_r_r0, cpy_r_r10);
    CPyTagged_DECREF(cpy_r_r10);
    cpy_r_r12 = CPyTagged_Add(cpy_r_r11, 2);
    CPyTagged_DECREF(cpy_r_r11);
    cpy_r_r13 = 0;
    CPyTagged_INCREF(cpy_r_r13);
    cpy_r_i = cpy_r_r13;
    CPyTagged_DECREF(cpy_r_i);
CPyL7: ;
    cpy_r_r14 = cpy_r_r13 & 1;
    cpy_r_r15 = cpy_r_r14 != 0;
    if (cpy_r_r15) goto CPyL9;
    cpy_r_r16 = cpy_r_r12 & 1;
    cpy_r_r17 = cpy_r_r16 != 0;
    if (!cpy_r_r17) goto CPyL10;
CPyL9: ;
    cpy_r_r18 = CPyTagged_IsLt_(cpy_r_r13, cpy_r_r12);
    if (cpy_r_r18) {
        goto CPyL11;
    } else
        goto CPyL20;
CPyL10: ;
    cpy_r_r19 = (Py_ssize_t)cpy_r_r13 < (Py_ssize_t)cpy_r_r12;
    if (!cpy_r_r19) goto CPyL20;
CPyL11: ;
    CPyTagged_INCREF(cpy_r_r13);
    cpy_r_i = cpy_r_r13;
    cpy_r_r20 = CPyDef_binary___BinaryWord____check_repeat(cpy_r_self, cpy_r_i, cpy_r_p);
    CPyTagged_DECREF(cpy_r_i);
    if (unlikely(cpy_r_r20 == 2)) {
        CPy_AddTraceback("tandem/binary.py", "is_square_free", 176, CPyStatic_binary___globals);
        goto CPyL21;
    }
    if (cpy_r_r20) {
        goto CPyL22;
    } else
        goto CPyL14;
CPyL13: ;
    return 0;
CPyL14: ;
    cpy_r_r21 = CPyTagged_Add(cpy_r_r13, 2);
    CPyTagged_DECREF(cpy_r_r13);
    cpy_r_r13 = cpy_r_r21;
    goto CPyL7;
CPyL15: ;
    cpy_r_r22 = CPyTagged_Add(cpy_r_r3, 2);
    CPyTagged_DECREF(cpy_r_r3);
    cpy_r_r3 = cpy_r_r22;
    goto CPyL2;
CPyL16: ;
    return 1;
CPyL17: ;
    cpy_r_r23 = 2;
    return cpy_r_r23;
CPyL18: ;
    CPyTagged_DecRef(cpy_r_r0);
    goto CPyL17;
CPyL19: ;
    CPyTagged_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r2);
    CPyTagged_DECREF(cpy_r_r3);
    goto CPyL16;
CPyL20: ;
    CPyTagged_DECREF(cpy_r_p);
    CPyTagged_DECREF(cpy_r_r12);
    CPyTagged_DECREF(cpy_r_r13);
    goto CPyL15;
CPyL21: ;
    CPyTagged_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r3);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r12);
    CPyTagged_DecRef(cpy_r_r13);
    goto CPyL17;
CPyL22: ;
    CPyTagged_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r2);
    CPyTagged_DECREF(cpy_r_r3);
    CPyTagged_DECREF(cpy_r_p);
    CPyTagged_DECREF(cpy_r_r12);
    CPyTagged_DECREF(cpy_r_r13);
    goto CPyL13;
}
    
    PyObject *CPyPy_binary___BinaryWord___is_square_free(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":is_square_free", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        char retval = CPyDef_binary___BinaryWord___is_square_free(arg_self);
        if (retval == 2) {
            return NULL;
        }
        PyObject *retbox = retval ? Py_True : Py_False;
        CPy_INCREF(retbox);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "is_square_free", 171, CPyStatic_binary___globals);
        return NULL;
    }
    
char CPyDef_binary___BinaryWord___is_root(PyObject *cpy_r_self) {
    char cpy_r_r0;
    char cpy_r_r1;
    cpy_r_r0 = CPyDef_binary___BinaryWord___is_square_free(cpy_r_self);
    if (unlikely(cpy_r_r0 == 2)) {
        CPy_AddTraceback("tandem/binary.py", "is_root", 183, CPyStatic_binary___globals);
        goto CPyL2;
    }
CPyL1: ;
    return cpy_r_r0;
CPyL2: ;
    cpy_r_r1 = 2;
    return cpy_r_r1;
}
    
    PyObject *CPyPy_binary___BinaryWord___is_root(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":is_root", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        char retval = CPyDef_binary___BinaryWord___is_root(arg_self);
        if (retval == 2) {
            return NULL;
        }
        PyObject *retbox = retval ? Py_True : Py_False;
        CPy_INCREF(retbox);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "is_root", 181, CPyStatic_binary___globals);
        return NULL;
    }
    
char CPyDef_binary___BinaryWord___is_binary_root(PyObject *cpy_r_self) {
    tuple_T2II cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    int32_t cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    char cpy_r_r9;
    cpy_r_r0 = CPyDef_binary___BinaryWord___key(cpy_r_self);
    if (unlikely(cpy_r_r0.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "is_binary_root", 187, CPyStatic_binary___globals);
        goto CPyL5;
    }
CPyL1: ;
    cpy_r_r1 = CPyStatic_binary___globals;
    cpy_r_r2 = CPyStatics[10]; /* 'BINARY_ROOT_SET' */
    cpy_r_r3 = CPyDict_GetItem(cpy_r_r1, cpy_r_r2);
    if (unlikely(cpy_r_r3 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "is_binary_root", 187, CPyStatic_binary___globals);
        goto CPyL6;
    }
    if (likely(PySet_Check(cpy_r_r3)))
        cpy_r_r4 = cpy_r_r3;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "is_binary_root", 187, CPyStatic_binary___globals, "set", cpy_r_r3);
        goto CPyL6;
    }
    cpy_r_r5 = PyTuple_New(2);
    if (unlikely(cpy_r_r5 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp19 = CPyTagged_StealAsObject(cpy_r_r0.f0);
    PyTuple_SET_ITEM(cpy_r_r5, 0, __tmp19);
    PyObject *__tmp20 = CPyTagged_StealAsObject(cpy_r_r0.f1);
    PyTuple_SET_ITEM(cpy_r_r5, 1, __tmp20);
    cpy_r_r6 = PySet_Contains(cpy_r_r4, cpy_r_r5);
    CPy_DECREF(cpy_r_r4);
    CPy_DECREF(cpy_r_r5);
    cpy_r_r7 = cpy_r_r6 >= 0;
    if (unlikely(!cpy_r_r7)) {
        CPy_AddTraceback("tandem/binary.py", "is_binary_root", 187, CPyStatic_binary___globals);
        goto CPyL5;
    }
    cpy_r_r8 = cpy_r_r6;
    return cpy_r_r8;
CPyL5: ;
    cpy_r_r9 = 2;
    return cpy_r_r9;
CPyL6: ;
    CPyTagged_DecRef(cpy_r_r0.f0);
    CPyTagged_DecRef(cpy_r_r0.f1);
    goto CPyL5;
}
    
    PyObject *CPyPy_binary___BinaryWord___is_binary_root(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":is_binary_root", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        char retval = CPyDef_binary___BinaryWord___is_binary_root(arg_self);
        if (retval == 2) {
            return NULL;
        }
        PyObject *retbox = retval ? Py_True : Py_False;
        CPy_INCREF(retbox);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "is_binary_root", 185, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___tandem_repeats(PyObject *cpy_r_self) {
    CPyTagged cpy_r_r0;
    PyObject *cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_p;
    int64_t cpy_r_r5;
    char cpy_r_r6;
    int64_t cpy_r_r7;
    char cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_i;
    int64_t cpy_r_r15;
    char cpy_r_r16;
    int64_t cpy_r_r17;
    char cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    char cpy_r_r21;
    tuple_T2II cpy_r_r22;
    PyObject *cpy_r_r23;
    int32_t cpy_r_r24;
    char cpy_r_r25;
    CPyTagged cpy_r_r26;
    CPyTagged cpy_r_r27;
    PyObject *cpy_r_r28;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r0);
    cpy_r_r1 = PyList_New(0);
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "tandem_repeats", 195, CPyStatic_binary___globals);
        goto CPyL19;
    }
    cpy_r_r2 = CPyTagged_Rshift(cpy_r_r0, 2);
    if (unlikely(cpy_r_r2 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "tandem_repeats", 196, CPyStatic_binary___globals);
        goto CPyL20;
    }
    cpy_r_r3 = CPyTagged_Add(cpy_r_r2, 2);
    CPyTagged_DECREF(cpy_r_r2);
    cpy_r_r4 = 2;
    CPyTagged_INCREF(cpy_r_r4);
    cpy_r_p = cpy_r_r4;
    CPyTagged_DECREF(cpy_r_p);
CPyL3: ;
    cpy_r_r5 = cpy_r_r4 & 1;
    cpy_r_r6 = cpy_r_r5 != 0;
    if (cpy_r_r6) goto CPyL5;
    cpy_r_r7 = cpy_r_r3 & 1;
    cpy_r_r8 = cpy_r_r7 != 0;
    if (!cpy_r_r8) goto CPyL6;
CPyL5: ;
    cpy_r_r9 = CPyTagged_IsLt_(cpy_r_r4, cpy_r_r3);
    if (cpy_r_r9) {
        goto CPyL7;
    } else
        goto CPyL21;
CPyL6: ;
    cpy_r_r10 = (Py_ssize_t)cpy_r_r4 < (Py_ssize_t)cpy_r_r3;
    if (!cpy_r_r10) goto CPyL21;
CPyL7: ;
    CPyTagged_INCREF(cpy_r_r4);
    cpy_r_p = cpy_r_r4;
    cpy_r_r11 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r12 = CPyTagged_Subtract(cpy_r_r0, cpy_r_r11);
    CPyTagged_DECREF(cpy_r_r11);
    cpy_r_r13 = CPyTagged_Add(cpy_r_r12, 2);
    CPyTagged_DECREF(cpy_r_r12);
    cpy_r_r14 = 0;
    CPyTagged_INCREF(cpy_r_r14);
    cpy_r_i = cpy_r_r14;
    CPyTagged_DECREF(cpy_r_i);
CPyL8: ;
    cpy_r_r15 = cpy_r_r14 & 1;
    cpy_r_r16 = cpy_r_r15 != 0;
    if (cpy_r_r16) goto CPyL10;
    cpy_r_r17 = cpy_r_r13 & 1;
    cpy_r_r18 = cpy_r_r17 != 0;
    if (!cpy_r_r18) goto CPyL11;
CPyL10: ;
    cpy_r_r19 = CPyTagged_IsLt_(cpy_r_r14, cpy_r_r13);
    if (cpy_r_r19) {
        goto CPyL12;
    } else
        goto CPyL22;
CPyL11: ;
    cpy_r_r20 = (Py_ssize_t)cpy_r_r14 < (Py_ssize_t)cpy_r_r13;
    if (!cpy_r_r20) goto CPyL22;
CPyL12: ;
    CPyTagged_INCREF(cpy_r_r14);
    cpy_r_i = cpy_r_r14;
    cpy_r_r21 = CPyDef_binary___BinaryWord____check_repeat(cpy_r_self, cpy_r_i, cpy_r_p);
    if (unlikely(cpy_r_r21 == 2)) {
        CPy_AddTraceback("tandem/binary.py", "tandem_repeats", 198, CPyStatic_binary___globals);
        goto CPyL23;
    }
    if (!cpy_r_r21) goto CPyL24;
    CPyTagged_INCREF(cpy_r_p);
    cpy_r_r22.f0 = cpy_r_i;
    cpy_r_r22.f1 = cpy_r_p;
    cpy_r_r23 = PyTuple_New(2);
    if (unlikely(cpy_r_r23 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp21 = CPyTagged_StealAsObject(cpy_r_r22.f0);
    PyTuple_SET_ITEM(cpy_r_r23, 0, __tmp21);
    PyObject *__tmp22 = CPyTagged_StealAsObject(cpy_r_r22.f1);
    PyTuple_SET_ITEM(cpy_r_r23, 1, __tmp22);
    cpy_r_r24 = PyList_Append(cpy_r_r1, cpy_r_r23);
    CPy_DECREF(cpy_r_r23);
    cpy_r_r25 = cpy_r_r24 >= 0;
    if (unlikely(!cpy_r_r25)) {
        CPy_AddTraceback("tandem/binary.py", "tandem_repeats", 199, CPyStatic_binary___globals);
        goto CPyL25;
    }
CPyL15: ;
    cpy_r_r26 = CPyTagged_Add(cpy_r_r14, 2);
    CPyTagged_DECREF(cpy_r_r14);
    cpy_r_r14 = cpy_r_r26;
    goto CPyL8;
CPyL16: ;
    cpy_r_r27 = CPyTagged_Add(cpy_r_r4, 2);
    CPyTagged_DECREF(cpy_r_r4);
    cpy_r_r4 = cpy_r_r27;
    goto CPyL3;
CPyL17: ;
    return cpy_r_r1;
CPyL18: ;
    cpy_r_r28 = NULL;
    return cpy_r_r28;
CPyL19: ;
    CPyTagged_DecRef(cpy_r_r0);
    goto CPyL18;
CPyL20: ;
    CPyTagged_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    goto CPyL18;
CPyL21: ;
    CPyTagged_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r3);
    CPyTagged_DECREF(cpy_r_r4);
    goto CPyL17;
CPyL22: ;
    CPyTagged_DECREF(cpy_r_p);
    CPyTagged_DECREF(cpy_r_r13);
    CPyTagged_DECREF(cpy_r_r14);
    goto CPyL16;
CPyL23: ;
    CPyTagged_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r3);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r13);
    CPyTagged_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_i);
    goto CPyL18;
CPyL24: ;
    CPyTagged_DECREF(cpy_r_i);
    goto CPyL15;
CPyL25: ;
    CPyTagged_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r3);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r13);
    CPyTagged_DecRef(cpy_r_r14);
    goto CPyL18;
}
    
    PyObject *CPyPy_binary___BinaryWord___tandem_repeats(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":tandem_repeats", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___tandem_repeats(arg_self);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "tandem_repeats", 189, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___deduplicate(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p) {
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_r5;
    CPyTagged cpy_r_r6;
    CPyTagged cpy_r_r7;
    CPyTagged cpy_r_r8;
    CPyTagged cpy_r_r9;
    CPyTagged cpy_r_r10;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_r15;
    CPyTagged cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r0);
    cpy_r_r1 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r2 = CPyTagged_Subtract(cpy_r_r1, cpy_r_i);
    cpy_r_r3 = CPyTagged_Subtract(cpy_r_r2, cpy_r_p);
    CPyTagged_DECREF(cpy_r_r2);
    cpy_r_r4 = CPyTagged_Rshift(cpy_r_r0, cpy_r_r3);
    CPyTagged_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r3);
    if (unlikely(cpy_r_r4 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "deduplicate", 214, CPyStatic_binary___globals);
        goto CPyL5;
    }
    cpy_r_r5 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r6 = CPyTagged_Subtract(cpy_r_r5, cpy_r_i);
    cpy_r_r7 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r8 = CPyTagged_Subtract(cpy_r_r6, cpy_r_r7);
    CPyTagged_DECREF(cpy_r_r6);
    CPyTagged_DECREF(cpy_r_r7);
    cpy_r_r9 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r9);
    cpy_r_r10 = CPyTagged_Lshift(2, cpy_r_r8);
    if (unlikely(cpy_r_r10 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "deduplicate", 217, CPyStatic_binary___globals);
        goto CPyL6;
    }
    cpy_r_r11 = CPyTagged_Subtract(cpy_r_r10, 2);
    CPyTagged_DECREF(cpy_r_r10);
    cpy_r_r12 = CPyTagged_And(cpy_r_r9, cpy_r_r11);
    CPyTagged_DECREF(cpy_r_r9);
    CPyTagged_DECREF(cpy_r_r11);
    cpy_r_r13 = CPyTagged_Lshift(cpy_r_r4, cpy_r_r8);
    CPyTagged_DECREF(cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r8);
    if (unlikely(cpy_r_r13 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "deduplicate", 218, CPyStatic_binary___globals);
        goto CPyL7;
    }
    cpy_r_r14 = CPyTagged_Or(cpy_r_r13, cpy_r_r12);
    CPyTagged_DECREF(cpy_r_r13);
    CPyTagged_DECREF(cpy_r_r12);
    cpy_r_r15 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r16 = CPyTagged_Subtract(cpy_r_r15, cpy_r_p);
    cpy_r_r17 = CPyDef_binary___BinaryWord(cpy_r_r14, cpy_r_r16);
    CPyTagged_DECREF(cpy_r_r14);
    CPyTagged_DECREF(cpy_r_r16);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "deduplicate", 219, CPyStatic_binary___globals);
        goto CPyL5;
    }
    return cpy_r_r17;
CPyL5: ;
    cpy_r_r18 = NULL;
    return cpy_r_r18;
CPyL6: ;
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r9);
    goto CPyL5;
CPyL7: ;
    CPyTagged_DecRef(cpy_r_r12);
    goto CPyL5;
}
    
    PyObject *CPyPy_binary___BinaryWord___deduplicate(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"i", "p", 0};
        static CPyArg_Parser parser = {"OO:deduplicate", kwlist, 0};
        PyObject *obj_i;
        PyObject *obj_p;
        if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_i, &obj_p)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged arg_i;
        if (likely(PyLong_Check(obj_i)))
            arg_i = CPyTagged_BorrowFromObject(obj_i);
        else {
            CPy_TypeError("int", obj_i); goto fail;
        }
        CPyTagged arg_p;
        if (likely(PyLong_Check(obj_p)))
            arg_p = CPyTagged_BorrowFromObject(obj_p);
        else {
            CPy_TypeError("int", obj_p); goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___deduplicate(arg_self, arg_i, arg_p);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "deduplicate", 206, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___deduplicate_safe(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p) {
    int64_t cpy_r_r0;
    char cpy_r_r1;
    int64_t cpy_r_r2;
    char cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    int64_t cpy_r_r6;
    char cpy_r_r7;
    int64_t cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    char cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    int64_t cpy_r_r15;
    char cpy_r_r16;
    int64_t cpy_r_r17;
    char cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    char cpy_r_r21;
    PyObject *cpy_r_r22;
    char cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    cpy_r_r0 = cpy_r_i & 1;
    cpy_r_r1 = cpy_r_r0 != 0;
    if (cpy_r_r1) goto CPyL2;
    cpy_r_r2 = 0 & 1;
    cpy_r_r3 = cpy_r_r2 != 0;
    if (!cpy_r_r3) goto CPyL3;
CPyL2: ;
    cpy_r_r4 = CPyTagged_IsLt_(cpy_r_i, 0);
    if (cpy_r_r4) {
        goto CPyL13;
    } else
        goto CPyL4;
CPyL3: ;
    cpy_r_r5 = (Py_ssize_t)cpy_r_i < (Py_ssize_t)0;
    if (cpy_r_r5) goto CPyL13;
CPyL4: ;
    cpy_r_r6 = cpy_r_p & 1;
    cpy_r_r7 = cpy_r_r6 != 0;
    if (cpy_r_r7) goto CPyL6;
    cpy_r_r8 = 2 & 1;
    cpy_r_r9 = cpy_r_r8 != 0;
    if (!cpy_r_r9) goto CPyL7;
CPyL6: ;
    cpy_r_r10 = CPyTagged_IsLt_(cpy_r_p, 2);
    if (cpy_r_r10) {
        goto CPyL13;
    } else
        goto CPyL8;
CPyL7: ;
    cpy_r_r11 = (Py_ssize_t)cpy_r_p < (Py_ssize_t)2;
    if (cpy_r_r11) goto CPyL13;
CPyL8: ;
    cpy_r_r12 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r13 = CPyTagged_Add(cpy_r_i, cpy_r_r12);
    CPyTagged_DECREF(cpy_r_r12);
    cpy_r_r14 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r15 = cpy_r_r13 & 1;
    cpy_r_r16 = cpy_r_r15 != 0;
    if (cpy_r_r16) goto CPyL10;
    cpy_r_r17 = cpy_r_r14 & 1;
    cpy_r_r18 = cpy_r_r17 != 0;
    if (!cpy_r_r18) goto CPyL11;
CPyL10: ;
    cpy_r_r19 = CPyTagged_IsLt_(cpy_r_r14, cpy_r_r13);
    cpy_r_r20 = cpy_r_r19;
    goto CPyL12;
CPyL11: ;
    cpy_r_r21 = (Py_ssize_t)cpy_r_r13 > (Py_ssize_t)cpy_r_r14;
    cpy_r_r20 = cpy_r_r21;
CPyL12: ;
    CPyTagged_DECREF(cpy_r_r13);
    if (!cpy_r_r20) goto CPyL14;
CPyL13: ;
    cpy_r_r22 = Py_None;
    return cpy_r_r22;
CPyL14: ;
    cpy_r_r23 = CPyDef_binary___BinaryWord____check_repeat(cpy_r_self, cpy_r_i, cpy_r_p);
    if (unlikely(cpy_r_r23 == 2)) {
        CPy_AddTraceback("tandem/binary.py", "deduplicate_safe", 225, CPyStatic_binary___globals);
        goto CPyL19;
    }
    if (cpy_r_r23) goto CPyL17;
    cpy_r_r24 = Py_None;
    return cpy_r_r24;
CPyL17: ;
    cpy_r_r25 = CPyDef_binary___BinaryWord___deduplicate(cpy_r_self, cpy_r_i, cpy_r_p);
    if (unlikely(cpy_r_r25 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "deduplicate_safe", 227, CPyStatic_binary___globals);
        goto CPyL19;
    }
    return cpy_r_r25;
CPyL19: ;
    cpy_r_r26 = NULL;
    return cpy_r_r26;
}
    
    PyObject *CPyPy_binary___BinaryWord___deduplicate_safe(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"i", "p", 0};
        static CPyArg_Parser parser = {"OO:deduplicate_safe", kwlist, 0};
        PyObject *obj_i;
        PyObject *obj_p;
        if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_i, &obj_p)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged arg_i;
        if (likely(PyLong_Check(obj_i)))
            arg_i = CPyTagged_BorrowFromObject(obj_i);
        else {
            CPy_TypeError("int", obj_i); goto fail;
        }
        CPyTagged arg_p;
        if (likely(PyLong_Check(obj_p)))
            arg_p = CPyTagged_BorrowFromObject(obj_p);
        else {
            CPy_TypeError("int", obj_p); goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___deduplicate_safe(arg_self, arg_i, arg_p);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "deduplicate_safe", 221, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___all_deduplications(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_r5;
    CPyTagged cpy_r_p;
    int64_t cpy_r_r6;
    char cpy_r_r7;
    int64_t cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    char cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_r15;
    CPyTagged cpy_r_i;
    int64_t cpy_r_r16;
    char cpy_r_r17;
    int64_t cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    char cpy_r_r21;
    char cpy_r_r22;
    PyObject *cpy_r_r23;
    tuple_T2II cpy_r_r24;
    PyObject *cpy_r_r25;
    int32_t cpy_r_r26;
    char cpy_r_r27;
    char cpy_r_r28;
    char cpy_r_r29;
    PyObject *cpy_r_r30;
    int32_t cpy_r_r31;
    char cpy_r_r32;
    int32_t cpy_r_r33;
    char cpy_r_r34;
    CPyTagged cpy_r_r35;
    CPyTagged cpy_r_r36;
    PyObject *cpy_r_r37;
    cpy_r_r0 = PySet_New(NULL);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_deduplications", 234, CPyStatic_binary___globals);
        goto CPyL24;
    }
    cpy_r_r1 = PyList_New(0);
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_deduplications", 235, CPyStatic_binary___globals);
        goto CPyL25;
    }
    cpy_r_r2 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r2);
    cpy_r_r3 = CPyTagged_Rshift(cpy_r_r2, 2);
    if (unlikely(cpy_r_r3 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "all_deduplications", 237, CPyStatic_binary___globals);
        goto CPyL26;
    }
    cpy_r_r4 = CPyTagged_Add(cpy_r_r3, 2);
    CPyTagged_DECREF(cpy_r_r3);
    cpy_r_r5 = 2;
    CPyTagged_INCREF(cpy_r_r5);
    cpy_r_p = cpy_r_r5;
    CPyTagged_DECREF(cpy_r_p);
CPyL4: ;
    cpy_r_r6 = cpy_r_r5 & 1;
    cpy_r_r7 = cpy_r_r6 != 0;
    if (cpy_r_r7) goto CPyL6;
    cpy_r_r8 = cpy_r_r4 & 1;
    cpy_r_r9 = cpy_r_r8 != 0;
    if (!cpy_r_r9) goto CPyL7;
CPyL6: ;
    cpy_r_r10 = CPyTagged_IsLt_(cpy_r_r5, cpy_r_r4);
    if (cpy_r_r10) {
        goto CPyL8;
    } else
        goto CPyL27;
CPyL7: ;
    cpy_r_r11 = (Py_ssize_t)cpy_r_r5 < (Py_ssize_t)cpy_r_r4;
    if (!cpy_r_r11) goto CPyL27;
CPyL8: ;
    CPyTagged_INCREF(cpy_r_r5);
    cpy_r_p = cpy_r_r5;
    cpy_r_r12 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r13 = CPyTagged_Subtract(cpy_r_r2, cpy_r_r12);
    CPyTagged_DECREF(cpy_r_r12);
    cpy_r_r14 = CPyTagged_Add(cpy_r_r13, 2);
    CPyTagged_DECREF(cpy_r_r13);
    cpy_r_r15 = 0;
    CPyTagged_INCREF(cpy_r_r15);
    cpy_r_i = cpy_r_r15;
    CPyTagged_DECREF(cpy_r_i);
CPyL9: ;
    cpy_r_r16 = cpy_r_r15 & 1;
    cpy_r_r17 = cpy_r_r16 != 0;
    if (cpy_r_r17) goto CPyL11;
    cpy_r_r18 = cpy_r_r14 & 1;
    cpy_r_r19 = cpy_r_r18 != 0;
    if (!cpy_r_r19) goto CPyL12;
CPyL11: ;
    cpy_r_r20 = CPyTagged_IsLt_(cpy_r_r15, cpy_r_r14);
    if (cpy_r_r20) {
        goto CPyL13;
    } else
        goto CPyL28;
CPyL12: ;
    cpy_r_r21 = (Py_ssize_t)cpy_r_r15 < (Py_ssize_t)cpy_r_r14;
    if (!cpy_r_r21) goto CPyL28;
CPyL13: ;
    CPyTagged_INCREF(cpy_r_r15);
    cpy_r_i = cpy_r_r15;
    cpy_r_r22 = CPyDef_binary___BinaryWord____check_repeat(cpy_r_self, cpy_r_i, cpy_r_p);
    if (unlikely(cpy_r_r22 == 2)) {
        CPy_AddTraceback("tandem/binary.py", "all_deduplications", 239, CPyStatic_binary___globals);
        goto CPyL29;
    }
    if (!cpy_r_r22) goto CPyL30;
    cpy_r_r23 = CPyDef_binary___BinaryWord___deduplicate(cpy_r_self, cpy_r_i, cpy_r_p);
    CPyTagged_DECREF(cpy_r_i);
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_deduplications", 240, CPyStatic_binary___globals);
        goto CPyL31;
    }
    cpy_r_r24 = CPyDef_binary___BinaryWord___key(cpy_r_r23);
    if (unlikely(cpy_r_r24.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "all_deduplications", 241, CPyStatic_binary___globals);
        goto CPyL32;
    }
CPyL17: ;
    CPyTagged_INCREF(cpy_r_r24.f0);
    CPyTagged_INCREF(cpy_r_r24.f1);
    cpy_r_r25 = PyTuple_New(2);
    if (unlikely(cpy_r_r25 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp23 = CPyTagged_StealAsObject(cpy_r_r24.f0);
    PyTuple_SET_ITEM(cpy_r_r25, 0, __tmp23);
    PyObject *__tmp24 = CPyTagged_StealAsObject(cpy_r_r24.f1);
    PyTuple_SET_ITEM(cpy_r_r25, 1, __tmp24);
    cpy_r_r26 = PySet_Contains(cpy_r_r0, cpy_r_r25);
    CPy_DECREF(cpy_r_r25);
    cpy_r_r27 = cpy_r_r26 >= 0;
    if (unlikely(!cpy_r_r27)) {
        CPy_AddTraceback("tandem/binary.py", "all_deduplications", 242, CPyStatic_binary___globals);
        goto CPyL33;
    }
    cpy_r_r28 = cpy_r_r26;
    cpy_r_r29 = cpy_r_r28 ^ 1;
    if (!cpy_r_r29) goto CPyL34;
    cpy_r_r30 = PyTuple_New(2);
    if (unlikely(cpy_r_r30 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp25 = CPyTagged_StealAsObject(cpy_r_r24.f0);
    PyTuple_SET_ITEM(cpy_r_r30, 0, __tmp25);
    PyObject *__tmp26 = CPyTagged_StealAsObject(cpy_r_r24.f1);
    PyTuple_SET_ITEM(cpy_r_r30, 1, __tmp26);
    cpy_r_r31 = PySet_Add(cpy_r_r0, cpy_r_r30);
    CPy_DECREF(cpy_r_r30);
    cpy_r_r32 = cpy_r_r31 >= 0;
    if (unlikely(!cpy_r_r32)) {
        CPy_AddTraceback("tandem/binary.py", "all_deduplications", 243, CPyStatic_binary___globals);
        goto CPyL32;
    }
    cpy_r_r33 = PyList_Append(cpy_r_r1, cpy_r_r23);
    CPy_DECREF_NO_IMM(cpy_r_r23);
    cpy_r_r34 = cpy_r_r33 >= 0;
    if (unlikely(!cpy_r_r34)) {
        CPy_AddTraceback("tandem/binary.py", "all_deduplications", 244, CPyStatic_binary___globals);
        goto CPyL31;
    }
CPyL21: ;
    cpy_r_r35 = CPyTagged_Add(cpy_r_r15, 2);
    CPyTagged_DECREF(cpy_r_r15);
    cpy_r_r15 = cpy_r_r35;
    goto CPyL9;
CPyL22: ;
    cpy_r_r36 = CPyTagged_Add(cpy_r_r5, 2);
    CPyTagged_DECREF(cpy_r_r5);
    cpy_r_r5 = cpy_r_r36;
    goto CPyL4;
CPyL23: ;
    return cpy_r_r1;
CPyL24: ;
    cpy_r_r37 = NULL;
    return cpy_r_r37;
CPyL25: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL24;
CPyL26: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    goto CPyL24;
CPyL27: ;
    CPy_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r2);
    CPyTagged_DECREF(cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r5);
    goto CPyL23;
CPyL28: ;
    CPyTagged_DECREF(cpy_r_p);
    CPyTagged_DECREF(cpy_r_r14);
    CPyTagged_DECREF(cpy_r_r15);
    goto CPyL22;
CPyL29: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r15);
    CPyTagged_DecRef(cpy_r_i);
    goto CPyL24;
CPyL30: ;
    CPyTagged_DECREF(cpy_r_i);
    goto CPyL21;
CPyL31: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r15);
    goto CPyL24;
CPyL32: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r15);
    CPy_DecRef(cpy_r_r23);
    goto CPyL24;
CPyL33: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r15);
    CPy_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_r24.f0);
    CPyTagged_DecRef(cpy_r_r24.f1);
    goto CPyL24;
CPyL34: ;
    CPy_DECREF_NO_IMM(cpy_r_r23);
    CPyTagged_DECREF(cpy_r_r24.f0);
    CPyTagged_DECREF(cpy_r_r24.f1);
    goto CPyL21;
}
    
    PyObject *CPyPy_binary___BinaryWord___all_deduplications(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":all_deduplications", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___all_deduplications(arg_self);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "all_deduplications", 229, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___all_dedup_with_ops(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_r5;
    CPyTagged cpy_r_p;
    int64_t cpy_r_r6;
    char cpy_r_r7;
    int64_t cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    char cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_r15;
    CPyTagged cpy_r_i;
    int64_t cpy_r_r16;
    char cpy_r_r17;
    int64_t cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    char cpy_r_r21;
    char cpy_r_r22;
    PyObject *cpy_r_r23;
    tuple_T2II cpy_r_r24;
    PyObject *cpy_r_r25;
    int32_t cpy_r_r26;
    char cpy_r_r27;
    char cpy_r_r28;
    char cpy_r_r29;
    PyObject *cpy_r_r30;
    int32_t cpy_r_r31;
    char cpy_r_r32;
    tuple_T3OII cpy_r_r33;
    PyObject *cpy_r_r34;
    int32_t cpy_r_r35;
    char cpy_r_r36;
    CPyTagged cpy_r_r37;
    CPyTagged cpy_r_r38;
    PyObject *cpy_r_r39;
    cpy_r_r0 = PySet_New(NULL);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_dedup_with_ops", 252, CPyStatic_binary___globals);
        goto CPyL24;
    }
    cpy_r_r1 = PyList_New(0);
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_dedup_with_ops", 253, CPyStatic_binary___globals);
        goto CPyL25;
    }
    cpy_r_r2 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r2);
    cpy_r_r3 = CPyTagged_Rshift(cpy_r_r2, 2);
    if (unlikely(cpy_r_r3 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "all_dedup_with_ops", 255, CPyStatic_binary___globals);
        goto CPyL26;
    }
    cpy_r_r4 = CPyTagged_Add(cpy_r_r3, 2);
    CPyTagged_DECREF(cpy_r_r3);
    cpy_r_r5 = 2;
    CPyTagged_INCREF(cpy_r_r5);
    cpy_r_p = cpy_r_r5;
    CPyTagged_DECREF(cpy_r_p);
CPyL4: ;
    cpy_r_r6 = cpy_r_r5 & 1;
    cpy_r_r7 = cpy_r_r6 != 0;
    if (cpy_r_r7) goto CPyL6;
    cpy_r_r8 = cpy_r_r4 & 1;
    cpy_r_r9 = cpy_r_r8 != 0;
    if (!cpy_r_r9) goto CPyL7;
CPyL6: ;
    cpy_r_r10 = CPyTagged_IsLt_(cpy_r_r5, cpy_r_r4);
    if (cpy_r_r10) {
        goto CPyL8;
    } else
        goto CPyL27;
CPyL7: ;
    cpy_r_r11 = (Py_ssize_t)cpy_r_r5 < (Py_ssize_t)cpy_r_r4;
    if (!cpy_r_r11) goto CPyL27;
CPyL8: ;
    CPyTagged_INCREF(cpy_r_r5);
    cpy_r_p = cpy_r_r5;
    cpy_r_r12 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r13 = CPyTagged_Subtract(cpy_r_r2, cpy_r_r12);
    CPyTagged_DECREF(cpy_r_r12);
    cpy_r_r14 = CPyTagged_Add(cpy_r_r13, 2);
    CPyTagged_DECREF(cpy_r_r13);
    cpy_r_r15 = 0;
    CPyTagged_INCREF(cpy_r_r15);
    cpy_r_i = cpy_r_r15;
    CPyTagged_DECREF(cpy_r_i);
CPyL9: ;
    cpy_r_r16 = cpy_r_r15 & 1;
    cpy_r_r17 = cpy_r_r16 != 0;
    if (cpy_r_r17) goto CPyL11;
    cpy_r_r18 = cpy_r_r14 & 1;
    cpy_r_r19 = cpy_r_r18 != 0;
    if (!cpy_r_r19) goto CPyL12;
CPyL11: ;
    cpy_r_r20 = CPyTagged_IsLt_(cpy_r_r15, cpy_r_r14);
    if (cpy_r_r20) {
        goto CPyL13;
    } else
        goto CPyL28;
CPyL12: ;
    cpy_r_r21 = (Py_ssize_t)cpy_r_r15 < (Py_ssize_t)cpy_r_r14;
    if (!cpy_r_r21) goto CPyL28;
CPyL13: ;
    CPyTagged_INCREF(cpy_r_r15);
    cpy_r_i = cpy_r_r15;
    cpy_r_r22 = CPyDef_binary___BinaryWord____check_repeat(cpy_r_self, cpy_r_i, cpy_r_p);
    if (unlikely(cpy_r_r22 == 2)) {
        CPy_AddTraceback("tandem/binary.py", "all_dedup_with_ops", 257, CPyStatic_binary___globals);
        goto CPyL29;
    }
    if (!cpy_r_r22) goto CPyL30;
    cpy_r_r23 = CPyDef_binary___BinaryWord___deduplicate(cpy_r_self, cpy_r_i, cpy_r_p);
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_dedup_with_ops", 258, CPyStatic_binary___globals);
        goto CPyL29;
    }
    cpy_r_r24 = CPyDef_binary___BinaryWord___key(cpy_r_r23);
    if (unlikely(cpy_r_r24.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "all_dedup_with_ops", 259, CPyStatic_binary___globals);
        goto CPyL31;
    }
CPyL17: ;
    CPyTagged_INCREF(cpy_r_r24.f0);
    CPyTagged_INCREF(cpy_r_r24.f1);
    cpy_r_r25 = PyTuple_New(2);
    if (unlikely(cpy_r_r25 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp27 = CPyTagged_StealAsObject(cpy_r_r24.f0);
    PyTuple_SET_ITEM(cpy_r_r25, 0, __tmp27);
    PyObject *__tmp28 = CPyTagged_StealAsObject(cpy_r_r24.f1);
    PyTuple_SET_ITEM(cpy_r_r25, 1, __tmp28);
    cpy_r_r26 = PySet_Contains(cpy_r_r0, cpy_r_r25);
    CPy_DECREF(cpy_r_r25);
    cpy_r_r27 = cpy_r_r26 >= 0;
    if (unlikely(!cpy_r_r27)) {
        CPy_AddTraceback("tandem/binary.py", "all_dedup_with_ops", 260, CPyStatic_binary___globals);
        goto CPyL32;
    }
    cpy_r_r28 = cpy_r_r26;
    cpy_r_r29 = cpy_r_r28 ^ 1;
    if (!cpy_r_r29) goto CPyL33;
    cpy_r_r30 = PyTuple_New(2);
    if (unlikely(cpy_r_r30 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp29 = CPyTagged_StealAsObject(cpy_r_r24.f0);
    PyTuple_SET_ITEM(cpy_r_r30, 0, __tmp29);
    PyObject *__tmp30 = CPyTagged_StealAsObject(cpy_r_r24.f1);
    PyTuple_SET_ITEM(cpy_r_r30, 1, __tmp30);
    cpy_r_r31 = PySet_Add(cpy_r_r0, cpy_r_r30);
    CPy_DECREF(cpy_r_r30);
    cpy_r_r32 = cpy_r_r31 >= 0;
    if (unlikely(!cpy_r_r32)) {
        CPy_AddTraceback("tandem/binary.py", "all_dedup_with_ops", 261, CPyStatic_binary___globals);
        goto CPyL31;
    }
    CPyTagged_INCREF(cpy_r_p);
    cpy_r_r33.f0 = cpy_r_r23;
    cpy_r_r33.f1 = cpy_r_i;
    cpy_r_r33.f2 = cpy_r_p;
    cpy_r_r34 = PyTuple_New(3);
    if (unlikely(cpy_r_r34 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp31 = cpy_r_r33.f0;
    PyTuple_SET_ITEM(cpy_r_r34, 0, __tmp31);
    PyObject *__tmp32 = CPyTagged_StealAsObject(cpy_r_r33.f1);
    PyTuple_SET_ITEM(cpy_r_r34, 1, __tmp32);
    PyObject *__tmp33 = CPyTagged_StealAsObject(cpy_r_r33.f2);
    PyTuple_SET_ITEM(cpy_r_r34, 2, __tmp33);
    cpy_r_r35 = PyList_Append(cpy_r_r1, cpy_r_r34);
    CPy_DECREF(cpy_r_r34);
    cpy_r_r36 = cpy_r_r35 >= 0;
    if (unlikely(!cpy_r_r36)) {
        CPy_AddTraceback("tandem/binary.py", "all_dedup_with_ops", 262, CPyStatic_binary___globals);
        goto CPyL34;
    }
CPyL21: ;
    cpy_r_r37 = CPyTagged_Add(cpy_r_r15, 2);
    CPyTagged_DECREF(cpy_r_r15);
    cpy_r_r15 = cpy_r_r37;
    goto CPyL9;
CPyL22: ;
    cpy_r_r38 = CPyTagged_Add(cpy_r_r5, 2);
    CPyTagged_DECREF(cpy_r_r5);
    cpy_r_r5 = cpy_r_r38;
    goto CPyL4;
CPyL23: ;
    return cpy_r_r1;
CPyL24: ;
    cpy_r_r39 = NULL;
    return cpy_r_r39;
CPyL25: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL24;
CPyL26: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    goto CPyL24;
CPyL27: ;
    CPy_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r2);
    CPyTagged_DECREF(cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r5);
    goto CPyL23;
CPyL28: ;
    CPyTagged_DECREF(cpy_r_p);
    CPyTagged_DECREF(cpy_r_r14);
    CPyTagged_DECREF(cpy_r_r15);
    goto CPyL22;
CPyL29: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r15);
    CPyTagged_DecRef(cpy_r_i);
    goto CPyL24;
CPyL30: ;
    CPyTagged_DECREF(cpy_r_i);
    goto CPyL21;
CPyL31: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r15);
    CPyTagged_DecRef(cpy_r_i);
    CPy_DecRef(cpy_r_r23);
    goto CPyL24;
CPyL32: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r15);
    CPyTagged_DecRef(cpy_r_i);
    CPy_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_r24.f0);
    CPyTagged_DecRef(cpy_r_r24.f1);
    goto CPyL24;
CPyL33: ;
    CPyTagged_DECREF(cpy_r_i);
    CPy_DECREF_NO_IMM(cpy_r_r23);
    CPyTagged_DECREF(cpy_r_r24.f0);
    CPyTagged_DECREF(cpy_r_r24.f1);
    goto CPyL21;
CPyL34: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r15);
    goto CPyL24;
}
    
    PyObject *CPyPy_binary___BinaryWord___all_dedup_with_ops(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":all_dedup_with_ops", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___all_dedup_with_ops(arg_self);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "all_dedup_with_ops", 247, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___duplicate(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p) {
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_r5;
    CPyTagged cpy_r_r6;
    CPyTagged cpy_r_r7;
    CPyTagged cpy_r_r8;
    CPyTagged cpy_r_r9;
    CPyTagged cpy_r_r10;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_r15;
    CPyTagged cpy_r_r16;
    CPyTagged cpy_r_r17;
    CPyTagged cpy_r_r18;
    CPyTagged cpy_r_r19;
    CPyTagged cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    cpy_r_r0 = CPyTagged_Add(cpy_r_i, cpy_r_p);
    cpy_r_r1 = CPyDef_binary___BinaryWord___slice(cpy_r_self, cpy_r_i, cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r0);
    if (unlikely(cpy_r_r1 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "duplicate", 275, CPyStatic_binary___globals);
        goto CPyL7;
    }
    cpy_r_r2 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r2);
    cpy_r_r3 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r4 = CPyTagged_Subtract(cpy_r_r3, cpy_r_i);
    cpy_r_r5 = CPyTagged_Subtract(cpy_r_r4, cpy_r_p);
    CPyTagged_DECREF(cpy_r_r4);
    cpy_r_r6 = CPyTagged_Rshift(cpy_r_r2, cpy_r_r5);
    CPyTagged_DECREF(cpy_r_r2);
    CPyTagged_DECREF(cpy_r_r5);
    if (unlikely(cpy_r_r6 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "duplicate", 276, CPyStatic_binary___globals);
        goto CPyL8;
    }
    cpy_r_r7 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r8 = CPyTagged_Subtract(cpy_r_r7, cpy_r_i);
    cpy_r_r9 = CPyTagged_Subtract(cpy_r_r8, cpy_r_p);
    CPyTagged_DECREF(cpy_r_r8);
    cpy_r_r10 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r10);
    cpy_r_r11 = CPyTagged_Lshift(2, cpy_r_r9);
    if (unlikely(cpy_r_r11 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "duplicate", 278, CPyStatic_binary___globals);
        goto CPyL9;
    }
    cpy_r_r12 = CPyTagged_Subtract(cpy_r_r11, 2);
    CPyTagged_DECREF(cpy_r_r11);
    cpy_r_r13 = CPyTagged_And(cpy_r_r10, cpy_r_r12);
    CPyTagged_DECREF(cpy_r_r10);
    CPyTagged_DECREF(cpy_r_r12);
    cpy_r_r14 = CPyTagged_Add(cpy_r_p, cpy_r_r9);
    cpy_r_r15 = CPyTagged_Lshift(cpy_r_r6, cpy_r_r14);
    CPyTagged_DECREF(cpy_r_r6);
    CPyTagged_DECREF(cpy_r_r14);
    if (unlikely(cpy_r_r15 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "duplicate", 279, CPyStatic_binary___globals);
        goto CPyL10;
    }
    cpy_r_r16 = CPyTagged_Lshift(cpy_r_r1, cpy_r_r9);
    CPyTagged_DECREF(cpy_r_r1);
    CPyTagged_DECREF(cpy_r_r9);
    if (unlikely(cpy_r_r16 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "duplicate", 279, CPyStatic_binary___globals);
        goto CPyL11;
    }
    cpy_r_r17 = CPyTagged_Or(cpy_r_r15, cpy_r_r16);
    CPyTagged_DECREF(cpy_r_r15);
    CPyTagged_DECREF(cpy_r_r16);
    cpy_r_r18 = CPyTagged_Or(cpy_r_r17, cpy_r_r13);
    CPyTagged_DECREF(cpy_r_r17);
    CPyTagged_DECREF(cpy_r_r13);
    cpy_r_r19 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r20 = CPyTagged_Add(cpy_r_r19, cpy_r_p);
    cpy_r_r21 = CPyDef_binary___BinaryWord(cpy_r_r18, cpy_r_r20);
    CPyTagged_DECREF(cpy_r_r18);
    CPyTagged_DECREF(cpy_r_r20);
    if (unlikely(cpy_r_r21 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "duplicate", 280, CPyStatic_binary___globals);
        goto CPyL7;
    }
    return cpy_r_r21;
CPyL7: ;
    cpy_r_r22 = NULL;
    return cpy_r_r22;
CPyL8: ;
    CPyTagged_DecRef(cpy_r_r1);
    goto CPyL7;
CPyL9: ;
    CPyTagged_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r6);
    CPyTagged_DecRef(cpy_r_r9);
    CPyTagged_DecRef(cpy_r_r10);
    goto CPyL7;
CPyL10: ;
    CPyTagged_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r9);
    CPyTagged_DecRef(cpy_r_r13);
    goto CPyL7;
CPyL11: ;
    CPyTagged_DecRef(cpy_r_r13);
    CPyTagged_DecRef(cpy_r_r15);
    goto CPyL7;
}
    
    PyObject *CPyPy_binary___BinaryWord___duplicate(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"i", "p", 0};
        static CPyArg_Parser parser = {"OO:duplicate", kwlist, 0};
        PyObject *obj_i;
        PyObject *obj_p;
        if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_i, &obj_p)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged arg_i;
        if (likely(PyLong_Check(obj_i)))
            arg_i = CPyTagged_BorrowFromObject(obj_i);
        else {
            CPy_TypeError("int", obj_i); goto fail;
        }
        CPyTagged arg_p;
        if (likely(PyLong_Check(obj_p)))
            arg_p = CPyTagged_BorrowFromObject(obj_p);
        else {
            CPy_TypeError("int", obj_p); goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___duplicate(arg_self, arg_i, arg_p);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "duplicate", 269, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___all_duplications(PyObject *cpy_r_self, PyObject *cpy_r_max_len) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    CPyTagged cpy_r_r3;
    PyObject *cpy_r_r4;
    char cpy_r_r5;
    CPyTagged cpy_r_r6;
    char cpy_r_r7;
    CPyTagged cpy_r_r8;
    CPyTagged cpy_r_r9;
    CPyTagged cpy_r_r10;
    CPyTagged cpy_r_cap;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_p;
    int64_t cpy_r_r13;
    char cpy_r_r14;
    int64_t cpy_r_r15;
    char cpy_r_r16;
    char cpy_r_r17;
    char cpy_r_r18;
    CPyTagged cpy_r_r19;
    int64_t cpy_r_r20;
    char cpy_r_r21;
    int64_t cpy_r_r22;
    char cpy_r_r23;
    char cpy_r_r24;
    char cpy_r_r25;
    char cpy_r_r26;
    CPyTagged cpy_r_r27;
    CPyTagged cpy_r_r28;
    CPyTagged cpy_r_r29;
    CPyTagged cpy_r_i;
    int64_t cpy_r_r30;
    char cpy_r_r31;
    int64_t cpy_r_r32;
    char cpy_r_r33;
    char cpy_r_r34;
    char cpy_r_r35;
    PyObject *cpy_r_r36;
    tuple_T2II cpy_r_r37;
    PyObject *cpy_r_r38;
    int32_t cpy_r_r39;
    char cpy_r_r40;
    char cpy_r_r41;
    char cpy_r_r42;
    PyObject *cpy_r_r43;
    int32_t cpy_r_r44;
    char cpy_r_r45;
    int32_t cpy_r_r46;
    char cpy_r_r47;
    CPyTagged cpy_r_r48;
    CPyTagged cpy_r_r49;
    PyObject *cpy_r_r50;
    if (cpy_r_max_len != NULL) goto CPyL35;
    cpy_r_r0 = Py_None;
    cpy_r_max_len = cpy_r_r0;
CPyL2: ;
    cpy_r_r1 = PySet_New(NULL);
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_duplications", 284, CPyStatic_binary___globals);
        goto CPyL36;
    }
    cpy_r_r2 = PyList_New(0);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_duplications", 285, CPyStatic_binary___globals);
        goto CPyL37;
    }
    cpy_r_r3 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r3);
    cpy_r_r4 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r5 = cpy_r_max_len != cpy_r_r4;
    if (!cpy_r_r5) goto CPyL38;
    if (likely(PyLong_Check(cpy_r_max_len)))
        cpy_r_r6 = CPyTagged_FromObject(cpy_r_max_len);
    else {
        CPy_TypeError("int", cpy_r_max_len); cpy_r_r6 = CPY_INT_TAG;
    }
    if (unlikely(cpy_r_r6 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "all_duplications", 282, CPyStatic_binary___globals);
        goto CPyL39;
    }
    cpy_r_r7 = cpy_r_r6 != 0;
    CPyTagged_DECREF(cpy_r_r6);
    if (!cpy_r_r7) goto CPyL38;
    if (likely(PyLong_Check(cpy_r_max_len)))
        cpy_r_r8 = CPyTagged_FromObject(cpy_r_max_len);
    else {
        CPy_TypeError("int", cpy_r_max_len); cpy_r_r8 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_max_len);
    if (unlikely(cpy_r_r8 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "all_duplications", 287, CPyStatic_binary___globals);
        goto CPyL40;
    }
    cpy_r_r9 = cpy_r_r8;
    goto CPyL10;
CPyL9: ;
    cpy_r_r10 = CPyTagged_Multiply(cpy_r_r3, 4);
    cpy_r_r9 = cpy_r_r10;
CPyL10: ;
    cpy_r_cap = cpy_r_r9;
    cpy_r_r11 = CPyTagged_Add(cpy_r_r3, 2);
    cpy_r_r12 = 2;
    CPyTagged_INCREF(cpy_r_r12);
    cpy_r_p = cpy_r_r12;
    CPyTagged_DECREF(cpy_r_p);
CPyL11: ;
    cpy_r_r13 = cpy_r_r12 & 1;
    cpy_r_r14 = cpy_r_r13 != 0;
    if (cpy_r_r14) goto CPyL13;
    cpy_r_r15 = cpy_r_r11 & 1;
    cpy_r_r16 = cpy_r_r15 != 0;
    if (!cpy_r_r16) goto CPyL14;
CPyL13: ;
    cpy_r_r17 = CPyTagged_IsLt_(cpy_r_r12, cpy_r_r11);
    if (cpy_r_r17) {
        goto CPyL15;
    } else
        goto CPyL41;
CPyL14: ;
    cpy_r_r18 = (Py_ssize_t)cpy_r_r12 < (Py_ssize_t)cpy_r_r11;
    if (!cpy_r_r18) goto CPyL41;
CPyL15: ;
    CPyTagged_INCREF(cpy_r_r12);
    cpy_r_p = cpy_r_r12;
    cpy_r_r19 = CPyTagged_Add(cpy_r_r3, cpy_r_p);
    cpy_r_r20 = cpy_r_r19 & 1;
    cpy_r_r21 = cpy_r_r20 != 0;
    if (cpy_r_r21) goto CPyL17;
    cpy_r_r22 = cpy_r_cap & 1;
    cpy_r_r23 = cpy_r_r22 != 0;
    if (!cpy_r_r23) goto CPyL18;
CPyL17: ;
    cpy_r_r24 = CPyTagged_IsLt_(cpy_r_cap, cpy_r_r19);
    cpy_r_r25 = cpy_r_r24;
    goto CPyL19;
CPyL18: ;
    cpy_r_r26 = (Py_ssize_t)cpy_r_r19 > (Py_ssize_t)cpy_r_cap;
    cpy_r_r25 = cpy_r_r26;
CPyL19: ;
    CPyTagged_DECREF(cpy_r_r19);
    if (cpy_r_r25) goto CPyL42;
    cpy_r_r27 = CPyTagged_Subtract(cpy_r_r3, cpy_r_p);
    cpy_r_r28 = CPyTagged_Add(cpy_r_r27, 2);
    CPyTagged_DECREF(cpy_r_r27);
    cpy_r_r29 = 0;
    CPyTagged_INCREF(cpy_r_r29);
    cpy_r_i = cpy_r_r29;
    CPyTagged_DECREF(cpy_r_i);
CPyL21: ;
    cpy_r_r30 = cpy_r_r29 & 1;
    cpy_r_r31 = cpy_r_r30 != 0;
    if (cpy_r_r31) goto CPyL23;
    cpy_r_r32 = cpy_r_r28 & 1;
    cpy_r_r33 = cpy_r_r32 != 0;
    if (!cpy_r_r33) goto CPyL24;
CPyL23: ;
    cpy_r_r34 = CPyTagged_IsLt_(cpy_r_r29, cpy_r_r28);
    if (cpy_r_r34) {
        goto CPyL25;
    } else
        goto CPyL43;
CPyL24: ;
    cpy_r_r35 = (Py_ssize_t)cpy_r_r29 < (Py_ssize_t)cpy_r_r28;
    if (!cpy_r_r35) goto CPyL43;
CPyL25: ;
    CPyTagged_INCREF(cpy_r_r29);
    cpy_r_i = cpy_r_r29;
    cpy_r_r36 = CPyDef_binary___BinaryWord___duplicate(cpy_r_self, cpy_r_i, cpy_r_p);
    CPyTagged_DECREF(cpy_r_i);
    if (unlikely(cpy_r_r36 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_duplications", 292, CPyStatic_binary___globals);
        goto CPyL44;
    }
    cpy_r_r37 = CPyDef_binary___BinaryWord___key(cpy_r_r36);
    if (unlikely(cpy_r_r37.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "all_duplications", 293, CPyStatic_binary___globals);
        goto CPyL45;
    }
CPyL27: ;
    CPyTagged_INCREF(cpy_r_r37.f0);
    CPyTagged_INCREF(cpy_r_r37.f1);
    cpy_r_r38 = PyTuple_New(2);
    if (unlikely(cpy_r_r38 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp34 = CPyTagged_StealAsObject(cpy_r_r37.f0);
    PyTuple_SET_ITEM(cpy_r_r38, 0, __tmp34);
    PyObject *__tmp35 = CPyTagged_StealAsObject(cpy_r_r37.f1);
    PyTuple_SET_ITEM(cpy_r_r38, 1, __tmp35);
    cpy_r_r39 = PySet_Contains(cpy_r_r1, cpy_r_r38);
    CPy_DECREF(cpy_r_r38);
    cpy_r_r40 = cpy_r_r39 >= 0;
    if (unlikely(!cpy_r_r40)) {
        CPy_AddTraceback("tandem/binary.py", "all_duplications", 294, CPyStatic_binary___globals);
        goto CPyL46;
    }
    cpy_r_r41 = cpy_r_r39;
    cpy_r_r42 = cpy_r_r41 ^ 1;
    if (!cpy_r_r42) goto CPyL47;
    cpy_r_r43 = PyTuple_New(2);
    if (unlikely(cpy_r_r43 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp36 = CPyTagged_StealAsObject(cpy_r_r37.f0);
    PyTuple_SET_ITEM(cpy_r_r43, 0, __tmp36);
    PyObject *__tmp37 = CPyTagged_StealAsObject(cpy_r_r37.f1);
    PyTuple_SET_ITEM(cpy_r_r43, 1, __tmp37);
    cpy_r_r44 = PySet_Add(cpy_r_r1, cpy_r_r43);
    CPy_DECREF(cpy_r_r43);
    cpy_r_r45 = cpy_r_r44 >= 0;
    if (unlikely(!cpy_r_r45)) {
        CPy_AddTraceback("tandem/binary.py", "all_duplications", 295, CPyStatic_binary___globals);
        goto CPyL45;
    }
    cpy_r_r46 = PyList_Append(cpy_r_r2, cpy_r_r36);
    CPy_DECREF_NO_IMM(cpy_r_r36);
    cpy_r_r47 = cpy_r_r46 >= 0;
    if (unlikely(!cpy_r_r47)) {
        CPy_AddTraceback("tandem/binary.py", "all_duplications", 296, CPyStatic_binary___globals);
        goto CPyL44;
    }
CPyL31: ;
    cpy_r_r48 = CPyTagged_Add(cpy_r_r29, 2);
    CPyTagged_DECREF(cpy_r_r29);
    cpy_r_r29 = cpy_r_r48;
    goto CPyL21;
CPyL32: ;
    cpy_r_r49 = CPyTagged_Add(cpy_r_r12, 2);
    CPyTagged_DECREF(cpy_r_r12);
    cpy_r_r12 = cpy_r_r49;
    goto CPyL11;
CPyL33: ;
    return cpy_r_r2;
CPyL34: ;
    cpy_r_r50 = NULL;
    return cpy_r_r50;
CPyL35: ;
    CPy_INCREF(cpy_r_max_len);
    goto CPyL2;
CPyL36: ;
    CPy_DecRef(cpy_r_max_len);
    goto CPyL34;
CPyL37: ;
    CPy_DecRef(cpy_r_max_len);
    CPy_DecRef(cpy_r_r1);
    goto CPyL34;
CPyL38: ;
    CPy_DECREF(cpy_r_max_len);
    goto CPyL9;
CPyL39: ;
    CPy_DecRef(cpy_r_max_len);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r3);
    goto CPyL34;
CPyL40: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r3);
    goto CPyL34;
CPyL41: ;
    CPy_DECREF(cpy_r_r1);
    CPyTagged_DECREF(cpy_r_r3);
    CPyTagged_DECREF(cpy_r_cap);
    CPyTagged_DECREF(cpy_r_r11);
    CPyTagged_DECREF(cpy_r_r12);
    goto CPyL33;
CPyL42: ;
    CPy_DECREF(cpy_r_r1);
    CPyTagged_DECREF(cpy_r_r3);
    CPyTagged_DECREF(cpy_r_cap);
    CPyTagged_DECREF(cpy_r_r11);
    CPyTagged_DECREF(cpy_r_r12);
    CPyTagged_DECREF(cpy_r_p);
    goto CPyL33;
CPyL43: ;
    CPyTagged_DECREF(cpy_r_p);
    CPyTagged_DECREF(cpy_r_r28);
    CPyTagged_DECREF(cpy_r_r29);
    goto CPyL32;
CPyL44: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r3);
    CPyTagged_DecRef(cpy_r_cap);
    CPyTagged_DecRef(cpy_r_r11);
    CPyTagged_DecRef(cpy_r_r12);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r28);
    CPyTagged_DecRef(cpy_r_r29);
    goto CPyL34;
CPyL45: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r3);
    CPyTagged_DecRef(cpy_r_cap);
    CPyTagged_DecRef(cpy_r_r11);
    CPyTagged_DecRef(cpy_r_r12);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r28);
    CPyTagged_DecRef(cpy_r_r29);
    CPy_DecRef(cpy_r_r36);
    goto CPyL34;
CPyL46: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r3);
    CPyTagged_DecRef(cpy_r_cap);
    CPyTagged_DecRef(cpy_r_r11);
    CPyTagged_DecRef(cpy_r_r12);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r28);
    CPyTagged_DecRef(cpy_r_r29);
    CPy_DecRef(cpy_r_r36);
    CPyTagged_DecRef(cpy_r_r37.f0);
    CPyTagged_DecRef(cpy_r_r37.f1);
    goto CPyL34;
CPyL47: ;
    CPy_DECREF_NO_IMM(cpy_r_r36);
    CPyTagged_DECREF(cpy_r_r37.f0);
    CPyTagged_DECREF(cpy_r_r37.f1);
    goto CPyL31;
}
    
    PyObject *CPyPy_binary___BinaryWord___all_duplications(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"max_len", 0};
        static CPyArg_Parser parser = {"|O:all_duplications", kwlist, 0};
        PyObject *obj_max_len = NULL;
        if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_max_len)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *arg_max_len;
        if (obj_max_len == NULL) {
            arg_max_len = NULL;
            goto __LL38;
        }
        if (PyLong_Check(obj_max_len))
            arg_max_len = obj_max_len;
        else {
            arg_max_len = NULL;
        }
        if (arg_max_len != NULL) goto __LL38;
        if (obj_max_len == Py_None)
            arg_max_len = obj_max_len;
        else {
            arg_max_len = NULL;
        }
        if (arg_max_len != NULL) goto __LL38;
        CPy_TypeError("int or None", obj_max_len); 
        goto fail;
__LL38: ;
        PyObject *retval = CPyDef_binary___BinaryWord___all_duplications(arg_self, arg_max_len);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "all_duplications", 282, CPyStatic_binary___globals);
        return NULL;
    }
    
CPyTagged CPyDef_binary___BinaryWord___N_k(PyObject *cpy_r_self, CPyTagged cpy_r_k) {
    int64_t cpy_r_r0;
    char cpy_r_r1;
    int64_t cpy_r_r2;
    char cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    char cpy_r_r6;
    CPyTagged cpy_r_r7;
    int64_t cpy_r_r8;
    char cpy_r_r9;
    int64_t cpy_r_r10;
    char cpy_r_r11;
    char cpy_r_r12;
    char cpy_r_r13;
    PyObject *cpy_r_r14;
    CPyTagged cpy_r_r15;
    CPyTagged cpy_r_r16;
    CPyTagged cpy_r_r17;
    CPyTagged cpy_r_r18;
    CPyTagged cpy_r_r19;
    CPyTagged cpy_r_r20;
    CPyTagged cpy_r_shifted;
    CPyTagged cpy_r_r21;
    PyObject *cpy_r_r22;
    int32_t cpy_r_r23;
    char cpy_r_r24;
    CPyTagged cpy_r_r25;
    CPyTagged cpy_r_r26;
    CPyTagged cpy_r_r27;
    CPyTagged cpy_r_r28;
    CPyTagged cpy_r_j;
    int64_t cpy_r_r29;
    char cpy_r_r30;
    int64_t cpy_r_r31;
    char cpy_r_r32;
    char cpy_r_r33;
    char cpy_r_r34;
    CPyTagged cpy_r_r35;
    CPyTagged cpy_r_r36;
    CPyTagged cpy_r_r37;
    CPyTagged cpy_r_r38;
    CPyTagged cpy_r_r39;
    CPyTagged cpy_r_r40;
    PyObject *cpy_r_r41;
    int32_t cpy_r_r42;
    char cpy_r_r43;
    CPyTagged cpy_r_r44;
    CPyPtr cpy_r_r45;
    int64_t cpy_r_r46;
    CPyTagged cpy_r_r47;
    CPyTagged cpy_r_r48;
    cpy_r_r0 = cpy_r_k & 1;
    cpy_r_r1 = cpy_r_r0 != 0;
    if (cpy_r_r1) goto CPyL2;
    cpy_r_r2 = 0 & 1;
    cpy_r_r3 = cpy_r_r2 != 0;
    if (!cpy_r_r3) goto CPyL3;
CPyL2: ;
    cpy_r_r4 = CPyTagged_IsLt_(0, cpy_r_k);
    cpy_r_r5 = cpy_r_r4 ^ 1;
    if (cpy_r_r5) {
        goto CPyL8;
    } else
        goto CPyL4;
CPyL3: ;
    cpy_r_r6 = (Py_ssize_t)cpy_r_k <= (Py_ssize_t)0;
    if (cpy_r_r6) goto CPyL8;
CPyL4: ;
    cpy_r_r7 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r8 = cpy_r_k & 1;
    cpy_r_r9 = cpy_r_r8 != 0;
    if (cpy_r_r9) goto CPyL6;
    cpy_r_r10 = cpy_r_r7 & 1;
    cpy_r_r11 = cpy_r_r10 != 0;
    if (!cpy_r_r11) goto CPyL7;
CPyL6: ;
    cpy_r_r12 = CPyTagged_IsLt_(cpy_r_r7, cpy_r_k);
    if (cpy_r_r12) {
        goto CPyL8;
    } else
        goto CPyL9;
CPyL7: ;
    cpy_r_r13 = (Py_ssize_t)cpy_r_k > (Py_ssize_t)cpy_r_r7;
    if (!cpy_r_r13) goto CPyL9;
CPyL8: ;
    return 0;
CPyL9: ;
    cpy_r_r14 = PySet_New(NULL);
    if (unlikely(cpy_r_r14 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "N_k", 310, CPyStatic_binary___globals);
        goto CPyL22;
    }
    cpy_r_r15 = CPyTagged_Lshift(2, cpy_r_k);
    if (unlikely(cpy_r_r15 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "N_k", 311, CPyStatic_binary___globals);
        goto CPyL23;
    }
    cpy_r_r16 = CPyTagged_Subtract(cpy_r_r15, 2);
    CPyTagged_DECREF(cpy_r_r15);
    cpy_r_r17 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r17);
    cpy_r_r18 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r19 = CPyTagged_Subtract(cpy_r_r18, cpy_r_k);
    cpy_r_r20 = CPyTagged_Rshift(cpy_r_r17, cpy_r_r19);
    CPyTagged_DECREF(cpy_r_r17);
    CPyTagged_DECREF(cpy_r_r19);
    if (unlikely(cpy_r_r20 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "N_k", 313, CPyStatic_binary___globals);
        goto CPyL24;
    }
    cpy_r_shifted = cpy_r_r20;
    cpy_r_r21 = CPyTagged_And(cpy_r_shifted, cpy_r_r16);
    CPyTagged_DECREF(cpy_r_shifted);
    cpy_r_r22 = CPyTagged_StealAsObject(cpy_r_r21);
    cpy_r_r23 = PySet_Add(cpy_r_r14, cpy_r_r22);
    CPy_DECREF(cpy_r_r22);
    cpy_r_r24 = cpy_r_r23 >= 0;
    if (unlikely(!cpy_r_r24)) {
        CPy_AddTraceback("tandem/binary.py", "N_k", 314, CPyStatic_binary___globals);
        goto CPyL24;
    }
    cpy_r_r25 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r26 = CPyTagged_Subtract(cpy_r_r25, cpy_r_k);
    cpy_r_r27 = CPyTagged_Add(cpy_r_r26, 2);
    CPyTagged_DECREF(cpy_r_r26);
    cpy_r_r28 = 2;
    CPyTagged_INCREF(cpy_r_r28);
    cpy_r_j = cpy_r_r28;
    CPyTagged_DECREF(cpy_r_j);
CPyL14: ;
    cpy_r_r29 = cpy_r_r28 & 1;
    cpy_r_r30 = cpy_r_r29 != 0;
    if (cpy_r_r30) goto CPyL16;
    cpy_r_r31 = cpy_r_r27 & 1;
    cpy_r_r32 = cpy_r_r31 != 0;
    if (!cpy_r_r32) goto CPyL17;
CPyL16: ;
    cpy_r_r33 = CPyTagged_IsLt_(cpy_r_r28, cpy_r_r27);
    if (cpy_r_r33) {
        goto CPyL18;
    } else
        goto CPyL25;
CPyL17: ;
    cpy_r_r34 = (Py_ssize_t)cpy_r_r28 < (Py_ssize_t)cpy_r_r27;
    if (!cpy_r_r34) goto CPyL25;
CPyL18: ;
    CPyTagged_INCREF(cpy_r_r28);
    cpy_r_j = cpy_r_r28;
    cpy_r_r35 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r35);
    cpy_r_r36 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r37 = CPyTagged_Subtract(cpy_r_r36, cpy_r_k);
    cpy_r_r38 = CPyTagged_Subtract(cpy_r_r37, cpy_r_j);
    CPyTagged_DECREF(cpy_r_r37);
    CPyTagged_DECREF(cpy_r_j);
    cpy_r_r39 = CPyTagged_Rshift(cpy_r_r35, cpy_r_r38);
    CPyTagged_DECREF(cpy_r_r35);
    CPyTagged_DECREF(cpy_r_r38);
    if (unlikely(cpy_r_r39 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "N_k", 316, CPyStatic_binary___globals);
        goto CPyL26;
    }
    cpy_r_shifted = cpy_r_r39;
    cpy_r_r40 = CPyTagged_And(cpy_r_shifted, cpy_r_r16);
    CPyTagged_DECREF(cpy_r_shifted);
    cpy_r_r41 = CPyTagged_StealAsObject(cpy_r_r40);
    cpy_r_r42 = PySet_Add(cpy_r_r14, cpy_r_r41);
    CPy_DECREF(cpy_r_r41);
    cpy_r_r43 = cpy_r_r42 >= 0;
    if (unlikely(!cpy_r_r43)) {
        CPy_AddTraceback("tandem/binary.py", "N_k", 317, CPyStatic_binary___globals);
        goto CPyL26;
    }
    cpy_r_r44 = CPyTagged_Add(cpy_r_r28, 2);
    CPyTagged_DECREF(cpy_r_r28);
    cpy_r_r28 = cpy_r_r44;
    goto CPyL14;
CPyL21: ;
    cpy_r_r45 = (CPyPtr)((CPyPtr)cpy_r_r14 + offsetof(PySetObject, used));
    cpy_r_r46 = *(int64_t *)cpy_r_r45;
    CPy_DECREF(cpy_r_r14);
    cpy_r_r47 = cpy_r_r46 << 1;
    return cpy_r_r47;
CPyL22: ;
    cpy_r_r48 = CPY_INT_TAG;
    return cpy_r_r48;
CPyL23: ;
    CPy_DecRef(cpy_r_r14);
    goto CPyL22;
CPyL24: ;
    CPy_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r16);
    goto CPyL22;
CPyL25: ;
    CPyTagged_DECREF(cpy_r_r16);
    CPyTagged_DECREF(cpy_r_r27);
    CPyTagged_DECREF(cpy_r_r28);
    goto CPyL21;
CPyL26: ;
    CPy_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r16);
    CPyTagged_DecRef(cpy_r_r27);
    CPyTagged_DecRef(cpy_r_r28);
    goto CPyL22;
}
    
    PyObject *CPyPy_binary___BinaryWord___N_k(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"k", 0};
        static CPyArg_Parser parser = {"O:N_k", kwlist, 0};
        PyObject *obj_k;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_k)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged arg_k;
        if (likely(PyLong_Check(obj_k)))
            arg_k = CPyTagged_BorrowFromObject(obj_k);
        else {
            CPy_TypeError("int", obj_k); goto fail;
        }
        CPyTagged retval = CPyDef_binary___BinaryWord___N_k(arg_self, arg_k);
        if (retval == CPY_INT_TAG) {
            return NULL;
        }
        PyObject *retbox = CPyTagged_StealAsObject(retval);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "N_k", 303, CPyStatic_binary___globals);
        return NULL;
    }
    
double CPyDef_binary___BinaryWord___kmer_lower_bound(PyObject *cpy_r_self, CPyTagged cpy_r_k) {
    int64_t cpy_r_r0;
    char cpy_r_r1;
    int64_t cpy_r_r2;
    char cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject **cpy_r_r11;
    PyObject *cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    double cpy_r_r15;
    char cpy_r_r16;
    PyObject *cpy_r_r17;
    double cpy_r_r18;
    cpy_r_r0 = cpy_r_k & 1;
    cpy_r_r1 = cpy_r_r0 != 0;
    if (cpy_r_r1) goto CPyL2;
    cpy_r_r2 = 4 & 1;
    cpy_r_r3 = cpy_r_r2 != 0;
    if (!cpy_r_r3) goto CPyL3;
CPyL2: ;
    cpy_r_r4 = CPyTagged_IsLt_(cpy_r_k, 4);
    if (cpy_r_r4) {
        goto CPyL4;
    } else
        goto CPyL8;
CPyL3: ;
    cpy_r_r5 = (Py_ssize_t)cpy_r_k < (Py_ssize_t)4;
    if (!cpy_r_r5) goto CPyL8;
CPyL4: ;
    cpy_r_r6 = CPyStatics[11]; /* 'k must be >= 2' */
    cpy_r_r7 = CPyModule_builtins;
    cpy_r_r8 = CPyStatics[12]; /* 'ValueError' */
    cpy_r_r9 = CPyObject_GetAttr(cpy_r_r7, cpy_r_r8);
    if (unlikely(cpy_r_r9 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "kmer_lower_bound", 323, CPyStatic_binary___globals);
        goto CPyL12;
    }
    PyObject *cpy_r_r10[1] = {cpy_r_r6};
    cpy_r_r11 = (PyObject **)&cpy_r_r10;
    cpy_r_r12 = PyObject_Vectorcall(cpy_r_r9, cpy_r_r11, 1, 0);
    CPy_DECREF(cpy_r_r9);
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "kmer_lower_bound", 323, CPyStatic_binary___globals);
        goto CPyL12;
    }
    CPy_Raise(cpy_r_r12);
    CPy_DECREF(cpy_r_r12);
    if (unlikely(!0)) {
        CPy_AddTraceback("tandem/binary.py", "kmer_lower_bound", 323, CPyStatic_binary___globals);
        goto CPyL12;
    }
    CPy_Unreachable();
CPyL8: ;
    cpy_r_r13 = CPyDef_binary___BinaryWord___N_k(cpy_r_self, cpy_r_k);
    if (unlikely(cpy_r_r13 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "kmer_lower_bound", 324, CPyStatic_binary___globals);
        goto CPyL12;
    }
    cpy_r_r14 = CPyTagged_Subtract(cpy_r_k, 2);
    cpy_r_r15 = CPyTagged_TrueDivide(cpy_r_r13, cpy_r_r14);
    CPyTagged_DECREF(cpy_r_r13);
    CPyTagged_DECREF(cpy_r_r14);
    cpy_r_r16 = cpy_r_r15 == -113.0;
    if (unlikely(cpy_r_r16)) goto CPyL11;
CPyL10: ;
    return cpy_r_r15;
CPyL11: ;
    cpy_r_r17 = PyErr_Occurred();
    if (unlikely(cpy_r_r17 != NULL)) {
        CPy_AddTraceback("tandem/binary.py", "kmer_lower_bound", 324, CPyStatic_binary___globals);
    } else
        goto CPyL10;
CPyL12: ;
    cpy_r_r18 = -113.0;
    return cpy_r_r18;
}
    
    PyObject *CPyPy_binary___BinaryWord___kmer_lower_bound(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"k", 0};
        static CPyArg_Parser parser = {"O:kmer_lower_bound", kwlist, 0};
        PyObject *obj_k;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_k)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged arg_k;
        if (likely(PyLong_Check(obj_k)))
            arg_k = CPyTagged_BorrowFromObject(obj_k);
        else {
            CPy_TypeError("int", obj_k); goto fail;
        }
        double retval = CPyDef_binary___BinaryWord___kmer_lower_bound(arg_self, arg_k);
        if (retval == -113.0 && PyErr_Occurred()) {
            return NULL;
        }
        PyObject *retbox = PyFloat_FromDouble(retval);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "kmer_lower_bound", 320, CPyStatic_binary___globals);
        return NULL;
    }
    
tuple_T2FI CPyDef_binary___BinaryWord___best_kmer_lower_bound(PyObject *cpy_r_self) {
    double cpy_r_best;
    CPyTagged cpy_r_best_k;
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_k;
    int64_t cpy_r_r3;
    char cpy_r_r4;
    int64_t cpy_r_r5;
    char cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    CPyTagged cpy_r_r9;
    CPyTagged cpy_r_r10;
    double cpy_r_r11;
    char cpy_r_r12;
    char cpy_r_r13;
    PyObject *cpy_r_r14;
    CPyTagged cpy_r_r15;
    int64_t cpy_r_r16;
    char cpy_r_r17;
    int64_t cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    char cpy_r_r21;
    char cpy_r_r22;
    char cpy_r_r23;
    CPyTagged cpy_r_r24;
    tuple_T2FI cpy_r_r25;
    tuple_T2FI cpy_r_r26;
    cpy_r_best = 0.0;
    cpy_r_best_k = 4;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r1 = CPyTagged_Add(cpy_r_r0, 2);
    cpy_r_r2 = 4;
    CPyTagged_INCREF(cpy_r_r2);
    cpy_r_k = cpy_r_r2;
    CPyTagged_DECREF(cpy_r_k);
CPyL1: ;
    cpy_r_r3 = cpy_r_r2 & 1;
    cpy_r_r4 = cpy_r_r3 != 0;
    if (cpy_r_r4) goto CPyL3;
    cpy_r_r5 = cpy_r_r1 & 1;
    cpy_r_r6 = cpy_r_r5 != 0;
    if (!cpy_r_r6) goto CPyL4;
CPyL3: ;
    cpy_r_r7 = CPyTagged_IsLt_(cpy_r_r2, cpy_r_r1);
    if (cpy_r_r7) {
        goto CPyL5;
    } else
        goto CPyL18;
CPyL4: ;
    cpy_r_r8 = (Py_ssize_t)cpy_r_r2 < (Py_ssize_t)cpy_r_r1;
    if (!cpy_r_r8) goto CPyL18;
CPyL5: ;
    CPyTagged_INCREF(cpy_r_r2);
    cpy_r_k = cpy_r_r2;
    cpy_r_r9 = CPyDef_binary___BinaryWord___N_k(cpy_r_self, cpy_r_k);
    if (unlikely(cpy_r_r9 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "best_kmer_lower_bound", 330, CPyStatic_binary___globals);
        goto CPyL19;
    }
    cpy_r_r10 = CPyTagged_Subtract(cpy_r_k, 2);
    cpy_r_r11 = CPyTagged_TrueDivide(cpy_r_r9, cpy_r_r10);
    CPyTagged_DECREF(cpy_r_r10);
    cpy_r_r12 = cpy_r_r11 == -113.0;
    if (unlikely(cpy_r_r12)) goto CPyL8;
CPyL7: ;
    cpy_r_r13 = cpy_r_r11 > cpy_r_best;
    if (cpy_r_r13) {
        goto CPyL20;
    } else
        goto CPyL10;
CPyL8: ;
    cpy_r_r14 = PyErr_Occurred();
    if (unlikely(cpy_r_r14 != NULL)) {
        CPy_AddTraceback("tandem/binary.py", "best_kmer_lower_bound", 331, CPyStatic_binary___globals);
        goto CPyL21;
    } else
        goto CPyL7;
CPyL9: ;
    CPyTagged_INCREF(cpy_r_k);
    cpy_r_r15 = cpy_r_k;
    cpy_r_best = cpy_r_r11;
    cpy_r_best_k = cpy_r_r15;
CPyL10: ;
    cpy_r_r16 = cpy_r_r9 & 1;
    cpy_r_r17 = cpy_r_r16 != 0;
    if (cpy_r_r17) goto CPyL12;
    cpy_r_r18 = cpy_r_k & 1;
    cpy_r_r19 = cpy_r_r18 != 0;
    if (!cpy_r_r19) goto CPyL13;
CPyL12: ;
    cpy_r_r20 = CPyTagged_IsLt_(cpy_r_k, cpy_r_r9);
    cpy_r_r21 = cpy_r_r20 ^ 1;
    cpy_r_r22 = cpy_r_r21;
    goto CPyL14;
CPyL13: ;
    cpy_r_r23 = (Py_ssize_t)cpy_r_r9 <= (Py_ssize_t)cpy_r_k;
    cpy_r_r22 = cpy_r_r23;
CPyL14: ;
    CPyTagged_DECREF(cpy_r_r9);
    CPyTagged_DECREF(cpy_r_k);
    if (cpy_r_r22) goto CPyL18;
    cpy_r_r24 = CPyTagged_Add(cpy_r_r2, 2);
    CPyTagged_DECREF(cpy_r_r2);
    cpy_r_r2 = cpy_r_r24;
    goto CPyL1;
CPyL16: ;
    cpy_r_r25.f0 = cpy_r_best;
    cpy_r_r25.f1 = cpy_r_best_k;
    return cpy_r_r25;
CPyL17: ;
    tuple_T2FI __tmp39 = { -113.0, CPY_INT_TAG };
    cpy_r_r26 = __tmp39;
    return cpy_r_r26;
CPyL18: ;
    CPyTagged_DECREF(cpy_r_r1);
    CPyTagged_DECREF(cpy_r_r2);
    goto CPyL16;
CPyL19: ;
    CPyTagged_DecRef(cpy_r_best_k);
    CPyTagged_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_k);
    goto CPyL17;
CPyL20: ;
    CPyTagged_DECREF(cpy_r_best_k);
    goto CPyL9;
CPyL21: ;
    CPyTagged_DecRef(cpy_r_best_k);
    CPyTagged_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_k);
    CPyTagged_DecRef(cpy_r_r9);
    goto CPyL17;
}
    
    PyObject *CPyPy_binary___BinaryWord___best_kmer_lower_bound(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":best_kmer_lower_bound", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        tuple_T2FI retval = CPyDef_binary___BinaryWord___best_kmer_lower_bound(arg_self);
        if (retval.f1 == CPY_INT_TAG) {
            return NULL;
        }
        PyObject *retbox = PyTuple_New(2);
        if (unlikely(retbox == NULL))
            CPyError_OutOfMemory();
        PyObject *__tmp40 = PyFloat_FromDouble(retval.f0);
        PyTuple_SET_ITEM(retbox, 0, __tmp40);
        PyObject *__tmp41 = CPyTagged_StealAsObject(retval.f1);
        PyTuple_SET_ITEM(retbox, 1, __tmp41);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "best_kmer_lower_bound", 326, CPyStatic_binary___globals);
        return NULL;
    }
    
CPyTagged CPyDef_binary___BinaryWord___weight(PyObject *cpy_r_self) {
    CPyTagged cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject **cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    int64_t cpy_r_r10;
    char cpy_r_r11;
    char cpy_r_r12;
    char cpy_r_r13;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_r15;
    CPyTagged cpy_r_r16;
    CPyTagged cpy_r_r17;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r0);
    cpy_r_r1 = CPyModule_builtins;
    cpy_r_r2 = CPyStatics[13]; /* 'bin' */
    cpy_r_r3 = CPyObject_GetAttr(cpy_r_r1, cpy_r_r2);
    if (unlikely(cpy_r_r3 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "weight", 345, CPyStatic_binary___globals);
        goto CPyL11;
    }
    cpy_r_r4 = CPyTagged_StealAsObject(cpy_r_r0);
    PyObject *cpy_r_r5[1] = {cpy_r_r4};
    cpy_r_r6 = (PyObject **)&cpy_r_r5;
    cpy_r_r7 = PyObject_Vectorcall(cpy_r_r3, cpy_r_r6, 1, 0);
    CPy_DECREF(cpy_r_r3);
    if (unlikely(cpy_r_r7 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "weight", 345, CPyStatic_binary___globals);
        goto CPyL12;
    }
    CPy_DECREF(cpy_r_r4);
    if (likely(PyUnicode_Check(cpy_r_r7)))
        cpy_r_r8 = cpy_r_r7;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "weight", 345, CPyStatic_binary___globals, "str", cpy_r_r7);
        goto CPyL10;
    }
    cpy_r_r9 = CPyStatics[14]; /* '1' */
    cpy_r_r10 = CPyStr_Count(cpy_r_r8, cpy_r_r9, 0);
    CPy_DECREF(cpy_r_r8);
    cpy_r_r11 = cpy_r_r10 >= 0;
    if (unlikely(!cpy_r_r11)) {
        CPy_AddTraceback("tandem/binary.py", "weight", 345, CPyStatic_binary___globals);
        goto CPyL10;
    }
    cpy_r_r12 = cpy_r_r10 <= 4611686018427387903LL;
    if (!cpy_r_r12) goto CPyL6;
    cpy_r_r13 = cpy_r_r10 >= -4611686018427387904LL;
    if (cpy_r_r13) goto CPyL8;
CPyL6: ;
    cpy_r_r14 = CPyTagged_FromInt64(cpy_r_r10);
    if (unlikely(cpy_r_r14 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "weight", 345, CPyStatic_binary___globals);
        goto CPyL10;
    }
    cpy_r_r15 = cpy_r_r14;
    goto CPyL9;
CPyL8: ;
    cpy_r_r16 = cpy_r_r10 << 1;
    cpy_r_r15 = cpy_r_r16;
CPyL9: ;
    return cpy_r_r15;
CPyL10: ;
    cpy_r_r17 = CPY_INT_TAG;
    return cpy_r_r17;
CPyL11: ;
    CPyTagged_DecRef(cpy_r_r0);
    goto CPyL10;
CPyL12: ;
    CPy_DecRef(cpy_r_r4);
    goto CPyL10;
}
    
    PyObject *CPyPy_binary___BinaryWord___weight(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":weight", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        CPyTagged retval = CPyDef_binary___BinaryWord___weight(arg_self);
        if (retval == CPY_INT_TAG) {
            return NULL;
        }
        PyObject *retbox = CPyTagged_StealAsObject(retval);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "weight", 343, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___complement(PyObject *cpy_r_self) {
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r0);
    cpy_r_r1 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r1);
    cpy_r_r2 = CPyTagged_Lshift(2, cpy_r_r1);
    CPyTagged_DECREF(cpy_r_r1);
    if (unlikely(cpy_r_r2 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "complement", 350, CPyStatic_binary___globals);
        goto CPyL4;
    }
    cpy_r_r3 = CPyTagged_Subtract(cpy_r_r2, 2);
    CPyTagged_DECREF(cpy_r_r2);
    cpy_r_r4 = CPyTagged_Xor(cpy_r_r0, cpy_r_r3);
    CPyTagged_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r3);
    cpy_r_r5 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r5);
    cpy_r_r6 = CPyDef_binary___BinaryWord(cpy_r_r4, cpy_r_r5);
    CPyTagged_DECREF(cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r5);
    if (unlikely(cpy_r_r6 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "complement", 350, CPyStatic_binary___globals);
        goto CPyL3;
    }
    return cpy_r_r6;
CPyL3: ;
    cpy_r_r7 = NULL;
    return cpy_r_r7;
CPyL4: ;
    CPyTagged_DecRef(cpy_r_r0);
    goto CPyL3;
}
    
    PyObject *CPyPy_binary___BinaryWord___complement(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":complement", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___complement(arg_self);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "complement", 348, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___reversal(PyObject *cpy_r_self) {
    CPyTagged cpy_r_v;
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_x;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r__;
    int64_t cpy_r_r4;
    char cpy_r_r5;
    int64_t cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    char cpy_r_r9;
    PyObject *cpy_r_r10;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_r15;
    CPyTagged cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    cpy_r_v = 0;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r0);
    cpy_r_x = cpy_r_r0;
    cpy_r_r1 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r1);
    cpy_r_r2 = 0;
    CPyTagged_INCREF(cpy_r_r2);
    cpy_r_r3 = CPyTagged_StealAsObject(cpy_r_r2);
    cpy_r__ = cpy_r_r3;
    CPy_DECREF(cpy_r__);
CPyL1: ;
    cpy_r_r4 = cpy_r_r2 & 1;
    cpy_r_r5 = cpy_r_r4 != 0;
    if (cpy_r_r5) goto CPyL3;
    cpy_r_r6 = cpy_r_r1 & 1;
    cpy_r_r7 = cpy_r_r6 != 0;
    if (!cpy_r_r7) goto CPyL4;
CPyL3: ;
    cpy_r_r8 = CPyTagged_IsLt_(cpy_r_r2, cpy_r_r1);
    if (cpy_r_r8) {
        goto CPyL5;
    } else
        goto CPyL12;
CPyL4: ;
    cpy_r_r9 = (Py_ssize_t)cpy_r_r2 < (Py_ssize_t)cpy_r_r1;
    if (!cpy_r_r9) goto CPyL12;
CPyL5: ;
    CPyTagged_INCREF(cpy_r_r2);
    cpy_r_r10 = CPyTagged_StealAsObject(cpy_r_r2);
    cpy_r__ = cpy_r_r10;
    CPy_DECREF(cpy_r__);
    cpy_r_r11 = CPyTagged_Lshift(cpy_r_v, 2);
    CPyTagged_DECREF(cpy_r_v);
    if (unlikely(cpy_r_r11 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "reversal", 358, CPyStatic_binary___globals);
        goto CPyL13;
    }
    cpy_r_r12 = CPyTagged_And(cpy_r_x, 2);
    cpy_r_r13 = CPyTagged_Or(cpy_r_r11, cpy_r_r12);
    CPyTagged_DECREF(cpy_r_r11);
    CPyTagged_DECREF(cpy_r_r12);
    cpy_r_v = cpy_r_r13;
    cpy_r_r14 = CPyTagged_Rshift(cpy_r_x, 2);
    CPyTagged_DECREF(cpy_r_x);
    if (unlikely(cpy_r_r14 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "reversal", 359, CPyStatic_binary___globals);
        goto CPyL14;
    }
    cpy_r_x = cpy_r_r14;
    cpy_r_r15 = CPyTagged_Add(cpy_r_r2, 2);
    CPyTagged_DECREF(cpy_r_r2);
    cpy_r_r2 = cpy_r_r15;
    goto CPyL1;
CPyL9: ;
    cpy_r_r16 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    CPyTagged_INCREF(cpy_r_r16);
    cpy_r_r17 = CPyDef_binary___BinaryWord(cpy_r_v, cpy_r_r16);
    CPyTagged_DECREF(cpy_r_v);
    CPyTagged_DECREF(cpy_r_r16);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "reversal", 360, CPyStatic_binary___globals);
        goto CPyL11;
    }
    return cpy_r_r17;
CPyL11: ;
    cpy_r_r18 = NULL;
    return cpy_r_r18;
CPyL12: ;
    CPyTagged_DECREF(cpy_r_x);
    CPyTagged_DECREF(cpy_r_r1);
    CPyTagged_DECREF(cpy_r_r2);
    goto CPyL9;
CPyL13: ;
    CPyTagged_DecRef(cpy_r_x);
    CPyTagged_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    goto CPyL11;
CPyL14: ;
    CPyTagged_DecRef(cpy_r_v);
    CPyTagged_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    goto CPyL11;
}
    
    PyObject *CPyPy_binary___BinaryWord___reversal(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":reversal", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___reversal(arg_self);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "reversal", 353, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___concatenate(PyObject *cpy_r_self, PyObject *cpy_r_other) {
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_r5;
    CPyTagged cpy_r_r6;
    CPyTagged cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_val;
    CPyTagged_INCREF(cpy_r_r0);
    cpy_r_r1 = ((tandem___binary___BinaryWordObject *)cpy_r_other)->_n;
    CPyTagged_INCREF(cpy_r_r1);
    cpy_r_r2 = CPyTagged_Lshift(cpy_r_r0, cpy_r_r1);
    CPyTagged_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r1);
    if (unlikely(cpy_r_r2 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "concatenate", 364, CPyStatic_binary___globals);
        goto CPyL3;
    }
    cpy_r_r3 = ((tandem___binary___BinaryWordObject *)cpy_r_other)->_val;
    CPyTagged_INCREF(cpy_r_r3);
    cpy_r_r4 = CPyTagged_Or(cpy_r_r2, cpy_r_r3);
    CPyTagged_DECREF(cpy_r_r2);
    CPyTagged_DECREF(cpy_r_r3);
    cpy_r_r5 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r6 = ((tandem___binary___BinaryWordObject *)cpy_r_other)->_n;
    cpy_r_r7 = CPyTagged_Add(cpy_r_r5, cpy_r_r6);
    cpy_r_r8 = CPyDef_binary___BinaryWord(cpy_r_r4, cpy_r_r7);
    CPyTagged_DECREF(cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r7);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "concatenate", 364, CPyStatic_binary___globals);
        goto CPyL3;
    }
    return cpy_r_r8;
CPyL3: ;
    cpy_r_r9 = NULL;
    return cpy_r_r9;
}
    
    PyObject *CPyPy_binary___BinaryWord___concatenate(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"other", 0};
        static CPyArg_Parser parser = {"O:concatenate", kwlist, 0};
        PyObject *obj_other;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_other)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *arg_other;
        if (likely(Py_TYPE(obj_other) == CPyType_binary___BinaryWord))
            arg_other = obj_other;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_other); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___concatenate(arg_self, arg_other);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "concatenate", 362, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord_____add__(PyObject *cpy_r_self, PyObject *cpy_r_other) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    cpy_r_r0 = CPyDef_binary___BinaryWord___concatenate(cpy_r_self, cpy_r_other);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "__add__", 367, CPyStatic_binary___globals);
        goto CPyL2;
    }
    return cpy_r_r0;
CPyL2: ;
    cpy_r_r1 = NULL;
    return cpy_r_r1;
}
    
    PyObject *CPyPy_binary___BinaryWord_____add__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {"other", 0};
        static CPyArg_Parser parser = {"O:__add__", kwlist, 0};
        PyObject *obj_other;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_other)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *arg_other;
        if (likely(Py_TYPE(obj_other) == CPyType_binary___BinaryWord))
            arg_other = obj_other;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_other); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord_____add__(arg_self, arg_other);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__add__", 366, CPyStatic_binary___globals);
        return NULL;
    }
    
tuple_T2II CPyDef_binary___BinaryWord___symbol_counts(PyObject *cpy_r_self) {
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    tuple_T2II cpy_r_r3;
    tuple_T2II cpy_r_r4;
    cpy_r_r0 = CPyDef_binary___BinaryWord___weight(cpy_r_self);
    if (unlikely(cpy_r_r0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "symbol_counts", 372, CPyStatic_binary___globals);
        goto CPyL2;
    }
CPyL1: ;
    cpy_r_r1 = ((tandem___binary___BinaryWordObject *)cpy_r_self)->_n;
    cpy_r_r2 = CPyTagged_Subtract(cpy_r_r1, cpy_r_r0);
    cpy_r_r3.f0 = cpy_r_r2;
    cpy_r_r3.f1 = cpy_r_r0;
    return cpy_r_r3;
CPyL2: ;
    tuple_T2II __tmp42 = { CPY_INT_TAG, CPY_INT_TAG };
    cpy_r_r4 = __tmp42;
    return cpy_r_r4;
}
    
    PyObject *CPyPy_binary___BinaryWord___symbol_counts(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":symbol_counts", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        tuple_T2II retval = CPyDef_binary___BinaryWord___symbol_counts(arg_self);
        if (retval.f0 == CPY_INT_TAG) {
            return NULL;
        }
        PyObject *retbox = PyTuple_New(2);
        if (unlikely(retbox == NULL))
            CPyError_OutOfMemory();
        PyObject *__tmp43 = CPyTagged_StealAsObject(retval.f0);
        PyTuple_SET_ITEM(retbox, 0, __tmp43);
        PyObject *__tmp44 = CPyTagged_StealAsObject(retval.f1);
        PyTuple_SET_ITEM(retbox, 1, __tmp44);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "symbol_counts", 370, CPyStatic_binary___globals);
        return NULL;
    }
    
char CPyDef_binary___BinaryWord___is_even(PyObject *cpy_r_self) {
    tuple_T2II cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_r5;
    char cpy_r_r6;
    char cpy_r_r7;
    CPyTagged cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    cpy_r_r0 = CPyDef_binary___BinaryWord___symbol_counts(cpy_r_self);
    if (unlikely(cpy_r_r0.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "is_even", 378, CPyStatic_binary___globals);
        goto CPyL7;
    }
CPyL1: ;
    cpy_r_r1 = cpy_r_r0.f0;
    cpy_r_r2 = cpy_r_r0.f1;
    cpy_r_r3 = cpy_r_r1;
    cpy_r_r4 = cpy_r_r2;
    cpy_r_r5 = CPyTagged_Remainder(cpy_r_r3, 4);
    CPyTagged_DECREF(cpy_r_r3);
    if (unlikely(cpy_r_r5 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "is_even", 379, CPyStatic_binary___globals);
        goto CPyL8;
    }
    cpy_r_r6 = cpy_r_r5 == 0;
    CPyTagged_DECREF(cpy_r_r5);
    if (cpy_r_r6) {
        goto CPyL4;
    } else
        goto CPyL9;
CPyL3: ;
    cpy_r_r7 = cpy_r_r6;
    goto CPyL6;
CPyL4: ;
    cpy_r_r8 = CPyTagged_Remainder(cpy_r_r4, 4);
    CPyTagged_DECREF(cpy_r_r4);
    if (unlikely(cpy_r_r8 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "is_even", 379, CPyStatic_binary___globals);
        goto CPyL7;
    }
    cpy_r_r9 = cpy_r_r8 == 0;
    CPyTagged_DECREF(cpy_r_r8);
    cpy_r_r7 = cpy_r_r9;
CPyL6: ;
    return cpy_r_r7;
CPyL7: ;
    cpy_r_r10 = 2;
    return cpy_r_r10;
CPyL8: ;
    CPyTagged_DecRef(cpy_r_r4);
    goto CPyL7;
CPyL9: ;
    CPyTagged_DECREF(cpy_r_r4);
    goto CPyL3;
}
    
    PyObject *CPyPy_binary___BinaryWord___is_even(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":is_even", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        char retval = CPyDef_binary___BinaryWord___is_even(arg_self);
        if (retval == 2) {
            return NULL;
        }
        PyObject *retbox = retval ? Py_True : Py_False;
        CPy_INCREF(retbox);
        return retbox;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "is_even", 376, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___all_of_length_BinaryWord_gen_____mypyc_generator_helper__(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_type, PyObject *cpy_r_value, PyObject *cpy_r_traceback, PyObject *cpy_r_arg, PyObject **cpy_r_stop_iter_ptr) {
    PyObject *cpy_r_r0;
    int32_t cpy_r_r1;
    PyObject *cpy_r_r2;
    char cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_r5;
    char cpy_r_r6;
    CPyTagged cpy_r_r7;
    char cpy_r_r8;
    CPyTagged cpy_r_r9;
    char cpy_r_r10;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_r12;
    int64_t cpy_r_r13;
    char cpy_r_r14;
    int64_t cpy_r_r15;
    char cpy_r_r16;
    char cpy_r_r17;
    char cpy_r_r18;
    char cpy_r_r19;
    CPyTagged cpy_r_r20;
    char cpy_r_r21;
    CPyTagged cpy_r_r22;
    CPyTagged cpy_r_r23;
    PyObject *cpy_r_r24;
    char cpy_r_r25;
    PyObject *cpy_r_r26;
    char cpy_r_r27;
    CPyTagged cpy_r_r28;
    CPyTagged cpy_r_r29;
    char cpy_r_r30;
    PyObject *cpy_r_r31;
    char cpy_r_r32;
    char cpy_r_r33;
    char cpy_r_r34;
    char cpy_r_r35;
    PyObject *cpy_r_r36;
    cpy_r_r0 = ((tandem___binary___all_of_length_BinaryWord_genObject *)cpy_r___mypyc_self__)->___mypyc_env__;
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "all_of_length", "all_of_length_BinaryWord_gen", "__mypyc_env__", 386, CPyStatic_binary___globals);
        goto CPyL38;
    }
    CPy_INCREF_NO_IMM(cpy_r_r0);
CPyL1: ;
    cpy_r_r1 = ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_next_label__;
    goto CPyL34;
CPyL2: ;
    cpy_r_r2 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r3 = cpy_r_type != cpy_r_r2;
    if (cpy_r_r3) {
        goto CPyL39;
    } else
        goto CPyL5;
CPyL3: ;
    CPyErr_SetObjectAndTraceback(cpy_r_type, cpy_r_value, cpy_r_traceback);
    if (unlikely(!0)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 386, CPyStatic_binary___globals);
        goto CPyL38;
    }
    CPy_Unreachable();
CPyL5: ;
    cpy_r_r4 = ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__n;
    if (unlikely(cpy_r_r4 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/binary.py", "all_of_length", "all_of_length_BinaryWord_env", "n", 388, CPyStatic_binary___globals);
        goto CPyL40;
    }
    CPyTagged_INCREF(cpy_r_r4);
CPyL6: ;
    cpy_r_r5 = CPyTagged_Lshift(2, cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r4);
    if (unlikely(cpy_r_r5 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 388, CPyStatic_binary___globals);
        goto CPyL40;
    }
    if (((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__0 != CPY_INT_TAG) {
        CPyTagged_DECREF(((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__0);
    }
    ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__0 = cpy_r_r5;
    cpy_r_r6 = 1;
    if (!cpy_r_r6) goto CPyL40;
    cpy_r_r7 = 0;
    if (((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__1 != CPY_INT_TAG) {
        CPyTagged_DECREF(((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__1);
    }
    ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__1 = cpy_r_r7;
    cpy_r_r8 = 1;
    if (!cpy_r_r8) goto CPyL40;
    cpy_r_r9 = ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__1;
    if (unlikely(cpy_r_r9 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/binary.py", "all_of_length", "all_of_length_BinaryWord_env", "__mypyc_temp__1", 388, CPyStatic_binary___globals);
        goto CPyL40;
    }
    CPyTagged_INCREF(cpy_r_r9);
CPyL10: ;
    if (((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__v != CPY_INT_TAG) {
        CPyTagged_DECREF(((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__v);
    }
    ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__v = cpy_r_r9;
    cpy_r_r10 = 1;
    if (unlikely(!cpy_r_r10)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 388, CPyStatic_binary___globals);
        goto CPyL40;
    }
CPyL11: ;
    cpy_r_r11 = ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__1;
    if (unlikely(cpy_r_r11 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/binary.py", "all_of_length", "all_of_length_BinaryWord_env", "__mypyc_temp__1", 388, CPyStatic_binary___globals);
        goto CPyL40;
    }
    CPyTagged_INCREF(cpy_r_r11);
CPyL12: ;
    cpy_r_r12 = ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__0;
    if (unlikely(cpy_r_r12 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/binary.py", "all_of_length", "all_of_length_BinaryWord_env", "__mypyc_temp__0", 388, CPyStatic_binary___globals);
        goto CPyL41;
    }
    CPyTagged_INCREF(cpy_r_r12);
CPyL13: ;
    cpy_r_r13 = cpy_r_r11 & 1;
    cpy_r_r14 = cpy_r_r13 != 0;
    if (cpy_r_r14) goto CPyL15;
    cpy_r_r15 = cpy_r_r12 & 1;
    cpy_r_r16 = cpy_r_r15 != 0;
    if (!cpy_r_r16) goto CPyL16;
CPyL15: ;
    cpy_r_r17 = CPyTagged_IsLt_(cpy_r_r11, cpy_r_r12);
    cpy_r_r18 = cpy_r_r17;
    goto CPyL17;
CPyL16: ;
    cpy_r_r19 = (Py_ssize_t)cpy_r_r11 < (Py_ssize_t)cpy_r_r12;
    cpy_r_r18 = cpy_r_r19;
CPyL17: ;
    CPyTagged_DECREF(cpy_r_r11);
    CPyTagged_DECREF(cpy_r_r12);
    if (!cpy_r_r18) goto CPyL29;
    cpy_r_r20 = ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__1;
    if (unlikely(cpy_r_r20 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/binary.py", "all_of_length", "all_of_length_BinaryWord_env", "__mypyc_temp__1", 388, CPyStatic_binary___globals);
        goto CPyL40;
    }
    CPyTagged_INCREF(cpy_r_r20);
CPyL19: ;
    if (((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__v != CPY_INT_TAG) {
        CPyTagged_DECREF(((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__v);
    }
    ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__v = cpy_r_r20;
    cpy_r_r21 = 1;
    if (unlikely(!cpy_r_r21)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 388, CPyStatic_binary___globals);
        goto CPyL40;
    }
    cpy_r_r22 = ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__v;
    if (unlikely(cpy_r_r22 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/binary.py", "all_of_length", "all_of_length_BinaryWord_env", "v", 389, CPyStatic_binary___globals);
        goto CPyL40;
    }
    CPyTagged_INCREF(cpy_r_r22);
CPyL21: ;
    cpy_r_r23 = ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__n;
    if (unlikely(cpy_r_r23 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/binary.py", "all_of_length", "all_of_length_BinaryWord_env", "n", 389, CPyStatic_binary___globals);
        goto CPyL42;
    }
    CPyTagged_INCREF(cpy_r_r23);
CPyL22: ;
    cpy_r_r24 = CPyDef_binary___BinaryWord(cpy_r_r22, cpy_r_r23);
    CPyTagged_DECREF(cpy_r_r22);
    CPyTagged_DECREF(cpy_r_r23);
    if (unlikely(cpy_r_r24 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 389, CPyStatic_binary___globals);
        goto CPyL40;
    }
    ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_next_label__ = 1;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    return cpy_r_r24;
CPyL24: ;
    cpy_r_r26 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r27 = cpy_r_type != cpy_r_r26;
    if (cpy_r_r27) {
        goto CPyL43;
    } else
        goto CPyL27;
CPyL25: ;
    CPyErr_SetObjectAndTraceback(cpy_r_type, cpy_r_value, cpy_r_traceback);
    if (unlikely(!0)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 389, CPyStatic_binary___globals);
        goto CPyL38;
    }
    CPy_Unreachable();
CPyL27: ;
    cpy_r_r28 = ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__1;
    if (unlikely(cpy_r_r28 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/binary.py", "all_of_length", "all_of_length_BinaryWord_env", "__mypyc_temp__1", 388, CPyStatic_binary___globals);
        goto CPyL40;
    }
    CPyTagged_INCREF(cpy_r_r28);
CPyL28: ;
    cpy_r_r29 = CPyTagged_Add(cpy_r_r28, 2);
    CPyTagged_DECREF(cpy_r_r28);
    if (((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__1 != CPY_INT_TAG) {
        CPyTagged_DECREF(((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__1);
    }
    ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_temp__1 = cpy_r_r29;
    cpy_r_r30 = 1;
    if (unlikely(!cpy_r_r30)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 388, CPyStatic_binary___globals);
        goto CPyL40;
    } else
        goto CPyL11;
CPyL29: ;
    cpy_r_r31 = Py_None;
    ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_next_label__ = -1;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    if (cpy_r_stop_iter_ptr != NULL) goto CPyL33;
    CPyGen_SetStopIterationValue(cpy_r_r31);
    if (!0) goto CPyL38;
    CPy_Unreachable();
CPyL33: ;
    *(PyObject * *)cpy_r_stop_iter_ptr = cpy_r_r31;
    return 0;
CPyL34: ;
    cpy_r_r33 = cpy_r_r1 == 0;
    if (cpy_r_r33) goto CPyL2;
    cpy_r_r34 = cpy_r_r1 == 1;
    if (cpy_r_r34) {
        goto CPyL24;
    } else
        goto CPyL44;
CPyL36: ;
    PyErr_SetNone(PyExc_StopIteration);
    cpy_r_r35 = 0;
    if (unlikely(!cpy_r_r35)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 386, CPyStatic_binary___globals);
        goto CPyL38;
    }
    CPy_Unreachable();
CPyL38: ;
    cpy_r_r36 = NULL;
    return cpy_r_r36;
CPyL39: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    goto CPyL3;
CPyL40: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    goto CPyL38;
CPyL41: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r11);
    goto CPyL38;
CPyL42: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r22);
    goto CPyL38;
CPyL43: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    goto CPyL25;
CPyL44: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    goto CPyL36;
}
    
PyObject *CPyDef_binary___all_of_length_BinaryWord_gen_____next__(PyObject *cpy_r___mypyc_self__) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    cpy_r_r0 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r1 = CPyDef_binary___all_of_length_BinaryWord_gen_____mypyc_generator_helper__(cpy_r___mypyc_self__, cpy_r_r0, cpy_r_r0, cpy_r_r0, cpy_r_r0, 0);
    if (cpy_r_r1 == NULL) goto CPyL2;
    return cpy_r_r1;
CPyL2: ;
    cpy_r_r2 = NULL;
    return cpy_r_r2;
}
    
    PyObject *CPyPy_binary___all_of_length_BinaryWord_gen_____next__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj___mypyc_self__ = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":__next__", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg___mypyc_self__;
        if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_binary___all_of_length_BinaryWord_gen))
            arg___mypyc_self__ = obj___mypyc_self__;
        else {
            CPy_TypeError("tandem.binary.all_of_length_BinaryWord_gen", obj___mypyc_self__); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___all_of_length_BinaryWord_gen_____next__(arg___mypyc_self__);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__next__", -1, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___all_of_length_BinaryWord_gen___send(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_arg) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    cpy_r_r0 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r1 = CPyDef_binary___all_of_length_BinaryWord_gen_____mypyc_generator_helper__(cpy_r___mypyc_self__, cpy_r_r0, cpy_r_r0, cpy_r_r0, cpy_r_arg, 0);
    if (cpy_r_r1 == NULL) goto CPyL2;
    return cpy_r_r1;
CPyL2: ;
    cpy_r_r2 = NULL;
    return cpy_r_r2;
}
    
    PyObject *CPyPy_binary___all_of_length_BinaryWord_gen___send(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj___mypyc_self__ = self;
        static const char * const kwlist[] = {"arg", 0};
        static CPyArg_Parser parser = {"O:send", kwlist, 0};
        PyObject *obj_arg;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_arg)) {
            return NULL;
        }
        PyObject *arg___mypyc_self__;
        if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_binary___all_of_length_BinaryWord_gen))
            arg___mypyc_self__ = obj___mypyc_self__;
        else {
            CPy_TypeError("tandem.binary.all_of_length_BinaryWord_gen", obj___mypyc_self__); 
            goto fail;
        }
        PyObject *arg_arg = obj_arg;
        PyObject *retval = CPyDef_binary___all_of_length_BinaryWord_gen___send(arg___mypyc_self__, arg_arg);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "send", -1, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___all_of_length_BinaryWord_gen_____iter__(PyObject *cpy_r___mypyc_self__) {
    CPy_INCREF_NO_IMM(cpy_r___mypyc_self__);
    return cpy_r___mypyc_self__;
}
    
    PyObject *CPyPy_binary___all_of_length_BinaryWord_gen_____iter__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj___mypyc_self__ = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":__iter__", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg___mypyc_self__;
        if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_binary___all_of_length_BinaryWord_gen))
            arg___mypyc_self__ = obj___mypyc_self__;
        else {
            CPy_TypeError("tandem.binary.all_of_length_BinaryWord_gen", obj___mypyc_self__); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___all_of_length_BinaryWord_gen_____iter__(arg___mypyc_self__);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__iter__", -1, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___all_of_length_BinaryWord_gen___throw(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_type, PyObject *cpy_r_value, PyObject *cpy_r_traceback) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    cpy_r_r0 = (PyObject *)&_Py_NoneStruct;
    if (cpy_r_value != NULL) goto CPyL7;
    CPy_INCREF(cpy_r_r0);
    cpy_r_value = cpy_r_r0;
CPyL2: ;
    if (cpy_r_traceback != NULL) goto CPyL8;
    CPy_INCREF(cpy_r_r0);
    cpy_r_traceback = cpy_r_r0;
CPyL4: ;
    cpy_r_r1 = CPyDef_binary___all_of_length_BinaryWord_gen_____mypyc_generator_helper__(cpy_r___mypyc_self__, cpy_r_type, cpy_r_value, cpy_r_traceback, cpy_r_r0, 0);
    CPy_DECREF(cpy_r_value);
    CPy_DECREF(cpy_r_traceback);
    if (cpy_r_r1 == NULL) goto CPyL6;
    return cpy_r_r1;
CPyL6: ;
    cpy_r_r2 = NULL;
    return cpy_r_r2;
CPyL7: ;
    CPy_INCREF(cpy_r_value);
    goto CPyL2;
CPyL8: ;
    CPy_INCREF(cpy_r_traceback);
    goto CPyL4;
}
    
    PyObject *CPyPy_binary___all_of_length_BinaryWord_gen___throw(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj___mypyc_self__ = self;
        static const char * const kwlist[] = {"type", "value", "traceback", 0};
        static CPyArg_Parser parser = {"O|OO:throw", kwlist, 0};
        PyObject *obj_type;
        PyObject *obj_value = NULL;
        PyObject *obj_traceback = NULL;
        if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_type, &obj_value, &obj_traceback)) {
            return NULL;
        }
        PyObject *arg___mypyc_self__;
        if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_binary___all_of_length_BinaryWord_gen))
            arg___mypyc_self__ = obj___mypyc_self__;
        else {
            CPy_TypeError("tandem.binary.all_of_length_BinaryWord_gen", obj___mypyc_self__); 
            goto fail;
        }
        PyObject *arg_type = obj_type;
        PyObject *arg_value;
        if (obj_value == NULL) {
            arg_value = NULL;
        } else {
            arg_value = obj_value; 
        }
        PyObject *arg_traceback;
        if (obj_traceback == NULL) {
            arg_traceback = NULL;
        } else {
            arg_traceback = obj_traceback; 
        }
        PyObject *retval = CPyDef_binary___all_of_length_BinaryWord_gen___throw(arg___mypyc_self__, arg_type, arg_value, arg_traceback);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "throw", -1, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___all_of_length_BinaryWord_gen___close(PyObject *cpy_r___mypyc_self__) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    tuple_T3OOO cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    tuple_T2OO cpy_r_r10;
    PyObject *cpy_r_r11;
    char cpy_r_r12;
    PyObject *cpy_r_r13;
    char cpy_r_r14;
    PyObject *cpy_r_r15;
    cpy_r_r0 = CPyModule_builtins;
    cpy_r_r1 = CPyStatics[15]; /* 'GeneratorExit' */
    cpy_r_r2 = CPyObject_GetAttr(cpy_r_r0, cpy_r_r1);
    if (cpy_r_r2 == NULL) goto CPyL3;
    cpy_r_r3 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r4 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r5 = CPyDef_binary___all_of_length_BinaryWord_gen___throw(cpy_r___mypyc_self__, cpy_r_r2, cpy_r_r3, cpy_r_r4);
    if (cpy_r_r5 != NULL) goto CPyL11;
CPyL3: ;
    cpy_r_r6 = CPy_CatchError();
    cpy_r_r7 = CPyModule_builtins;
    cpy_r_r8 = CPyStatics[16]; /* 'StopIteration' */
    cpy_r_r9 = CPyObject_GetAttr(cpy_r_r7, cpy_r_r8);
    if (cpy_r_r9 == NULL) goto CPyL12;
    cpy_r_r10.f0 = cpy_r_r2;
    cpy_r_r10.f1 = cpy_r_r9;
    cpy_r_r11 = PyTuple_New(2);
    if (unlikely(cpy_r_r11 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp45 = cpy_r_r10.f0;
    PyTuple_SET_ITEM(cpy_r_r11, 0, __tmp45);
    PyObject *__tmp46 = cpy_r_r10.f1;
    PyTuple_SET_ITEM(cpy_r_r11, 1, __tmp46);
    cpy_r_r12 = CPy_ExceptionMatches(cpy_r_r11);
    CPy_DECREF(cpy_r_r11);
    if (!cpy_r_r12) goto CPyL13;
    CPy_RestoreExcInfo(cpy_r_r6);
    CPy_DECREF(cpy_r_r6.f0);
    CPy_DECREF(cpy_r_r6.f1);
    CPy_DECREF(cpy_r_r6.f2);
    cpy_r_r13 = (PyObject *)&_Py_NoneStruct;
    CPy_INCREF(cpy_r_r13);
    return cpy_r_r13;
CPyL6: ;
    CPy_Reraise();
    if (!0) goto CPyL10;
    CPy_Unreachable();
CPyL8: ;
    PyErr_SetString(PyExc_RuntimeError, "generator ignored GeneratorExit");
    cpy_r_r14 = 0;
    if (!cpy_r_r14) goto CPyL10;
    CPy_Unreachable();
CPyL10: ;
    cpy_r_r15 = NULL;
    return cpy_r_r15;
CPyL11: ;
    CPy_DECREF(cpy_r_r2);
    CPy_DECREF(cpy_r_r5);
    goto CPyL8;
CPyL12: ;
    CPy_DECREF(cpy_r_r2);
    CPy_DECREF(cpy_r_r6.f0);
    CPy_DECREF(cpy_r_r6.f1);
    CPy_DECREF(cpy_r_r6.f2);
    goto CPyL10;
CPyL13: ;
    CPy_DECREF(cpy_r_r6.f0);
    CPy_DECREF(cpy_r_r6.f1);
    CPy_DECREF(cpy_r_r6.f2);
    goto CPyL6;
}
    
    PyObject *CPyPy_binary___all_of_length_BinaryWord_gen___close(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj___mypyc_self__ = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":close", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg___mypyc_self__;
        if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_binary___all_of_length_BinaryWord_gen))
            arg___mypyc_self__ = obj___mypyc_self__;
        else {
            CPy_TypeError("tandem.binary.all_of_length_BinaryWord_gen", obj___mypyc_self__); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___all_of_length_BinaryWord_gen___close(arg___mypyc_self__);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "close", -1, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___all_of_length(CPyTagged cpy_r_n) {
    PyObject *cpy_r_r0;
    char cpy_r_r1;
    PyObject *cpy_r_r2;
    char cpy_r_r3;
    char cpy_r_r4;
    PyObject *cpy_r_r5;
    cpy_r_r0 = CPyDef_binary___all_of_length_BinaryWord_env();
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 386, CPyStatic_binary___globals);
        goto CPyL5;
    }
    CPyTagged_INCREF(cpy_r_n);
    if (((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__n != CPY_INT_TAG) {
        CPyTagged_DECREF(((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__n);
    }
    ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_generator_attribute__n = cpy_r_n;
    cpy_r_r1 = 1;
    if (unlikely(!cpy_r_r1)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 386, CPyStatic_binary___globals);
        goto CPyL6;
    }
    cpy_r_r2 = CPyDef_binary___all_of_length_BinaryWord_gen();
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 386, CPyStatic_binary___globals);
        goto CPyL6;
    }
    CPy_INCREF_NO_IMM(cpy_r_r0);
    if (((tandem___binary___all_of_length_BinaryWord_genObject *)cpy_r_r2)->___mypyc_env__ != NULL) {
        CPy_DECREF_NO_IMM(((tandem___binary___all_of_length_BinaryWord_genObject *)cpy_r_r2)->___mypyc_env__);
    }
    ((tandem___binary___all_of_length_BinaryWord_genObject *)cpy_r_r2)->___mypyc_env__ = cpy_r_r0;
    cpy_r_r3 = 1;
    if (unlikely(!cpy_r_r3)) {
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 386, CPyStatic_binary___globals);
        goto CPyL7;
    }
    ((tandem___binary___all_of_length_BinaryWord_envObject *)cpy_r_r0)->___mypyc_next_label__ = 0;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    return cpy_r_r2;
CPyL5: ;
    cpy_r_r5 = NULL;
    return cpy_r_r5;
CPyL6: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL5;
CPyL7: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r2);
    goto CPyL5;
}
    
    PyObject *CPyPy_binary___BinaryWord___all_of_length(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        static const char * const kwlist[] = {"n", 0};
        static CPyArg_Parser parser = {"O:all_of_length", kwlist, 0};
        PyObject *obj_n;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_n)) {
            return NULL;
        }
        CPyTagged arg_n;
        if (likely(PyLong_Check(obj_n)))
            arg_n = CPyTagged_BorrowFromObject(obj_n);
        else {
            CPy_TypeError("int", obj_n); goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___all_of_length(arg_n);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "all_of_length", 386, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___all_square_free_of_length(CPyTagged cpy_r_n) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    char cpy_r_r5;
    int32_t cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    PyObject *cpy_r_r9;
    cpy_r_r0 = PyList_New(0);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_square_free_of_length", 394, CPyStatic_binary___globals);
        goto CPyL10;
    }
    cpy_r_r1 = CPyDef_binary___BinaryWord___all_of_length(cpy_r_n);
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_square_free_of_length", 394, CPyStatic_binary___globals);
        goto CPyL11;
    }
    cpy_r_r2 = PyObject_GetIter(cpy_r_r1);
    CPy_DECREF(cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "all_square_free_of_length", 394, CPyStatic_binary___globals);
        goto CPyL11;
    }
CPyL3: ;
    cpy_r_r3 = PyIter_Next(cpy_r_r2);
    if (cpy_r_r3 == NULL) goto CPyL12;
    if (likely(Py_TYPE(cpy_r_r3) == CPyType_binary___BinaryWord))
        cpy_r_r4 = cpy_r_r3;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "all_square_free_of_length", 394, CPyStatic_binary___globals, "tandem.binary.BinaryWord", cpy_r_r3);
        goto CPyL13;
    }
    cpy_r_r5 = CPyDef_binary___BinaryWord___is_square_free(cpy_r_r4);
    if (unlikely(cpy_r_r5 == 2)) {
        CPy_AddTraceback("tandem/binary.py", "all_square_free_of_length", 394, CPyStatic_binary___globals);
        goto CPyL14;
    }
CPyL6: ;
    if (!cpy_r_r5) goto CPyL15;
CPyL7: ;
    cpy_r_r6 = PyList_Append(cpy_r_r0, cpy_r_r4);
    CPy_DECREF_NO_IMM(cpy_r_r4);
    cpy_r_r7 = cpy_r_r6 >= 0;
    if (unlikely(!cpy_r_r7)) {
        CPy_AddTraceback("tandem/binary.py", "all_square_free_of_length", 394, CPyStatic_binary___globals);
        goto CPyL13;
    } else
        goto CPyL3;
CPyL8: ;
    cpy_r_r8 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r8)) {
        CPy_AddTraceback("tandem/binary.py", "all_square_free_of_length", 394, CPyStatic_binary___globals);
        goto CPyL11;
    }
    return cpy_r_r0;
CPyL10: ;
    cpy_r_r9 = NULL;
    return cpy_r_r9;
CPyL11: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL10;
CPyL12: ;
    CPy_DECREF(cpy_r_r2);
    goto CPyL8;
CPyL13: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r2);
    goto CPyL10;
CPyL14: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r4);
    goto CPyL10;
CPyL15: ;
    CPy_DECREF_NO_IMM(cpy_r_r4);
    goto CPyL3;
}
    
    PyObject *CPyPy_binary___BinaryWord___all_square_free_of_length(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        static const char * const kwlist[] = {"n", 0};
        static CPyArg_Parser parser = {"O:all_square_free_of_length", kwlist, 0};
        PyObject *obj_n;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_n)) {
            return NULL;
        }
        CPyTagged arg_n;
        if (likely(PyLong_Check(obj_n)))
            arg_n = CPyTagged_BorrowFromObject(obj_n);
        else {
            CPy_TypeError("int", obj_n); goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___all_square_free_of_length(arg_n);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "all_square_free_of_length", 392, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___roots(void) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    CPyPtr cpy_r_r4;
    int64_t cpy_r_r5;
    PyObject *cpy_r_r6;
    int64_t cpy_r_r7;
    CPyPtr cpy_r_r8;
    int64_t cpy_r_r9;
    char cpy_r_r10;
    CPyPtr cpy_r_r11;
    CPyPtr cpy_r_r12;
    int64_t cpy_r_r13;
    CPyPtr cpy_r_r14;
    PyObject *cpy_r_r15;
    tuple_T2II cpy_r_r16;
    CPyTagged cpy_r_r17;
    CPyTagged cpy_r_r18;
    PyObject *cpy_r_r19;
    int64_t cpy_r_r20;
    PyObject *cpy_r_r21;
    cpy_r_r0 = CPyStatic_binary___globals;
    cpy_r_r1 = CPyStatics[17]; /* 'BINARY_ROOTS' */
    cpy_r_r2 = CPyDict_GetItem(cpy_r_r0, cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "roots", 399, CPyStatic_binary___globals);
        goto CPyL10;
    }
    if (likely(PyList_Check(cpy_r_r2)))
        cpy_r_r3 = cpy_r_r2;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "roots", 399, CPyStatic_binary___globals, "list", cpy_r_r2);
        goto CPyL10;
    }
    cpy_r_r4 = (CPyPtr)((CPyPtr)cpy_r_r3 + offsetof(PyVarObject, ob_size));
    cpy_r_r5 = *(int64_t *)cpy_r_r4;
    cpy_r_r6 = PyList_New(cpy_r_r5);
    if (unlikely(cpy_r_r6 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "roots", 399, CPyStatic_binary___globals);
        goto CPyL11;
    }
    cpy_r_r7 = 0;
CPyL4: ;
    cpy_r_r8 = (CPyPtr)((CPyPtr)cpy_r_r3 + offsetof(PyVarObject, ob_size));
    cpy_r_r9 = *(int64_t *)cpy_r_r8;
    cpy_r_r10 = cpy_r_r7 < cpy_r_r9;
    if (!cpy_r_r10) goto CPyL12;
    cpy_r_r11 = (CPyPtr)((CPyPtr)cpy_r_r3 + offsetof(PyListObject, ob_item));
    cpy_r_r12 = *(CPyPtr *)cpy_r_r11;
    cpy_r_r13 = cpy_r_r7 * 8;
    cpy_r_r14 = cpy_r_r12 + cpy_r_r13;
    cpy_r_r15 = *(PyObject * *)cpy_r_r14;
    CPy_INCREF(cpy_r_r15);
    PyObject *__tmp47;
    if (unlikely(!(PyTuple_Check(cpy_r_r15) && PyTuple_GET_SIZE(cpy_r_r15) == 2))) {
        __tmp47 = NULL;
        goto __LL48;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r15, 0))))
        __tmp47 = PyTuple_GET_ITEM(cpy_r_r15, 0);
    else {
        __tmp47 = NULL;
    }
    if (__tmp47 == NULL) goto __LL48;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r15, 1))))
        __tmp47 = PyTuple_GET_ITEM(cpy_r_r15, 1);
    else {
        __tmp47 = NULL;
    }
    if (__tmp47 == NULL) goto __LL48;
    __tmp47 = cpy_r_r15;
__LL48: ;
    if (unlikely(__tmp47 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_r15); cpy_r_r16 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp49 = PyTuple_GET_ITEM(cpy_r_r15, 0);
        CPyTagged __tmp50;
        if (likely(PyLong_Check(__tmp49)))
            __tmp50 = CPyTagged_FromObject(__tmp49);
        else {
            CPy_TypeError("int", __tmp49); __tmp50 = CPY_INT_TAG;
        }
        cpy_r_r16.f0 = __tmp50;
        PyObject *__tmp51 = PyTuple_GET_ITEM(cpy_r_r15, 1);
        CPyTagged __tmp52;
        if (likely(PyLong_Check(__tmp51)))
            __tmp52 = CPyTagged_FromObject(__tmp51);
        else {
            CPy_TypeError("int", __tmp51); __tmp52 = CPY_INT_TAG;
        }
        cpy_r_r16.f1 = __tmp52;
    }
    CPy_DECREF(cpy_r_r15);
    if (unlikely(cpy_r_r16.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "roots", 399, CPyStatic_binary___globals);
        goto CPyL13;
    }
    cpy_r_r17 = cpy_r_r16.f0;
    CPyTagged_INCREF(cpy_r_r17);
    cpy_r_r18 = cpy_r_r16.f1;
    CPyTagged_INCREF(cpy_r_r18);
    CPyTagged_DECREF(cpy_r_r16.f0);
    CPyTagged_DECREF(cpy_r_r16.f1);
    cpy_r_r19 = CPyDef_binary___BinaryWord(cpy_r_r17, cpy_r_r18);
    CPyTagged_DECREF(cpy_r_r17);
    CPyTagged_DECREF(cpy_r_r18);
    if (unlikely(cpy_r_r19 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "roots", 399, CPyStatic_binary___globals);
        goto CPyL13;
    }
    CPyList_SetItemUnsafe(cpy_r_r6, cpy_r_r7, cpy_r_r19);
    cpy_r_r20 = cpy_r_r7 + 1;
    cpy_r_r7 = cpy_r_r20;
    goto CPyL4;
CPyL9: ;
    return cpy_r_r6;
CPyL10: ;
    cpy_r_r21 = NULL;
    return cpy_r_r21;
CPyL11: ;
    CPy_DecRef(cpy_r_r3);
    goto CPyL10;
CPyL12: ;
    CPy_DECREF_NO_IMM(cpy_r_r3);
    goto CPyL9;
CPyL13: ;
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r6);
    goto CPyL10;
}
    
    PyObject *CPyPy_binary___BinaryWord___roots(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":roots", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___roots();
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "roots", 397, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary____gen_de_bruijn_BinaryWord_obj_____get__(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_instance, PyObject *cpy_r_owner) {
    PyObject *cpy_r_r0;
    char cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    cpy_r_r0 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r1 = cpy_r_instance == cpy_r_r0;
    if (!cpy_r_r1) goto CPyL2;
    CPy_INCREF(cpy_r___mypyc_self__);
    return cpy_r___mypyc_self__;
CPyL2: ;
    cpy_r_r2 = PyMethod_New(cpy_r___mypyc_self__, cpy_r_instance);
    if (cpy_r_r2 == NULL) goto CPyL4;
    return cpy_r_r2;
CPyL4: ;
    cpy_r_r3 = NULL;
    return cpy_r_r3;
}
    
    PyObject *CPyPy_binary____gen_de_bruijn_BinaryWord_obj_____get__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj___mypyc_self__ = self;
        static const char * const kwlist[] = {"instance", "owner", 0};
        static CPyArg_Parser parser = {"OO:__get__", kwlist, 0};
        PyObject *obj_instance;
        PyObject *obj_owner;
        if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_instance, &obj_owner)) {
            return NULL;
        }
        PyObject *arg___mypyc_self__ = obj___mypyc_self__;
        PyObject *arg_instance = obj_instance;
        PyObject *arg_owner = obj_owner;
        PyObject *retval = CPyDef_binary____gen_de_bruijn_BinaryWord_obj_____get__(arg___mypyc_self__, arg_instance, arg_owner);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__get__", -1, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary____gen_de_bruijn_BinaryWord_obj_____call__(PyObject *cpy_r___mypyc_self__, CPyTagged cpy_r_t, CPyTagged cpy_r_p) {
    PyObject *cpy_r_r0;
    CPyTagged cpy_r_r1;
    int64_t cpy_r_r2;
    char cpy_r_r3;
    int64_t cpy_r_r4;
    char cpy_r_r5;
    char cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    CPyTagged cpy_r_r9;
    CPyTagged cpy_r_r10;
    char cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    CPyTagged cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    CPyTagged cpy_r_r19;
    PyObject *cpy_r_r20;
    CPyTagged cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject *cpy_r_r23;
    char cpy_r_r24;
    CPyTagged cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject **cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    CPyTagged cpy_r_r33;
    PyObject *cpy_r_r34;
    CPyTagged cpy_r_r35;
    CPyTagged cpy_r_r36;
    CPyTagged cpy_r_r37;
    CPyTagged cpy_r_j;
    int64_t cpy_r_r38;
    char cpy_r_r39;
    int64_t cpy_r_r40;
    char cpy_r_r41;
    char cpy_r_r42;
    char cpy_r_r43;
    PyObject *cpy_r_r44;
    PyObject *cpy_r_r45;
    char cpy_r_r46;
    CPyTagged cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject **cpy_r_r52;
    PyObject *cpy_r_r53;
    CPyTagged cpy_r_r54;
    PyObject *cpy_r_r55;
    PyObject *cpy_r_r56;
    cpy_r_r0 = ((tandem___binary____gen_de_bruijn_BinaryWord_objObject *)cpy_r___mypyc_self__)->___mypyc_env__;
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "_gen", "_gen_de_bruijn_BinaryWord_obj", "__mypyc_env__", 410, CPyStatic_binary___globals);
        goto CPyL37;
    }
    CPy_INCREF_NO_IMM(cpy_r_r0);
CPyL1: ;
    cpy_r_r1 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_n;
    if (unlikely(cpy_r_r1 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/binary.py", "_gen", "de_bruijn_BinaryWord_env", "n", 411, CPyStatic_binary___globals);
        goto CPyL38;
    }
    CPyTagged_INCREF(cpy_r_r1);
CPyL2: ;
    cpy_r_r2 = cpy_r_t & 1;
    cpy_r_r3 = cpy_r_r2 != 0;
    if (cpy_r_r3) goto CPyL4;
    cpy_r_r4 = cpy_r_r1 & 1;
    cpy_r_r5 = cpy_r_r4 != 0;
    if (!cpy_r_r5) goto CPyL5;
CPyL4: ;
    cpy_r_r6 = CPyTagged_IsLt_(cpy_r_r1, cpy_r_t);
    cpy_r_r7 = cpy_r_r6;
    goto CPyL6;
CPyL5: ;
    cpy_r_r8 = (Py_ssize_t)cpy_r_t > (Py_ssize_t)cpy_r_r1;
    cpy_r_r7 = cpy_r_r8;
CPyL6: ;
    CPyTagged_DECREF(cpy_r_r1);
    if (!cpy_r_r7) goto CPyL15;
    cpy_r_r9 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_n;
    if (unlikely(cpy_r_r9 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/binary.py", "_gen", "de_bruijn_BinaryWord_env", "n", 412, CPyStatic_binary___globals);
        goto CPyL38;
    }
    CPyTagged_INCREF(cpy_r_r9);
CPyL8: ;
    cpy_r_r10 = CPyTagged_Remainder(cpy_r_r9, cpy_r_p);
    CPyTagged_DECREF(cpy_r_r9);
    if (unlikely(cpy_r_r10 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 412, CPyStatic_binary___globals);
        goto CPyL38;
    }
    cpy_r_r11 = cpy_r_r10 == 0;
    CPyTagged_DECREF(cpy_r_r10);
    if (!cpy_r_r11) goto CPyL39;
    cpy_r_r12 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_seq;
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "_gen", "de_bruijn_BinaryWord_env", "seq", 413, CPyStatic_binary___globals);
        goto CPyL38;
    }
    CPy_INCREF_NO_IMM(cpy_r_r12);
CPyL11: ;
    cpy_r_r13 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_a;
    if (unlikely(cpy_r_r13 == NULL)) {
        PyErr_SetString(PyExc_AttributeError, "attribute 'a' of 'de_bruijn_BinaryWord_env' undefined");
    } else {
        CPy_INCREF_NO_IMM(cpy_r_r13);
    }
    CPy_DECREF_NO_IMM(cpy_r_r0);
    if (unlikely(cpy_r_r13 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 413, CPyStatic_binary___globals);
        goto CPyL40;
    }
CPyL12: ;
    cpy_r_r14 = CPyTagged_Add(cpy_r_p, 2);
    cpy_r_r15 = CPyList_GetSlice(cpy_r_r13, 2, cpy_r_r14);
    CPy_DECREF_NO_IMM(cpy_r_r13);
    CPyTagged_DECREF(cpy_r_r14);
    if (unlikely(cpy_r_r15 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 413, CPyStatic_binary___globals);
        goto CPyL40;
    }
    if (likely(PyList_Check(cpy_r_r15)))
        cpy_r_r16 = cpy_r_r15;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "_gen", 413, CPyStatic_binary___globals, "list", cpy_r_r15);
        goto CPyL40;
    }
    cpy_r_r17 = CPyList_Extend(cpy_r_r12, cpy_r_r16);
    CPy_DECREF_NO_IMM(cpy_r_r12);
    CPy_DECREF_NO_IMM(cpy_r_r16);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 413, CPyStatic_binary___globals);
        goto CPyL37;
    } else
        goto CPyL41;
CPyL15: ;
    cpy_r_r18 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_a;
    if (unlikely(cpy_r_r18 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "_gen", "de_bruijn_BinaryWord_env", "a", 415, CPyStatic_binary___globals);
        goto CPyL38;
    }
    CPy_INCREF_NO_IMM(cpy_r_r18);
CPyL16: ;
    cpy_r_r19 = CPyTagged_Subtract(cpy_r_t, cpy_r_p);
    cpy_r_r20 = CPyList_GetItem(cpy_r_r18, cpy_r_r19);
    CPy_DECREF_NO_IMM(cpy_r_r18);
    CPyTagged_DECREF(cpy_r_r19);
    if (unlikely(cpy_r_r20 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 415, CPyStatic_binary___globals);
        goto CPyL38;
    }
    if (likely(PyLong_Check(cpy_r_r20)))
        cpy_r_r21 = CPyTagged_FromObject(cpy_r_r20);
    else {
        CPy_TypeError("int", cpy_r_r20); cpy_r_r21 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r20);
    if (unlikely(cpy_r_r21 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 415, CPyStatic_binary___globals);
        goto CPyL38;
    }
    cpy_r_r22 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_a;
    if (unlikely(cpy_r_r22 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "_gen", "de_bruijn_BinaryWord_env", "a", 415, CPyStatic_binary___globals);
        goto CPyL42;
    }
    CPy_INCREF_NO_IMM(cpy_r_r22);
CPyL19: ;
    cpy_r_r23 = CPyTagged_StealAsObject(cpy_r_r21);
    cpy_r_r24 = CPyList_SetItem(cpy_r_r22, cpy_r_t, cpy_r_r23);
    CPy_DECREF_NO_IMM(cpy_r_r22);
    if (unlikely(!cpy_r_r24)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 415, CPyStatic_binary___globals);
        goto CPyL38;
    }
    cpy_r_r25 = CPyTagged_Add(cpy_r_t, 2);
    cpy_r_r26 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->__gen;
    if (unlikely(cpy_r_r26 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "_gen", "de_bruijn_BinaryWord_env", "_gen", 416, CPyStatic_binary___globals);
        goto CPyL43;
    }
    CPy_INCREF(cpy_r_r26);
CPyL21: ;
    cpy_r_r27 = CPyTagged_StealAsObject(cpy_r_r25);
    CPyTagged_INCREF(cpy_r_p);
    cpy_r_r28 = CPyTagged_StealAsObject(cpy_r_p);
    PyObject *cpy_r_r29[2] = {cpy_r_r27, cpy_r_r28};
    cpy_r_r30 = (PyObject **)&cpy_r_r29;
    cpy_r_r31 = PyObject_Vectorcall(cpy_r_r26, cpy_r_r30, 2, 0);
    CPy_DECREF(cpy_r_r26);
    if (unlikely(cpy_r_r31 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 416, CPyStatic_binary___globals);
        goto CPyL44;
    } else
        goto CPyL45;
CPyL22: ;
    CPy_DECREF(cpy_r_r27);
    CPy_DECREF(cpy_r_r28);
    cpy_r_r32 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_a;
    if (unlikely(cpy_r_r32 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "_gen", "de_bruijn_BinaryWord_env", "a", 417, CPyStatic_binary___globals);
        goto CPyL38;
    }
    CPy_INCREF_NO_IMM(cpy_r_r32);
CPyL23: ;
    cpy_r_r33 = CPyTagged_Subtract(cpy_r_t, cpy_r_p);
    cpy_r_r34 = CPyList_GetItemBorrow(cpy_r_r32, cpy_r_r33);
    if (unlikely(cpy_r_r34 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 417, CPyStatic_binary___globals);
        goto CPyL46;
    }
    if (likely(PyLong_Check(cpy_r_r34)))
        cpy_r_r35 = CPyTagged_FromObject(cpy_r_r34);
    else {
        CPy_TypeError("int", cpy_r_r34); cpy_r_r35 = CPY_INT_TAG;
    }
    if (unlikely(cpy_r_r35 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 417, CPyStatic_binary___globals);
        goto CPyL46;
    }
    cpy_r_r36 = CPyTagged_Add(cpy_r_r35, 2);
    CPyTagged_DECREF(cpy_r_r35);
    CPy_DECREF_NO_IMM(cpy_r_r32);
    CPyTagged_DECREF(cpy_r_r33);
    cpy_r_r37 = cpy_r_r36;
    CPyTagged_INCREF(cpy_r_r37);
    cpy_r_j = cpy_r_r37;
    CPyTagged_DECREF(cpy_r_j);
CPyL26: ;
    cpy_r_r38 = cpy_r_r37 & 1;
    cpy_r_r39 = cpy_r_r38 != 0;
    if (cpy_r_r39) goto CPyL28;
    cpy_r_r40 = 4 & 1;
    cpy_r_r41 = cpy_r_r40 != 0;
    if (!cpy_r_r41) goto CPyL29;
CPyL28: ;
    cpy_r_r42 = CPyTagged_IsLt_(cpy_r_r37, 4);
    if (cpy_r_r42) {
        goto CPyL30;
    } else
        goto CPyL47;
CPyL29: ;
    cpy_r_r43 = (Py_ssize_t)cpy_r_r37 < (Py_ssize_t)4;
    if (!cpy_r_r43) goto CPyL47;
CPyL30: ;
    CPyTagged_INCREF(cpy_r_r37);
    cpy_r_j = cpy_r_r37;
    cpy_r_r44 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_a;
    if (unlikely(cpy_r_r44 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "_gen", "de_bruijn_BinaryWord_env", "a", 418, CPyStatic_binary___globals);
        goto CPyL48;
    }
    CPy_INCREF_NO_IMM(cpy_r_r44);
CPyL31: ;
    cpy_r_r45 = CPyTagged_StealAsObject(cpy_r_j);
    cpy_r_r46 = CPyList_SetItem(cpy_r_r44, cpy_r_t, cpy_r_r45);
    CPy_DECREF_NO_IMM(cpy_r_r44);
    if (unlikely(!cpy_r_r46)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 418, CPyStatic_binary___globals);
        goto CPyL49;
    }
    cpy_r_r47 = CPyTagged_Add(cpy_r_t, 2);
    cpy_r_r48 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->__gen;
    if (unlikely(cpy_r_r48 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "_gen", "de_bruijn_BinaryWord_env", "_gen", 419, CPyStatic_binary___globals);
        goto CPyL50;
    }
    CPy_INCREF(cpy_r_r48);
CPyL33: ;
    cpy_r_r49 = CPyTagged_StealAsObject(cpy_r_r47);
    CPyTagged_INCREF(cpy_r_t);
    cpy_r_r50 = CPyTagged_StealAsObject(cpy_r_t);
    PyObject *cpy_r_r51[2] = {cpy_r_r49, cpy_r_r50};
    cpy_r_r52 = (PyObject **)&cpy_r_r51;
    cpy_r_r53 = PyObject_Vectorcall(cpy_r_r48, cpy_r_r52, 2, 0);
    CPy_DECREF(cpy_r_r48);
    if (unlikely(cpy_r_r53 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "_gen", 419, CPyStatic_binary___globals);
        goto CPyL51;
    } else
        goto CPyL52;
CPyL34: ;
    CPy_DECREF(cpy_r_r49);
    CPy_DECREF(cpy_r_r50);
    cpy_r_r54 = CPyTagged_Add(cpy_r_r37, 2);
    CPyTagged_DECREF(cpy_r_r37);
    cpy_r_r37 = cpy_r_r54;
    goto CPyL26;
CPyL36: ;
    cpy_r_r55 = Py_None;
    return cpy_r_r55;
CPyL37: ;
    cpy_r_r56 = NULL;
    return cpy_r_r56;
CPyL38: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL37;
CPyL39: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    goto CPyL36;
CPyL40: ;
    CPy_DecRef(cpy_r_r12);
    goto CPyL37;
CPyL41: ;
    CPy_DECREF(cpy_r_r17);
    goto CPyL36;
CPyL42: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r21);
    goto CPyL37;
CPyL43: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r25);
    goto CPyL37;
CPyL44: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r27);
    CPy_DecRef(cpy_r_r28);
    goto CPyL37;
CPyL45: ;
    CPy_DECREF(cpy_r_r31);
    goto CPyL22;
CPyL46: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r32);
    CPyTagged_DecRef(cpy_r_r33);
    goto CPyL37;
CPyL47: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r37);
    goto CPyL36;
CPyL48: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r37);
    CPyTagged_DecRef(cpy_r_j);
    goto CPyL37;
CPyL49: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r37);
    goto CPyL37;
CPyL50: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r37);
    CPyTagged_DecRef(cpy_r_r47);
    goto CPyL37;
CPyL51: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r49);
    CPy_DecRef(cpy_r_r50);
    goto CPyL37;
CPyL52: ;
    CPy_DECREF(cpy_r_r53);
    goto CPyL34;
}
    
    PyObject *CPyPy_binary____gen_de_bruijn_BinaryWord_obj_____call__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj___mypyc_self__ = self;
        static const char * const kwlist[] = {"t", "p", 0};
        static CPyArg_Parser parser = {"OO:__call__", kwlist, 0};
        PyObject *obj_t;
        PyObject *obj_p;
        if (!CPyArg_ParseStackAndKeywordsSimple(args, PyVectorcall_NARGS(nargs), kwnames, &parser, &obj_t, &obj_p)) {
            return NULL;
        }
        PyObject *arg___mypyc_self__ = obj___mypyc_self__;
        CPyTagged arg_t;
        if (likely(PyLong_Check(obj_t)))
            arg_t = CPyTagged_BorrowFromObject(obj_t);
        else {
            CPy_TypeError("int", obj_t); goto fail;
        }
        CPyTagged arg_p;
        if (likely(PyLong_Check(obj_p)))
            arg_p = CPyTagged_BorrowFromObject(obj_p);
        else {
            CPy_TypeError("int", obj_p); goto fail;
        }
        PyObject *retval = CPyDef_binary____gen_de_bruijn_BinaryWord_obj_____call__(arg___mypyc_self__, arg_t, arg_p);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "_gen", 410, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___de_bruijn(CPyTagged cpy_r_n) {
    PyObject *cpy_r_r0;
    char cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    CPyPtr cpy_r_r4;
    CPyPtr cpy_r_r5;
    CPyTagged cpy_r_r6;
    CPyTagged cpy_r_r7;
    PyObject *cpy_r_r8;
    char cpy_r_r9;
    PyObject *cpy_r_r10;
    char cpy_r_r11;
    PyObject *cpy_r_r12;
    char cpy_r_r13;
    char cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject **cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    CPyTagged cpy_r_r23;
    CPyTagged cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    cpy_r_r0 = CPyDef_binary___de_bruijn_BinaryWord_env();
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 402, CPyStatic_binary___globals);
        goto CPyL21;
    }
    CPyTagged_INCREF(cpy_r_n);
    if (((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_n != CPY_INT_TAG) {
        CPyTagged_DECREF(((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_n);
    }
    ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_n = cpy_r_n;
    cpy_r_r1 = 1;
    if (unlikely(!cpy_r_r1)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 402, CPyStatic_binary___globals);
        goto CPyL22;
    }
    cpy_r_r2 = PyList_New(1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 407, CPyStatic_binary___globals);
        goto CPyL22;
    }
    cpy_r_r3 = CPyStatics[203]; /* 0 */
    cpy_r_r4 = (CPyPtr)((CPyPtr)cpy_r_r2 + offsetof(PyListObject, ob_item));
    cpy_r_r5 = *(CPyPtr *)cpy_r_r4;
    *(PyObject * *)cpy_r_r5 = cpy_r_r3;
    cpy_r_r6 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_n;
    if (unlikely(cpy_r_r6 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/binary.py", "de_bruijn", "de_bruijn_BinaryWord_env", "n", 407, CPyStatic_binary___globals);
        goto CPyL23;
    }
    CPyTagged_INCREF(cpy_r_r6);
CPyL4: ;
    cpy_r_r7 = CPyTagged_Multiply(4, cpy_r_r6);
    CPyTagged_DECREF(cpy_r_r6);
    cpy_r_r8 = CPySequence_Multiply(cpy_r_r2, cpy_r_r7);
    CPy_DECREF_NO_IMM(cpy_r_r2);
    CPyTagged_DECREF(cpy_r_r7);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 407, CPyStatic_binary___globals);
        goto CPyL22;
    }
    if (((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_a != NULL) {
        CPy_DECREF_NO_IMM(((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_a);
    }
    ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_a = cpy_r_r8;
    cpy_r_r9 = 1;
    if (unlikely(!cpy_r_r9)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 407, CPyStatic_binary___globals);
        goto CPyL22;
    }
    cpy_r_r10 = PyList_New(0);
    if (unlikely(cpy_r_r10 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 408, CPyStatic_binary___globals);
        goto CPyL22;
    }
    if (((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_seq != NULL) {
        CPy_DECREF_NO_IMM(((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_seq);
    }
    ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_seq = cpy_r_r10;
    cpy_r_r11 = 1;
    if (unlikely(!cpy_r_r11)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 408, CPyStatic_binary___globals);
        goto CPyL22;
    }
    cpy_r_r12 = CPyDef_binary____gen_de_bruijn_BinaryWord_obj();
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 410, CPyStatic_binary___globals);
        goto CPyL22;
    }
    CPy_INCREF_NO_IMM(cpy_r_r0);
    if (((tandem___binary____gen_de_bruijn_BinaryWord_objObject *)cpy_r_r12)->___mypyc_env__ != NULL) {
        CPy_DECREF_NO_IMM(((tandem___binary____gen_de_bruijn_BinaryWord_objObject *)cpy_r_r12)->___mypyc_env__);
    }
    ((tandem___binary____gen_de_bruijn_BinaryWord_objObject *)cpy_r_r12)->___mypyc_env__ = cpy_r_r0;
    cpy_r_r13 = 1;
    if (unlikely(!cpy_r_r13)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 410, CPyStatic_binary___globals);
        goto CPyL24;
    }
    if (((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->__gen != NULL) {
        CPy_DECREF(((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->__gen);
    }
    ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->__gen = cpy_r_r12;
    cpy_r_r14 = 1;
    if (unlikely(!cpy_r_r14)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 410, CPyStatic_binary___globals);
        goto CPyL22;
    }
    cpy_r_r15 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->__gen;
    if (unlikely(cpy_r_r15 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "de_bruijn", "de_bruijn_BinaryWord_env", "_gen", 421, CPyStatic_binary___globals);
        goto CPyL22;
    }
    CPy_INCREF(cpy_r_r15);
CPyL12: ;
    cpy_r_r16 = CPyStatics[202]; /* 1 */
    cpy_r_r17 = CPyStatics[202]; /* 1 */
    PyObject *cpy_r_r18[2] = {cpy_r_r16, cpy_r_r17};
    cpy_r_r19 = (PyObject **)&cpy_r_r18;
    cpy_r_r20 = PyObject_Vectorcall(cpy_r_r15, cpy_r_r19, 2, 0);
    CPy_DECREF(cpy_r_r15);
    if (unlikely(cpy_r_r20 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 421, CPyStatic_binary___globals);
        goto CPyL22;
    } else
        goto CPyL25;
CPyL13: ;
    cpy_r_r21 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_seq;
    if (unlikely(cpy_r_r21 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "de_bruijn", "de_bruijn_BinaryWord_env", "seq", 422, CPyStatic_binary___globals);
        goto CPyL22;
    }
    CPy_INCREF_NO_IMM(cpy_r_r21);
CPyL14: ;
    cpy_r_r22 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_seq;
    if (unlikely(cpy_r_r22 == NULL)) {
        CPy_AttributeError("tandem/binary.py", "de_bruijn", "de_bruijn_BinaryWord_env", "seq", 422, CPyStatic_binary___globals);
        goto CPyL26;
    }
    CPy_INCREF_NO_IMM(cpy_r_r22);
CPyL15: ;
    cpy_r_r23 = ((tandem___binary___de_bruijn_BinaryWord_envObject *)cpy_r_r0)->_n;
    if (unlikely(cpy_r_r23 == CPY_INT_TAG)) {
        PyErr_SetString(PyExc_AttributeError, "attribute 'n' of 'de_bruijn_BinaryWord_env' undefined");
    } else {
        CPyTagged_INCREF(cpy_r_r23);
    }
    CPy_DECREF_NO_IMM(cpy_r_r0);
    if (unlikely(cpy_r_r23 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 422, CPyStatic_binary___globals);
        goto CPyL27;
    }
CPyL16: ;
    cpy_r_r24 = CPyTagged_Subtract(cpy_r_r23, 2);
    CPyTagged_DECREF(cpy_r_r23);
    cpy_r_r25 = CPyList_GetSlice(cpy_r_r22, 0, cpy_r_r24);
    CPy_DECREF_NO_IMM(cpy_r_r22);
    CPyTagged_DECREF(cpy_r_r24);
    if (unlikely(cpy_r_r25 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 422, CPyStatic_binary___globals);
        goto CPyL28;
    }
    if (likely(PyList_Check(cpy_r_r25)))
        cpy_r_r26 = cpy_r_r25;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "de_bruijn", 422, CPyStatic_binary___globals, "list", cpy_r_r25);
        goto CPyL28;
    }
    cpy_r_r27 = PySequence_Concat(cpy_r_r21, cpy_r_r26);
    CPy_DECREF_NO_IMM(cpy_r_r21);
    CPy_DECREF_NO_IMM(cpy_r_r26);
    if (unlikely(cpy_r_r27 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 422, CPyStatic_binary___globals);
        goto CPyL21;
    }
    cpy_r_r28 = CPyDef_binary___BinaryWord___from_seq(cpy_r_r27);
    CPy_DECREF_NO_IMM(cpy_r_r27);
    if (unlikely(cpy_r_r28 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 423, CPyStatic_binary___globals);
        goto CPyL21;
    }
    return cpy_r_r28;
CPyL21: ;
    cpy_r_r29 = NULL;
    return cpy_r_r29;
CPyL22: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL21;
CPyL23: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r2);
    goto CPyL21;
CPyL24: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r12);
    goto CPyL21;
CPyL25: ;
    CPy_DECREF(cpy_r_r20);
    goto CPyL13;
CPyL26: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r21);
    goto CPyL21;
CPyL27: ;
    CPy_DecRef(cpy_r_r21);
    CPy_DecRef(cpy_r_r22);
    goto CPyL21;
CPyL28: ;
    CPy_DecRef(cpy_r_r21);
    goto CPyL21;
}
    
    PyObject *CPyPy_binary___BinaryWord___de_bruijn(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        static const char * const kwlist[] = {"n", 0};
        static CPyArg_Parser parser = {"O:de_bruijn", kwlist, 0};
        PyObject *obj_n;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_n)) {
            return NULL;
        }
        CPyTagged arg_n;
        if (likely(PyLong_Check(obj_n)))
            arg_n = CPyTagged_BorrowFromObject(obj_n);
        else {
            CPy_TypeError("int", obj_n); goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___de_bruijn(arg_n);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "de_bruijn", 402, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___thue_morse(CPyTagged cpy_r_n) {
    CPyTagged cpy_r_val;
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_i;
    int64_t cpy_r_r1;
    char cpy_r_r2;
    int64_t cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    char cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject **cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    int64_t cpy_r_r16;
    char cpy_r_r17;
    char cpy_r_r18;
    char cpy_r_r19;
    CPyTagged cpy_r_r20;
    CPyTagged cpy_r_r21;
    CPyTagged cpy_r_r22;
    CPyTagged cpy_r_r23;
    CPyTagged cpy_r_r24;
    CPyTagged cpy_r_r25;
    CPyTagged cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    cpy_r_val = 0;
    cpy_r_r0 = 0;
    CPyTagged_INCREF(cpy_r_r0);
    cpy_r_i = cpy_r_r0;
    CPyTagged_DECREF(cpy_r_i);
CPyL1: ;
    cpy_r_r1 = cpy_r_r0 & 1;
    cpy_r_r2 = cpy_r_r1 != 0;
    if (cpy_r_r2) goto CPyL3;
    cpy_r_r3 = cpy_r_n & 1;
    cpy_r_r4 = cpy_r_r3 != 0;
    if (!cpy_r_r4) goto CPyL4;
CPyL3: ;
    cpy_r_r5 = CPyTagged_IsLt_(cpy_r_r0, cpy_r_n);
    if (cpy_r_r5) {
        goto CPyL5;
    } else
        goto CPyL21;
CPyL4: ;
    cpy_r_r6 = (Py_ssize_t)cpy_r_r0 < (Py_ssize_t)cpy_r_n;
    if (!cpy_r_r6) goto CPyL21;
CPyL5: ;
    CPyTagged_INCREF(cpy_r_r0);
    cpy_r_i = cpy_r_r0;
    cpy_r_r7 = CPyModule_builtins;
    cpy_r_r8 = CPyStatics[13]; /* 'bin' */
    cpy_r_r9 = CPyObject_GetAttr(cpy_r_r7, cpy_r_r8);
    if (unlikely(cpy_r_r9 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "thue_morse", 430, CPyStatic_binary___globals);
        goto CPyL22;
    }
    cpy_r_r10 = CPyTagged_StealAsObject(cpy_r_i);
    PyObject *cpy_r_r11[1] = {cpy_r_r10};
    cpy_r_r12 = (PyObject **)&cpy_r_r11;
    cpy_r_r13 = PyObject_Vectorcall(cpy_r_r9, cpy_r_r12, 1, 0);
    CPy_DECREF(cpy_r_r9);
    if (unlikely(cpy_r_r13 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "thue_morse", 430, CPyStatic_binary___globals);
        goto CPyL23;
    }
    CPy_DECREF(cpy_r_r10);
    if (likely(PyUnicode_Check(cpy_r_r13)))
        cpy_r_r14 = cpy_r_r13;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "thue_morse", 430, CPyStatic_binary___globals, "str", cpy_r_r13);
        goto CPyL24;
    }
    cpy_r_r15 = CPyStatics[14]; /* '1' */
    cpy_r_r16 = CPyStr_Count(cpy_r_r14, cpy_r_r15, 0);
    CPy_DECREF(cpy_r_r14);
    cpy_r_r17 = cpy_r_r16 >= 0;
    if (unlikely(!cpy_r_r17)) {
        CPy_AddTraceback("tandem/binary.py", "thue_morse", 430, CPyStatic_binary___globals);
        goto CPyL24;
    }
    cpy_r_r18 = cpy_r_r16 <= 4611686018427387903LL;
    if (!cpy_r_r18) goto CPyL11;
    cpy_r_r19 = cpy_r_r16 >= -4611686018427387904LL;
    if (cpy_r_r19) goto CPyL13;
CPyL11: ;
    cpy_r_r20 = CPyTagged_FromInt64(cpy_r_r16);
    if (unlikely(cpy_r_r20 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "thue_morse", 430, CPyStatic_binary___globals);
        goto CPyL24;
    }
    cpy_r_r21 = cpy_r_r20;
    goto CPyL14;
CPyL13: ;
    cpy_r_r22 = cpy_r_r16 << 1;
    cpy_r_r21 = cpy_r_r22;
CPyL14: ;
    cpy_r_r23 = CPyTagged_Remainder(cpy_r_r21, 4);
    CPyTagged_DECREF(cpy_r_r21);
    if (unlikely(cpy_r_r23 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "thue_morse", 430, CPyStatic_binary___globals);
        goto CPyL24;
    }
    cpy_r_r24 = CPyTagged_Lshift(cpy_r_val, 2);
    CPyTagged_DECREF(cpy_r_val);
    if (unlikely(cpy_r_r24 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "thue_morse", 431, CPyStatic_binary___globals);
        goto CPyL25;
    }
    cpy_r_r25 = CPyTagged_Or(cpy_r_r24, cpy_r_r23);
    CPyTagged_DECREF(cpy_r_r24);
    CPyTagged_DECREF(cpy_r_r23);
    cpy_r_val = cpy_r_r25;
    cpy_r_r26 = CPyTagged_Add(cpy_r_r0, 2);
    CPyTagged_DECREF(cpy_r_r0);
    cpy_r_r0 = cpy_r_r26;
    goto CPyL1;
CPyL18: ;
    cpy_r_r27 = CPyDef_binary___BinaryWord(cpy_r_val, cpy_r_n);
    CPyTagged_DECREF(cpy_r_val);
    if (unlikely(cpy_r_r27 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "thue_morse", 432, CPyStatic_binary___globals);
        goto CPyL20;
    }
    return cpy_r_r27;
CPyL20: ;
    cpy_r_r28 = NULL;
    return cpy_r_r28;
CPyL21: ;
    CPyTagged_DECREF(cpy_r_r0);
    goto CPyL18;
CPyL22: ;
    CPyTagged_DecRef(cpy_r_val);
    CPyTagged_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_i);
    goto CPyL20;
CPyL23: ;
    CPyTagged_DecRef(cpy_r_val);
    CPyTagged_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r10);
    goto CPyL20;
CPyL24: ;
    CPyTagged_DecRef(cpy_r_val);
    CPyTagged_DecRef(cpy_r_r0);
    goto CPyL20;
CPyL25: ;
    CPyTagged_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r23);
    goto CPyL20;
}
    
    PyObject *CPyPy_binary___BinaryWord___thue_morse(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        static const char * const kwlist[] = {"n", 0};
        static CPyArg_Parser parser = {"O:thue_morse", kwlist, 0};
        PyObject *obj_n;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_n)) {
            return NULL;
        }
        CPyTagged arg_n;
        if (likely(PyLong_Check(obj_n)))
            arg_n = CPyTagged_BorrowFromObject(obj_n);
        else {
            CPy_TypeError("int", obj_n); goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___thue_morse(arg_n);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "thue_morse", 426, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___fibonacci_word(CPyTagged cpy_r_n) {
    char cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    CPyPtr cpy_r_r4;
    CPyPtr cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    CPyPtr cpy_r_r9;
    CPyPtr cpy_r_r10;
    CPyPtr cpy_r_r11;
    PyObject *cpy_r_a;
    PyObject *cpy_r_b;
    CPyPtr cpy_r_r12;
    int64_t cpy_r_r13;
    CPyTagged cpy_r_r14;
    int64_t cpy_r_r15;
    char cpy_r_r16;
    int64_t cpy_r_r17;
    char cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    cpy_r_r0 = cpy_r_n == 0;
    if (!cpy_r_r0) goto CPyL3;
    cpy_r_r1 = CPyDef_binary___BinaryWord(0, 0);
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "fibonacci_word", 438, CPyStatic_binary___globals);
        goto CPyL16;
    }
    return cpy_r_r1;
CPyL3: ;
    cpy_r_r2 = PyList_New(1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "fibonacci_word", 439, CPyStatic_binary___globals);
        goto CPyL16;
    }
    cpy_r_r3 = CPyStatics[203]; /* 0 */
    cpy_r_r4 = (CPyPtr)((CPyPtr)cpy_r_r2 + offsetof(PyListObject, ob_item));
    cpy_r_r5 = *(CPyPtr *)cpy_r_r4;
    *(PyObject * *)cpy_r_r5 = cpy_r_r3;
    cpy_r_r6 = PyList_New(2);
    if (unlikely(cpy_r_r6 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "fibonacci_word", 439, CPyStatic_binary___globals);
        goto CPyL17;
    }
    cpy_r_r7 = CPyStatics[203]; /* 0 */
    cpy_r_r8 = CPyStatics[202]; /* 1 */
    cpy_r_r9 = (CPyPtr)((CPyPtr)cpy_r_r6 + offsetof(PyListObject, ob_item));
    cpy_r_r10 = *(CPyPtr *)cpy_r_r9;
    *(PyObject * *)cpy_r_r10 = cpy_r_r7;
    cpy_r_r11 = cpy_r_r10 + 8;
    *(PyObject * *)cpy_r_r11 = cpy_r_r8;
    cpy_r_a = cpy_r_r2;
    cpy_r_b = cpy_r_r6;
CPyL6: ;
    cpy_r_r12 = (CPyPtr)((CPyPtr)cpy_r_b + offsetof(PyVarObject, ob_size));
    cpy_r_r13 = *(int64_t *)cpy_r_r12;
    cpy_r_r14 = cpy_r_r13 << 1;
    cpy_r_r15 = cpy_r_r14 & 1;
    cpy_r_r16 = cpy_r_r15 != 0;
    if (cpy_r_r16) goto CPyL8;
    cpy_r_r17 = cpy_r_n & 1;
    cpy_r_r18 = cpy_r_r17 != 0;
    if (!cpy_r_r18) goto CPyL9;
CPyL8: ;
    cpy_r_r19 = CPyTagged_IsLt_(cpy_r_r14, cpy_r_n);
    if (cpy_r_r19) {
        goto CPyL10;
    } else
        goto CPyL18;
CPyL9: ;
    cpy_r_r20 = (Py_ssize_t)cpy_r_r14 < (Py_ssize_t)cpy_r_n;
    if (!cpy_r_r20) goto CPyL18;
CPyL10: ;
    CPy_INCREF_NO_IMM(cpy_r_b);
    cpy_r_r21 = cpy_r_b;
    cpy_r_r22 = PySequence_Concat(cpy_r_b, cpy_r_a);
    CPy_DECREF_NO_IMM(cpy_r_b);
    CPy_DECREF_NO_IMM(cpy_r_a);
    if (unlikely(cpy_r_r22 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "fibonacci_word", 441, CPyStatic_binary___globals);
        goto CPyL19;
    }
    cpy_r_a = cpy_r_r21;
    cpy_r_b = cpy_r_r22;
    goto CPyL6;
CPyL12: ;
    cpy_r_r23 = CPyList_GetSlice(cpy_r_b, 0, cpy_r_n);
    CPy_DECREF_NO_IMM(cpy_r_b);
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "fibonacci_word", 442, CPyStatic_binary___globals);
        goto CPyL16;
    }
    if (likely(PyList_Check(cpy_r_r23)))
        cpy_r_r24 = cpy_r_r23;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "fibonacci_word", 442, CPyStatic_binary___globals, "list", cpy_r_r23);
        goto CPyL16;
    }
    cpy_r_r25 = CPyDef_binary___BinaryWord___from_seq(cpy_r_r24);
    CPy_DECREF_NO_IMM(cpy_r_r24);
    if (unlikely(cpy_r_r25 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "fibonacci_word", 442, CPyStatic_binary___globals);
        goto CPyL16;
    }
    return cpy_r_r25;
CPyL16: ;
    cpy_r_r26 = NULL;
    return cpy_r_r26;
CPyL17: ;
    CPy_DecRef(cpy_r_r2);
    goto CPyL16;
CPyL18: ;
    CPy_DECREF_NO_IMM(cpy_r_a);
    goto CPyL12;
CPyL19: ;
    CPy_DecRef(cpy_r_r21);
    goto CPyL16;
}
    
    PyObject *CPyPy_binary___BinaryWord___fibonacci_word(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        static const char * const kwlist[] = {"n", 0};
        static CPyArg_Parser parser = {"O:fibonacci_word", kwlist, 0};
        PyObject *obj_n;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_n)) {
            return NULL;
        }
        CPyTagged arg_n;
        if (likely(PyLong_Check(obj_n)))
            arg_n = CPyTagged_BorrowFromObject(obj_n);
        else {
            CPy_TypeError("int", obj_n); goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___fibonacci_word(arg_n);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "fibonacci_word", 435, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord___highlight_repeats(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    CPyPtr cpy_r_r1;
    int64_t cpy_r_r2;
    CPyTagged cpy_r_r3;
    char cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    tuple_T2II cpy_r_r7;
    CPyTagged cpy_r_r8;
    CPyTagged cpy_r_r9;
    CPyTagged cpy_r_r10;
    CPyTagged cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    CPyTagged cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    CPyTagged cpy_r_r20;
    CPyTagged cpy_r_r21;
    CPyTagged cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    CPyTagged cpy_r_r26;
    CPyTagged cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject *cpy_r_r31;
    cpy_r_r0 = CPyDef_binary___BinaryWord___tandem_repeats(cpy_r_self);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "highlight_repeats", 450, CPyStatic_binary___globals);
        goto CPyL17;
    }
    cpy_r_r1 = (CPyPtr)((CPyPtr)cpy_r_r0 + offsetof(PyVarObject, ob_size));
    cpy_r_r2 = *(int64_t *)cpy_r_r1;
    cpy_r_r3 = cpy_r_r2 << 1;
    cpy_r_r4 = cpy_r_r3 != 0;
    if (cpy_r_r4) {
        goto CPyL4;
    } else
        goto CPyL18;
CPyL2: ;
    cpy_r_r5 = PyObject_Str(cpy_r_self);
    if (unlikely(cpy_r_r5 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "highlight_repeats", 452, CPyStatic_binary___globals);
        goto CPyL17;
    }
    return cpy_r_r5;
CPyL4: ;
    cpy_r_r6 = CPyList_GetItemShort(cpy_r_r0, 0);
    CPy_DECREF_NO_IMM(cpy_r_r0);
    if (unlikely(cpy_r_r6 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "highlight_repeats", 453, CPyStatic_binary___globals);
        goto CPyL17;
    }
    PyObject *__tmp53;
    if (unlikely(!(PyTuple_Check(cpy_r_r6) && PyTuple_GET_SIZE(cpy_r_r6) == 2))) {
        __tmp53 = NULL;
        goto __LL54;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r6, 0))))
        __tmp53 = PyTuple_GET_ITEM(cpy_r_r6, 0);
    else {
        __tmp53 = NULL;
    }
    if (__tmp53 == NULL) goto __LL54;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r6, 1))))
        __tmp53 = PyTuple_GET_ITEM(cpy_r_r6, 1);
    else {
        __tmp53 = NULL;
    }
    if (__tmp53 == NULL) goto __LL54;
    __tmp53 = cpy_r_r6;
__LL54: ;
    if (unlikely(__tmp53 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_r6); cpy_r_r7 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp55 = PyTuple_GET_ITEM(cpy_r_r6, 0);
        CPyTagged __tmp56;
        if (likely(PyLong_Check(__tmp55)))
            __tmp56 = CPyTagged_FromObject(__tmp55);
        else {
            CPy_TypeError("int", __tmp55); __tmp56 = CPY_INT_TAG;
        }
        cpy_r_r7.f0 = __tmp56;
        PyObject *__tmp57 = PyTuple_GET_ITEM(cpy_r_r6, 1);
        CPyTagged __tmp58;
        if (likely(PyLong_Check(__tmp57)))
            __tmp58 = CPyTagged_FromObject(__tmp57);
        else {
            CPy_TypeError("int", __tmp57); __tmp58 = CPY_INT_TAG;
        }
        cpy_r_r7.f1 = __tmp58;
    }
    CPy_DECREF(cpy_r_r6);
    if (unlikely(cpy_r_r7.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/binary.py", "highlight_repeats", 453, CPyStatic_binary___globals);
        goto CPyL17;
    }
    cpy_r_r8 = cpy_r_r7.f0;
    cpy_r_r9 = cpy_r_r7.f1;
    cpy_r_r10 = cpy_r_r8;
    cpy_r_r11 = cpy_r_r9;
    cpy_r_r12 = PyObject_Str(cpy_r_self);
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "highlight_repeats", 454, CPyStatic_binary___globals);
        goto CPyL19;
    }
    cpy_r_r13 = CPyStr_GetSlice(cpy_r_r12, 0, cpy_r_r10);
    if (unlikely(cpy_r_r13 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "highlight_repeats", 455, CPyStatic_binary___globals);
        goto CPyL20;
    }
    if (likely(PyUnicode_Check(cpy_r_r13)))
        cpy_r_r14 = cpy_r_r13;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "highlight_repeats", 455, CPyStatic_binary___globals, "str", cpy_r_r13);
        goto CPyL20;
    }
    cpy_r_r15 = CPyStatics[18]; /* '[' */
    cpy_r_r16 = CPyTagged_Add(cpy_r_r10, cpy_r_r11);
    cpy_r_r17 = CPyStr_GetSlice(cpy_r_r12, cpy_r_r10, cpy_r_r16);
    CPyTagged_DECREF(cpy_r_r16);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "highlight_repeats", 455, CPyStatic_binary___globals);
        goto CPyL21;
    }
    if (likely(PyUnicode_Check(cpy_r_r17)))
        cpy_r_r18 = cpy_r_r17;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "highlight_repeats", 455, CPyStatic_binary___globals, "str", cpy_r_r17);
        goto CPyL21;
    }
    cpy_r_r19 = CPyStatics[19]; /* '|' */
    cpy_r_r20 = CPyTagged_Add(cpy_r_r10, cpy_r_r11);
    cpy_r_r21 = CPyTagged_Multiply(4, cpy_r_r11);
    cpy_r_r22 = CPyTagged_Add(cpy_r_r10, cpy_r_r21);
    CPyTagged_DECREF(cpy_r_r21);
    cpy_r_r23 = CPyStr_GetSlice(cpy_r_r12, cpy_r_r20, cpy_r_r22);
    CPyTagged_DECREF(cpy_r_r20);
    CPyTagged_DECREF(cpy_r_r22);
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "highlight_repeats", 455, CPyStatic_binary___globals);
        goto CPyL22;
    }
    if (likely(PyUnicode_Check(cpy_r_r23)))
        cpy_r_r24 = cpy_r_r23;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "highlight_repeats", 455, CPyStatic_binary___globals, "str", cpy_r_r23);
        goto CPyL22;
    }
    cpy_r_r25 = CPyStatics[20]; /* ']' */
    cpy_r_r26 = CPyTagged_Multiply(4, cpy_r_r11);
    CPyTagged_DECREF(cpy_r_r11);
    cpy_r_r27 = CPyTagged_Add(cpy_r_r10, cpy_r_r26);
    CPyTagged_DECREF(cpy_r_r10);
    CPyTagged_DECREF(cpy_r_r26);
    cpy_r_r28 = CPyStr_GetSlice(cpy_r_r12, cpy_r_r27, 9223372036854775806LL);
    CPy_DECREF(cpy_r_r12);
    CPyTagged_DECREF(cpy_r_r27);
    if (unlikely(cpy_r_r28 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "highlight_repeats", 455, CPyStatic_binary___globals);
        goto CPyL23;
    }
    if (likely(PyUnicode_Check(cpy_r_r28)))
        cpy_r_r29 = cpy_r_r28;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "highlight_repeats", 455, CPyStatic_binary___globals, "str", cpy_r_r28);
        goto CPyL23;
    }
    cpy_r_r30 = CPyStr_Build(7, cpy_r_r14, cpy_r_r15, cpy_r_r18, cpy_r_r19, cpy_r_r24, cpy_r_r25, cpy_r_r29);
    CPy_DECREF(cpy_r_r14);
    CPy_DECREF(cpy_r_r18);
    CPy_DECREF(cpy_r_r24);
    CPy_DECREF(cpy_r_r29);
    if (unlikely(cpy_r_r30 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "highlight_repeats", 455, CPyStatic_binary___globals);
        goto CPyL17;
    }
    return cpy_r_r30;
CPyL17: ;
    cpy_r_r31 = NULL;
    return cpy_r_r31;
CPyL18: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    goto CPyL2;
CPyL19: ;
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    goto CPyL17;
CPyL20: ;
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    CPy_DecRef(cpy_r_r12);
    goto CPyL17;
CPyL21: ;
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r14);
    goto CPyL17;
CPyL22: ;
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r14);
    CPy_DecRef(cpy_r_r18);
    goto CPyL17;
CPyL23: ;
    CPy_DecRef(cpy_r_r14);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_r24);
    goto CPyL17;
}
    
    PyObject *CPyPy_binary___BinaryWord___highlight_repeats(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj_self = self;
        static const char * const kwlist[] = {0};
        static CPyArg_Parser parser = {":highlight_repeats", kwlist, 0};
        if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
            return NULL;
        }
        PyObject *arg_self;
        if (likely(Py_TYPE(obj_self) == CPyType_binary___BinaryWord))
            arg_self = obj_self;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj_self); 
            goto fail;
        }
        PyObject *retval = CPyDef_binary___BinaryWord___highlight_repeats(arg_self);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "highlight_repeats", 448, CPyStatic_binary___globals);
        return NULL;
    }
    
PyObject *CPyDef_binary___BinaryWord_____ne__(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_rhs) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    PyObject *cpy_r_r6;
    char cpy_r_r7;
    int32_t cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    cpy_r_r0 = CPyDef_binary___BinaryWord_____eq__(cpy_r___mypyc_self__, cpy_r_rhs);
    if (cpy_r_r0 == NULL) goto CPyL10;
    cpy_r_r1 = (PyObject *)&_Py_NotImplementedStruct;
    cpy_r_r2 = cpy_r_r0 == cpy_r_r1;
    if (cpy_r_r2) goto CPyL11;
    cpy_r_r3 = Py_True;
    cpy_r_r4 = cpy_r_r0 == cpy_r_r3;
    if (cpy_r_r4) {
        goto CPyL12;
    } else
        goto CPyL4;
CPyL3: ;
    cpy_r_r5 = 0;
    goto CPyL8;
CPyL4: ;
    cpy_r_r6 = Py_False;
    cpy_r_r7 = cpy_r_r0 == cpy_r_r6;
    if (cpy_r_r7) {
        goto CPyL13;
    } else
        goto CPyL6;
CPyL5: ;
    cpy_r_r5 = 1;
    goto CPyL8;
CPyL6: ;
    cpy_r_r8 = PyObject_Not(cpy_r_r0);
    CPy_DECREF(cpy_r_r0);
    cpy_r_r9 = cpy_r_r8 >= 0;
    if (!cpy_r_r9) goto CPyL10;
    cpy_r_r10 = cpy_r_r8;
    cpy_r_r5 = cpy_r_r10;
CPyL8: ;
    cpy_r_r11 = cpy_r_r5 ? Py_True : Py_False;
    return cpy_r_r11;
CPyL9: ;
    CPy_INCREF(cpy_r_r1);
    return cpy_r_r1;
CPyL10: ;
    cpy_r_r12 = NULL;
    return cpy_r_r12;
CPyL11: ;
    CPy_DECREF(cpy_r_r0);
    goto CPyL9;
CPyL12: ;
    CPy_DECREF(cpy_r_r0);
    goto CPyL3;
CPyL13: ;
    CPy_DECREF(cpy_r_r0);
    goto CPyL5;
}
    
    PyObject *CPyPy_binary___BinaryWord_____ne__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
        PyObject *obj___mypyc_self__ = self;
        static const char * const kwlist[] = {"rhs", 0};
        static CPyArg_Parser parser = {"O:__ne__", kwlist, 0};
        PyObject *obj_rhs;
        if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_rhs)) {
            return NULL;
        }
        PyObject *arg___mypyc_self__;
        if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_binary___BinaryWord))
            arg___mypyc_self__ = obj___mypyc_self__;
        else {
            CPy_TypeError("tandem.binary.BinaryWord", obj___mypyc_self__); 
            goto fail;
        }
        PyObject *arg_rhs = obj_rhs;
        PyObject *retval = CPyDef_binary___BinaryWord_____ne__(arg___mypyc_self__, arg_rhs);
        return retval;
fail: ;
        CPy_AddTraceback("tandem/binary.py", "__ne__", -1, CPyStatic_binary___globals);
        return NULL;
    }
    
char CPyDef_binary_____top_level__(void) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    tuple_T2II cpy_r_r9;
    tuple_T2II cpy_r_r10;
    tuple_T2II cpy_r_r11;
    tuple_T2II cpy_r_r12;
    tuple_T2II cpy_r_r13;
    tuple_T2II cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    CPyPtr cpy_r_r22;
    CPyPtr cpy_r_r23;
    CPyPtr cpy_r_r24;
    CPyPtr cpy_r_r25;
    CPyPtr cpy_r_r26;
    CPyPtr cpy_r_r27;
    CPyPtr cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    int32_t cpy_r_r31;
    char cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    PyObject *cpy_r_r36;
    PyObject *cpy_r_r37;
    PyObject *cpy_r_r38;
    PyObject *cpy_r_r39;
    int32_t cpy_r_r40;
    char cpy_r_r41;
    PyObject *cpy_r_r42;
    PyObject *cpy_r_r43;
    PyObject *cpy_r_r44;
    PyObject *cpy_r_r45;
    char cpy_r_r46;
    char cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject *cpy_r_r51;
    PyObject *cpy_r_r52;
    int32_t cpy_r_r53;
    char cpy_r_r54;
    PyObject *cpy_r_r55;
    PyObject *cpy_r_r56;
    int32_t cpy_r_r57;
    char cpy_r_r58;
    char cpy_r_r59;
    char cpy_r_r60;
    cpy_r_r0 = CPyModule_builtins;
    cpy_r_r1 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r2 = cpy_r_r0 != cpy_r_r1;
    if (cpy_r_r2) goto CPyL3;
    cpy_r_r3 = CPyStatics[21]; /* 'builtins' */
    cpy_r_r4 = PyImport_Import(cpy_r_r3);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 1, CPyStatic_binary___globals);
        goto CPyL18;
    }
    CPyModule_builtins = cpy_r_r4;
    CPy_INCREF(CPyModule_builtins);
    CPy_DECREF(cpy_r_r4);
CPyL3: ;
    cpy_r_r5 = CPyStatics[218]; /* ('Iterator', 'List', 'Optional', 'Tuple') */
    cpy_r_r6 = CPyStatics[26]; /* 'typing' */
    cpy_r_r7 = CPyStatic_binary___globals;
    cpy_r_r8 = CPyImport_ImportFromMany(cpy_r_r6, cpy_r_r5, cpy_r_r5, cpy_r_r7);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 39, CPyStatic_binary___globals);
        goto CPyL18;
    }
    CPyModule_typing = cpy_r_r8;
    CPy_INCREF(CPyModule_typing);
    CPy_DECREF(cpy_r_r8);
    cpy_r_r9.f0 = 0;
    cpy_r_r9.f1 = 2;
    cpy_r_r10.f0 = 2;
    cpy_r_r10.f1 = 2;
    cpy_r_r11.f0 = 2;
    cpy_r_r11.f1 = 4;
    cpy_r_r12.f0 = 4;
    cpy_r_r12.f1 = 4;
    cpy_r_r13.f0 = 4;
    cpy_r_r13.f1 = 6;
    cpy_r_r14.f0 = 10;
    cpy_r_r14.f1 = 6;
    cpy_r_r15 = PyList_New(6);
    if (unlikely(cpy_r_r15 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 43, CPyStatic_binary___globals);
        goto CPyL19;
    }
    cpy_r_r16 = PyTuple_New(2);
    if (unlikely(cpy_r_r16 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp59 = CPyTagged_StealAsObject(cpy_r_r9.f0);
    PyTuple_SET_ITEM(cpy_r_r16, 0, __tmp59);
    PyObject *__tmp60 = CPyTagged_StealAsObject(cpy_r_r9.f1);
    PyTuple_SET_ITEM(cpy_r_r16, 1, __tmp60);
    cpy_r_r17 = PyTuple_New(2);
    if (unlikely(cpy_r_r17 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp61 = CPyTagged_StealAsObject(cpy_r_r10.f0);
    PyTuple_SET_ITEM(cpy_r_r17, 0, __tmp61);
    PyObject *__tmp62 = CPyTagged_StealAsObject(cpy_r_r10.f1);
    PyTuple_SET_ITEM(cpy_r_r17, 1, __tmp62);
    cpy_r_r18 = PyTuple_New(2);
    if (unlikely(cpy_r_r18 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp63 = CPyTagged_StealAsObject(cpy_r_r11.f0);
    PyTuple_SET_ITEM(cpy_r_r18, 0, __tmp63);
    PyObject *__tmp64 = CPyTagged_StealAsObject(cpy_r_r11.f1);
    PyTuple_SET_ITEM(cpy_r_r18, 1, __tmp64);
    cpy_r_r19 = PyTuple_New(2);
    if (unlikely(cpy_r_r19 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp65 = CPyTagged_StealAsObject(cpy_r_r12.f0);
    PyTuple_SET_ITEM(cpy_r_r19, 0, __tmp65);
    PyObject *__tmp66 = CPyTagged_StealAsObject(cpy_r_r12.f1);
    PyTuple_SET_ITEM(cpy_r_r19, 1, __tmp66);
    cpy_r_r20 = PyTuple_New(2);
    if (unlikely(cpy_r_r20 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp67 = CPyTagged_StealAsObject(cpy_r_r13.f0);
    PyTuple_SET_ITEM(cpy_r_r20, 0, __tmp67);
    PyObject *__tmp68 = CPyTagged_StealAsObject(cpy_r_r13.f1);
    PyTuple_SET_ITEM(cpy_r_r20, 1, __tmp68);
    cpy_r_r21 = PyTuple_New(2);
    if (unlikely(cpy_r_r21 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp69 = CPyTagged_StealAsObject(cpy_r_r14.f0);
    PyTuple_SET_ITEM(cpy_r_r21, 0, __tmp69);
    PyObject *__tmp70 = CPyTagged_StealAsObject(cpy_r_r14.f1);
    PyTuple_SET_ITEM(cpy_r_r21, 1, __tmp70);
    cpy_r_r22 = (CPyPtr)((CPyPtr)cpy_r_r15 + offsetof(PyListObject, ob_item));
    cpy_r_r23 = *(CPyPtr *)cpy_r_r22;
    *(PyObject * *)cpy_r_r23 = cpy_r_r16;
    cpy_r_r24 = cpy_r_r23 + 8;
    *(PyObject * *)cpy_r_r24 = cpy_r_r17;
    cpy_r_r25 = cpy_r_r23 + 16;
    *(PyObject * *)cpy_r_r25 = cpy_r_r18;
    cpy_r_r26 = cpy_r_r23 + 24;
    *(PyObject * *)cpy_r_r26 = cpy_r_r19;
    cpy_r_r27 = cpy_r_r23 + 32;
    *(PyObject * *)cpy_r_r27 = cpy_r_r20;
    cpy_r_r28 = cpy_r_r23 + 40;
    *(PyObject * *)cpy_r_r28 = cpy_r_r21;
    cpy_r_r29 = CPyStatic_binary___globals;
    cpy_r_r30 = CPyStatics[17]; /* 'BINARY_ROOTS' */
    cpy_r_r31 = CPyDict_SetItem(cpy_r_r29, cpy_r_r30, cpy_r_r15);
    CPy_DECREF_NO_IMM(cpy_r_r15);
    cpy_r_r32 = cpy_r_r31 >= 0;
    if (unlikely(!cpy_r_r32)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 43, CPyStatic_binary___globals);
        goto CPyL18;
    }
    cpy_r_r33 = CPyStatic_binary___globals;
    cpy_r_r34 = CPyStatics[17]; /* 'BINARY_ROOTS' */
    cpy_r_r35 = CPyDict_GetItem(cpy_r_r33, cpy_r_r34);
    if (unlikely(cpy_r_r35 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 51, CPyStatic_binary___globals);
        goto CPyL18;
    }
    if (likely(PyList_Check(cpy_r_r35)))
        cpy_r_r36 = cpy_r_r35;
    else {
        CPy_TypeErrorTraceback("tandem/binary.py", "<module>", 51, CPyStatic_binary___globals, "list", cpy_r_r35);
        goto CPyL18;
    }
    cpy_r_r37 = PySet_New(cpy_r_r36);
    CPy_DECREF_NO_IMM(cpy_r_r36);
    if (unlikely(cpy_r_r37 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 51, CPyStatic_binary___globals);
        goto CPyL18;
    }
    cpy_r_r38 = CPyStatic_binary___globals;
    cpy_r_r39 = CPyStatics[10]; /* 'BINARY_ROOT_SET' */
    cpy_r_r40 = CPyDict_SetItem(cpy_r_r38, cpy_r_r39, cpy_r_r37);
    CPy_DECREF(cpy_r_r37);
    cpy_r_r41 = cpy_r_r40 >= 0;
    if (unlikely(!cpy_r_r41)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 51, CPyStatic_binary___globals);
        goto CPyL18;
    }
    cpy_r_r42 = NULL;
    cpy_r_r43 = CPyStatics[27]; /* 'tandem.binary' */
    cpy_r_r44 = (PyObject *)CPyType_binary___BinaryWord_template;
    cpy_r_r45 = CPyType_FromTemplate(cpy_r_r44, cpy_r_r42, cpy_r_r43);
    if (unlikely(cpy_r_r45 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 54, CPyStatic_binary___globals);
        goto CPyL18;
    }
    cpy_r_r46 = CPyDef_binary___BinaryWord_trait_vtable_setup();
    if (unlikely(cpy_r_r46 == 2)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 54, CPyStatic_binary___globals);
        goto CPyL20;
    }
    cpy_r_r47 = CPyDef_binary___BinaryWord_coroutine_setup(cpy_r_r45);
    if (unlikely(cpy_r_r47 == 2)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 54, CPyStatic_binary___globals);
        goto CPyL20;
    }
    cpy_r_r48 = CPyStatics[28]; /* '__mypyc_attrs__' */
    cpy_r_r49 = CPyStatics[29]; /* 'val' */
    cpy_r_r50 = CPyStatics[30]; /* 'n' */
    cpy_r_r51 = CPyStatics[31]; /* '_hash' */
    cpy_r_r52 = PyTuple_Pack(3, cpy_r_r49, cpy_r_r50, cpy_r_r51);
    if (unlikely(cpy_r_r52 == NULL)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 54, CPyStatic_binary___globals);
        goto CPyL20;
    }
    cpy_r_r53 = PyObject_SetAttr(cpy_r_r45, cpy_r_r48, cpy_r_r52);
    CPy_DECREF(cpy_r_r52);
    cpy_r_r54 = cpy_r_r53 >= 0;
    if (unlikely(!cpy_r_r54)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 54, CPyStatic_binary___globals);
        goto CPyL20;
    }
    CPyType_binary___BinaryWord = (PyTypeObject *)cpy_r_r45;
    CPy_INCREF(CPyType_binary___BinaryWord);
    cpy_r_r55 = CPyStatic_binary___globals;
    cpy_r_r56 = CPyStatics[32]; /* 'BinaryWord' */
    cpy_r_r57 = PyDict_SetItem(cpy_r_r55, cpy_r_r56, cpy_r_r45);
    cpy_r_r58 = cpy_r_r57 >= 0;
    if (unlikely(!cpy_r_r58)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 54, CPyStatic_binary___globals);
        goto CPyL20;
    }
    cpy_r_r59 = CPy_InitSubclass(cpy_r_r45);
    CPy_DECREF(cpy_r_r45);
    if (unlikely(!cpy_r_r59)) {
        CPy_AddTraceback("tandem/binary.py", "<module>", 54, CPyStatic_binary___globals);
        goto CPyL18;
    }
    return 1;
CPyL18: ;
    cpy_r_r60 = 2;
    return cpy_r_r60;
CPyL19: ;
    CPyTagged_DecRef(cpy_r_r9.f0);
    CPyTagged_DecRef(cpy_r_r9.f1);
    CPyTagged_DecRef(cpy_r_r10.f0);
    CPyTagged_DecRef(cpy_r_r10.f1);
    CPyTagged_DecRef(cpy_r_r11.f0);
    CPyTagged_DecRef(cpy_r_r11.f1);
    CPyTagged_DecRef(cpy_r_r12.f0);
    CPyTagged_DecRef(cpy_r_r12.f1);
    CPyTagged_DecRef(cpy_r_r13.f0);
    CPyTagged_DecRef(cpy_r_r13.f1);
    CPyTagged_DecRef(cpy_r_r14.f0);
    CPyTagged_DecRef(cpy_r_r14.f1);
    goto CPyL18;
CPyL20: ;
    CPy_DecRef(cpy_r_r45);
    goto CPyL18;
}
    
    static Py_ssize_t CPyDunder___hash__words___Word(PyObject *self) {
        CPyTagged retval = CPyDef_words___Word_____hash__(self);
        if (retval == CPY_INT_TAG) {
            return -1;
        }
        Py_ssize_t val = CPyTagged_AsSsize_t(retval);
        CPyTagged_DECREF(retval);
        if (PyErr_Occurred()) return -1;
        if (val == -1) return -2;
        return val;
    }
    static int
    words___Word_init(PyObject *self, PyObject *args, PyObject *kwds)
    {
        return 0;
    }
    static PyObject *CPyDunder___getitem__words___Word(PyObject *obj_self, PyObject *obj_key) {
        PyObject *arg_self = obj_self;
        PyObject *arg_key = obj_key;
        return CPyDef_words___Word_____getitem__(arg_self, arg_key);
    }
    static Py_ssize_t CPyDunder___len__words___Word(PyObject *self) {
        CPyTagged retval = CPyDef_words___Word_____len__(self);
        if (retval == CPY_INT_TAG) {
            return -1;
        }
        Py_ssize_t val = CPyTagged_AsSsize_t(retval);
        CPyTagged_DECREF(retval);
        if (PyErr_Occurred()) return -1;
        return val;
    }
    static PyMappingMethods words___Word_as_mapping = {
        .mp_subscript = CPyDunder___getitem__words___Word,
        .mp_length = CPyDunder___len__words___Word,
    };
    static PyObject *CPyDunder__RichCompare_words___Word(PyObject *obj_lhs, PyObject *obj_rhs, int op) {
        switch (op) {
            case Py_EQ: {
                PyObject *arg_lhs;
                if (likely(Py_TYPE(obj_lhs) == CPyType_words___Word))
                    arg_lhs = obj_lhs;
                else {
                    CPy_TypeError("tandem.words.Word", obj_lhs); 
                    return NULL;
                }
                PyObject *arg_rhs = obj_rhs;
                return CPyDef_words___Word_____eq__(arg_lhs, arg_rhs);
            }
            case Py_LT: {
                PyObject *arg_lhs;
                if (likely(Py_TYPE(obj_lhs) == CPyType_words___Word))
                    arg_lhs = obj_lhs;
                else {
                    CPy_TypeError("tandem.words.Word", obj_lhs); 
                    return NULL;
                }
                PyObject *arg_rhs = obj_rhs;
                return CPyDef_words___Word_____lt__(arg_lhs, arg_rhs);
            }
            case Py_NE: {
                PyObject *arg_lhs;
                if (likely(Py_TYPE(obj_lhs) == CPyType_words___Word))
                    arg_lhs = obj_lhs;
                else {
                    CPy_TypeError("tandem.words.Word", obj_lhs); 
                    return NULL;
                }
                PyObject *arg_rhs = obj_rhs;
                return CPyDef_words___Word_____ne__(arg_lhs, arg_rhs);
            }
        }
        Py_INCREF(Py_NotImplemented);
        return Py_NotImplemented;
    }
    PyObject *CPyDef_words_____mypyc__Word_setup(PyObject *cpy_r_type);
    PyObject *CPyDef_words___Word(PyObject *cpy_r_data, PyObject *cpy_r_alphabet_size);
    
    static PyObject *
    words___Word_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
    {
        if (type != CPyType_words___Word) {
            PyErr_SetString(PyExc_TypeError, "interpreted classes cannot inherit from compiled");
            return NULL;
        }
        PyObject *self = CPyDef_words_____mypyc__Word_setup((PyObject*)type);
        if (self == NULL)
            return NULL;
        PyObject *ret = CPyPy_words___Word_____init__(self, args, kwds);
        if (ret == NULL)
            return NULL;
        return self;
    }
    
    static int
    words___Word_traverse(tandem___words___WordObject *self, visitproc visit, void *arg)
    {
        Py_VISIT(self->_data);
        if (CPyTagged_CheckLong(self->_alphabet_size)) {
            Py_VISIT(CPyTagged_LongAsObject(self->_alphabet_size));
        }
        if (CPyTagged_CheckLong(self->__hash)) {
            Py_VISIT(CPyTagged_LongAsObject(self->__hash));
        }
        return 0;
    }
    
    static int
    words___Word_clear(tandem___words___WordObject *self)
    {
        Py_CLEAR(self->_data);
        if (CPyTagged_CheckLong(self->_alphabet_size)) {
            CPyTagged __tmp = self->_alphabet_size;
            self->_alphabet_size = CPY_INT_TAG;
            Py_XDECREF(CPyTagged_LongAsObject(__tmp));
        }
        if (CPyTagged_CheckLong(self->__hash)) {
            CPyTagged __tmp = self->__hash;
            self->__hash = CPY_INT_TAG;
            Py_XDECREF(CPyTagged_LongAsObject(__tmp));
        }
        return 0;
    }
    
    static void
    words___Word_dealloc(tandem___words___WordObject *self)
    {
        PyObject_GC_UnTrack(self);
        CPy_TRASHCAN_BEGIN(self, words___Word_dealloc)
        words___Word_clear(self);
        Py_TYPE(self)->tp_free((PyObject *)self);
        CPy_TRASHCAN_END(self)
        done: ;
    }
    
    static CPyVTableItem words___Word_vtable[22];
    static bool
    CPyDef_words___Word_trait_vtable_setup(void)
    {
        CPyVTableItem words___Word_vtable_scratch[] = {
            (CPyVTableItem)CPyDef_words___Word_____init__,
            (CPyVTableItem)CPyDef_words___Word___key,
            (CPyVTableItem)CPyDef_words___Word_____hash__,
            (CPyVTableItem)CPyDef_words___Word_____eq__,
            (CPyVTableItem)CPyDef_words___Word_____lt__,
            (CPyVTableItem)CPyDef_words___Word_____len__,
            (CPyVTableItem)CPyDef_words___Word_____getitem__,
            (CPyVTableItem)CPyDef_words___Word_____repr__,
            (CPyVTableItem)CPyDef_words___Word_____str__,
            (CPyVTableItem)CPyDef_words___Word___is_square_free,
            (CPyVTableItem)CPyDef_words___Word___is_root,
            (CPyVTableItem)CPyDef_words___Word___tandem_repeats,
            (CPyVTableItem)CPyDef_words___Word___deduplicate,
            (CPyVTableItem)CPyDef_words___Word___all_deduplications,
            (CPyVTableItem)CPyDef_words___Word___duplicate,
            (CPyVTableItem)CPyDef_words___Word___all_duplications,
            (CPyVTableItem)CPyDef_words___Word___N_k,
            (CPyVTableItem)CPyDef_words___Word___best_kmer_lower_bound,
            (CPyVTableItem)CPyDef_words___Word___pattern,
            (CPyVTableItem)CPyDef_words___Word___all_words,
            (CPyVTableItem)CPyDef_words___Word___all_square_free,
            (CPyVTableItem)CPyDef_words___Word_____ne__,
        };
        memcpy(words___Word_vtable, words___Word_vtable_scratch, sizeof(words___Word_vtable));
        return 1;
    }
    
    static bool
    CPyDef_words___Word_coroutine_setup(PyObject *type)
    {
        return 1;
    }
    
    static PyObject *
    words___Word_get_data(tandem___words___WordObject *self, void *closure);
    static int
    words___Word_set_data(tandem___words___WordObject *self, PyObject *value, void *closure);
    static PyObject *
    words___Word_get_alphabet_size(tandem___words___WordObject *self, void *closure);
    static int
    words___Word_set_alphabet_size(tandem___words___WordObject *self, PyObject *value, void *closure);
    static PyObject *
    words___Word_get__hash(tandem___words___WordObject *self, void *closure);
    static int
    words___Word_set__hash(tandem___words___WordObject *self, PyObject *value, void *closure);
    static PyObject *
    words___Word_get_key(tandem___words___WordObject *self, void *closure);
    static PyObject *
    words___Word_get_is_square_free(tandem___words___WordObject *self, void *closure);
    static PyObject *
    words___Word_get_is_root(tandem___words___WordObject *self, void *closure);
    static PyObject *
    words___Word_get_pattern(tandem___words___WordObject *self, void *closure);
    
    static PyGetSetDef words___Word_getseters[] = {
        {"data",
         (getter)words___Word_get_data, (setter)words___Word_set_data,
         NULL, NULL},
        {"alphabet_size",
         (getter)words___Word_get_alphabet_size, (setter)words___Word_set_alphabet_size,
         NULL, NULL},
        {"_hash",
         (getter)words___Word_get__hash, (setter)words___Word_set__hash,
         NULL, NULL},
        {"key",
         (getter)words___Word_get_key,
        NULL, NULL, NULL},
        {"is_square_free",
         (getter)words___Word_get_is_square_free,
        NULL, NULL, NULL},
        {"is_root",
         (getter)words___Word_get_is_root,
        NULL, NULL, NULL},
        {"pattern",
         (getter)words___Word_get_pattern,
        NULL, NULL, NULL},
        {NULL}  /* Sentinel */
    };
    
    static PyMethodDef words___Word_methods[] = {
        {"__internal_mypyc_setup", (PyCFunction)CPyDef_words_____mypyc__Word_setup, METH_O, NULL},
        {"__init__",
         (PyCFunction)CPyPy_words___Word_____init__,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__init__($self, data, alphabet_size=None)\n--\n\n")},
        {"__hash__",
         (PyCFunction)CPyPy_words___Word_____hash__,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__hash__($self)\n--\n\n")},
        {"__eq__",
         (PyCFunction)CPyPy_words___Word_____eq__,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__eq__($self, other, /)\n--\n\n")},
        {"__lt__",
         (PyCFunction)CPyPy_words___Word_____lt__,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__lt__($self, other, /)\n--\n\n")},
        {"__len__",
         (PyCFunction)CPyPy_words___Word_____len__,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__len__($self, /)\n--\n\n")},
        {"__getitem__",
         (PyCFunction)CPyPy_words___Word_____getitem__,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__getitem__($self, key, /)\n--\n\n")},
        {"__repr__",
         (PyCFunction)CPyPy_words___Word_____repr__,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__repr__($self, /)\n--\n\n")},
        {"__str__",
         (PyCFunction)CPyPy_words___Word_____str__,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__str__($self, /)\n--\n\n")},
        {"tandem_repeats",
         (PyCFunction)CPyPy_words___Word___tandem_repeats,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("tandem_repeats($self)\n--\n\n")},
        {"deduplicate",
         (PyCFunction)CPyPy_words___Word___deduplicate,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("deduplicate($self, i, p)\n--\n\n")},
        {"all_deduplications",
         (PyCFunction)CPyPy_words___Word___all_deduplications,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("all_deduplications($self)\n--\n\n")},
        {"duplicate",
         (PyCFunction)CPyPy_words___Word___duplicate,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("duplicate($self, i, p)\n--\n\n")},
        {"all_duplications",
         (PyCFunction)CPyPy_words___Word___all_duplications,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("all_duplications($self, max_len=None)\n--\n\n")},
        {"N_k",
         (PyCFunction)CPyPy_words___Word___N_k,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("N_k($self, k)\n--\n\n")},
        {"best_kmer_lower_bound",
         (PyCFunction)CPyPy_words___Word___best_kmer_lower_bound,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("best_kmer_lower_bound($self)\n--\n\n")},
        {"all_words",
         (PyCFunction)CPyPy_words___Word___all_words,
         METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("all_words(n, k)\n--\n\n")},
        {"all_square_free",
         (PyCFunction)CPyPy_words___Word___all_square_free,
         METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("all_square_free(n, k)\n--\n\n")},
        {"__ne__",
         (PyCFunction)CPyPy_words___Word_____ne__,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__ne__($rhs)\n--\n\n")},
        {"__setstate__", (PyCFunction)CPyPickle_SetState, METH_O, NULL},
        {"__getstate__", (PyCFunction)CPyPickle_GetState, METH_NOARGS, NULL},
        {NULL}  /* Sentinel */
    };
    
    static PyTypeObject CPyType_words___Word_template_ = {
        PyVarObject_HEAD_INIT(NULL, 0)
        .tp_name = "Word",
        .tp_new = words___Word_new,
        .tp_dealloc = (destructor)words___Word_dealloc,
        .tp_traverse = (traverseproc)words___Word_traverse,
        .tp_clear = (inquiry)words___Word_clear,
        .tp_getset = words___Word_getseters,
        .tp_methods = words___Word_methods,
        .tp_hash = CPyDunder___hash__words___Word,
        .tp_init = words___Word_init,
        .tp_str = CPyDef_words___Word_____str__,
        .tp_repr = CPyDef_words___Word_____repr__,
        .tp_as_mapping = &words___Word_as_mapping,
        .tp_richcompare = CPyDunder__RichCompare_words___Word,
        .tp_basicsize = sizeof(tandem___words___WordObject),
        .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HEAPTYPE | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HAVE_GC,
        .tp_doc = PyDoc_STR("Word(data, alphabet_size=None)\n--\n\n"),
    };
    static PyTypeObject *CPyType_words___Word_template = &CPyType_words___Word_template_;
    
    PyObject *CPyDef_words_____mypyc__Word_setup(PyObject *cpy_r_type)
    {
        PyTypeObject *type = (PyTypeObject*)cpy_r_type;
        tandem___words___WordObject *self;
        self = (tandem___words___WordObject *)type->tp_alloc(type, 0);
        if (self == NULL)
            return NULL;
        self->vtable = words___Word_vtable;
        self->_alphabet_size = CPY_INT_TAG;
        self->__hash = CPY_INT_TAG;
        return (PyObject *)self;
    }
    
    PyObject *CPyDef_words___Word(PyObject *cpy_r_data, PyObject *cpy_r_alphabet_size)
    {
        PyObject *self = CPyDef_words_____mypyc__Word_setup((PyObject *)CPyType_words___Word);
        if (self == NULL)
            return NULL;
        char res = CPyDef_words___Word_____init__(self, cpy_r_data, cpy_r_alphabet_size);
        if (res == 2) {
            Py_DECREF(self);
            return NULL;
        }
        return self;
    }
    
    static PyObject *
    words___Word_get_data(tandem___words___WordObject *self, void *closure)
    {
        if (unlikely(self->_data == NULL)) {
            PyErr_SetString(PyExc_AttributeError,
                "attribute 'data' of 'Word' undefined");
            return NULL;
        }
        CPy_INCREF(self->_data);
        PyObject *retval = self->_data;
        return retval;
    }
    
    static int
    words___Word_set_data(tandem___words___WordObject *self, PyObject *value, void *closure)
    {
        if (value == NULL) {
            PyErr_SetString(PyExc_AttributeError,
                "'Word' object attribute 'data' cannot be deleted");
            return -1;
        }
        if (self->_data != NULL) {
            CPy_DECREF(self->_data);
        }
        PyObject * tmp;
        if (likely(PyTuple_Check(value)))
            tmp = value;
        else {
            CPy_TypeError("tuple", value); 
            tmp = NULL;
        }
        if (!tmp)
            return -1;
        CPy_INCREF(tmp);
        self->_data = tmp;
        return 0;
    }
    
    static PyObject *
    words___Word_get_alphabet_size(tandem___words___WordObject *self, void *closure)
    {
        if (unlikely(self->_alphabet_size == CPY_INT_TAG)) {
            PyErr_SetString(PyExc_AttributeError,
                "attribute 'alphabet_size' of 'Word' undefined");
            return NULL;
        }
        CPyTagged_INCREF(self->_alphabet_size);
        PyObject *retval = CPyTagged_StealAsObject(self->_alphabet_size);
        return retval;
    }
    
    static int
    words___Word_set_alphabet_size(tandem___words___WordObject *self, PyObject *value, void *closure)
    {
        if (value == NULL) {
            PyErr_SetString(PyExc_AttributeError,
                "'Word' object attribute 'alphabet_size' cannot be deleted");
            return -1;
        }
        if (self->_alphabet_size != CPY_INT_TAG) {
            CPyTagged_DECREF(self->_alphabet_size);
        }
        CPyTagged tmp;
        if (likely(PyLong_Check(value)))
            tmp = CPyTagged_FromObject(value);
        else {
            CPy_TypeError("int", value); return -1;
        }
        CPyTagged_INCREF(tmp);
        self->_alphabet_size = tmp;
        return 0;
    }
    
    static PyObject *
    words___Word_get__hash(tandem___words___WordObject *self, void *closure)
    {
        if (unlikely(self->__hash == CPY_INT_TAG)) {
            PyErr_SetString(PyExc_AttributeError,
                "attribute '_hash' of 'Word' undefined");
            return NULL;
        }
        CPyTagged_INCREF(self->__hash);
        PyObject *retval = CPyTagged_StealAsObject(self->__hash);
        return retval;
    }
    
    static int
    words___Word_set__hash(tandem___words___WordObject *self, PyObject *value, void *closure)
    {
        if (value == NULL) {
            PyErr_SetString(PyExc_AttributeError,
                "'Word' object attribute '_hash' cannot be deleted");
            return -1;
        }
        if (self->__hash != CPY_INT_TAG) {
            CPyTagged_DECREF(self->__hash);
        }
        CPyTagged tmp;
        if (likely(PyLong_Check(value)))
            tmp = CPyTagged_FromObject(value);
        else {
            CPy_TypeError("int", value); return -1;
        }
        CPyTagged_INCREF(tmp);
        self->__hash = tmp;
        return 0;
    }
    
    static PyObject *
    words___Word_get_key(tandem___words___WordObject *self, void *closure)
    {
        return CPyDef_words___Word___key((PyObject *) self);
    }
    
    static PyObject *
    words___Word_get_is_square_free(tandem___words___WordObject *self, void *closure)
    {
        char retval = CPyDef_words___Word___is_square_free((PyObject *) self);
        if (retval == 2) {
            return NULL;
        }
        PyObject *retbox = retval ? Py_True : Py_False;
        CPy_INCREF(retbox);
        return retbox;
    }
    
    static PyObject *
    words___Word_get_is_root(tandem___words___WordObject *self, void *closure)
    {
        char retval = CPyDef_words___Word___is_root((PyObject *) self);
        if (retval == 2) {
            return NULL;
        }
        PyObject *retbox = retval ? Py_True : Py_False;
        CPy_INCREF(retbox);
        return retbox;
    }
    
    static PyObject *
    words___Word_get_pattern(tandem___words___WordObject *self, void *closure)
    {
        return CPyDef_words___Word___pattern((PyObject *) self);
    }
    
    PyObject *CPyDef_words_____mypyc__all_words_Word_env_setup(PyObject *cpy_r_type);
    PyObject *CPyDef_words___all_words_Word_env(void);
    
    static PyObject *
    words___all_words_Word_env_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
    {
        if (type != CPyType_words___all_words_Word_env) {
            PyErr_SetString(PyExc_TypeError, "interpreted classes cannot inherit from compiled");
            return NULL;
        }
        PyObject *self = CPyDef_words_____mypyc__all_words_Word_env_setup((PyObject*)type);
        if (self == NULL)
            return NULL;
        return self;
    }
    
    static int
    words___all_words_Word_env_traverse(tandem___words___all_words_Word_envObject *self, visitproc visit, void *arg)
    {
        Py_VISIT(self->___mypyc_self__);
        if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__n)) {
            Py_VISIT(CPyTagged_LongAsObject(self->___mypyc_generator_attribute__n));
        }
        if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__k)) {
            Py_VISIT(CPyTagged_LongAsObject(self->___mypyc_generator_attribute__k));
        }
        Py_VISIT(self->_type);
        Py_VISIT(self->_value);
        Py_VISIT(self->_traceback);
        Py_VISIT(self->_arg);
        Py_VISIT(self->___mypyc_temp__0);
        Py_VISIT(self->___mypyc_temp__1);
        Py_VISIT(self->___mypyc_generator_attribute__w);
        return 0;
    }
    
    static int
    words___all_words_Word_env_clear(tandem___words___all_words_Word_envObject *self)
    {
        Py_CLEAR(self->___mypyc_self__);
        if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__n)) {
            CPyTagged __tmp = self->___mypyc_generator_attribute__n;
            self->___mypyc_generator_attribute__n = CPY_INT_TAG;
            Py_XDECREF(CPyTagged_LongAsObject(__tmp));
        }
        if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__k)) {
            CPyTagged __tmp = self->___mypyc_generator_attribute__k;
            self->___mypyc_generator_attribute__k = CPY_INT_TAG;
            Py_XDECREF(CPyTagged_LongAsObject(__tmp));
        }
        Py_CLEAR(self->_type);
        Py_CLEAR(self->_value);
        Py_CLEAR(self->_traceback);
        Py_CLEAR(self->_arg);
        Py_CLEAR(self->___mypyc_temp__0);
        Py_CLEAR(self->___mypyc_temp__1);
        Py_CLEAR(self->___mypyc_generator_attribute__w);
        return 0;
    }
    
    static void
    words___all_words_Word_env_dealloc(tandem___words___all_words_Word_envObject *self)
    {
        PyObject_GC_UnTrack(self);
        if (words___all_words_Word_env_free_instance == NULL) {
            words___all_words_Word_env_free_instance = self;
            Py_CLEAR(self->___mypyc_self__);
            if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__n)) {
                CPyTagged __tmp = self->___mypyc_generator_attribute__n;
                self->___mypyc_generator_attribute__n = CPY_INT_TAG;
                Py_XDECREF(CPyTagged_LongAsObject(__tmp));
            } else {
                self->___mypyc_generator_attribute__n = CPY_INT_TAG;
            }
            if (CPyTagged_CheckLong(self->___mypyc_generator_attribute__k)) {
                CPyTagged __tmp = self->___mypyc_generator_attribute__k;
                self->___mypyc_generator_attribute__k = CPY_INT_TAG;
                Py_XDECREF(CPyTagged_LongAsObject(__tmp));
            } else {
                self->___mypyc_generator_attribute__k = CPY_INT_TAG;
            }
            Py_CLEAR(self->_type);
            Py_CLEAR(self->_value);
            Py_CLEAR(self->_traceback);
            Py_CLEAR(self->_arg);
            self->_stop_iter_ptr = NULL;
            self->___mypyc_next_label__ = -113;
            Py_CLEAR(self->___mypyc_temp__0);
            Py_CLEAR(self->___mypyc_temp__1);
            Py_CLEAR(self->___mypyc_generator_attribute__w);
            return;
        }
        CPy_TRASHCAN_BEGIN(self, words___all_words_Word_env_dealloc)
        words___all_words_Word_env_clear(self);
        Py_TYPE(self)->tp_free((PyObject *)self);
        CPy_TRASHCAN_END(self)
        done: ;
    }
    
    static CPyVTableItem words___all_words_Word_env_vtable[1];
    static bool
    CPyDef_words___all_words_Word_env_trait_vtable_setup(void)
    {
        CPyVTableItem words___all_words_Word_env_vtable_scratch[] = {
            NULL
        };
        memcpy(words___all_words_Word_env_vtable, words___all_words_Word_env_vtable_scratch, sizeof(words___all_words_Word_env_vtable));
        return 1;
    }
    
    static bool
    CPyDef_words___all_words_Word_env_coroutine_setup(PyObject *type)
    {
        return 1;
    }
    
    static PyMethodDef words___all_words_Word_env_methods[] = {
        {"__internal_mypyc_setup", (PyCFunction)CPyDef_words_____mypyc__all_words_Word_env_setup, METH_O, NULL},
        {"__setstate__", (PyCFunction)CPyPickle_SetState, METH_O, NULL},
        {"__getstate__", (PyCFunction)CPyPickle_GetState, METH_NOARGS, NULL},
        {NULL}  /* Sentinel */
    };
    
    static PyTypeObject CPyType_words___all_words_Word_env_template_ = {
        PyVarObject_HEAD_INIT(NULL, 0)
        .tp_name = "all_words_Word_env",
        .tp_new = words___all_words_Word_env_new,
        .tp_dealloc = (destructor)words___all_words_Word_env_dealloc,
        .tp_traverse = (traverseproc)words___all_words_Word_env_traverse,
        .tp_clear = (inquiry)words___all_words_Word_env_clear,
        .tp_methods = words___all_words_Word_env_methods,
        .tp_basicsize = sizeof(tandem___words___all_words_Word_envObject),
        .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HEAPTYPE | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HAVE_GC,
        .tp_doc = PyDoc_STR("all_words_Word_env()\n--\n\n"),
    };
    static PyTypeObject *CPyType_words___all_words_Word_env_template = &CPyType_words___all_words_Word_env_template_;
    
    PyObject *CPyDef_words_____mypyc__all_words_Word_env_setup(PyObject *cpy_r_type)
    {
        PyTypeObject *type = (PyTypeObject*)cpy_r_type;
        tandem___words___all_words_Word_envObject *self;
        if (words___all_words_Word_env_free_instance != NULL) {
            self = words___all_words_Word_env_free_instance;
            words___all_words_Word_env_free_instance = NULL;
            Py_SET_REFCNT(self, 1);
            PyObject_GC_Track(self);
            return (PyObject *)self;
        }
        self = (tandem___words___all_words_Word_envObject *)type->tp_alloc(type, 0);
        if (self == NULL)
            return NULL;
        self->vtable = words___all_words_Word_env_vtable;
        self->___mypyc_generator_attribute__n = CPY_INT_TAG;
        self->___mypyc_generator_attribute__k = CPY_INT_TAG;
        self->___mypyc_next_label__ = -113;
        return (PyObject *)self;
    }
    
    PyObject *CPyDef_words___all_words_Word_env(void)
    {
        PyObject *self = CPyDef_words_____mypyc__all_words_Word_env_setup((PyObject *)CPyType_words___all_words_Word_env);
        if (self == NULL)
            return NULL;
        return self;
    }
    
    
    PyObject *CPyDef_words_____mypyc__all_words_Word_gen_setup(PyObject *cpy_r_type);
    PyObject *CPyDef_words___all_words_Word_gen(void);
    
    static PyObject *
    words___all_words_Word_gen_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
    {
        if (type != CPyType_words___all_words_Word_gen) {
            PyErr_SetString(PyExc_TypeError, "interpreted classes cannot inherit from compiled");
            return NULL;
        }
        PyObject *self = CPyDef_words_____mypyc__all_words_Word_gen_setup((PyObject*)type);
        if (self == NULL)
            return NULL;
        return self;
    }
    
    static int
    words___all_words_Word_gen_traverse(tandem___words___all_words_Word_genObject *self, visitproc visit, void *arg)
    {
        Py_VISIT(self->___mypyc_env__);
        return 0;
    }
    
    static int
    words___all_words_Word_gen_clear(tandem___words___all_words_Word_genObject *self)
    {
        Py_CLEAR(self->___mypyc_env__);
        return 0;
    }
    
    static void
    words___all_words_Word_gen_dealloc(tandem___words___all_words_Word_genObject *self)
    {
        PyObject_GC_UnTrack(self);
        if (words___all_words_Word_gen_free_instance == NULL) {
            words___all_words_Word_gen_free_instance = self;
            Py_CLEAR(self->___mypyc_env__);
            return;
        }
        CPy_TRASHCAN_BEGIN(self, words___all_words_Word_gen_dealloc)
        words___all_words_Word_gen_clear(self);
        Py_TYPE(self)->tp_free((PyObject *)self);
        CPy_TRASHCAN_END(self)
        done: ;
    }
    
    static CPyVTableItem words___all_words_Word_gen_vtable[6];
    static bool
    CPyDef_words___all_words_Word_gen_trait_vtable_setup(void)
    {
        CPyVTableItem words___all_words_Word_gen_vtable_scratch[] = {
            (CPyVTableItem)CPyDef_words___all_words_Word_gen_____mypyc_generator_helper__,
            (CPyVTableItem)CPyDef_words___all_words_Word_gen_____next__,
            (CPyVTableItem)CPyDef_words___all_words_Word_gen___send,
            (CPyVTableItem)CPyDef_words___all_words_Word_gen_____iter__,
            (CPyVTableItem)CPyDef_words___all_words_Word_gen___throw,
            (CPyVTableItem)CPyDef_words___all_words_Word_gen___close,
        };
        memcpy(words___all_words_Word_gen_vtable, words___all_words_Word_gen_vtable_scratch, sizeof(words___all_words_Word_gen_vtable));
        return 1;
    }
    
    static bool
    CPyDef_words___all_words_Word_gen_coroutine_setup(PyObject *type)
    {
        return 1;
    }
    
    static PyMethodDef words___all_words_Word_gen_methods[] = {
        {"__internal_mypyc_setup", (PyCFunction)CPyDef_words_____mypyc__all_words_Word_gen_setup, METH_O, NULL},
        {"__next__",
         (PyCFunction)CPyPy_words___all_words_Word_gen_____next__,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__next__()\n--\n\n")},
        {"send",
         (PyCFunction)CPyPy_words___all_words_Word_gen___send,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("send($arg)\n--\n\n")},
        {"__iter__",
         (PyCFunction)CPyPy_words___all_words_Word_gen_____iter__,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__iter__()\n--\n\n")},
        {"throw",
         (PyCFunction)CPyPy_words___all_words_Word_gen___throw,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR(NULL)},
        {"close",
         (PyCFunction)CPyPy_words___all_words_Word_gen___close,
         METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("close()\n--\n\n")},
        {"__setstate__", (PyCFunction)CPyPickle_SetState, METH_O, NULL},
        {"__getstate__", (PyCFunction)CPyPickle_GetState, METH_NOARGS, NULL},
        {NULL}  /* Sentinel */
    };
    
    static PyTypeObject CPyType_words___all_words_Word_gen_template_ = {
        PyVarObject_HEAD_INIT(NULL, 0)
        .tp_name = "all_words_Word_gen",
        .tp_new = words___all_words_Word_gen_new,
        .tp_dealloc = (destructor)words___all_words_Word_gen_dealloc,
        .tp_traverse = (traverseproc)words___all_words_Word_gen_traverse,
        .tp_clear = (inquiry)words___all_words_Word_gen_clear,
        .tp_methods = words___all_words_Word_gen_methods,
        .tp_iter = CPyDef_words___all_words_Word_gen_____iter__,
        .tp_iternext = CPyDef_words___all_words_Word_gen_____next__,
        .tp_basicsize = sizeof(tandem___words___all_words_Word_genObject),
        .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HEAPTYPE | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HAVE_GC,
        .tp_doc = PyDoc_STR("all_words_Word_gen()\n--\n\n"),
    };
    static PyTypeObject *CPyType_words___all_words_Word_gen_template = &CPyType_words___all_words_Word_gen_template_;
    
    PyObject *CPyDef_words_____mypyc__all_words_Word_gen_setup(PyObject *cpy_r_type)
    {
        PyTypeObject *type = (PyTypeObject*)cpy_r_type;
        tandem___words___all_words_Word_genObject *self;
        if (words___all_words_Word_gen_free_instance != NULL) {
            self = words___all_words_Word_gen_free_instance;
            words___all_words_Word_gen_free_instance = NULL;
            Py_SET_REFCNT(self, 1);
            PyObject_GC_Track(self);
            return (PyObject *)self;
        }
        self = (tandem___words___all_words_Word_genObject *)type->tp_alloc(type, 0);
        if (self == NULL)
            return NULL;
        self->vtable = words___all_words_Word_gen_vtable;
        return (PyObject *)self;
    }
    
    PyObject *CPyDef_words___all_words_Word_gen(void)
    {
        PyObject *self = CPyDef_words_____mypyc__all_words_Word_gen_setup((PyObject *)CPyType_words___all_words_Word_gen);
        if (self == NULL)
            return NULL;
        return self;
    }
    
    static PyMethodDef wordsmodule_methods[] = {
        {NULL, NULL, 0, NULL}
    };
    
    int CPyExec_tandem___words(PyObject *module)
    {
        intern_strings();
        PyObject* modname = NULL;
        modname = PyObject_GetAttrString((PyObject *)CPyModule_tandem___words__internal, "__name__");
        CPyStatic_words___globals = PyModule_GetDict(CPyModule_tandem___words__internal);
        if (unlikely(CPyStatic_words___globals == NULL))
            goto fail;
        CPyType_words___all_words_Word_env = (PyTypeObject *)CPyType_FromTemplate((PyObject *)CPyType_words___all_words_Word_env_template, NULL, modname);
        if (unlikely(!CPyType_words___all_words_Word_env))
            goto fail;
        CPyDef_words___all_words_Word_env_trait_vtable_setup();
        CPyType_words___all_words_Word_gen = (PyTypeObject *)CPyType_FromTemplate((PyObject *)CPyType_words___all_words_Word_gen_template, NULL, modname);
        if (unlikely(!CPyType_words___all_words_Word_gen))
            goto fail;
        CPyDef_words___all_words_Word_gen_trait_vtable_setup();
        if (CPyGlobalsInit() < 0)
            goto fail;
        char result = CPyDef_words_____top_level__();
        if (result == 2)
            goto fail;
        Py_DECREF(modname);
        return 0;
        fail:
        Py_CLEAR(CPyModule_tandem___words__internal);
        Py_CLEAR(modname);
        Py_CLEAR(CPyType_words___Word);
        Py_CLEAR(CPyType_words___all_words_Word_env);
        Py_CLEAR(CPyType_words___all_words_Word_gen);
        return -1;
    }
    static struct PyModuleDef wordsmodule = {
        PyModuleDef_HEAD_INIT,
        "tandem.words",
        NULL, /* docstring */
        0,       /* size of per-interpreter state of the module */
        wordsmodule_methods,
        NULL,
    };
    
    PyObject *CPyInitOnly_tandem___words(void)
    {
        if (CPyModule_tandem___words__internal) {
            Py_INCREF(CPyModule_tandem___words__internal);
            return CPyModule_tandem___words__internal;
        }
        CPyModule_tandem___words__internal = PyModule_Create(&wordsmodule);
        return CPyModule_tandem___words__internal;
    }
    
    PyObject *CPyInit_tandem___words(void)
    {
        PyObject* modname = NULL;
        if (CPyModule_tandem___words__internal) {
            Py_INCREF(CPyModule_tandem___words__internal);
            return CPyModule_tandem___words__internal;
        }
        CPyModule_tandem___words__internal = PyModule_Create(&wordsmodule);
        if (unlikely(CPyModule_tandem___words__internal == NULL))
            goto fail;
        modname = PyUnicode_FromString("tandem.words");
        if (modname == NULL) CPyError_OutOfMemory();
        if (PyObject_SetItem(PyImport_GetModuleDict(), modname, CPyModule_tandem___words__internal) < 0)
            goto fail;
        Py_CLEAR(modname);
        if (CPyExec_tandem___words(CPyModule_tandem___words__internal) != 0)
            goto fail;
        return CPyModule_tandem___words__internal;
        fail:
        {
                PyObject *exc_type, *exc_val, *exc_tb;
                PyErr_Fetch(&exc_type, &exc_val, &exc_tb);
                if (modname == NULL) {
                        modname = PyUnicode_FromString("tandem.words");
                        if (modname == NULL) CPyError_OutOfMemory();
                    }
                    PyObject_DelItem(PyImport_GetModuleDict(), modname);
                    PyErr_Clear();
                    Py_DECREF(modname);
                    Py_CLEAR(CPyModule_tandem___words__internal);
                    PyErr_Restore(exc_type, exc_val, exc_tb);
            }
            return NULL;
        }
        
char CPyDef_words___Word_____init__(PyObject *cpy_r_self, PyObject *cpy_r_data, PyObject *cpy_r_alphabet_size) {
    PyObject *cpy_r_r0;
    char cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    int64_t cpy_r_r4;
    char cpy_r_r5;
    int64_t cpy_r_r6;
    char cpy_r_r7;
    PyObject *cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    int64_t cpy_r_r11;
    PyObject *cpy_r_r12;
    int64_t cpy_r_r13;
    char cpy_r_r14;
    PyObject *cpy_r_r15;
    int64_t cpy_r_r16;
    char cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    CPyTagged cpy_r_r20;
    PyObject *cpy_r_r21;
    int64_t cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    int64_t cpy_r_r25;
    char cpy_r_r26;
    PyObject *cpy_r_r27;
    int64_t cpy_r_r28;
    char cpy_r_r29;
    PyObject *cpy_r_r30;
    int64_t cpy_r_r31;
    CPyTagged cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    CPyTagged cpy_r_r35;
    PyObject *cpy_r_r36;
    int64_t cpy_r_r37;
    PyObject *cpy_r_r38;
    PyObject *cpy_r_r39;
    char cpy_r_r40;
    CPyTagged cpy_r_r41;
    PyObject *cpy_r_r42;
    CPyPtr cpy_r_r43;
    int64_t cpy_r_r44;
    CPyTagged cpy_r_r45;
    char cpy_r_r46;
    PyObject *cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject **cpy_r_r52;
    PyObject *cpy_r_r53;
    CPyTagged cpy_r_r54;
    CPyTagged cpy_r_r55;
    CPyTagged cpy_r_r56;
    PyObject *cpy_r_r57;
    CPyTagged cpy_r_r58;
    char cpy_r_r59;
    if (cpy_r_alphabet_size != NULL) goto CPyL50;
    cpy_r_r0 = Py_None;
    cpy_r_alphabet_size = cpy_r_r0;
CPyL2: ;
    cpy_r_r1 = PyUnicode_Check(cpy_r_data);
    if (!cpy_r_r1) goto CPyL35;
    cpy_r_r2 = 1;
    CPy_INCREF(cpy_r_data);
    if (likely(PyUnicode_Check(cpy_r_data)))
        cpy_r_r3 = cpy_r_data;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "__init__", 40, CPyStatic_words___globals, "str", cpy_r_data);
        goto CPyL51;
    }
    cpy_r_r4 = CPyStr_Size_size_t(cpy_r_r3);
    cpy_r_r5 = cpy_r_r4 >= 0;
    if (unlikely(!cpy_r_r5)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 40, CPyStatic_words___globals);
        goto CPyL52;
    }
    cpy_r_r6 = 0;
CPyL6: ;
    cpy_r_r7 = cpy_r_r6 < cpy_r_r4;
    if (!cpy_r_r7) goto CPyL53;
    cpy_r_r8 = CPyStr_GetItemUnsafe(cpy_r_r3, cpy_r_r6);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 40, CPyStatic_words___globals);
        goto CPyL52;
    }
    cpy_r_r9 = CPyStr_IsDigit(cpy_r_r8);
    CPy_DECREF(cpy_r_r8);
    cpy_r_r10 = cpy_r_r9 ^ 1;
    if (cpy_r_r10) {
        goto CPyL54;
    } else
        goto CPyL10;
CPyL9: ;
    cpy_r_r2 = 0;
    goto CPyL11;
CPyL10: ;
    cpy_r_r11 = cpy_r_r6 + 1;
    cpy_r_r6 = cpy_r_r11;
    goto CPyL6;
CPyL11: ;
    if (!cpy_r_r2) goto CPyL23;
    CPy_INCREF(cpy_r_data);
    if (likely(PyUnicode_Check(cpy_r_data)))
        cpy_r_r12 = cpy_r_data;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "__init__", 41, CPyStatic_words___globals, "str", cpy_r_data);
        goto CPyL51;
    }
    cpy_r_r13 = CPyStr_Size_size_t(cpy_r_r12);
    cpy_r_r14 = cpy_r_r13 >= 0;
    if (unlikely(!cpy_r_r14)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 41, CPyStatic_words___globals);
        goto CPyL55;
    }
    cpy_r_r15 = PyTuple_New(cpy_r_r13);
    if (unlikely(cpy_r_r15 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 41, CPyStatic_words___globals);
        goto CPyL55;
    }
    cpy_r_r16 = 0;
CPyL16: ;
    cpy_r_r17 = cpy_r_r16 < cpy_r_r13;
    if (!cpy_r_r17) goto CPyL56;
    cpy_r_r18 = CPyStr_GetItemUnsafe(cpy_r_r12, cpy_r_r16);
    if (unlikely(cpy_r_r18 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 41, CPyStatic_words___globals);
        goto CPyL57;
    }
    cpy_r_r19 = CPyLong_FromStr(cpy_r_r18);
    CPy_DECREF(cpy_r_r18);
    if (unlikely(cpy_r_r19 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 41, CPyStatic_words___globals);
        goto CPyL57;
    }
    if (likely(PyLong_Check(cpy_r_r19)))
        cpy_r_r20 = CPyTagged_FromObject(cpy_r_r19);
    else {
        CPy_TypeError("int", cpy_r_r19); cpy_r_r20 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r19);
    if (unlikely(cpy_r_r20 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 41, CPyStatic_words___globals);
        goto CPyL57;
    }
    cpy_r_r21 = CPyTagged_StealAsObject(cpy_r_r20);
    CPySequenceTuple_SetItemUnsafe(cpy_r_r15, cpy_r_r16, cpy_r_r21);
    cpy_r_r22 = cpy_r_r16 + 1;
    cpy_r_r16 = cpy_r_r22;
    goto CPyL16;
CPyL22: ;
    ((tandem___words___WordObject *)cpy_r_self)->_data = cpy_r_r15;
    goto CPyL37;
CPyL23: ;
    cpy_r_r23 = PyDict_New();
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 43, CPyStatic_words___globals);
        goto CPyL51;
    }
    CPy_INCREF(cpy_r_data);
    if (likely(PyUnicode_Check(cpy_r_data)))
        cpy_r_r24 = cpy_r_data;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "__init__", 45, CPyStatic_words___globals, "str", cpy_r_data);
        goto CPyL58;
    }
    cpy_r_r25 = CPyStr_Size_size_t(cpy_r_r24);
    cpy_r_r26 = cpy_r_r25 >= 0;
    if (unlikely(!cpy_r_r26)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 44, CPyStatic_words___globals);
        goto CPyL59;
    }
    cpy_r_r27 = PyTuple_New(cpy_r_r25);
    if (unlikely(cpy_r_r27 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 44, CPyStatic_words___globals);
        goto CPyL59;
    }
    cpy_r_r28 = 0;
CPyL28: ;
    cpy_r_r29 = cpy_r_r28 < cpy_r_r25;
    if (!cpy_r_r29) goto CPyL60;
    cpy_r_r30 = CPyStr_GetItemUnsafe(cpy_r_r24, cpy_r_r28);
    if (unlikely(cpy_r_r30 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 44, CPyStatic_words___globals);
        goto CPyL61;
    }
    cpy_r_r31 = PyDict_Size(cpy_r_r23);
    cpy_r_r32 = cpy_r_r31 << 1;
    cpy_r_r33 = CPyTagged_StealAsObject(cpy_r_r32);
    cpy_r_r34 = CPyDict_SetDefault(cpy_r_r23, cpy_r_r30, cpy_r_r33);
    CPy_DECREF(cpy_r_r30);
    CPy_DECREF(cpy_r_r33);
    if (unlikely(cpy_r_r34 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 45, CPyStatic_words___globals);
        goto CPyL61;
    }
    if (likely(PyLong_Check(cpy_r_r34)))
        cpy_r_r35 = CPyTagged_FromObject(cpy_r_r34);
    else {
        CPy_TypeError("int", cpy_r_r34); cpy_r_r35 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r34);
    if (unlikely(cpy_r_r35 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 45, CPyStatic_words___globals);
        goto CPyL61;
    }
    cpy_r_r36 = CPyTagged_StealAsObject(cpy_r_r35);
    CPySequenceTuple_SetItemUnsafe(cpy_r_r27, cpy_r_r28, cpy_r_r36);
    cpy_r_r37 = cpy_r_r28 + 1;
    cpy_r_r28 = cpy_r_r37;
    goto CPyL28;
CPyL34: ;
    ((tandem___words___WordObject *)cpy_r_self)->_data = cpy_r_r27;
    goto CPyL37;
CPyL35: ;
    cpy_r_r38 = PySequence_Tuple(cpy_r_data);
    if (unlikely(cpy_r_r38 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 48, CPyStatic_words___globals);
        goto CPyL51;
    }
    ((tandem___words___WordObject *)cpy_r_self)->_data = cpy_r_r38;
CPyL37: ;
    cpy_r_r39 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r40 = cpy_r_alphabet_size != cpy_r_r39;
    if (!cpy_r_r40) goto CPyL62;
    if (likely(PyLong_Check(cpy_r_alphabet_size)))
        cpy_r_r41 = CPyTagged_FromObject(cpy_r_alphabet_size);
    else {
        CPy_TypeError("int", cpy_r_alphabet_size); cpy_r_r41 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_alphabet_size);
    if (unlikely(cpy_r_r41 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 51, CPyStatic_words___globals);
        goto CPyL49;
    }
    ((tandem___words___WordObject *)cpy_r_self)->_alphabet_size = cpy_r_r41;
    goto CPyL47;
CPyL40: ;
    cpy_r_r42 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r42);
    cpy_r_r43 = (CPyPtr)((CPyPtr)cpy_r_r42 + offsetof(PyVarObject, ob_size));
    cpy_r_r44 = *(int64_t *)cpy_r_r43;
    CPy_DECREF(cpy_r_r42);
    cpy_r_r45 = cpy_r_r44 << 1;
    cpy_r_r46 = cpy_r_r45 != 0;
    if (!cpy_r_r46) goto CPyL45;
    cpy_r_r47 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r47);
    cpy_r_r48 = CPyModule_builtins;
    cpy_r_r49 = CPyStatics[33]; /* 'max' */
    cpy_r_r50 = CPyObject_GetAttr(cpy_r_r48, cpy_r_r49);
    if (unlikely(cpy_r_r50 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 53, CPyStatic_words___globals);
        goto CPyL63;
    }
    PyObject *cpy_r_r51[1] = {cpy_r_r47};
    cpy_r_r52 = (PyObject **)&cpy_r_r51;
    cpy_r_r53 = PyObject_Vectorcall(cpy_r_r50, cpy_r_r52, 1, 0);
    CPy_DECREF(cpy_r_r50);
    if (unlikely(cpy_r_r53 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 53, CPyStatic_words___globals);
        goto CPyL63;
    }
    CPy_DECREF(cpy_r_r47);
    if (likely(PyLong_Check(cpy_r_r53)))
        cpy_r_r54 = CPyTagged_FromObject(cpy_r_r53);
    else {
        CPy_TypeError("int", cpy_r_r53); cpy_r_r54 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r53);
    if (unlikely(cpy_r_r54 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 53, CPyStatic_words___globals);
        goto CPyL49;
    }
    cpy_r_r55 = CPyTagged_Add(cpy_r_r54, 2);
    CPyTagged_DECREF(cpy_r_r54);
    cpy_r_r56 = cpy_r_r55;
    goto CPyL46;
CPyL45: ;
    cpy_r_r56 = 0;
CPyL46: ;
    ((tandem___words___WordObject *)cpy_r_self)->_alphabet_size = cpy_r_r56;
CPyL47: ;
    cpy_r_r57 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r57);
    cpy_r_r58 = CPyObject_Hash(cpy_r_r57);
    CPy_DECREF(cpy_r_r57);
    if (unlikely(cpy_r_r58 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "__init__", 55, CPyStatic_words___globals);
        goto CPyL49;
    }
    ((tandem___words___WordObject *)cpy_r_self)->__hash = cpy_r_r58;
    return 1;
CPyL49: ;
    cpy_r_r59 = 2;
    return cpy_r_r59;
CPyL50: ;
    CPy_INCREF(cpy_r_alphabet_size);
    goto CPyL2;
CPyL51: ;
    CPy_DecRef(cpy_r_alphabet_size);
    goto CPyL49;
CPyL52: ;
    CPy_DecRef(cpy_r_alphabet_size);
    CPy_DecRef(cpy_r_r3);
    goto CPyL49;
CPyL53: ;
    CPy_DECREF(cpy_r_r3);
    goto CPyL11;
CPyL54: ;
    CPy_DECREF(cpy_r_r3);
    goto CPyL9;
CPyL55: ;
    CPy_DecRef(cpy_r_alphabet_size);
    CPy_DecRef(cpy_r_r12);
    goto CPyL49;
CPyL56: ;
    CPy_DECREF(cpy_r_r12);
    goto CPyL22;
CPyL57: ;
    CPy_DecRef(cpy_r_alphabet_size);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r15);
    goto CPyL49;
CPyL58: ;
    CPy_DecRef(cpy_r_alphabet_size);
    CPy_DecRef(cpy_r_r23);
    goto CPyL49;
CPyL59: ;
    CPy_DecRef(cpy_r_alphabet_size);
    CPy_DecRef(cpy_r_r23);
    CPy_DecRef(cpy_r_r24);
    goto CPyL49;
CPyL60: ;
    CPy_DECREF(cpy_r_r23);
    CPy_DECREF(cpy_r_r24);
    goto CPyL34;
CPyL61: ;
    CPy_DecRef(cpy_r_alphabet_size);
    CPy_DecRef(cpy_r_r23);
    CPy_DecRef(cpy_r_r24);
    CPy_DecRef(cpy_r_r27);
    goto CPyL49;
CPyL62: ;
    CPy_DECREF(cpy_r_alphabet_size);
    goto CPyL40;
CPyL63: ;
    CPy_DecRef(cpy_r_r47);
    goto CPyL49;
}
        
        PyObject *CPyPy_words___Word_____init__(PyObject *self, PyObject *args, PyObject *kw) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {"data", "alphabet_size", 0};
            PyObject *obj_data;
            PyObject *obj_alphabet_size = NULL;
            if (!CPyArg_ParseTupleAndKeywords(args, kw, "O|O", "__init__", kwlist, &obj_data, &obj_alphabet_size)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            PyObject *arg_data = obj_data;
            PyObject *arg_alphabet_size;
            if (obj_alphabet_size == NULL) {
                arg_alphabet_size = NULL;
                goto __LL71;
            }
            if (PyLong_Check(obj_alphabet_size))
                arg_alphabet_size = obj_alphabet_size;
            else {
                arg_alphabet_size = NULL;
            }
            if (arg_alphabet_size != NULL) goto __LL71;
            if (obj_alphabet_size == Py_None)
                arg_alphabet_size = obj_alphabet_size;
            else {
                arg_alphabet_size = NULL;
            }
            if (arg_alphabet_size != NULL) goto __LL71;
            CPy_TypeError("int or None", obj_alphabet_size); 
            goto fail;
__LL71: ;
            char retval = CPyDef_words___Word_____init__(arg_self, arg_data, arg_alphabet_size);
            if (retval == 2) {
                return NULL;
            }
            PyObject *retbox = Py_None;
            CPy_INCREF(retbox);
            return retbox;
fail: ;
            CPy_AddTraceback("tandem/words.py", "__init__", 38, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word___key(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    cpy_r_r0 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r0);
    return cpy_r_r0;
}
        
        PyObject *CPyPy_words___Word___key(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":key", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            PyObject *retval = CPyDef_words___Word___key(arg_self);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "key", 62, CPyStatic_words___globals);
            return NULL;
        }
        
CPyTagged CPyDef_words___Word_____hash__(PyObject *cpy_r_self) {
    CPyTagged cpy_r_r0;
    cpy_r_r0 = ((tandem___words___WordObject *)cpy_r_self)->__hash;
    CPyTagged_INCREF(cpy_r_r0);
    return cpy_r_r0;
}
        
        PyObject *CPyPy_words___Word_____hash__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":__hash__", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            CPyTagged retval = CPyDef_words___Word_____hash__(arg_self);
            if (retval == CPY_INT_TAG) {
                return NULL;
            }
            PyObject *retbox = CPyTagged_StealAsObject(retval);
            return retbox;
fail: ;
            CPy_AddTraceback("tandem/words.py", "__hash__", 66, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word_____eq__(PyObject *cpy_r_self, PyObject *cpy_r_other) {
    PyObject *cpy_r_r0;
    CPyPtr cpy_r_r1;
    PyObject *cpy_r_r2;
    char cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    CPyTagged cpy_r_r11;
    PyObject *cpy_r_r12;
    CPyTagged cpy_r_r13;
    int64_t cpy_r_r14;
    char cpy_r_r15;
    char cpy_r_r16;
    char cpy_r_r17;
    char cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    cpy_r_r0 = (PyObject *)CPyType_words___Word;
    cpy_r_r1 = (CPyPtr)((CPyPtr)cpy_r_other + offsetof(PyObject, ob_type));
    cpy_r_r2 = *(PyObject * *)cpy_r_r1;
    cpy_r_r3 = cpy_r_r2 == cpy_r_r0;
    if (cpy_r_r3) goto CPyL2;
    cpy_r_r4 = (PyObject *)&_Py_NotImplementedStruct;
    CPy_INCREF(cpy_r_r4);
    return cpy_r_r4;
CPyL2: ;
    cpy_r_r5 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r5);
    if (likely(Py_TYPE(cpy_r_other) == CPyType_words___Word))
        cpy_r_r6 = cpy_r_other;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "__eq__", 72, CPyStatic_words___globals, "tandem.words.Word", cpy_r_other);
        goto CPyL14;
    }
    cpy_r_r7 = ((tandem___words___WordObject *)cpy_r_r6)->_data;
    CPy_INCREF(cpy_r_r7);
    cpy_r_r8 = PyObject_RichCompare(cpy_r_r5, cpy_r_r7, 2);
    CPy_DECREF(cpy_r_r5);
    CPy_DECREF(cpy_r_r7);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__eq__", 72, CPyStatic_words___globals);
        goto CPyL13;
    }
    if (unlikely(!PyBool_Check(cpy_r_r8))) {
        CPy_TypeError("bool", cpy_r_r8); cpy_r_r9 = 2;
    } else
        cpy_r_r9 = cpy_r_r8 == Py_True;
    CPy_DECREF(cpy_r_r8);
    if (unlikely(cpy_r_r9 == 2)) {
        CPy_AddTraceback("tandem/words.py", "__eq__", 72, CPyStatic_words___globals);
        goto CPyL13;
    }
    if (cpy_r_r9) goto CPyL7;
    cpy_r_r10 = cpy_r_r9;
    goto CPyL12;
CPyL7: ;
    cpy_r_r11 = ((tandem___words___WordObject *)cpy_r_self)->_alphabet_size;
    if (likely(Py_TYPE(cpy_r_other) == CPyType_words___Word))
        cpy_r_r12 = cpy_r_other;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "__eq__", 72, CPyStatic_words___globals, "tandem.words.Word", cpy_r_other);
        goto CPyL13;
    }
    cpy_r_r13 = ((tandem___words___WordObject *)cpy_r_r12)->_alphabet_size;
    cpy_r_r14 = cpy_r_r11 & 1;
    cpy_r_r15 = cpy_r_r14 != 0;
    if (!cpy_r_r15) goto CPyL10;
    cpy_r_r16 = CPyTagged_IsEq_(cpy_r_r11, cpy_r_r13);
    cpy_r_r17 = cpy_r_r16;
    goto CPyL11;
CPyL10: ;
    cpy_r_r18 = cpy_r_r11 == cpy_r_r13;
    cpy_r_r17 = cpy_r_r18;
CPyL11: ;
    cpy_r_r10 = cpy_r_r17;
CPyL12: ;
    cpy_r_r19 = cpy_r_r10 ? Py_True : Py_False;
    return cpy_r_r19;
CPyL13: ;
    cpy_r_r20 = NULL;
    return cpy_r_r20;
CPyL14: ;
    CPy_DecRef(cpy_r_r5);
    goto CPyL13;
}
        
        PyObject *CPyPy_words___Word_____eq__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {"other", 0};
            static CPyArg_Parser parser = {"O:__eq__", kwlist, 0};
            PyObject *obj_other;
            if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_other)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            PyObject *arg_other = obj_other;
            PyObject *retval = CPyDef_words___Word_____eq__(arg_self, arg_other);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "__eq__", 69, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word_____lt__(PyObject *cpy_r_self, PyObject *cpy_r_other) {
    PyObject *cpy_r_r0;
    CPyPtr cpy_r_r1;
    PyObject *cpy_r_r2;
    char cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    char cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    cpy_r_r0 = (PyObject *)CPyType_words___Word;
    cpy_r_r1 = (CPyPtr)((CPyPtr)cpy_r_other + offsetof(PyObject, ob_type));
    cpy_r_r2 = *(PyObject * *)cpy_r_r1;
    cpy_r_r3 = cpy_r_r2 == cpy_r_r0;
    if (cpy_r_r3) goto CPyL2;
    cpy_r_r4 = (PyObject *)&_Py_NotImplementedStruct;
    CPy_INCREF(cpy_r_r4);
    return cpy_r_r4;
CPyL2: ;
    cpy_r_r5 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r5);
    if (likely(Py_TYPE(cpy_r_other) == CPyType_words___Word))
        cpy_r_r6 = cpy_r_other;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "__lt__", 77, CPyStatic_words___globals, "tandem.words.Word", cpy_r_other);
        goto CPyL7;
    }
    cpy_r_r7 = ((tandem___words___WordObject *)cpy_r_r6)->_data;
    CPy_INCREF(cpy_r_r7);
    cpy_r_r8 = PyObject_RichCompare(cpy_r_r5, cpy_r_r7, 0);
    CPy_DECREF(cpy_r_r5);
    CPy_DECREF(cpy_r_r7);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__lt__", 77, CPyStatic_words___globals);
        goto CPyL6;
    }
    if (unlikely(!PyBool_Check(cpy_r_r8))) {
        CPy_TypeError("bool", cpy_r_r8); cpy_r_r9 = 2;
    } else
        cpy_r_r9 = cpy_r_r8 == Py_True;
    CPy_DECREF(cpy_r_r8);
    if (unlikely(cpy_r_r9 == 2)) {
        CPy_AddTraceback("tandem/words.py", "__lt__", 77, CPyStatic_words___globals);
        goto CPyL6;
    }
    cpy_r_r10 = cpy_r_r9 ? Py_True : Py_False;
    return cpy_r_r10;
CPyL6: ;
    cpy_r_r11 = NULL;
    return cpy_r_r11;
CPyL7: ;
    CPy_DecRef(cpy_r_r5);
    goto CPyL6;
}
        
        PyObject *CPyPy_words___Word_____lt__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {"other", 0};
            static CPyArg_Parser parser = {"O:__lt__", kwlist, 0};
            PyObject *obj_other;
            if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_other)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            PyObject *arg_other = obj_other;
            PyObject *retval = CPyDef_words___Word_____lt__(arg_self, arg_other);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "__lt__", 74, CPyStatic_words___globals);
            return NULL;
        }
        
CPyTagged CPyDef_words___Word_____len__(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    CPyPtr cpy_r_r1;
    int64_t cpy_r_r2;
    CPyTagged cpy_r_r3;
    cpy_r_r0 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r0);
    cpy_r_r1 = (CPyPtr)((CPyPtr)cpy_r_r0 + offsetof(PyVarObject, ob_size));
    cpy_r_r2 = *(int64_t *)cpy_r_r1;
    CPy_DECREF(cpy_r_r0);
    cpy_r_r3 = cpy_r_r2 << 1;
    return cpy_r_r3;
}
        
        PyObject *CPyPy_words___Word_____len__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":__len__", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            CPyTagged retval = CPyDef_words___Word_____len__(arg_self);
            if (retval == CPY_INT_TAG) {
                return NULL;
            }
            PyObject *retbox = CPyTagged_StealAsObject(retval);
            return retbox;
fail: ;
            CPy_AddTraceback("tandem/words.py", "__len__", 79, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word_____getitem__(PyObject *cpy_r_self, PyObject *cpy_r_key) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    int32_t cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    PyObject *cpy_r_r6;
    int32_t cpy_r_r7;
    char cpy_r_r8;
    char cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    CPyTagged cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    cpy_r_r0 = CPyModule_builtins;
    cpy_r_r1 = CPyStatics[34]; /* 'slice' */
    cpy_r_r2 = CPyObject_GetAttr(cpy_r_r0, cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__getitem__", 83, CPyStatic_words___globals);
        goto CPyL10;
    }
    cpy_r_r3 = PyObject_IsInstance(cpy_r_key, cpy_r_r2);
    CPy_DECREF(cpy_r_r2);
    cpy_r_r4 = cpy_r_r3 >= 0;
    if (unlikely(!cpy_r_r4)) {
        CPy_AddTraceback("tandem/words.py", "__getitem__", 83, CPyStatic_words___globals);
        goto CPyL10;
    }
    cpy_r_r5 = cpy_r_r3;
    cpy_r_r6 = PyLong_FromLong(cpy_r_r3);
    cpy_r_r7 = PyObject_IsTrue(cpy_r_r6);
    CPy_DECREF(cpy_r_r6);
    cpy_r_r8 = cpy_r_r7 >= 0;
    if (unlikely(!cpy_r_r8)) {
        CPy_AddTraceback("tandem/words.py", "__getitem__", 83, CPyStatic_words___globals);
        goto CPyL10;
    }
    cpy_r_r9 = cpy_r_r7;
    if (!cpy_r_r9) goto CPyL8;
    cpy_r_r10 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r10);
    cpy_r_r11 = PyObject_GetItem(cpy_r_r10, cpy_r_key);
    CPy_DECREF(cpy_r_r10);
    if (unlikely(cpy_r_r11 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__getitem__", 84, CPyStatic_words___globals);
        goto CPyL10;
    }
    cpy_r_r12 = ((tandem___words___WordObject *)cpy_r_self)->_alphabet_size;
    CPyTagged_INCREF(cpy_r_r12);
    cpy_r_r13 = CPyTagged_StealAsObject(cpy_r_r12);
    if (PyLong_Check(cpy_r_r13))
        cpy_r_r14 = cpy_r_r13;
    else {
        cpy_r_r14 = NULL;
    }
    if (cpy_r_r14 != NULL) goto __LL72;
    if (cpy_r_r13 == Py_None)
        cpy_r_r14 = cpy_r_r13;
    else {
        cpy_r_r14 = NULL;
    }
    if (cpy_r_r14 != NULL) goto __LL72;
    CPy_TypeErrorTraceback("tandem/words.py", "__getitem__", 84, CPyStatic_words___globals, "int or None", cpy_r_r13);
    goto CPyL11;
__LL72: ;
    cpy_r_r15 = CPyDef_words___Word(cpy_r_r11, cpy_r_r14);
    CPy_DECREF(cpy_r_r11);
    CPy_DECREF(cpy_r_r14);
    if (unlikely(cpy_r_r15 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__getitem__", 84, CPyStatic_words___globals);
        goto CPyL10;
    }
    return cpy_r_r15;
CPyL8: ;
    cpy_r_r16 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r16);
    cpy_r_r17 = PyObject_GetItem(cpy_r_r16, cpy_r_key);
    CPy_DECREF(cpy_r_r16);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__getitem__", 85, CPyStatic_words___globals);
        goto CPyL10;
    }
    return cpy_r_r17;
CPyL10: ;
    cpy_r_r18 = NULL;
    return cpy_r_r18;
CPyL11: ;
    CPy_DecRef(cpy_r_r11);
    goto CPyL10;
}
        
        PyObject *CPyPy_words___Word_____getitem__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {"key", 0};
            static CPyArg_Parser parser = {"O:__getitem__", kwlist, 0};
            PyObject *obj_key;
            if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_key)) {
                return NULL;
            }
            PyObject *arg_self = obj_self;
            PyObject *arg_key = obj_key;
            PyObject *retval = CPyDef_words___Word_____getitem__(arg_self, arg_key);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "__getitem__", 82, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word_____repr__(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    CPyTagged cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    cpy_r_r0 = CPyStatics[35]; /* 'Word(' */
    cpy_r_r1 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r1);
    cpy_r_r2 = PyObject_Str(cpy_r_r1);
    CPy_DECREF(cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__repr__", 88, CPyStatic_words___globals);
        goto CPyL4;
    }
    cpy_r_r3 = CPyStatics[36]; /* ', k=' */
    cpy_r_r4 = ((tandem___words___WordObject *)cpy_r_self)->_alphabet_size;
    CPyTagged_INCREF(cpy_r_r4);
    cpy_r_r5 = CPyTagged_Str(cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r4);
    if (unlikely(cpy_r_r5 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__repr__", 88, CPyStatic_words___globals);
        goto CPyL5;
    }
    cpy_r_r6 = CPyStatics[5]; /* ')' */
    cpy_r_r7 = CPyStr_Build(5, cpy_r_r0, cpy_r_r2, cpy_r_r3, cpy_r_r5, cpy_r_r6);
    CPy_DECREF(cpy_r_r2);
    CPy_DECREF(cpy_r_r5);
    if (unlikely(cpy_r_r7 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__repr__", 88, CPyStatic_words___globals);
        goto CPyL4;
    }
    return cpy_r_r7;
CPyL4: ;
    cpy_r_r8 = NULL;
    return cpy_r_r8;
CPyL5: ;
    CPy_DecRef(cpy_r_r2);
    goto CPyL4;
}
        
        PyObject *CPyPy_words___Word_____repr__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":__repr__", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            PyObject *retval = CPyDef_words___Word_____repr__(arg_self);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "__repr__", 87, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word_____str__(PyObject *cpy_r_self) {
    CPyTagged cpy_r_r0;
    int64_t cpy_r_r1;
    char cpy_r_r2;
    int64_t cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    char cpy_r_r6;
    char cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    CPyPtr cpy_r_r10;
    int64_t cpy_r_r11;
    PyObject *cpy_r_r12;
    int64_t cpy_r_r13;
    char cpy_r_r14;
    PyObject *cpy_r_r15;
    CPyTagged cpy_r_r16;
    PyObject *cpy_r_r17;
    int64_t cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    CPyPtr cpy_r_r22;
    int64_t cpy_r_r23;
    PyObject *cpy_r_r24;
    int64_t cpy_r_r25;
    char cpy_r_r26;
    PyObject *cpy_r_r27;
    CPyTagged cpy_r_r28;
    PyObject *cpy_r_r29;
    int64_t cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    cpy_r_r0 = ((tandem___words___WordObject *)cpy_r_self)->_alphabet_size;
    cpy_r_r1 = cpy_r_r0 & 1;
    cpy_r_r2 = cpy_r_r1 != 0;
    if (cpy_r_r2) goto CPyL2;
    cpy_r_r3 = 20 & 1;
    cpy_r_r4 = cpy_r_r3 != 0;
    if (!cpy_r_r4) goto CPyL3;
CPyL2: ;
    cpy_r_r5 = CPyTagged_IsLt_(20, cpy_r_r0);
    cpy_r_r6 = cpy_r_r5 ^ 1;
    if (cpy_r_r6) {
        goto CPyL4;
    } else
        goto CPyL13;
CPyL3: ;
    cpy_r_r7 = (Py_ssize_t)cpy_r_r0 <= (Py_ssize_t)20;
    if (!cpy_r_r7) goto CPyL13;
CPyL4: ;
    cpy_r_r8 = CPyStatics[6]; /* '' */
    cpy_r_r9 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r9);
    cpy_r_r10 = (CPyPtr)((CPyPtr)cpy_r_r9 + offsetof(PyVarObject, ob_size));
    cpy_r_r11 = *(int64_t *)cpy_r_r10;
    cpy_r_r12 = PyList_New(cpy_r_r11);
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__str__", 92, CPyStatic_words___globals);
        goto CPyL23;
    }
    cpy_r_r13 = 0;
CPyL6: ;
    cpy_r_r14 = cpy_r_r13 < cpy_r_r11;
    if (!cpy_r_r14) goto CPyL24;
    cpy_r_r15 = CPySequenceTuple_GetItemUnsafe(cpy_r_r9, cpy_r_r13);
    if (likely(PyLong_Check(cpy_r_r15)))
        cpy_r_r16 = CPyTagged_FromObject(cpy_r_r15);
    else {
        CPy_TypeError("int", cpy_r_r15); cpy_r_r16 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r15);
    if (unlikely(cpy_r_r16 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "__str__", 92, CPyStatic_words___globals);
        goto CPyL25;
    }
    cpy_r_r17 = CPyTagged_Str(cpy_r_r16);
    CPyTagged_DECREF(cpy_r_r16);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__str__", 92, CPyStatic_words___globals);
        goto CPyL25;
    }
    CPyList_SetItemUnsafe(cpy_r_r12, cpy_r_r13, cpy_r_r17);
    cpy_r_r18 = cpy_r_r13 + 1;
    cpy_r_r13 = cpy_r_r18;
    goto CPyL6;
CPyL11: ;
    cpy_r_r19 = PyUnicode_Join(cpy_r_r8, cpy_r_r12);
    CPy_DECREF_NO_IMM(cpy_r_r12);
    if (unlikely(cpy_r_r19 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__str__", 92, CPyStatic_words___globals);
        goto CPyL22;
    }
    return cpy_r_r19;
CPyL13: ;
    cpy_r_r20 = CPyStatics[37]; /* ',' */
    cpy_r_r21 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r21);
    cpy_r_r22 = (CPyPtr)((CPyPtr)cpy_r_r21 + offsetof(PyVarObject, ob_size));
    cpy_r_r23 = *(int64_t *)cpy_r_r22;
    cpy_r_r24 = PyList_New(cpy_r_r23);
    if (unlikely(cpy_r_r24 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__str__", 93, CPyStatic_words___globals);
        goto CPyL26;
    }
    cpy_r_r25 = 0;
CPyL15: ;
    cpy_r_r26 = cpy_r_r25 < cpy_r_r23;
    if (!cpy_r_r26) goto CPyL27;
    cpy_r_r27 = CPySequenceTuple_GetItemUnsafe(cpy_r_r21, cpy_r_r25);
    if (likely(PyLong_Check(cpy_r_r27)))
        cpy_r_r28 = CPyTagged_FromObject(cpy_r_r27);
    else {
        CPy_TypeError("int", cpy_r_r27); cpy_r_r28 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r27);
    if (unlikely(cpy_r_r28 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "__str__", 93, CPyStatic_words___globals);
        goto CPyL28;
    }
    cpy_r_r29 = CPyTagged_Str(cpy_r_r28);
    CPyTagged_DECREF(cpy_r_r28);
    if (unlikely(cpy_r_r29 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__str__", 93, CPyStatic_words___globals);
        goto CPyL28;
    }
    CPyList_SetItemUnsafe(cpy_r_r24, cpy_r_r25, cpy_r_r29);
    cpy_r_r30 = cpy_r_r25 + 1;
    cpy_r_r25 = cpy_r_r30;
    goto CPyL15;
CPyL20: ;
    cpy_r_r31 = PyUnicode_Join(cpy_r_r20, cpy_r_r24);
    CPy_DECREF_NO_IMM(cpy_r_r24);
    if (unlikely(cpy_r_r31 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "__str__", 93, CPyStatic_words___globals);
        goto CPyL22;
    }
    return cpy_r_r31;
CPyL22: ;
    cpy_r_r32 = NULL;
    return cpy_r_r32;
CPyL23: ;
    CPy_DecRef(cpy_r_r9);
    goto CPyL22;
CPyL24: ;
    CPy_DECREF(cpy_r_r9);
    goto CPyL11;
CPyL25: ;
    CPy_DecRef(cpy_r_r9);
    CPy_DecRef(cpy_r_r12);
    goto CPyL22;
CPyL26: ;
    CPy_DecRef(cpy_r_r21);
    goto CPyL22;
CPyL27: ;
    CPy_DECREF(cpy_r_r21);
    goto CPyL20;
CPyL28: ;
    CPy_DecRef(cpy_r_r21);
    CPy_DecRef(cpy_r_r24);
    goto CPyL22;
}
        
        PyObject *CPyPy_words___Word_____str__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":__str__", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            PyObject *retval = CPyDef_words___Word_____str__(arg_self);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "__str__", 90, CPyStatic_words___globals);
            return NULL;
        }
        
char CPyDef_words___Word___is_square_free(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    CPyPtr cpy_r_r2;
    int64_t cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_n;
    CPyTagged cpy_r_r5;
    CPyTagged cpy_r_r6;
    CPyTagged cpy_r_r7;
    CPyTagged cpy_r_p;
    int64_t cpy_r_r8;
    char cpy_r_r9;
    int64_t cpy_r_r10;
    char cpy_r_r11;
    char cpy_r_r12;
    char cpy_r_r13;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_r15;
    CPyTagged cpy_r_r16;
    CPyTagged cpy_r_r17;
    CPyTagged cpy_r_i;
    int64_t cpy_r_r18;
    char cpy_r_r19;
    int64_t cpy_r_r20;
    char cpy_r_r21;
    char cpy_r_r22;
    char cpy_r_r23;
    CPyTagged cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    CPyTagged cpy_r_r27;
    CPyTagged cpy_r_r28;
    CPyTagged cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    char cpy_r_r33;
    CPyTagged cpy_r_r34;
    CPyTagged cpy_r_r35;
    char cpy_r_r36;
    cpy_r_r0 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r0);
    cpy_r_r1 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r1);
    cpy_r_r2 = (CPyPtr)((CPyPtr)cpy_r_r1 + offsetof(PyVarObject, ob_size));
    cpy_r_r3 = *(int64_t *)cpy_r_r2;
    CPy_DECREF(cpy_r_r1);
    cpy_r_r4 = cpy_r_r3 << 1;
    cpy_r_n = cpy_r_r4;
    cpy_r_r5 = CPyTagged_Rshift(cpy_r_n, 2);
    if (unlikely(cpy_r_r5 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "is_square_free", 102, CPyStatic_words___globals);
        goto CPyL23;
    }
    cpy_r_r6 = CPyTagged_Add(cpy_r_r5, 2);
    CPyTagged_DECREF(cpy_r_r5);
    cpy_r_r7 = 2;
    CPyTagged_INCREF(cpy_r_r7);
    cpy_r_p = cpy_r_r7;
    CPyTagged_DECREF(cpy_r_p);
CPyL2: ;
    cpy_r_r8 = cpy_r_r7 & 1;
    cpy_r_r9 = cpy_r_r8 != 0;
    if (cpy_r_r9) goto CPyL4;
    cpy_r_r10 = cpy_r_r6 & 1;
    cpy_r_r11 = cpy_r_r10 != 0;
    if (!cpy_r_r11) goto CPyL5;
CPyL4: ;
    cpy_r_r12 = CPyTagged_IsLt_(cpy_r_r7, cpy_r_r6);
    if (cpy_r_r12) {
        goto CPyL6;
    } else
        goto CPyL24;
CPyL5: ;
    cpy_r_r13 = (Py_ssize_t)cpy_r_r7 < (Py_ssize_t)cpy_r_r6;
    if (!cpy_r_r13) goto CPyL24;
CPyL6: ;
    CPyTagged_INCREF(cpy_r_r7);
    cpy_r_p = cpy_r_r7;
    cpy_r_r14 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r15 = CPyTagged_Subtract(cpy_r_n, cpy_r_r14);
    CPyTagged_DECREF(cpy_r_r14);
    cpy_r_r16 = CPyTagged_Add(cpy_r_r15, 2);
    CPyTagged_DECREF(cpy_r_r15);
    cpy_r_r17 = 0;
    CPyTagged_INCREF(cpy_r_r17);
    cpy_r_i = cpy_r_r17;
    CPyTagged_DECREF(cpy_r_i);
CPyL7: ;
    cpy_r_r18 = cpy_r_r17 & 1;
    cpy_r_r19 = cpy_r_r18 != 0;
    if (cpy_r_r19) goto CPyL9;
    cpy_r_r20 = cpy_r_r16 & 1;
    cpy_r_r21 = cpy_r_r20 != 0;
    if (!cpy_r_r21) goto CPyL10;
CPyL9: ;
    cpy_r_r22 = CPyTagged_IsLt_(cpy_r_r17, cpy_r_r16);
    if (cpy_r_r22) {
        goto CPyL11;
    } else
        goto CPyL25;
CPyL10: ;
    cpy_r_r23 = (Py_ssize_t)cpy_r_r17 < (Py_ssize_t)cpy_r_r16;
    if (!cpy_r_r23) goto CPyL25;
CPyL11: ;
    CPyTagged_INCREF(cpy_r_r17);
    cpy_r_i = cpy_r_r17;
    cpy_r_r24 = CPyTagged_Add(cpy_r_i, cpy_r_p);
    cpy_r_r25 = CPySequenceTuple_GetSlice(cpy_r_r0, cpy_r_i, cpy_r_r24);
    CPyTagged_DECREF(cpy_r_r24);
    if (unlikely(cpy_r_r25 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "is_square_free", 104, CPyStatic_words___globals);
        goto CPyL26;
    }
    if (likely(PyTuple_Check(cpy_r_r25)))
        cpy_r_r26 = cpy_r_r25;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "is_square_free", 104, CPyStatic_words___globals, "tuple", cpy_r_r25);
        goto CPyL26;
    }
    cpy_r_r27 = CPyTagged_Add(cpy_r_i, cpy_r_p);
    cpy_r_r28 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r29 = CPyTagged_Add(cpy_r_i, cpy_r_r28);
    CPyTagged_DECREF(cpy_r_i);
    CPyTagged_DECREF(cpy_r_r28);
    cpy_r_r30 = CPySequenceTuple_GetSlice(cpy_r_r0, cpy_r_r27, cpy_r_r29);
    CPyTagged_DECREF(cpy_r_r27);
    CPyTagged_DECREF(cpy_r_r29);
    if (unlikely(cpy_r_r30 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "is_square_free", 104, CPyStatic_words___globals);
        goto CPyL27;
    }
    if (likely(PyTuple_Check(cpy_r_r30)))
        cpy_r_r31 = cpy_r_r30;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "is_square_free", 104, CPyStatic_words___globals, "tuple", cpy_r_r30);
        goto CPyL27;
    }
    cpy_r_r32 = PyObject_RichCompare(cpy_r_r26, cpy_r_r31, 2);
    CPy_DECREF(cpy_r_r26);
    CPy_DECREF(cpy_r_r31);
    if (unlikely(cpy_r_r32 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "is_square_free", 104, CPyStatic_words___globals);
        goto CPyL28;
    }
    if (unlikely(!PyBool_Check(cpy_r_r32))) {
        CPy_TypeError("bool", cpy_r_r32); cpy_r_r33 = 2;
    } else
        cpy_r_r33 = cpy_r_r32 == Py_True;
    CPy_DECREF(cpy_r_r32);
    if (unlikely(cpy_r_r33 == 2)) {
        CPy_AddTraceback("tandem/words.py", "is_square_free", 104, CPyStatic_words___globals);
        goto CPyL28;
    }
    if (cpy_r_r33) {
        goto CPyL29;
    } else
        goto CPyL19;
CPyL18: ;
    return 0;
CPyL19: ;
    cpy_r_r34 = CPyTagged_Add(cpy_r_r17, 2);
    CPyTagged_DECREF(cpy_r_r17);
    cpy_r_r17 = cpy_r_r34;
    goto CPyL7;
CPyL20: ;
    cpy_r_r35 = CPyTagged_Add(cpy_r_r7, 2);
    CPyTagged_DECREF(cpy_r_r7);
    cpy_r_r7 = cpy_r_r35;
    goto CPyL2;
CPyL21: ;
    return 1;
CPyL22: ;
    cpy_r_r36 = 2;
    return cpy_r_r36;
CPyL23: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    goto CPyL22;
CPyL24: ;
    CPy_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_n);
    CPyTagged_DECREF(cpy_r_r6);
    CPyTagged_DECREF(cpy_r_r7);
    goto CPyL21;
CPyL25: ;
    CPyTagged_DECREF(cpy_r_p);
    CPyTagged_DECREF(cpy_r_r16);
    CPyTagged_DECREF(cpy_r_r17);
    goto CPyL20;
CPyL26: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    CPyTagged_DecRef(cpy_r_r6);
    CPyTagged_DecRef(cpy_r_r7);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r16);
    CPyTagged_DecRef(cpy_r_r17);
    CPyTagged_DecRef(cpy_r_i);
    goto CPyL22;
CPyL27: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    CPyTagged_DecRef(cpy_r_r6);
    CPyTagged_DecRef(cpy_r_r7);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r16);
    CPyTagged_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r26);
    goto CPyL22;
CPyL28: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    CPyTagged_DecRef(cpy_r_r6);
    CPyTagged_DecRef(cpy_r_r7);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r16);
    CPyTagged_DecRef(cpy_r_r17);
    goto CPyL22;
CPyL29: ;
    CPy_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_n);
    CPyTagged_DECREF(cpy_r_r6);
    CPyTagged_DECREF(cpy_r_r7);
    CPyTagged_DECREF(cpy_r_p);
    CPyTagged_DECREF(cpy_r_r16);
    CPyTagged_DECREF(cpy_r_r17);
    goto CPyL18;
}
        
        PyObject *CPyPy_words___Word___is_square_free(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":is_square_free", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            char retval = CPyDef_words___Word___is_square_free(arg_self);
            if (retval == 2) {
                return NULL;
            }
            PyObject *retbox = retval ? Py_True : Py_False;
            CPy_INCREF(retbox);
            return retbox;
fail: ;
            CPy_AddTraceback("tandem/words.py", "is_square_free", 100, CPyStatic_words___globals);
            return NULL;
        }
        
char CPyDef_words___Word___is_root(PyObject *cpy_r_self) {
    char cpy_r_r0;
    char cpy_r_r1;
    cpy_r_r0 = CPyDef_words___Word___is_square_free(cpy_r_self);
    if (unlikely(cpy_r_r0 == 2)) {
        CPy_AddTraceback("tandem/words.py", "is_root", 110, CPyStatic_words___globals);
        goto CPyL2;
    }
CPyL1: ;
    return cpy_r_r0;
CPyL2: ;
    cpy_r_r1 = 2;
    return cpy_r_r1;
}
        
        PyObject *CPyPy_words___Word___is_root(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":is_root", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            char retval = CPyDef_words___Word___is_root(arg_self);
            if (retval == 2) {
                return NULL;
            }
            PyObject *retbox = retval ? Py_True : Py_False;
            CPy_INCREF(retbox);
            return retbox;
fail: ;
            CPy_AddTraceback("tandem/words.py", "is_root", 109, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word___tandem_repeats(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    CPyPtr cpy_r_r2;
    int64_t cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_n;
    PyObject *cpy_r_r5;
    CPyTagged cpy_r_r6;
    CPyTagged cpy_r_r7;
    CPyTagged cpy_r_r8;
    CPyTagged cpy_r_p;
    int64_t cpy_r_r9;
    char cpy_r_r10;
    int64_t cpy_r_r11;
    char cpy_r_r12;
    char cpy_r_r13;
    char cpy_r_r14;
    CPyTagged cpy_r_r15;
    CPyTagged cpy_r_r16;
    CPyTagged cpy_r_r17;
    CPyTagged cpy_r_r18;
    CPyTagged cpy_r_i;
    int64_t cpy_r_r19;
    char cpy_r_r20;
    int64_t cpy_r_r21;
    char cpy_r_r22;
    char cpy_r_r23;
    char cpy_r_r24;
    CPyTagged cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    CPyTagged cpy_r_r28;
    CPyTagged cpy_r_r29;
    CPyTagged cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    char cpy_r_r34;
    tuple_T2II cpy_r_r35;
    PyObject *cpy_r_r36;
    int32_t cpy_r_r37;
    char cpy_r_r38;
    CPyTagged cpy_r_r39;
    CPyTagged cpy_r_r40;
    PyObject *cpy_r_r41;
    cpy_r_r0 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r0);
    cpy_r_r1 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r1);
    cpy_r_r2 = (CPyPtr)((CPyPtr)cpy_r_r1 + offsetof(PyVarObject, ob_size));
    cpy_r_r3 = *(int64_t *)cpy_r_r2;
    CPy_DECREF(cpy_r_r1);
    cpy_r_r4 = cpy_r_r3 << 1;
    cpy_r_n = cpy_r_r4;
    cpy_r_r5 = PyList_New(0);
    if (unlikely(cpy_r_r5 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "tandem_repeats", 115, CPyStatic_words___globals);
        goto CPyL24;
    }
    cpy_r_r6 = CPyTagged_Rshift(cpy_r_n, 2);
    if (unlikely(cpy_r_r6 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "tandem_repeats", 116, CPyStatic_words___globals);
        goto CPyL25;
    }
    cpy_r_r7 = CPyTagged_Add(cpy_r_r6, 2);
    CPyTagged_DECREF(cpy_r_r6);
    cpy_r_r8 = 2;
    CPyTagged_INCREF(cpy_r_r8);
    cpy_r_p = cpy_r_r8;
    CPyTagged_DECREF(cpy_r_p);
CPyL3: ;
    cpy_r_r9 = cpy_r_r8 & 1;
    cpy_r_r10 = cpy_r_r9 != 0;
    if (cpy_r_r10) goto CPyL5;
    cpy_r_r11 = cpy_r_r7 & 1;
    cpy_r_r12 = cpy_r_r11 != 0;
    if (!cpy_r_r12) goto CPyL6;
CPyL5: ;
    cpy_r_r13 = CPyTagged_IsLt_(cpy_r_r8, cpy_r_r7);
    if (cpy_r_r13) {
        goto CPyL7;
    } else
        goto CPyL26;
CPyL6: ;
    cpy_r_r14 = (Py_ssize_t)cpy_r_r8 < (Py_ssize_t)cpy_r_r7;
    if (!cpy_r_r14) goto CPyL26;
CPyL7: ;
    CPyTagged_INCREF(cpy_r_r8);
    cpy_r_p = cpy_r_r8;
    cpy_r_r15 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r16 = CPyTagged_Subtract(cpy_r_n, cpy_r_r15);
    CPyTagged_DECREF(cpy_r_r15);
    cpy_r_r17 = CPyTagged_Add(cpy_r_r16, 2);
    CPyTagged_DECREF(cpy_r_r16);
    cpy_r_r18 = 0;
    CPyTagged_INCREF(cpy_r_r18);
    cpy_r_i = cpy_r_r18;
    CPyTagged_DECREF(cpy_r_i);
CPyL8: ;
    cpy_r_r19 = cpy_r_r18 & 1;
    cpy_r_r20 = cpy_r_r19 != 0;
    if (cpy_r_r20) goto CPyL10;
    cpy_r_r21 = cpy_r_r17 & 1;
    cpy_r_r22 = cpy_r_r21 != 0;
    if (!cpy_r_r22) goto CPyL11;
CPyL10: ;
    cpy_r_r23 = CPyTagged_IsLt_(cpy_r_r18, cpy_r_r17);
    if (cpy_r_r23) {
        goto CPyL12;
    } else
        goto CPyL27;
CPyL11: ;
    cpy_r_r24 = (Py_ssize_t)cpy_r_r18 < (Py_ssize_t)cpy_r_r17;
    if (!cpy_r_r24) goto CPyL27;
CPyL12: ;
    CPyTagged_INCREF(cpy_r_r18);
    cpy_r_i = cpy_r_r18;
    cpy_r_r25 = CPyTagged_Add(cpy_r_i, cpy_r_p);
    cpy_r_r26 = CPySequenceTuple_GetSlice(cpy_r_r0, cpy_r_i, cpy_r_r25);
    CPyTagged_DECREF(cpy_r_r25);
    if (unlikely(cpy_r_r26 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "tandem_repeats", 118, CPyStatic_words___globals);
        goto CPyL28;
    }
    if (likely(PyTuple_Check(cpy_r_r26)))
        cpy_r_r27 = cpy_r_r26;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "tandem_repeats", 118, CPyStatic_words___globals, "tuple", cpy_r_r26);
        goto CPyL28;
    }
    cpy_r_r28 = CPyTagged_Add(cpy_r_i, cpy_r_p);
    cpy_r_r29 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r30 = CPyTagged_Add(cpy_r_i, cpy_r_r29);
    CPyTagged_DECREF(cpy_r_r29);
    cpy_r_r31 = CPySequenceTuple_GetSlice(cpy_r_r0, cpy_r_r28, cpy_r_r30);
    CPyTagged_DECREF(cpy_r_r28);
    CPyTagged_DECREF(cpy_r_r30);
    if (unlikely(cpy_r_r31 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "tandem_repeats", 118, CPyStatic_words___globals);
        goto CPyL29;
    }
    if (likely(PyTuple_Check(cpy_r_r31)))
        cpy_r_r32 = cpy_r_r31;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "tandem_repeats", 118, CPyStatic_words___globals, "tuple", cpy_r_r31);
        goto CPyL29;
    }
    cpy_r_r33 = PyObject_RichCompare(cpy_r_r27, cpy_r_r32, 2);
    CPy_DECREF(cpy_r_r27);
    CPy_DECREF(cpy_r_r32);
    if (unlikely(cpy_r_r33 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "tandem_repeats", 118, CPyStatic_words___globals);
        goto CPyL28;
    }
    if (unlikely(!PyBool_Check(cpy_r_r33))) {
        CPy_TypeError("bool", cpy_r_r33); cpy_r_r34 = 2;
    } else
        cpy_r_r34 = cpy_r_r33 == Py_True;
    CPy_DECREF(cpy_r_r33);
    if (unlikely(cpy_r_r34 == 2)) {
        CPy_AddTraceback("tandem/words.py", "tandem_repeats", 118, CPyStatic_words___globals);
        goto CPyL28;
    }
    if (!cpy_r_r34) goto CPyL30;
    CPyTagged_INCREF(cpy_r_p);
    cpy_r_r35.f0 = cpy_r_i;
    cpy_r_r35.f1 = cpy_r_p;
    cpy_r_r36 = PyTuple_New(2);
    if (unlikely(cpy_r_r36 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp73 = CPyTagged_StealAsObject(cpy_r_r35.f0);
    PyTuple_SET_ITEM(cpy_r_r36, 0, __tmp73);
    PyObject *__tmp74 = CPyTagged_StealAsObject(cpy_r_r35.f1);
    PyTuple_SET_ITEM(cpy_r_r36, 1, __tmp74);
    cpy_r_r37 = PyList_Append(cpy_r_r5, cpy_r_r36);
    CPy_DECREF(cpy_r_r36);
    cpy_r_r38 = cpy_r_r37 >= 0;
    if (unlikely(!cpy_r_r38)) {
        CPy_AddTraceback("tandem/words.py", "tandem_repeats", 119, CPyStatic_words___globals);
        goto CPyL31;
    }
CPyL20: ;
    cpy_r_r39 = CPyTagged_Add(cpy_r_r18, 2);
    CPyTagged_DECREF(cpy_r_r18);
    cpy_r_r18 = cpy_r_r39;
    goto CPyL8;
CPyL21: ;
    cpy_r_r40 = CPyTagged_Add(cpy_r_r8, 2);
    CPyTagged_DECREF(cpy_r_r8);
    cpy_r_r8 = cpy_r_r40;
    goto CPyL3;
CPyL22: ;
    return cpy_r_r5;
CPyL23: ;
    cpy_r_r41 = NULL;
    return cpy_r_r41;
CPyL24: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    goto CPyL23;
CPyL25: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_r5);
    goto CPyL23;
CPyL26: ;
    CPy_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_n);
    CPyTagged_DECREF(cpy_r_r7);
    CPyTagged_DECREF(cpy_r_r8);
    goto CPyL22;
CPyL27: ;
    CPyTagged_DECREF(cpy_r_p);
    CPyTagged_DECREF(cpy_r_r17);
    CPyTagged_DECREF(cpy_r_r18);
    goto CPyL21;
CPyL28: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_r7);
    CPyTagged_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r17);
    CPyTagged_DecRef(cpy_r_r18);
    CPyTagged_DecRef(cpy_r_i);
    goto CPyL23;
CPyL29: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_r7);
    CPyTagged_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r17);
    CPyTagged_DecRef(cpy_r_r18);
    CPyTagged_DecRef(cpy_r_i);
    CPy_DecRef(cpy_r_r27);
    goto CPyL23;
CPyL30: ;
    CPyTagged_DECREF(cpy_r_i);
    goto CPyL20;
CPyL31: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_r7);
    CPyTagged_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r17);
    CPyTagged_DecRef(cpy_r_r18);
    goto CPyL23;
}
        
        PyObject *CPyPy_words___Word___tandem_repeats(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":tandem_repeats", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            PyObject *retval = CPyDef_words___Word___tandem_repeats(arg_self);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "tandem_repeats", 112, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word___deduplicate(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p) {
    PyObject *cpy_r_r0;
    CPyTagged cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    CPyTagged cpy_r_r5;
    CPyTagged cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    CPyTagged cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    cpy_r_r0 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r0);
    cpy_r_r1 = CPyTagged_Add(cpy_r_i, cpy_r_p);
    cpy_r_r2 = CPySequenceTuple_GetSlice(cpy_r_r0, 0, cpy_r_r1);
    CPy_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "deduplicate", 128, CPyStatic_words___globals);
        goto CPyL7;
    }
    if (likely(PyTuple_Check(cpy_r_r2)))
        cpy_r_r3 = cpy_r_r2;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "deduplicate", 128, CPyStatic_words___globals, "tuple", cpy_r_r2);
        goto CPyL7;
    }
    cpy_r_r4 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r4);
    cpy_r_r5 = CPyTagged_Multiply(4, cpy_r_p);
    cpy_r_r6 = CPyTagged_Add(cpy_r_i, cpy_r_r5);
    CPyTagged_DECREF(cpy_r_r5);
    cpy_r_r7 = CPySequenceTuple_GetSlice(cpy_r_r4, cpy_r_r6, 9223372036854775806LL);
    CPy_DECREF(cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r6);
    if (unlikely(cpy_r_r7 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "deduplicate", 128, CPyStatic_words___globals);
        goto CPyL8;
    }
    if (likely(PyTuple_Check(cpy_r_r7)))
        cpy_r_r8 = cpy_r_r7;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "deduplicate", 128, CPyStatic_words___globals, "tuple", cpy_r_r7);
        goto CPyL8;
    }
    cpy_r_r9 = PySequence_Concat(cpy_r_r3, cpy_r_r8);
    CPy_DECREF(cpy_r_r3);
    CPy_DECREF(cpy_r_r8);
    if (unlikely(cpy_r_r9 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "deduplicate", 128, CPyStatic_words___globals);
        goto CPyL7;
    }
    cpy_r_r10 = ((tandem___words___WordObject *)cpy_r_self)->_alphabet_size;
    CPyTagged_INCREF(cpy_r_r10);
    cpy_r_r11 = CPyTagged_StealAsObject(cpy_r_r10);
    cpy_r_r12 = CPyDef_words___Word(cpy_r_r9, cpy_r_r11);
    CPy_DECREF(cpy_r_r9);
    CPy_DECREF(cpy_r_r11);
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "deduplicate", 128, CPyStatic_words___globals);
        goto CPyL7;
    }
    return cpy_r_r12;
CPyL7: ;
    cpy_r_r13 = NULL;
    return cpy_r_r13;
CPyL8: ;
    CPy_DecRef(cpy_r_r3);
    goto CPyL7;
}
        
        PyObject *CPyPy_words___Word___deduplicate(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {"i", "p", 0};
            static CPyArg_Parser parser = {"OO:deduplicate", kwlist, 0};
            PyObject *obj_i;
            PyObject *obj_p;
            if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_i, &obj_p)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            CPyTagged arg_i;
            if (likely(PyLong_Check(obj_i)))
                arg_i = CPyTagged_BorrowFromObject(obj_i);
            else {
                CPy_TypeError("int", obj_i); goto fail;
            }
            CPyTagged arg_p;
            if (likely(PyLong_Check(obj_p)))
                arg_p = CPyTagged_BorrowFromObject(obj_p);
            else {
                CPy_TypeError("int", obj_p); goto fail;
            }
            PyObject *retval = CPyDef_words___Word___deduplicate(arg_self, arg_i, arg_p);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "deduplicate", 126, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word___all_deduplications(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    int64_t cpy_r_r3;
    CPyPtr cpy_r_r4;
    int64_t cpy_r_r5;
    char cpy_r_r6;
    CPyPtr cpy_r_r7;
    CPyPtr cpy_r_r8;
    int64_t cpy_r_r9;
    CPyPtr cpy_r_r10;
    PyObject *cpy_r_r11;
    tuple_T2II cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    int32_t cpy_r_r17;
    char cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    PyObject *cpy_r_r21;
    int32_t cpy_r_r22;
    char cpy_r_r23;
    int32_t cpy_r_r24;
    char cpy_r_r25;
    int64_t cpy_r_r26;
    PyObject *cpy_r_r27;
    cpy_r_r0 = PySet_New(NULL);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_deduplications", 131, CPyStatic_words___globals);
        goto CPyL13;
    }
    cpy_r_r1 = PyList_New(0);
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_deduplications", 132, CPyStatic_words___globals);
        goto CPyL14;
    }
    cpy_r_r2 = CPyDef_words___Word___tandem_repeats(cpy_r_self);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_deduplications", 133, CPyStatic_words___globals);
        goto CPyL15;
    }
    cpy_r_r3 = 0;
CPyL4: ;
    cpy_r_r4 = (CPyPtr)((CPyPtr)cpy_r_r2 + offsetof(PyVarObject, ob_size));
    cpy_r_r5 = *(int64_t *)cpy_r_r4;
    cpy_r_r6 = cpy_r_r3 < cpy_r_r5;
    if (!cpy_r_r6) goto CPyL16;
    cpy_r_r7 = (CPyPtr)((CPyPtr)cpy_r_r2 + offsetof(PyListObject, ob_item));
    cpy_r_r8 = *(CPyPtr *)cpy_r_r7;
    cpy_r_r9 = cpy_r_r3 * 8;
    cpy_r_r10 = cpy_r_r8 + cpy_r_r9;
    cpy_r_r11 = *(PyObject * *)cpy_r_r10;
    CPy_INCREF(cpy_r_r11);
    PyObject *__tmp75;
    if (unlikely(!(PyTuple_Check(cpy_r_r11) && PyTuple_GET_SIZE(cpy_r_r11) == 2))) {
        __tmp75 = NULL;
        goto __LL76;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r11, 0))))
        __tmp75 = PyTuple_GET_ITEM(cpy_r_r11, 0);
    else {
        __tmp75 = NULL;
    }
    if (__tmp75 == NULL) goto __LL76;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r11, 1))))
        __tmp75 = PyTuple_GET_ITEM(cpy_r_r11, 1);
    else {
        __tmp75 = NULL;
    }
    if (__tmp75 == NULL) goto __LL76;
    __tmp75 = cpy_r_r11;
__LL76: ;
    if (unlikely(__tmp75 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_r11); cpy_r_r12 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp77 = PyTuple_GET_ITEM(cpy_r_r11, 0);
        CPyTagged __tmp78;
        if (likely(PyLong_Check(__tmp77)))
            __tmp78 = CPyTagged_FromObject(__tmp77);
        else {
            CPy_TypeError("int", __tmp77); __tmp78 = CPY_INT_TAG;
        }
        cpy_r_r12.f0 = __tmp78;
        PyObject *__tmp79 = PyTuple_GET_ITEM(cpy_r_r11, 1);
        CPyTagged __tmp80;
        if (likely(PyLong_Check(__tmp79)))
            __tmp80 = CPyTagged_FromObject(__tmp79);
        else {
            CPy_TypeError("int", __tmp79); __tmp80 = CPY_INT_TAG;
        }
        cpy_r_r12.f1 = __tmp80;
    }
    CPy_DECREF(cpy_r_r11);
    if (unlikely(cpy_r_r12.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "all_deduplications", 133, CPyStatic_words___globals);
        goto CPyL17;
    }
    cpy_r_r13 = cpy_r_r12.f0;
    CPyTagged_INCREF(cpy_r_r13);
    cpy_r_r14 = cpy_r_r12.f1;
    CPyTagged_INCREF(cpy_r_r14);
    CPyTagged_DECREF(cpy_r_r12.f0);
    CPyTagged_DECREF(cpy_r_r12.f1);
    cpy_r_r15 = CPyDef_words___Word___deduplicate(cpy_r_self, cpy_r_r13, cpy_r_r14);
    CPyTagged_DECREF(cpy_r_r13);
    CPyTagged_DECREF(cpy_r_r14);
    if (unlikely(cpy_r_r15 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_deduplications", 134, CPyStatic_words___globals);
        goto CPyL17;
    }
    cpy_r_r16 = ((tandem___words___WordObject *)cpy_r_r15)->_data;
    CPy_INCREF(cpy_r_r16);
    cpy_r_r17 = PySet_Contains(cpy_r_r0, cpy_r_r16);
    CPy_DECREF(cpy_r_r16);
    cpy_r_r18 = cpy_r_r17 >= 0;
    if (unlikely(!cpy_r_r18)) {
        CPy_AddTraceback("tandem/words.py", "all_deduplications", 135, CPyStatic_words___globals);
        goto CPyL18;
    }
    cpy_r_r19 = cpy_r_r17;
    cpy_r_r20 = cpy_r_r19 ^ 1;
    if (!cpy_r_r20) goto CPyL19;
    cpy_r_r21 = ((tandem___words___WordObject *)cpy_r_r15)->_data;
    CPy_INCREF(cpy_r_r21);
    cpy_r_r22 = PySet_Add(cpy_r_r0, cpy_r_r21);
    CPy_DECREF(cpy_r_r21);
    cpy_r_r23 = cpy_r_r22 >= 0;
    if (unlikely(!cpy_r_r23)) {
        CPy_AddTraceback("tandem/words.py", "all_deduplications", 136, CPyStatic_words___globals);
        goto CPyL18;
    }
    cpy_r_r24 = PyList_Append(cpy_r_r1, cpy_r_r15);
    CPy_DECREF_NO_IMM(cpy_r_r15);
    cpy_r_r25 = cpy_r_r24 >= 0;
    if (unlikely(!cpy_r_r25)) {
        CPy_AddTraceback("tandem/words.py", "all_deduplications", 137, CPyStatic_words___globals);
        goto CPyL17;
    }
CPyL11: ;
    cpy_r_r26 = cpy_r_r3 + 1;
    cpy_r_r3 = cpy_r_r26;
    goto CPyL4;
CPyL12: ;
    return cpy_r_r1;
CPyL13: ;
    cpy_r_r27 = NULL;
    return cpy_r_r27;
CPyL14: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL13;
CPyL15: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    goto CPyL13;
CPyL16: ;
    CPy_DECREF(cpy_r_r0);
    CPy_DECREF_NO_IMM(cpy_r_r2);
    goto CPyL12;
CPyL17: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r2);
    goto CPyL13;
CPyL18: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r15);
    goto CPyL13;
CPyL19: ;
    CPy_DECREF_NO_IMM(cpy_r_r15);
    goto CPyL11;
}
        
        PyObject *CPyPy_words___Word___all_deduplications(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":all_deduplications", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            PyObject *retval = CPyDef_words___Word___all_deduplications(arg_self);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "all_deduplications", 130, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word___duplicate(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p) {
    PyObject *cpy_r_r0;
    CPyTagged cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    CPyTagged cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    CPyTagged cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    CPyTagged cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    cpy_r_r0 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r0);
    cpy_r_r1 = CPyTagged_Add(cpy_r_i, cpy_r_p);
    cpy_r_r2 = CPySequenceTuple_GetSlice(cpy_r_r0, cpy_r_i, cpy_r_r1);
    CPy_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "duplicate", 142, CPyStatic_words___globals);
        goto CPyL10;
    }
    if (likely(PyTuple_Check(cpy_r_r2)))
        cpy_r_r3 = cpy_r_r2;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "duplicate", 142, CPyStatic_words___globals, "tuple", cpy_r_r2);
        goto CPyL10;
    }
    cpy_r_r4 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r4);
    cpy_r_r5 = CPyTagged_Add(cpy_r_i, cpy_r_p);
    cpy_r_r6 = CPySequenceTuple_GetSlice(cpy_r_r4, 0, cpy_r_r5);
    CPy_DECREF(cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r5);
    if (unlikely(cpy_r_r6 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "duplicate", 143, CPyStatic_words___globals);
        goto CPyL11;
    }
    if (likely(PyTuple_Check(cpy_r_r6)))
        cpy_r_r7 = cpy_r_r6;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "duplicate", 143, CPyStatic_words___globals, "tuple", cpy_r_r6);
        goto CPyL11;
    }
    cpy_r_r8 = PySequence_Concat(cpy_r_r7, cpy_r_r3);
    CPy_DECREF(cpy_r_r7);
    CPy_DECREF(cpy_r_r3);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "duplicate", 143, CPyStatic_words___globals);
        goto CPyL10;
    }
    cpy_r_r9 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r9);
    cpy_r_r10 = CPyTagged_Add(cpy_r_i, cpy_r_p);
    cpy_r_r11 = CPySequenceTuple_GetSlice(cpy_r_r9, cpy_r_r10, 9223372036854775806LL);
    CPy_DECREF(cpy_r_r9);
    CPyTagged_DECREF(cpy_r_r10);
    if (unlikely(cpy_r_r11 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "duplicate", 143, CPyStatic_words___globals);
        goto CPyL12;
    }
    if (likely(PyTuple_Check(cpy_r_r11)))
        cpy_r_r12 = cpy_r_r11;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "duplicate", 143, CPyStatic_words___globals, "tuple", cpy_r_r11);
        goto CPyL12;
    }
    cpy_r_r13 = PySequence_Concat(cpy_r_r8, cpy_r_r12);
    CPy_DECREF(cpy_r_r8);
    CPy_DECREF(cpy_r_r12);
    if (unlikely(cpy_r_r13 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "duplicate", 143, CPyStatic_words___globals);
        goto CPyL10;
    }
    cpy_r_r14 = ((tandem___words___WordObject *)cpy_r_self)->_alphabet_size;
    CPyTagged_INCREF(cpy_r_r14);
    cpy_r_r15 = CPyTagged_StealAsObject(cpy_r_r14);
    cpy_r_r16 = CPyDef_words___Word(cpy_r_r13, cpy_r_r15);
    CPy_DECREF(cpy_r_r13);
    CPy_DECREF(cpy_r_r15);
    if (unlikely(cpy_r_r16 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "duplicate", 143, CPyStatic_words___globals);
        goto CPyL10;
    }
    return cpy_r_r16;
CPyL10: ;
    cpy_r_r17 = NULL;
    return cpy_r_r17;
CPyL11: ;
    CPy_DecRef(cpy_r_r3);
    goto CPyL10;
CPyL12: ;
    CPy_DecRef(cpy_r_r8);
    goto CPyL10;
}
        
        PyObject *CPyPy_words___Word___duplicate(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {"i", "p", 0};
            static CPyArg_Parser parser = {"OO:duplicate", kwlist, 0};
            PyObject *obj_i;
            PyObject *obj_p;
            if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_i, &obj_p)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            CPyTagged arg_i;
            if (likely(PyLong_Check(obj_i)))
                arg_i = CPyTagged_BorrowFromObject(obj_i);
            else {
                CPy_TypeError("int", obj_i); goto fail;
            }
            CPyTagged arg_p;
            if (likely(PyLong_Check(obj_p)))
                arg_p = CPyTagged_BorrowFromObject(obj_p);
            else {
                CPy_TypeError("int", obj_p); goto fail;
            }
            PyObject *retval = CPyDef_words___Word___duplicate(arg_self, arg_i, arg_p);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "duplicate", 140, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word___all_duplications(PyObject *cpy_r_self, PyObject *cpy_r_max_len) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    CPyPtr cpy_r_r4;
    int64_t cpy_r_r5;
    CPyTagged cpy_r_r6;
    CPyTagged cpy_r_n;
    PyObject *cpy_r_r7;
    char cpy_r_r8;
    CPyTagged cpy_r_r9;
    char cpy_r_r10;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_cap;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_r15;
    CPyTagged cpy_r_p;
    int64_t cpy_r_r16;
    char cpy_r_r17;
    int64_t cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    char cpy_r_r21;
    CPyTagged cpy_r_r22;
    int64_t cpy_r_r23;
    char cpy_r_r24;
    int64_t cpy_r_r25;
    char cpy_r_r26;
    char cpy_r_r27;
    char cpy_r_r28;
    char cpy_r_r29;
    CPyTagged cpy_r_r30;
    CPyTagged cpy_r_r31;
    CPyTagged cpy_r_r32;
    CPyTagged cpy_r_i;
    int64_t cpy_r_r33;
    char cpy_r_r34;
    int64_t cpy_r_r35;
    char cpy_r_r36;
    char cpy_r_r37;
    char cpy_r_r38;
    PyObject *cpy_r_r39;
    PyObject *cpy_r_r40;
    int32_t cpy_r_r41;
    char cpy_r_r42;
    char cpy_r_r43;
    char cpy_r_r44;
    PyObject *cpy_r_r45;
    int32_t cpy_r_r46;
    char cpy_r_r47;
    int32_t cpy_r_r48;
    char cpy_r_r49;
    CPyTagged cpy_r_r50;
    CPyTagged cpy_r_r51;
    PyObject *cpy_r_r52;
    if (cpy_r_max_len != NULL) goto CPyL34;
    cpy_r_r0 = Py_None;
    cpy_r_max_len = cpy_r_r0;
CPyL2: ;
    cpy_r_r1 = PySet_New(NULL);
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_duplications", 146, CPyStatic_words___globals);
        goto CPyL35;
    }
    cpy_r_r2 = PyList_New(0);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_duplications", 147, CPyStatic_words___globals);
        goto CPyL36;
    }
    cpy_r_r3 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r3);
    cpy_r_r4 = (CPyPtr)((CPyPtr)cpy_r_r3 + offsetof(PyVarObject, ob_size));
    cpy_r_r5 = *(int64_t *)cpy_r_r4;
    CPy_DECREF(cpy_r_r3);
    cpy_r_r6 = cpy_r_r5 << 1;
    cpy_r_n = cpy_r_r6;
    cpy_r_r7 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r8 = cpy_r_max_len != cpy_r_r7;
    if (!cpy_r_r8) goto CPyL37;
    if (likely(PyLong_Check(cpy_r_max_len)))
        cpy_r_r9 = CPyTagged_FromObject(cpy_r_max_len);
    else {
        CPy_TypeError("int", cpy_r_max_len); cpy_r_r9 = CPY_INT_TAG;
    }
    if (unlikely(cpy_r_r9 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "all_duplications", 145, CPyStatic_words___globals);
        goto CPyL38;
    }
    cpy_r_r10 = cpy_r_r9 != 0;
    CPyTagged_DECREF(cpy_r_r9);
    if (!cpy_r_r10) goto CPyL37;
    if (likely(PyLong_Check(cpy_r_max_len)))
        cpy_r_r11 = CPyTagged_FromObject(cpy_r_max_len);
    else {
        CPy_TypeError("int", cpy_r_max_len); cpy_r_r11 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_max_len);
    if (unlikely(cpy_r_r11 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "all_duplications", 149, CPyStatic_words___globals);
        goto CPyL39;
    }
    cpy_r_r12 = cpy_r_r11;
    goto CPyL10;
CPyL9: ;
    cpy_r_r13 = CPyTagged_Multiply(cpy_r_n, 4);
    cpy_r_r12 = cpy_r_r13;
CPyL10: ;
    cpy_r_cap = cpy_r_r12;
    cpy_r_r14 = CPyTagged_Add(cpy_r_n, 2);
    cpy_r_r15 = 2;
    CPyTagged_INCREF(cpy_r_r15);
    cpy_r_p = cpy_r_r15;
    CPyTagged_DECREF(cpy_r_p);
CPyL11: ;
    cpy_r_r16 = cpy_r_r15 & 1;
    cpy_r_r17 = cpy_r_r16 != 0;
    if (cpy_r_r17) goto CPyL13;
    cpy_r_r18 = cpy_r_r14 & 1;
    cpy_r_r19 = cpy_r_r18 != 0;
    if (!cpy_r_r19) goto CPyL14;
CPyL13: ;
    cpy_r_r20 = CPyTagged_IsLt_(cpy_r_r15, cpy_r_r14);
    if (cpy_r_r20) {
        goto CPyL15;
    } else
        goto CPyL40;
CPyL14: ;
    cpy_r_r21 = (Py_ssize_t)cpy_r_r15 < (Py_ssize_t)cpy_r_r14;
    if (!cpy_r_r21) goto CPyL40;
CPyL15: ;
    CPyTagged_INCREF(cpy_r_r15);
    cpy_r_p = cpy_r_r15;
    cpy_r_r22 = CPyTagged_Add(cpy_r_n, cpy_r_p);
    cpy_r_r23 = cpy_r_r22 & 1;
    cpy_r_r24 = cpy_r_r23 != 0;
    if (cpy_r_r24) goto CPyL17;
    cpy_r_r25 = cpy_r_cap & 1;
    cpy_r_r26 = cpy_r_r25 != 0;
    if (!cpy_r_r26) goto CPyL18;
CPyL17: ;
    cpy_r_r27 = CPyTagged_IsLt_(cpy_r_cap, cpy_r_r22);
    cpy_r_r28 = cpy_r_r27;
    goto CPyL19;
CPyL18: ;
    cpy_r_r29 = (Py_ssize_t)cpy_r_r22 > (Py_ssize_t)cpy_r_cap;
    cpy_r_r28 = cpy_r_r29;
CPyL19: ;
    CPyTagged_DECREF(cpy_r_r22);
    if (cpy_r_r28) goto CPyL41;
    cpy_r_r30 = CPyTagged_Subtract(cpy_r_n, cpy_r_p);
    cpy_r_r31 = CPyTagged_Add(cpy_r_r30, 2);
    CPyTagged_DECREF(cpy_r_r30);
    cpy_r_r32 = 0;
    CPyTagged_INCREF(cpy_r_r32);
    cpy_r_i = cpy_r_r32;
    CPyTagged_DECREF(cpy_r_i);
CPyL21: ;
    cpy_r_r33 = cpy_r_r32 & 1;
    cpy_r_r34 = cpy_r_r33 != 0;
    if (cpy_r_r34) goto CPyL23;
    cpy_r_r35 = cpy_r_r31 & 1;
    cpy_r_r36 = cpy_r_r35 != 0;
    if (!cpy_r_r36) goto CPyL24;
CPyL23: ;
    cpy_r_r37 = CPyTagged_IsLt_(cpy_r_r32, cpy_r_r31);
    if (cpy_r_r37) {
        goto CPyL25;
    } else
        goto CPyL42;
CPyL24: ;
    cpy_r_r38 = (Py_ssize_t)cpy_r_r32 < (Py_ssize_t)cpy_r_r31;
    if (!cpy_r_r38) goto CPyL42;
CPyL25: ;
    CPyTagged_INCREF(cpy_r_r32);
    cpy_r_i = cpy_r_r32;
    cpy_r_r39 = CPyDef_words___Word___duplicate(cpy_r_self, cpy_r_i, cpy_r_p);
    CPyTagged_DECREF(cpy_r_i);
    if (unlikely(cpy_r_r39 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_duplications", 154, CPyStatic_words___globals);
        goto CPyL43;
    }
    cpy_r_r40 = ((tandem___words___WordObject *)cpy_r_r39)->_data;
    CPy_INCREF(cpy_r_r40);
    cpy_r_r41 = PySet_Contains(cpy_r_r1, cpy_r_r40);
    CPy_DECREF(cpy_r_r40);
    cpy_r_r42 = cpy_r_r41 >= 0;
    if (unlikely(!cpy_r_r42)) {
        CPy_AddTraceback("tandem/words.py", "all_duplications", 155, CPyStatic_words___globals);
        goto CPyL44;
    }
    cpy_r_r43 = cpy_r_r41;
    cpy_r_r44 = cpy_r_r43 ^ 1;
    if (!cpy_r_r44) goto CPyL45;
    cpy_r_r45 = ((tandem___words___WordObject *)cpy_r_r39)->_data;
    CPy_INCREF(cpy_r_r45);
    cpy_r_r46 = PySet_Add(cpy_r_r1, cpy_r_r45);
    CPy_DECREF(cpy_r_r45);
    cpy_r_r47 = cpy_r_r46 >= 0;
    if (unlikely(!cpy_r_r47)) {
        CPy_AddTraceback("tandem/words.py", "all_duplications", 156, CPyStatic_words___globals);
        goto CPyL44;
    }
    cpy_r_r48 = PyList_Append(cpy_r_r2, cpy_r_r39);
    CPy_DECREF_NO_IMM(cpy_r_r39);
    cpy_r_r49 = cpy_r_r48 >= 0;
    if (unlikely(!cpy_r_r49)) {
        CPy_AddTraceback("tandem/words.py", "all_duplications", 157, CPyStatic_words___globals);
        goto CPyL43;
    }
CPyL30: ;
    cpy_r_r50 = CPyTagged_Add(cpy_r_r32, 2);
    CPyTagged_DECREF(cpy_r_r32);
    cpy_r_r32 = cpy_r_r50;
    goto CPyL21;
CPyL31: ;
    cpy_r_r51 = CPyTagged_Add(cpy_r_r15, 2);
    CPyTagged_DECREF(cpy_r_r15);
    cpy_r_r15 = cpy_r_r51;
    goto CPyL11;
CPyL32: ;
    return cpy_r_r2;
CPyL33: ;
    cpy_r_r52 = NULL;
    return cpy_r_r52;
CPyL34: ;
    CPy_INCREF(cpy_r_max_len);
    goto CPyL2;
CPyL35: ;
    CPy_DecRef(cpy_r_max_len);
    goto CPyL33;
CPyL36: ;
    CPy_DecRef(cpy_r_max_len);
    CPy_DecRef(cpy_r_r1);
    goto CPyL33;
CPyL37: ;
    CPy_DECREF(cpy_r_max_len);
    goto CPyL9;
CPyL38: ;
    CPy_DecRef(cpy_r_max_len);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_n);
    goto CPyL33;
CPyL39: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_n);
    goto CPyL33;
CPyL40: ;
    CPy_DECREF(cpy_r_r1);
    CPyTagged_DECREF(cpy_r_n);
    CPyTagged_DECREF(cpy_r_cap);
    CPyTagged_DECREF(cpy_r_r14);
    CPyTagged_DECREF(cpy_r_r15);
    goto CPyL32;
CPyL41: ;
    CPy_DECREF(cpy_r_r1);
    CPyTagged_DECREF(cpy_r_n);
    CPyTagged_DECREF(cpy_r_cap);
    CPyTagged_DECREF(cpy_r_r14);
    CPyTagged_DECREF(cpy_r_r15);
    CPyTagged_DECREF(cpy_r_p);
    goto CPyL32;
CPyL42: ;
    CPyTagged_DECREF(cpy_r_p);
    CPyTagged_DECREF(cpy_r_r31);
    CPyTagged_DECREF(cpy_r_r32);
    goto CPyL31;
CPyL43: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_n);
    CPyTagged_DecRef(cpy_r_cap);
    CPyTagged_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r15);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r31);
    CPyTagged_DecRef(cpy_r_r32);
    goto CPyL33;
CPyL44: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_n);
    CPyTagged_DecRef(cpy_r_cap);
    CPyTagged_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r15);
    CPyTagged_DecRef(cpy_r_p);
    CPyTagged_DecRef(cpy_r_r31);
    CPyTagged_DecRef(cpy_r_r32);
    CPy_DecRef(cpy_r_r39);
    goto CPyL33;
CPyL45: ;
    CPy_DECREF_NO_IMM(cpy_r_r39);
    goto CPyL30;
}
        
        PyObject *CPyPy_words___Word___all_duplications(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {"max_len", 0};
            static CPyArg_Parser parser = {"|O:all_duplications", kwlist, 0};
            PyObject *obj_max_len = NULL;
            if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_max_len)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            PyObject *arg_max_len;
            if (obj_max_len == NULL) {
                arg_max_len = NULL;
                goto __LL81;
            }
            if (PyLong_Check(obj_max_len))
                arg_max_len = obj_max_len;
            else {
                arg_max_len = NULL;
            }
            if (arg_max_len != NULL) goto __LL81;
            if (obj_max_len == Py_None)
                arg_max_len = obj_max_len;
            else {
                arg_max_len = NULL;
            }
            if (arg_max_len != NULL) goto __LL81;
            CPy_TypeError("int or None", obj_max_len); 
            goto fail;
__LL81: ;
            PyObject *retval = CPyDef_words___Word___all_duplications(arg_self, arg_max_len);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "all_duplications", 145, CPyStatic_words___globals);
            return NULL;
        }
        
CPyTagged CPyDef_words___Word___N_k(PyObject *cpy_r_self, CPyTagged cpy_r_k) {
    int64_t cpy_r_r0;
    char cpy_r_r1;
    int64_t cpy_r_r2;
    char cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    char cpy_r_r6;
    PyObject *cpy_r_r7;
    CPyPtr cpy_r_r8;
    int64_t cpy_r_r9;
    CPyTagged cpy_r_r10;
    int64_t cpy_r_r11;
    char cpy_r_r12;
    int64_t cpy_r_r13;
    char cpy_r_r14;
    char cpy_r_r15;
    char cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    CPyPtr cpy_r_r19;
    int64_t cpy_r_r20;
    CPyTagged cpy_r_r21;
    CPyTagged cpy_r_r22;
    CPyTagged cpy_r_r23;
    CPyTagged cpy_r_r24;
    CPyTagged cpy_r_i;
    int64_t cpy_r_r25;
    char cpy_r_r26;
    int64_t cpy_r_r27;
    char cpy_r_r28;
    char cpy_r_r29;
    char cpy_r_r30;
    PyObject *cpy_r_r31;
    CPyTagged cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    int32_t cpy_r_r35;
    char cpy_r_r36;
    CPyTagged cpy_r_r37;
    CPyPtr cpy_r_r38;
    int64_t cpy_r_r39;
    CPyTagged cpy_r_r40;
    CPyTagged cpy_r_r41;
    cpy_r_r0 = cpy_r_k & 1;
    cpy_r_r1 = cpy_r_r0 != 0;
    if (cpy_r_r1) goto CPyL2;
    cpy_r_r2 = 0 & 1;
    cpy_r_r3 = cpy_r_r2 != 0;
    if (!cpy_r_r3) goto CPyL3;
CPyL2: ;
    cpy_r_r4 = CPyTagged_IsLt_(0, cpy_r_k);
    cpy_r_r5 = cpy_r_r4 ^ 1;
    if (cpy_r_r5) {
        goto CPyL8;
    } else
        goto CPyL4;
CPyL3: ;
    cpy_r_r6 = (Py_ssize_t)cpy_r_k <= (Py_ssize_t)0;
    if (cpy_r_r6) goto CPyL8;
CPyL4: ;
    cpy_r_r7 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r7);
    cpy_r_r8 = (CPyPtr)((CPyPtr)cpy_r_r7 + offsetof(PyVarObject, ob_size));
    cpy_r_r9 = *(int64_t *)cpy_r_r8;
    CPy_DECREF(cpy_r_r7);
    cpy_r_r10 = cpy_r_r9 << 1;
    cpy_r_r11 = cpy_r_k & 1;
    cpy_r_r12 = cpy_r_r11 != 0;
    if (cpy_r_r12) goto CPyL6;
    cpy_r_r13 = cpy_r_r10 & 1;
    cpy_r_r14 = cpy_r_r13 != 0;
    if (!cpy_r_r14) goto CPyL7;
CPyL6: ;
    cpy_r_r15 = CPyTagged_IsLt_(cpy_r_r10, cpy_r_k);
    if (cpy_r_r15) {
        goto CPyL8;
    } else
        goto CPyL9;
CPyL7: ;
    cpy_r_r16 = (Py_ssize_t)cpy_r_k > (Py_ssize_t)cpy_r_r10;
    if (!cpy_r_r16) goto CPyL9;
CPyL8: ;
    return 0;
CPyL9: ;
    cpy_r_r17 = PySet_New(NULL);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "N_k", 167, CPyStatic_words___globals);
        goto CPyL20;
    }
    cpy_r_r18 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r18);
    cpy_r_r19 = (CPyPtr)((CPyPtr)cpy_r_r18 + offsetof(PyVarObject, ob_size));
    cpy_r_r20 = *(int64_t *)cpy_r_r19;
    CPy_DECREF(cpy_r_r18);
    cpy_r_r21 = cpy_r_r20 << 1;
    cpy_r_r22 = CPyTagged_Subtract(cpy_r_r21, cpy_r_k);
    cpy_r_r23 = CPyTagged_Add(cpy_r_r22, 2);
    CPyTagged_DECREF(cpy_r_r22);
    cpy_r_r24 = 0;
    CPyTagged_INCREF(cpy_r_r24);
    cpy_r_i = cpy_r_r24;
    CPyTagged_DECREF(cpy_r_i);
CPyL11: ;
    cpy_r_r25 = cpy_r_r24 & 1;
    cpy_r_r26 = cpy_r_r25 != 0;
    if (cpy_r_r26) goto CPyL13;
    cpy_r_r27 = cpy_r_r23 & 1;
    cpy_r_r28 = cpy_r_r27 != 0;
    if (!cpy_r_r28) goto CPyL14;
CPyL13: ;
    cpy_r_r29 = CPyTagged_IsLt_(cpy_r_r24, cpy_r_r23);
    if (cpy_r_r29) {
        goto CPyL15;
    } else
        goto CPyL21;
CPyL14: ;
    cpy_r_r30 = (Py_ssize_t)cpy_r_r24 < (Py_ssize_t)cpy_r_r23;
    if (!cpy_r_r30) goto CPyL21;
CPyL15: ;
    CPyTagged_INCREF(cpy_r_r24);
    cpy_r_i = cpy_r_r24;
    cpy_r_r31 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r31);
    cpy_r_r32 = CPyTagged_Add(cpy_r_i, cpy_r_k);
    cpy_r_r33 = CPySequenceTuple_GetSlice(cpy_r_r31, cpy_r_i, cpy_r_r32);
    CPy_DECREF(cpy_r_r31);
    CPyTagged_DECREF(cpy_r_i);
    CPyTagged_DECREF(cpy_r_r32);
    if (unlikely(cpy_r_r33 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "N_k", 167, CPyStatic_words___globals);
        goto CPyL22;
    }
    if (likely(PyTuple_Check(cpy_r_r33)))
        cpy_r_r34 = cpy_r_r33;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "N_k", 167, CPyStatic_words___globals, "tuple", cpy_r_r33);
        goto CPyL22;
    }
    cpy_r_r35 = PySet_Add(cpy_r_r17, cpy_r_r34);
    CPy_DECREF(cpy_r_r34);
    cpy_r_r36 = cpy_r_r35 >= 0;
    if (unlikely(!cpy_r_r36)) {
        CPy_AddTraceback("tandem/words.py", "N_k", 167, CPyStatic_words___globals);
        goto CPyL22;
    }
    cpy_r_r37 = CPyTagged_Add(cpy_r_r24, 2);
    CPyTagged_DECREF(cpy_r_r24);
    cpy_r_r24 = cpy_r_r37;
    goto CPyL11;
CPyL19: ;
    cpy_r_r38 = (CPyPtr)((CPyPtr)cpy_r_r17 + offsetof(PySetObject, used));
    cpy_r_r39 = *(int64_t *)cpy_r_r38;
    CPy_DECREF(cpy_r_r17);
    cpy_r_r40 = cpy_r_r39 << 1;
    return cpy_r_r40;
CPyL20: ;
    cpy_r_r41 = CPY_INT_TAG;
    return cpy_r_r41;
CPyL21: ;
    CPyTagged_DECREF(cpy_r_r23);
    CPyTagged_DECREF(cpy_r_r24);
    goto CPyL19;
CPyL22: ;
    CPy_DecRef(cpy_r_r17);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_r24);
    goto CPyL20;
}
        
        PyObject *CPyPy_words___Word___N_k(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {"k", 0};
            static CPyArg_Parser parser = {"O:N_k", kwlist, 0};
            PyObject *obj_k;
            if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_k)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            CPyTagged arg_k;
            if (likely(PyLong_Check(obj_k)))
                arg_k = CPyTagged_BorrowFromObject(obj_k);
            else {
                CPy_TypeError("int", obj_k); goto fail;
            }
            CPyTagged retval = CPyDef_words___Word___N_k(arg_self, arg_k);
            if (retval == CPY_INT_TAG) {
                return NULL;
            }
            PyObject *retbox = CPyTagged_StealAsObject(retval);
            return retbox;
fail: ;
            CPy_AddTraceback("tandem/words.py", "N_k", 164, CPyStatic_words___globals);
            return NULL;
        }
        
tuple_T2FI CPyDef_words___Word___best_kmer_lower_bound(PyObject *cpy_r_self) {
    double cpy_r_best;
    CPyTagged cpy_r_best_k;
    PyObject *cpy_r_r0;
    CPyPtr cpy_r_r1;
    int64_t cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_r5;
    CPyTagged cpy_r_k;
    int64_t cpy_r_r6;
    char cpy_r_r7;
    int64_t cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    char cpy_r_r11;
    CPyTagged cpy_r_r12;
    CPyTagged cpy_r_r13;
    double cpy_r_r14;
    char cpy_r_r15;
    char cpy_r_r16;
    PyObject *cpy_r_r17;
    CPyTagged cpy_r_r18;
    int64_t cpy_r_r19;
    char cpy_r_r20;
    int64_t cpy_r_r21;
    char cpy_r_r22;
    char cpy_r_r23;
    char cpy_r_r24;
    char cpy_r_r25;
    char cpy_r_r26;
    CPyTagged cpy_r_r27;
    tuple_T2FI cpy_r_r28;
    tuple_T2FI cpy_r_r29;
    cpy_r_best = 0.0;
    cpy_r_best_k = 4;
    cpy_r_r0 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r0);
    cpy_r_r1 = (CPyPtr)((CPyPtr)cpy_r_r0 + offsetof(PyVarObject, ob_size));
    cpy_r_r2 = *(int64_t *)cpy_r_r1;
    CPy_DECREF(cpy_r_r0);
    cpy_r_r3 = cpy_r_r2 << 1;
    cpy_r_r4 = CPyTagged_Add(cpy_r_r3, 2);
    cpy_r_r5 = 4;
    CPyTagged_INCREF(cpy_r_r5);
    cpy_r_k = cpy_r_r5;
    CPyTagged_DECREF(cpy_r_k);
CPyL1: ;
    cpy_r_r6 = cpy_r_r5 & 1;
    cpy_r_r7 = cpy_r_r6 != 0;
    if (cpy_r_r7) goto CPyL3;
    cpy_r_r8 = cpy_r_r4 & 1;
    cpy_r_r9 = cpy_r_r8 != 0;
    if (!cpy_r_r9) goto CPyL4;
CPyL3: ;
    cpy_r_r10 = CPyTagged_IsLt_(cpy_r_r5, cpy_r_r4);
    if (cpy_r_r10) {
        goto CPyL5;
    } else
        goto CPyL18;
CPyL4: ;
    cpy_r_r11 = (Py_ssize_t)cpy_r_r5 < (Py_ssize_t)cpy_r_r4;
    if (!cpy_r_r11) goto CPyL18;
CPyL5: ;
    CPyTagged_INCREF(cpy_r_r5);
    cpy_r_k = cpy_r_r5;
    cpy_r_r12 = CPyDef_words___Word___N_k(cpy_r_self, cpy_r_k);
    if (unlikely(cpy_r_r12 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "best_kmer_lower_bound", 172, CPyStatic_words___globals);
        goto CPyL19;
    }
    cpy_r_r13 = CPyTagged_Subtract(cpy_r_k, 2);
    cpy_r_r14 = CPyTagged_TrueDivide(cpy_r_r12, cpy_r_r13);
    CPyTagged_DECREF(cpy_r_r13);
    cpy_r_r15 = cpy_r_r14 == -113.0;
    if (unlikely(cpy_r_r15)) goto CPyL8;
CPyL7: ;
    cpy_r_r16 = cpy_r_r14 > cpy_r_best;
    if (cpy_r_r16) {
        goto CPyL20;
    } else
        goto CPyL10;
CPyL8: ;
    cpy_r_r17 = PyErr_Occurred();
    if (unlikely(cpy_r_r17 != NULL)) {
        CPy_AddTraceback("tandem/words.py", "best_kmer_lower_bound", 173, CPyStatic_words___globals);
        goto CPyL21;
    } else
        goto CPyL7;
CPyL9: ;
    CPyTagged_INCREF(cpy_r_k);
    cpy_r_r18 = cpy_r_k;
    cpy_r_best = cpy_r_r14;
    cpy_r_best_k = cpy_r_r18;
CPyL10: ;
    cpy_r_r19 = cpy_r_r12 & 1;
    cpy_r_r20 = cpy_r_r19 != 0;
    if (cpy_r_r20) goto CPyL12;
    cpy_r_r21 = cpy_r_k & 1;
    cpy_r_r22 = cpy_r_r21 != 0;
    if (!cpy_r_r22) goto CPyL13;
CPyL12: ;
    cpy_r_r23 = CPyTagged_IsLt_(cpy_r_k, cpy_r_r12);
    cpy_r_r24 = cpy_r_r23 ^ 1;
    cpy_r_r25 = cpy_r_r24;
    goto CPyL14;
CPyL13: ;
    cpy_r_r26 = (Py_ssize_t)cpy_r_r12 <= (Py_ssize_t)cpy_r_k;
    cpy_r_r25 = cpy_r_r26;
CPyL14: ;
    CPyTagged_DECREF(cpy_r_r12);
    CPyTagged_DECREF(cpy_r_k);
    if (cpy_r_r25) goto CPyL18;
    cpy_r_r27 = CPyTagged_Add(cpy_r_r5, 2);
    CPyTagged_DECREF(cpy_r_r5);
    cpy_r_r5 = cpy_r_r27;
    goto CPyL1;
CPyL16: ;
    cpy_r_r28.f0 = cpy_r_best;
    cpy_r_r28.f1 = cpy_r_best_k;
    return cpy_r_r28;
CPyL17: ;
    tuple_T2FI __tmp82 = { -113.0, CPY_INT_TAG };
    cpy_r_r29 = __tmp82;
    return cpy_r_r29;
CPyL18: ;
    CPyTagged_DECREF(cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r5);
    goto CPyL16;
CPyL19: ;
    CPyTagged_DecRef(cpy_r_best_k);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_k);
    goto CPyL17;
CPyL20: ;
    CPyTagged_DECREF(cpy_r_best_k);
    goto CPyL9;
CPyL21: ;
    CPyTagged_DecRef(cpy_r_best_k);
    CPyTagged_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_k);
    CPyTagged_DecRef(cpy_r_r12);
    goto CPyL17;
}
        
        PyObject *CPyPy_words___Word___best_kmer_lower_bound(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":best_kmer_lower_bound", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            tuple_T2FI retval = CPyDef_words___Word___best_kmer_lower_bound(arg_self);
            if (retval.f1 == CPY_INT_TAG) {
                return NULL;
            }
            PyObject *retbox = PyTuple_New(2);
            if (unlikely(retbox == NULL))
                CPyError_OutOfMemory();
            PyObject *__tmp83 = PyFloat_FromDouble(retval.f0);
            PyTuple_SET_ITEM(retbox, 0, __tmp83);
            PyObject *__tmp84 = CPyTagged_StealAsObject(retval.f1);
            PyTuple_SET_ITEM(retbox, 1, __tmp84);
            return retbox;
fail: ;
            CPy_AddTraceback("tandem/words.py", "best_kmer_lower_bound", 169, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word___pattern(PyObject *cpy_r_self) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    CPyPtr cpy_r_r2;
    int64_t cpy_r_r3;
    PyObject *cpy_r_r4;
    int64_t cpy_r_r5;
    char cpy_r_r6;
    PyObject *cpy_r_r7;
    CPyTagged cpy_r_r8;
    int64_t cpy_r_r9;
    CPyTagged cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    CPyTagged cpy_r_r14;
    PyObject *cpy_r_r15;
    int64_t cpy_r_r16;
    int64_t cpy_r_r17;
    CPyTagged cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    cpy_r_r0 = PyDict_New();
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "pattern", 187, CPyStatic_words___globals);
        goto CPyL11;
    }
    cpy_r_r1 = ((tandem___words___WordObject *)cpy_r_self)->_data;
    CPy_INCREF(cpy_r_r1);
    cpy_r_r2 = (CPyPtr)((CPyPtr)cpy_r_r1 + offsetof(PyVarObject, ob_size));
    cpy_r_r3 = *(int64_t *)cpy_r_r2;
    cpy_r_r4 = PyTuple_New(cpy_r_r3);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "pattern", 188, CPyStatic_words___globals);
        goto CPyL12;
    }
    cpy_r_r5 = 0;
CPyL3: ;
    cpy_r_r6 = cpy_r_r5 < cpy_r_r3;
    if (!cpy_r_r6) goto CPyL13;
    cpy_r_r7 = CPySequenceTuple_GetItemUnsafe(cpy_r_r1, cpy_r_r5);
    if (likely(PyLong_Check(cpy_r_r7)))
        cpy_r_r8 = CPyTagged_FromObject(cpy_r_r7);
    else {
        CPy_TypeError("int", cpy_r_r7); cpy_r_r8 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r7);
    if (unlikely(cpy_r_r8 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "pattern", 188, CPyStatic_words___globals);
        goto CPyL14;
    }
    cpy_r_r9 = PyDict_Size(cpy_r_r0);
    cpy_r_r10 = cpy_r_r9 << 1;
    cpy_r_r11 = CPyTagged_StealAsObject(cpy_r_r8);
    cpy_r_r12 = CPyTagged_StealAsObject(cpy_r_r10);
    cpy_r_r13 = CPyDict_SetDefault(cpy_r_r0, cpy_r_r11, cpy_r_r12);
    CPy_DECREF(cpy_r_r11);
    CPy_DECREF(cpy_r_r12);
    if (unlikely(cpy_r_r13 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "pattern", 188, CPyStatic_words___globals);
        goto CPyL14;
    }
    if (likely(PyLong_Check(cpy_r_r13)))
        cpy_r_r14 = CPyTagged_FromObject(cpy_r_r13);
    else {
        CPy_TypeError("int", cpy_r_r13); cpy_r_r14 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r13);
    if (unlikely(cpy_r_r14 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/words.py", "pattern", 188, CPyStatic_words___globals);
        goto CPyL14;
    }
    cpy_r_r15 = CPyTagged_StealAsObject(cpy_r_r14);
    CPySequenceTuple_SetItemUnsafe(cpy_r_r4, cpy_r_r5, cpy_r_r15);
    cpy_r_r16 = cpy_r_r5 + 1;
    cpy_r_r5 = cpy_r_r16;
    goto CPyL3;
CPyL9: ;
    cpy_r_r17 = PyDict_Size(cpy_r_r0);
    CPy_DECREF(cpy_r_r0);
    cpy_r_r18 = cpy_r_r17 << 1;
    cpy_r_r19 = CPyTagged_StealAsObject(cpy_r_r18);
    cpy_r_r20 = CPyDef_words___Word(cpy_r_r4, cpy_r_r19);
    CPy_DECREF(cpy_r_r4);
    CPy_DECREF(cpy_r_r19);
    if (unlikely(cpy_r_r20 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "pattern", 189, CPyStatic_words___globals);
        goto CPyL11;
    }
    return cpy_r_r20;
CPyL11: ;
    cpy_r_r21 = NULL;
    return cpy_r_r21;
CPyL12: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    goto CPyL11;
CPyL13: ;
    CPy_DECREF(cpy_r_r1);
    goto CPyL9;
CPyL14: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r4);
    goto CPyL11;
}
        
        PyObject *CPyPy_words___Word___pattern(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj_self = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":pattern", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg_self;
            if (likely(Py_TYPE(obj_self) == CPyType_words___Word))
                arg_self = obj_self;
            else {
                CPy_TypeError("tandem.words.Word", obj_self); 
                goto fail;
            }
            PyObject *retval = CPyDef_words___Word___pattern(arg_self);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "pattern", 185, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___all_words_Word_gen_____mypyc_generator_helper__(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_type, PyObject *cpy_r_value, PyObject *cpy_r_traceback, PyObject *cpy_r_arg, PyObject **cpy_r_stop_iter_ptr) {
    PyObject *cpy_r_r0;
    int32_t cpy_r_r1;
    PyObject *cpy_r_r2;
    char cpy_r_r3;
    CPyTagged cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject **cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    CPyTagged cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject **cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    char cpy_r_r21;
    char cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    char cpy_r_r26;
    PyObject *cpy_r_r27;
    CPyTagged cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    char cpy_r_r31;
    PyObject *cpy_r_r32;
    char cpy_r_r33;
    char cpy_r_r34;
    PyObject *cpy_r_r35;
    char cpy_r_r36;
    char cpy_r_r37;
    char cpy_r_r38;
    char cpy_r_r39;
    PyObject *cpy_r_r40;
    cpy_r_r0 = ((tandem___words___all_words_Word_genObject *)cpy_r___mypyc_self__)->___mypyc_env__;
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AttributeError("tandem/words.py", "all_words", "all_words_Word_gen", "__mypyc_env__", 196, CPyStatic_words___globals);
        goto CPyL35;
    }
    CPy_INCREF_NO_IMM(cpy_r_r0);
CPyL1: ;
    cpy_r_r1 = ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_next_label__;
    goto CPyL31;
CPyL2: ;
    cpy_r_r2 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r3 = cpy_r_type != cpy_r_r2;
    if (cpy_r_r3) {
        goto CPyL36;
    } else
        goto CPyL5;
CPyL3: ;
    CPyErr_SetObjectAndTraceback(cpy_r_type, cpy_r_value, cpy_r_traceback);
    if (unlikely(!0)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 196, CPyStatic_words___globals);
        goto CPyL35;
    }
    CPy_Unreachable();
CPyL5: ;
    cpy_r_r4 = ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__k;
    if (unlikely(cpy_r_r4 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/words.py", "all_words", "all_words_Word_env", "k", 197, CPyStatic_words___globals);
        goto CPyL37;
    }
    CPyTagged_INCREF(cpy_r_r4);
CPyL6: ;
    cpy_r_r5 = (PyObject *)&PyRange_Type;
    cpy_r_r6 = CPyTagged_StealAsObject(cpy_r_r4);
    PyObject *cpy_r_r7[1] = {cpy_r_r6};
    cpy_r_r8 = (PyObject **)&cpy_r_r7;
    cpy_r_r9 = PyObject_Vectorcall(cpy_r_r5, cpy_r_r8, 1, 0);
    if (unlikely(cpy_r_r9 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 197, CPyStatic_words___globals);
        goto CPyL38;
    }
    CPy_DECREF(cpy_r_r6);
    if (likely(PyRange_Check(cpy_r_r9)))
        cpy_r_r10 = cpy_r_r9;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "all_words", 197, CPyStatic_words___globals, "range", cpy_r_r9);
        goto CPyL37;
    }
    cpy_r_r11 = ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__n;
    if (unlikely(cpy_r_r11 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/words.py", "all_words", "all_words_Word_env", "n", 197, CPyStatic_words___globals);
        goto CPyL39;
    }
    CPyTagged_INCREF(cpy_r_r11);
CPyL9: ;
    cpy_r_r12 = CPyModule_itertools;
    cpy_r_r13 = CPyStatics[38]; /* 'product' */
    cpy_r_r14 = CPyObject_GetAttr(cpy_r_r12, cpy_r_r13);
    if (unlikely(cpy_r_r14 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 197, CPyStatic_words___globals);
        goto CPyL40;
    }
    cpy_r_r15 = CPyTagged_StealAsObject(cpy_r_r11);
    PyObject *cpy_r_r16[2] = {cpy_r_r10, cpy_r_r15};
    cpy_r_r17 = (PyObject **)&cpy_r_r16;
    cpy_r_r18 = CPyStatics[219]; /* ('repeat',) */
    cpy_r_r19 = PyObject_Vectorcall(cpy_r_r14, cpy_r_r17, 1, cpy_r_r18);
    CPy_DECREF(cpy_r_r14);
    if (unlikely(cpy_r_r19 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 197, CPyStatic_words___globals);
        goto CPyL41;
    }
    CPy_DECREF(cpy_r_r10);
    CPy_DECREF(cpy_r_r15);
    cpy_r_r20 = PyObject_GetIter(cpy_r_r19);
    if (unlikely(cpy_r_r20 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 197, CPyStatic_words___globals);
        goto CPyL42;
    }
    if (((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_temp__0 != NULL) {
        CPy_DECREF(((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_temp__0);
    }
    ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_temp__0 = cpy_r_r19;
    cpy_r_r21 = 1;
    if (!cpy_r_r21) goto CPyL43;
    if (((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_temp__1 != NULL) {
        CPy_DECREF(((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_temp__1);
    }
    ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_temp__1 = cpy_r_r20;
    cpy_r_r22 = 1;
    if (!cpy_r_r22) goto CPyL37;
CPyL14: ;
    cpy_r_r23 = ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_temp__1;
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AttributeError("tandem/words.py", "all_words", "all_words_Word_env", "__mypyc_temp__1", 197, CPyStatic_words___globals);
        goto CPyL37;
    }
    CPy_INCREF(cpy_r_r23);
CPyL15: ;
    cpy_r_r24 = PyIter_Next(cpy_r_r23);
    CPy_DECREF(cpy_r_r23);
    if (cpy_r_r24 == NULL) goto CPyL25;
    if (likely(PyTuple_Check(cpy_r_r24)))
        cpy_r_r25 = cpy_r_r24;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "all_words", 197, CPyStatic_words___globals, "tuple", cpy_r_r24);
        goto CPyL37;
    }
    if (((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__w != NULL) {
        CPy_DECREF(((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__w);
    }
    ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__w = cpy_r_r25;
    cpy_r_r26 = 1;
    if (unlikely(!cpy_r_r26)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 197, CPyStatic_words___globals);
        goto CPyL37;
    }
    cpy_r_r27 = ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__w;
    if (unlikely(cpy_r_r27 == NULL)) {
        CPy_AttributeError("tandem/words.py", "all_words", "all_words_Word_env", "w", 198, CPyStatic_words___globals);
        goto CPyL37;
    }
    CPy_INCREF(cpy_r_r27);
CPyL19: ;
    cpy_r_r28 = ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__k;
    if (unlikely(cpy_r_r28 == CPY_INT_TAG)) {
        CPy_AttributeError("tandem/words.py", "all_words", "all_words_Word_env", "k", 198, CPyStatic_words___globals);
        goto CPyL44;
    }
    CPyTagged_INCREF(cpy_r_r28);
CPyL20: ;
    cpy_r_r29 = CPyTagged_StealAsObject(cpy_r_r28);
    cpy_r_r30 = CPyDef_words___Word(cpy_r_r27, cpy_r_r29);
    CPy_DECREF(cpy_r_r27);
    CPy_DECREF(cpy_r_r29);
    if (unlikely(cpy_r_r30 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 198, CPyStatic_words___globals);
        goto CPyL37;
    }
    ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_next_label__ = 1;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    return cpy_r_r30;
CPyL22: ;
    cpy_r_r32 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r33 = cpy_r_type != cpy_r_r32;
    if (cpy_r_r33) {
        goto CPyL45;
    } else
        goto CPyL14;
CPyL23: ;
    CPyErr_SetObjectAndTraceback(cpy_r_type, cpy_r_value, cpy_r_traceback);
    if (unlikely(!0)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 198, CPyStatic_words___globals);
        goto CPyL35;
    }
    CPy_Unreachable();
CPyL25: ;
    cpy_r_r34 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r34)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 197, CPyStatic_words___globals);
        goto CPyL37;
    }
    cpy_r_r35 = Py_None;
    ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_next_label__ = -1;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    if (cpy_r_stop_iter_ptr != NULL) goto CPyL30;
    CPyGen_SetStopIterationValue(cpy_r_r35);
    if (!0) goto CPyL35;
    CPy_Unreachable();
CPyL30: ;
    *(PyObject * *)cpy_r_stop_iter_ptr = cpy_r_r35;
    return 0;
CPyL31: ;
    cpy_r_r37 = cpy_r_r1 == 0;
    if (cpy_r_r37) goto CPyL2;
    cpy_r_r38 = cpy_r_r1 == 1;
    if (cpy_r_r38) {
        goto CPyL22;
    } else
        goto CPyL46;
CPyL33: ;
    PyErr_SetNone(PyExc_StopIteration);
    cpy_r_r39 = 0;
    if (unlikely(!cpy_r_r39)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 196, CPyStatic_words___globals);
        goto CPyL35;
    }
    CPy_Unreachable();
CPyL35: ;
    cpy_r_r40 = NULL;
    return cpy_r_r40;
CPyL36: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    goto CPyL3;
CPyL37: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    goto CPyL35;
CPyL38: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r6);
    goto CPyL35;
CPyL39: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r10);
    goto CPyL35;
CPyL40: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    goto CPyL35;
CPyL41: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r10);
    CPy_DecRef(cpy_r_r15);
    goto CPyL35;
CPyL42: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r19);
    goto CPyL35;
CPyL43: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    CPy_DECREF(cpy_r_r20);
    goto CPyL35;
CPyL44: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r27);
    goto CPyL35;
CPyL45: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    goto CPyL23;
CPyL46: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    goto CPyL33;
}
        
PyObject *CPyDef_words___all_words_Word_gen_____next__(PyObject *cpy_r___mypyc_self__) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    cpy_r_r0 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r1 = CPyDef_words___all_words_Word_gen_____mypyc_generator_helper__(cpy_r___mypyc_self__, cpy_r_r0, cpy_r_r0, cpy_r_r0, cpy_r_r0, 0);
    if (cpy_r_r1 == NULL) goto CPyL2;
    return cpy_r_r1;
CPyL2: ;
    cpy_r_r2 = NULL;
    return cpy_r_r2;
}
        
        PyObject *CPyPy_words___all_words_Word_gen_____next__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj___mypyc_self__ = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":__next__", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg___mypyc_self__;
            if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_words___all_words_Word_gen))
                arg___mypyc_self__ = obj___mypyc_self__;
            else {
                CPy_TypeError("tandem.words.all_words_Word_gen", obj___mypyc_self__); 
                goto fail;
            }
            PyObject *retval = CPyDef_words___all_words_Word_gen_____next__(arg___mypyc_self__);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "__next__", -1, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___all_words_Word_gen___send(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_arg) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    cpy_r_r0 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r1 = CPyDef_words___all_words_Word_gen_____mypyc_generator_helper__(cpy_r___mypyc_self__, cpy_r_r0, cpy_r_r0, cpy_r_r0, cpy_r_arg, 0);
    if (cpy_r_r1 == NULL) goto CPyL2;
    return cpy_r_r1;
CPyL2: ;
    cpy_r_r2 = NULL;
    return cpy_r_r2;
}
        
        PyObject *CPyPy_words___all_words_Word_gen___send(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj___mypyc_self__ = self;
            static const char * const kwlist[] = {"arg", 0};
            static CPyArg_Parser parser = {"O:send", kwlist, 0};
            PyObject *obj_arg;
            if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_arg)) {
                return NULL;
            }
            PyObject *arg___mypyc_self__;
            if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_words___all_words_Word_gen))
                arg___mypyc_self__ = obj___mypyc_self__;
            else {
                CPy_TypeError("tandem.words.all_words_Word_gen", obj___mypyc_self__); 
                goto fail;
            }
            PyObject *arg_arg = obj_arg;
            PyObject *retval = CPyDef_words___all_words_Word_gen___send(arg___mypyc_self__, arg_arg);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "send", -1, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___all_words_Word_gen_____iter__(PyObject *cpy_r___mypyc_self__) {
    CPy_INCREF_NO_IMM(cpy_r___mypyc_self__);
    return cpy_r___mypyc_self__;
}
        
        PyObject *CPyPy_words___all_words_Word_gen_____iter__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj___mypyc_self__ = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":__iter__", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg___mypyc_self__;
            if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_words___all_words_Word_gen))
                arg___mypyc_self__ = obj___mypyc_self__;
            else {
                CPy_TypeError("tandem.words.all_words_Word_gen", obj___mypyc_self__); 
                goto fail;
            }
            PyObject *retval = CPyDef_words___all_words_Word_gen_____iter__(arg___mypyc_self__);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "__iter__", -1, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___all_words_Word_gen___throw(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_type, PyObject *cpy_r_value, PyObject *cpy_r_traceback) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    cpy_r_r0 = (PyObject *)&_Py_NoneStruct;
    if (cpy_r_value != NULL) goto CPyL7;
    CPy_INCREF(cpy_r_r0);
    cpy_r_value = cpy_r_r0;
CPyL2: ;
    if (cpy_r_traceback != NULL) goto CPyL8;
    CPy_INCREF(cpy_r_r0);
    cpy_r_traceback = cpy_r_r0;
CPyL4: ;
    cpy_r_r1 = CPyDef_words___all_words_Word_gen_____mypyc_generator_helper__(cpy_r___mypyc_self__, cpy_r_type, cpy_r_value, cpy_r_traceback, cpy_r_r0, 0);
    CPy_DECREF(cpy_r_value);
    CPy_DECREF(cpy_r_traceback);
    if (cpy_r_r1 == NULL) goto CPyL6;
    return cpy_r_r1;
CPyL6: ;
    cpy_r_r2 = NULL;
    return cpy_r_r2;
CPyL7: ;
    CPy_INCREF(cpy_r_value);
    goto CPyL2;
CPyL8: ;
    CPy_INCREF(cpy_r_traceback);
    goto CPyL4;
}
        
        PyObject *CPyPy_words___all_words_Word_gen___throw(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj___mypyc_self__ = self;
            static const char * const kwlist[] = {"type", "value", "traceback", 0};
            static CPyArg_Parser parser = {"O|OO:throw", kwlist, 0};
            PyObject *obj_type;
            PyObject *obj_value = NULL;
            PyObject *obj_traceback = NULL;
            if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_type, &obj_value, &obj_traceback)) {
                return NULL;
            }
            PyObject *arg___mypyc_self__;
            if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_words___all_words_Word_gen))
                arg___mypyc_self__ = obj___mypyc_self__;
            else {
                CPy_TypeError("tandem.words.all_words_Word_gen", obj___mypyc_self__); 
                goto fail;
            }
            PyObject *arg_type = obj_type;
            PyObject *arg_value;
            if (obj_value == NULL) {
                arg_value = NULL;
            } else {
                arg_value = obj_value; 
            }
            PyObject *arg_traceback;
            if (obj_traceback == NULL) {
                arg_traceback = NULL;
            } else {
                arg_traceback = obj_traceback; 
            }
            PyObject *retval = CPyDef_words___all_words_Word_gen___throw(arg___mypyc_self__, arg_type, arg_value, arg_traceback);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "throw", -1, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___all_words_Word_gen___close(PyObject *cpy_r___mypyc_self__) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    tuple_T3OOO cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    tuple_T2OO cpy_r_r10;
    PyObject *cpy_r_r11;
    char cpy_r_r12;
    PyObject *cpy_r_r13;
    char cpy_r_r14;
    PyObject *cpy_r_r15;
    cpy_r_r0 = CPyModule_builtins;
    cpy_r_r1 = CPyStatics[15]; /* 'GeneratorExit' */
    cpy_r_r2 = CPyObject_GetAttr(cpy_r_r0, cpy_r_r1);
    if (cpy_r_r2 == NULL) goto CPyL3;
    cpy_r_r3 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r4 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r5 = CPyDef_words___all_words_Word_gen___throw(cpy_r___mypyc_self__, cpy_r_r2, cpy_r_r3, cpy_r_r4);
    if (cpy_r_r5 != NULL) goto CPyL11;
CPyL3: ;
    cpy_r_r6 = CPy_CatchError();
    cpy_r_r7 = CPyModule_builtins;
    cpy_r_r8 = CPyStatics[16]; /* 'StopIteration' */
    cpy_r_r9 = CPyObject_GetAttr(cpy_r_r7, cpy_r_r8);
    if (cpy_r_r9 == NULL) goto CPyL12;
    cpy_r_r10.f0 = cpy_r_r2;
    cpy_r_r10.f1 = cpy_r_r9;
    cpy_r_r11 = PyTuple_New(2);
    if (unlikely(cpy_r_r11 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp85 = cpy_r_r10.f0;
    PyTuple_SET_ITEM(cpy_r_r11, 0, __tmp85);
    PyObject *__tmp86 = cpy_r_r10.f1;
    PyTuple_SET_ITEM(cpy_r_r11, 1, __tmp86);
    cpy_r_r12 = CPy_ExceptionMatches(cpy_r_r11);
    CPy_DECREF(cpy_r_r11);
    if (!cpy_r_r12) goto CPyL13;
    CPy_RestoreExcInfo(cpy_r_r6);
    CPy_DECREF(cpy_r_r6.f0);
    CPy_DECREF(cpy_r_r6.f1);
    CPy_DECREF(cpy_r_r6.f2);
    cpy_r_r13 = (PyObject *)&_Py_NoneStruct;
    CPy_INCREF(cpy_r_r13);
    return cpy_r_r13;
CPyL6: ;
    CPy_Reraise();
    if (!0) goto CPyL10;
    CPy_Unreachable();
CPyL8: ;
    PyErr_SetString(PyExc_RuntimeError, "generator ignored GeneratorExit");
    cpy_r_r14 = 0;
    if (!cpy_r_r14) goto CPyL10;
    CPy_Unreachable();
CPyL10: ;
    cpy_r_r15 = NULL;
    return cpy_r_r15;
CPyL11: ;
    CPy_DECREF(cpy_r_r2);
    CPy_DECREF(cpy_r_r5);
    goto CPyL8;
CPyL12: ;
    CPy_DECREF(cpy_r_r2);
    CPy_DECREF(cpy_r_r6.f0);
    CPy_DECREF(cpy_r_r6.f1);
    CPy_DECREF(cpy_r_r6.f2);
    goto CPyL10;
CPyL13: ;
    CPy_DECREF(cpy_r_r6.f0);
    CPy_DECREF(cpy_r_r6.f1);
    CPy_DECREF(cpy_r_r6.f2);
    goto CPyL6;
}
        
        PyObject *CPyPy_words___all_words_Word_gen___close(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj___mypyc_self__ = self;
            static const char * const kwlist[] = {0};
            static CPyArg_Parser parser = {":close", kwlist, 0};
            if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                return NULL;
            }
            PyObject *arg___mypyc_self__;
            if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_words___all_words_Word_gen))
                arg___mypyc_self__ = obj___mypyc_self__;
            else {
                CPy_TypeError("tandem.words.all_words_Word_gen", obj___mypyc_self__); 
                goto fail;
            }
            PyObject *retval = CPyDef_words___all_words_Word_gen___close(arg___mypyc_self__);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "close", -1, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word___all_words(CPyTagged cpy_r_n, CPyTagged cpy_r_k) {
    PyObject *cpy_r_r0;
    char cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    PyObject *cpy_r_r6;
    cpy_r_r0 = CPyDef_words___all_words_Word_env();
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 196, CPyStatic_words___globals);
        goto CPyL6;
    }
    CPyTagged_INCREF(cpy_r_n);
    if (((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__n != CPY_INT_TAG) {
        CPyTagged_DECREF(((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__n);
    }
    ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__n = cpy_r_n;
    cpy_r_r1 = 1;
    if (unlikely(!cpy_r_r1)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 196, CPyStatic_words___globals);
        goto CPyL7;
    }
    CPyTagged_INCREF(cpy_r_k);
    if (((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__k != CPY_INT_TAG) {
        CPyTagged_DECREF(((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__k);
    }
    ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_generator_attribute__k = cpy_r_k;
    cpy_r_r2 = 1;
    if (unlikely(!cpy_r_r2)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 196, CPyStatic_words___globals);
        goto CPyL7;
    }
    cpy_r_r3 = CPyDef_words___all_words_Word_gen();
    if (unlikely(cpy_r_r3 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 196, CPyStatic_words___globals);
        goto CPyL7;
    }
    CPy_INCREF_NO_IMM(cpy_r_r0);
    if (((tandem___words___all_words_Word_genObject *)cpy_r_r3)->___mypyc_env__ != NULL) {
        CPy_DECREF_NO_IMM(((tandem___words___all_words_Word_genObject *)cpy_r_r3)->___mypyc_env__);
    }
    ((tandem___words___all_words_Word_genObject *)cpy_r_r3)->___mypyc_env__ = cpy_r_r0;
    cpy_r_r4 = 1;
    if (unlikely(!cpy_r_r4)) {
        CPy_AddTraceback("tandem/words.py", "all_words", 196, CPyStatic_words___globals);
        goto CPyL8;
    }
    ((tandem___words___all_words_Word_envObject *)cpy_r_r0)->___mypyc_next_label__ = 0;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    return cpy_r_r3;
CPyL6: ;
    cpy_r_r6 = NULL;
    return cpy_r_r6;
CPyL7: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL6;
CPyL8: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r3);
    goto CPyL6;
}
        
        PyObject *CPyPy_words___Word___all_words(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            static const char * const kwlist[] = {"n", "k", 0};
            static CPyArg_Parser parser = {"OO:all_words", kwlist, 0};
            PyObject *obj_n;
            PyObject *obj_k;
            if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_n, &obj_k)) {
                return NULL;
            }
            CPyTagged arg_n;
            if (likely(PyLong_Check(obj_n)))
                arg_n = CPyTagged_BorrowFromObject(obj_n);
            else {
                CPy_TypeError("int", obj_n); goto fail;
            }
            CPyTagged arg_k;
            if (likely(PyLong_Check(obj_k)))
                arg_k = CPyTagged_BorrowFromObject(obj_k);
            else {
                CPy_TypeError("int", obj_k); goto fail;
            }
            PyObject *retval = CPyDef_words___Word___all_words(arg_n, arg_k);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "all_words", 196, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word___all_square_free(CPyTagged cpy_r_n, CPyTagged cpy_r_k) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    char cpy_r_r5;
    int32_t cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    PyObject *cpy_r_r9;
    cpy_r_r0 = PyList_New(0);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_square_free", 202, CPyStatic_words___globals);
        goto CPyL10;
    }
    cpy_r_r1 = CPyDef_words___Word___all_words(cpy_r_n, cpy_r_k);
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_square_free", 202, CPyStatic_words___globals);
        goto CPyL11;
    }
    cpy_r_r2 = PyObject_GetIter(cpy_r_r1);
    CPy_DECREF(cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "all_square_free", 202, CPyStatic_words___globals);
        goto CPyL11;
    }
CPyL3: ;
    cpy_r_r3 = PyIter_Next(cpy_r_r2);
    if (cpy_r_r3 == NULL) goto CPyL12;
    if (likely(Py_TYPE(cpy_r_r3) == CPyType_words___Word))
        cpy_r_r4 = cpy_r_r3;
    else {
        CPy_TypeErrorTraceback("tandem/words.py", "all_square_free", 202, CPyStatic_words___globals, "tandem.words.Word", cpy_r_r3);
        goto CPyL13;
    }
    cpy_r_r5 = CPyDef_words___Word___is_square_free(cpy_r_r4);
    if (unlikely(cpy_r_r5 == 2)) {
        CPy_AddTraceback("tandem/words.py", "all_square_free", 202, CPyStatic_words___globals);
        goto CPyL14;
    }
CPyL6: ;
    if (!cpy_r_r5) goto CPyL15;
CPyL7: ;
    cpy_r_r6 = PyList_Append(cpy_r_r0, cpy_r_r4);
    CPy_DECREF_NO_IMM(cpy_r_r4);
    cpy_r_r7 = cpy_r_r6 >= 0;
    if (unlikely(!cpy_r_r7)) {
        CPy_AddTraceback("tandem/words.py", "all_square_free", 202, CPyStatic_words___globals);
        goto CPyL13;
    } else
        goto CPyL3;
CPyL8: ;
    cpy_r_r8 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r8)) {
        CPy_AddTraceback("tandem/words.py", "all_square_free", 202, CPyStatic_words___globals);
        goto CPyL11;
    }
    return cpy_r_r0;
CPyL10: ;
    cpy_r_r9 = NULL;
    return cpy_r_r9;
CPyL11: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL10;
CPyL12: ;
    CPy_DECREF(cpy_r_r2);
    goto CPyL8;
CPyL13: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r2);
    goto CPyL10;
CPyL14: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r4);
    goto CPyL10;
CPyL15: ;
    CPy_DECREF_NO_IMM(cpy_r_r4);
    goto CPyL3;
}
        
        PyObject *CPyPy_words___Word___all_square_free(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            static const char * const kwlist[] = {"n", "k", 0};
            static CPyArg_Parser parser = {"OO:all_square_free", kwlist, 0};
            PyObject *obj_n;
            PyObject *obj_k;
            if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_n, &obj_k)) {
                return NULL;
            }
            CPyTagged arg_n;
            if (likely(PyLong_Check(obj_n)))
                arg_n = CPyTagged_BorrowFromObject(obj_n);
            else {
                CPy_TypeError("int", obj_n); goto fail;
            }
            CPyTagged arg_k;
            if (likely(PyLong_Check(obj_k)))
                arg_k = CPyTagged_BorrowFromObject(obj_k);
            else {
                CPy_TypeError("int", obj_k); goto fail;
            }
            PyObject *retval = CPyDef_words___Word___all_square_free(arg_n, arg_k);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "all_square_free", 201, CPyStatic_words___globals);
            return NULL;
        }
        
PyObject *CPyDef_words___Word_____ne__(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_rhs) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    PyObject *cpy_r_r6;
    char cpy_r_r7;
    int32_t cpy_r_r8;
    char cpy_r_r9;
    char cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    cpy_r_r0 = CPyDef_words___Word_____eq__(cpy_r___mypyc_self__, cpy_r_rhs);
    if (cpy_r_r0 == NULL) goto CPyL10;
    cpy_r_r1 = (PyObject *)&_Py_NotImplementedStruct;
    cpy_r_r2 = cpy_r_r0 == cpy_r_r1;
    if (cpy_r_r2) goto CPyL11;
    cpy_r_r3 = Py_True;
    cpy_r_r4 = cpy_r_r0 == cpy_r_r3;
    if (cpy_r_r4) {
        goto CPyL12;
    } else
        goto CPyL4;
CPyL3: ;
    cpy_r_r5 = 0;
    goto CPyL8;
CPyL4: ;
    cpy_r_r6 = Py_False;
    cpy_r_r7 = cpy_r_r0 == cpy_r_r6;
    if (cpy_r_r7) {
        goto CPyL13;
    } else
        goto CPyL6;
CPyL5: ;
    cpy_r_r5 = 1;
    goto CPyL8;
CPyL6: ;
    cpy_r_r8 = PyObject_Not(cpy_r_r0);
    CPy_DECREF(cpy_r_r0);
    cpy_r_r9 = cpy_r_r8 >= 0;
    if (!cpy_r_r9) goto CPyL10;
    cpy_r_r10 = cpy_r_r8;
    cpy_r_r5 = cpy_r_r10;
CPyL8: ;
    cpy_r_r11 = cpy_r_r5 ? Py_True : Py_False;
    return cpy_r_r11;
CPyL9: ;
    CPy_INCREF(cpy_r_r1);
    return cpy_r_r1;
CPyL10: ;
    cpy_r_r12 = NULL;
    return cpy_r_r12;
CPyL11: ;
    CPy_DECREF(cpy_r_r0);
    goto CPyL9;
CPyL12: ;
    CPy_DECREF(cpy_r_r0);
    goto CPyL3;
CPyL13: ;
    CPy_DECREF(cpy_r_r0);
    goto CPyL5;
}
        
        PyObject *CPyPy_words___Word_____ne__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
            PyObject *obj___mypyc_self__ = self;
            static const char * const kwlist[] = {"rhs", 0};
            static CPyArg_Parser parser = {"O:__ne__", kwlist, 0};
            PyObject *obj_rhs;
            if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_rhs)) {
                return NULL;
            }
            PyObject *arg___mypyc_self__;
            if (likely(Py_TYPE(obj___mypyc_self__) == CPyType_words___Word))
                arg___mypyc_self__ = obj___mypyc_self__;
            else {
                CPy_TypeError("tandem.words.Word", obj___mypyc_self__); 
                goto fail;
            }
            PyObject *arg_rhs = obj_rhs;
            PyObject *retval = CPyDef_words___Word_____ne__(arg___mypyc_self__, arg_rhs);
            return retval;
fail: ;
            CPy_AddTraceback("tandem/words.py", "__ne__", -1, CPyStatic_words___globals);
            return NULL;
        }
        
char CPyDef_words_____top_level__(void) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject **cpy_r_r5;
    void *cpy_r_r7;
    void *cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    char cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    char cpy_r_r23;
    char cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    int32_t cpy_r_r30;
    char cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    int32_t cpy_r_r34;
    char cpy_r_r35;
    char cpy_r_r36;
    char cpy_r_r37;
    cpy_r_r0 = CPyModule_builtins;
    cpy_r_r1 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r2 = cpy_r_r0 != cpy_r_r1;
    if (cpy_r_r2) goto CPyL3;
    cpy_r_r3 = CPyStatics[21]; /* 'builtins' */
    cpy_r_r4 = PyImport_Import(cpy_r_r3);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "<module>", 1, CPyStatic_words___globals);
        goto CPyL13;
    }
    CPyModule_builtins = cpy_r_r4;
    CPy_INCREF(CPyModule_builtins);
    CPy_DECREF(cpy_r_r4);
CPyL3: ;
    cpy_r_r5 = (PyObject **)&CPyModule_itertools;
    PyObject **cpy_r_r6[1] = {cpy_r_r5};
    cpy_r_r7 = (void *)&cpy_r_r6;
    int64_t cpy_r_r8[1] = {23};
    cpy_r_r9 = (void *)&cpy_r_r8;
    cpy_r_r10 = CPyStatics[221]; /* (('itertools', 'itertools', 'itertools'),) */
    cpy_r_r11 = CPyStatic_words___globals;
    cpy_r_r12 = CPyStatics[41]; /* 'tandem/words.py' */
    cpy_r_r13 = CPyStatics[42]; /* '<module>' */
    cpy_r_r14 = CPyImport_ImportMany(cpy_r_r10, cpy_r_r7, cpy_r_r11, cpy_r_r12, cpy_r_r13, cpy_r_r9);
    if (!cpy_r_r14) goto CPyL13;
    cpy_r_r15 = CPyStatics[222]; /* ('Dict', 'Iterator', 'List', 'Optional', 'Set', 'Tuple') */
    cpy_r_r16 = CPyStatics[26]; /* 'typing' */
    cpy_r_r17 = CPyStatic_words___globals;
    cpy_r_r18 = CPyImport_ImportFromMany(cpy_r_r16, cpy_r_r15, cpy_r_r15, cpy_r_r17);
    if (unlikely(cpy_r_r18 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "<module>", 24, CPyStatic_words___globals);
        goto CPyL13;
    }
    CPyModule_typing = cpy_r_r18;
    CPy_INCREF(CPyModule_typing);
    CPy_DECREF(cpy_r_r18);
    cpy_r_r19 = NULL;
    cpy_r_r20 = CPyStatics[45]; /* 'tandem.words' */
    cpy_r_r21 = (PyObject *)CPyType_words___Word_template;
    cpy_r_r22 = CPyType_FromTemplate(cpy_r_r21, cpy_r_r19, cpy_r_r20);
    if (unlikely(cpy_r_r22 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "<module>", 27, CPyStatic_words___globals);
        goto CPyL13;
    }
    cpy_r_r23 = CPyDef_words___Word_trait_vtable_setup();
    if (unlikely(cpy_r_r23 == 2)) {
        CPy_AddTraceback("tandem/words.py", "<module>", 27, CPyStatic_words___globals);
        goto CPyL14;
    }
    cpy_r_r24 = CPyDef_words___Word_coroutine_setup(cpy_r_r22);
    if (unlikely(cpy_r_r24 == 2)) {
        CPy_AddTraceback("tandem/words.py", "<module>", 27, CPyStatic_words___globals);
        goto CPyL14;
    }
    cpy_r_r25 = CPyStatics[28]; /* '__mypyc_attrs__' */
    cpy_r_r26 = CPyStatics[46]; /* 'data' */
    cpy_r_r27 = CPyStatics[47]; /* 'alphabet_size' */
    cpy_r_r28 = CPyStatics[31]; /* '_hash' */
    cpy_r_r29 = PyTuple_Pack(3, cpy_r_r26, cpy_r_r27, cpy_r_r28);
    if (unlikely(cpy_r_r29 == NULL)) {
        CPy_AddTraceback("tandem/words.py", "<module>", 27, CPyStatic_words___globals);
        goto CPyL14;
    }
    cpy_r_r30 = PyObject_SetAttr(cpy_r_r22, cpy_r_r25, cpy_r_r29);
    CPy_DECREF(cpy_r_r29);
    cpy_r_r31 = cpy_r_r30 >= 0;
    if (unlikely(!cpy_r_r31)) {
        CPy_AddTraceback("tandem/words.py", "<module>", 27, CPyStatic_words___globals);
        goto CPyL14;
    }
    CPyType_words___Word = (PyTypeObject *)cpy_r_r22;
    CPy_INCREF(CPyType_words___Word);
    cpy_r_r32 = CPyStatic_words___globals;
    cpy_r_r33 = CPyStatics[48]; /* 'Word' */
    cpy_r_r34 = PyDict_SetItem(cpy_r_r32, cpy_r_r33, cpy_r_r22);
    cpy_r_r35 = cpy_r_r34 >= 0;
    if (unlikely(!cpy_r_r35)) {
        CPy_AddTraceback("tandem/words.py", "<module>", 27, CPyStatic_words___globals);
        goto CPyL14;
    }
    cpy_r_r36 = CPy_InitSubclass(cpy_r_r22);
    CPy_DECREF(cpy_r_r22);
    if (unlikely(!cpy_r_r36)) {
        CPy_AddTraceback("tandem/words.py", "<module>", 27, CPyStatic_words___globals);
        goto CPyL13;
    }
    return 1;
CPyL13: ;
    cpy_r_r37 = 2;
    return cpy_r_r37;
CPyL14: ;
    CPy_DecRef(cpy_r_r22);
    goto CPyL13;
}
        
        static int
        graph___DeduplicationGraph_init(PyObject *self, PyObject *args, PyObject *kwds)
        {
            return 0;
        }
        PyObject *CPyDef_graph_____mypyc__DeduplicationGraph_setup(PyObject *cpy_r_type);
        PyObject *CPyDef_graph___DeduplicationGraph(PyObject *cpy_r_store);
        
        static PyObject *
        graph___DeduplicationGraph_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
        {
            if (type != CPyType_graph___DeduplicationGraph) {
                PyErr_SetString(PyExc_TypeError, "interpreted classes cannot inherit from compiled");
                return NULL;
            }
            PyObject *self = CPyDef_graph_____mypyc__DeduplicationGraph_setup((PyObject*)type);
            if (self == NULL)
                return NULL;
            PyObject *ret = CPyPy_graph___DeduplicationGraph_____init__(self, args, kwds);
            if (ret == NULL)
                return NULL;
            return self;
        }
        
        static int
        graph___DeduplicationGraph_traverse(tandem___graph___DeduplicationGraphObject *self, visitproc visit, void *arg)
        {
            Py_VISIT(self->_store);
            return 0;
        }
        
        static int
        graph___DeduplicationGraph_clear(tandem___graph___DeduplicationGraphObject *self)
        {
            Py_CLEAR(self->_store);
            return 0;
        }
        
        static void
        graph___DeduplicationGraph_dealloc(tandem___graph___DeduplicationGraphObject *self)
        {
            PyObject_GC_UnTrack(self);
            CPy_TRASHCAN_BEGIN(self, graph___DeduplicationGraph_dealloc)
            graph___DeduplicationGraph_clear(self);
            Py_TYPE(self)->tp_free((PyObject *)self);
            CPy_TRASHCAN_END(self)
            done: ;
        }
        
        static CPyVTableItem graph___DeduplicationGraph_vtable[9];
        static bool
        CPyDef_graph___DeduplicationGraph_trait_vtable_setup(void)
        {
            CPyVTableItem graph___DeduplicationGraph_vtable_scratch[] = {
                (CPyVTableItem)CPyDef_graph___DeduplicationGraph_____init__,
                (CPyVTableItem)CPyDef_graph___DeduplicationGraph___bfs_to_root,
                (CPyVTableItem)CPyDef_graph___DeduplicationGraph____reconstruct_path,
                (CPyVTableItem)CPyDef_graph___DeduplicationGraph___explore_length,
                (CPyVTableItem)CPyDef_graph___DeduplicationGraph___explore_up_to,
                (CPyVTableItem)CPyDef_graph___DeduplicationGraph___compute_f_n_m,
                (CPyVTableItem)CPyDef_graph___DeduplicationGraph____bfs_to_length,
                (CPyVTableItem)CPyDef_graph___DeduplicationGraph___normal_deduplication,
                (CPyVTableItem)CPyDef_graph___DeduplicationGraph___explore_from_roots,
            };
            memcpy(graph___DeduplicationGraph_vtable, graph___DeduplicationGraph_vtable_scratch, sizeof(graph___DeduplicationGraph_vtable));
            return 1;
        }
        
        static bool
        CPyDef_graph___DeduplicationGraph_coroutine_setup(PyObject *type)
        {
            return 1;
        }
        
        static PyObject *
        graph___DeduplicationGraph_get_store(tandem___graph___DeduplicationGraphObject *self, void *closure);
        static int
        graph___DeduplicationGraph_set_store(tandem___graph___DeduplicationGraphObject *self, PyObject *value, void *closure);
        
        static PyGetSetDef graph___DeduplicationGraph_getseters[] = {
            {"store",
             (getter)graph___DeduplicationGraph_get_store, (setter)graph___DeduplicationGraph_set_store,
             NULL, NULL},
            {NULL}  /* Sentinel */
        };
        
        static PyMethodDef graph___DeduplicationGraph_methods[] = {
            {"__internal_mypyc_setup", (PyCFunction)CPyDef_graph_____mypyc__DeduplicationGraph_setup, METH_O, NULL},
            {"__init__",
             (PyCFunction)CPyPy_graph___DeduplicationGraph_____init__,
             METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__init__($self, store)\n--\n\n")},
            {"bfs_to_root",
             (PyCFunction)CPyPy_graph___DeduplicationGraph___bfs_to_root,
             METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("bfs_to_root($self, word)\n--\n\n")},
            {"_reconstruct_path",
             (PyCFunction)CPyPy_graph___DeduplicationGraph____reconstruct_path,
             METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("_reconstruct_path($self, word)\n--\n\n")},
            {"explore_length",
             (PyCFunction)CPyPy_graph___DeduplicationGraph___explore_length,
             METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("explore_length($self, n, progress_callback=None)\n--\n\n")},
            {"explore_up_to",
             (PyCFunction)CPyPy_graph___DeduplicationGraph___explore_up_to,
             METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("explore_up_to($self, max_n, progress_callback=None)\n--\n\n")},
            {"compute_f_n_m",
             (PyCFunction)CPyPy_graph___DeduplicationGraph___compute_f_n_m,
             METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("compute_f_n_m($self, n, m)\n--\n\n")},
            {"_bfs_to_length",
             (PyCFunction)CPyPy_graph___DeduplicationGraph____bfs_to_length,
             METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("_bfs_to_length($self, word, target_len)\n--\n\n")},
            {"normal_deduplication",
             (PyCFunction)CPyPy_graph___DeduplicationGraph___normal_deduplication,
             METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("normal_deduplication($self, word)\n--\n\n")},
            {"explore_from_roots",
             (PyCFunction)CPyPy_graph___DeduplicationGraph___explore_from_roots,
             METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("explore_from_roots($self, max_length, max_steps=None)\n--\n\n")},
            {"__setstate__", (PyCFunction)CPyPickle_SetState, METH_O, NULL},
            {"__getstate__", (PyCFunction)CPyPickle_GetState, METH_NOARGS, NULL},
            {NULL}  /* Sentinel */
        };
        
        static PyTypeObject CPyType_graph___DeduplicationGraph_template_ = {
            PyVarObject_HEAD_INIT(NULL, 0)
            .tp_name = "DeduplicationGraph",
            .tp_new = graph___DeduplicationGraph_new,
            .tp_dealloc = (destructor)graph___DeduplicationGraph_dealloc,
            .tp_traverse = (traverseproc)graph___DeduplicationGraph_traverse,
            .tp_clear = (inquiry)graph___DeduplicationGraph_clear,
            .tp_getset = graph___DeduplicationGraph_getseters,
            .tp_methods = graph___DeduplicationGraph_methods,
            .tp_init = graph___DeduplicationGraph_init,
            .tp_basicsize = sizeof(tandem___graph___DeduplicationGraphObject),
            .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HEAPTYPE | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HAVE_GC,
            .tp_doc = PyDoc_STR("DeduplicationGraph(store)\n--\n\n"),
        };
        static PyTypeObject *CPyType_graph___DeduplicationGraph_template = &CPyType_graph___DeduplicationGraph_template_;
        
        PyObject *CPyDef_graph_____mypyc__DeduplicationGraph_setup(PyObject *cpy_r_type)
        {
            PyTypeObject *type = (PyTypeObject*)cpy_r_type;
            tandem___graph___DeduplicationGraphObject *self;
            self = (tandem___graph___DeduplicationGraphObject *)type->tp_alloc(type, 0);
            if (self == NULL)
                return NULL;
            self->vtable = graph___DeduplicationGraph_vtable;
            return (PyObject *)self;
        }
        
        PyObject *CPyDef_graph___DeduplicationGraph(PyObject *cpy_r_store)
        {
            PyObject *self = CPyDef_graph_____mypyc__DeduplicationGraph_setup((PyObject *)CPyType_graph___DeduplicationGraph);
            if (self == NULL)
                return NULL;
            char res = CPyDef_graph___DeduplicationGraph_____init__(self, cpy_r_store);
            if (res == 2) {
                Py_DECREF(self);
                return NULL;
            }
            return self;
        }
        
        static PyObject *
        graph___DeduplicationGraph_get_store(tandem___graph___DeduplicationGraphObject *self, void *closure)
        {
            if (unlikely(self->_store == NULL)) {
                PyErr_SetString(PyExc_AttributeError,
                    "attribute 'store' of 'DeduplicationGraph' undefined");
                return NULL;
            }
            CPy_INCREF(self->_store);
            PyObject *retval = self->_store;
            return retval;
        }
        
        static int
        graph___DeduplicationGraph_set_store(tandem___graph___DeduplicationGraphObject *self, PyObject *value, void *closure)
        {
            if (value == NULL) {
                PyErr_SetString(PyExc_AttributeError,
                    "'DeduplicationGraph' object attribute 'store' cannot be deleted");
                return -1;
            }
            if (self->_store != NULL) {
                CPy_DECREF(self->_store);
            }
            PyObject *tmp = value;
            CPy_INCREF(tmp);
            self->_store = tmp;
            return 0;
        }
        static PyMethodDef graphmodule_methods[] = {
            {NULL, NULL, 0, NULL}
        };
        
        int CPyExec_tandem___graph(PyObject *module)
        {
            intern_strings();
            PyObject* modname = NULL;
            modname = PyObject_GetAttrString((PyObject *)CPyModule_tandem___graph__internal, "__name__");
            CPyStatic_graph___globals = PyModule_GetDict(CPyModule_tandem___graph__internal);
            if (unlikely(CPyStatic_graph___globals == NULL))
                goto fail;
            if (CPyGlobalsInit() < 0)
                goto fail;
            char result = CPyDef_graph_____top_level__();
            if (result == 2)
                goto fail;
            Py_DECREF(modname);
            return 0;
            fail:
            Py_CLEAR(CPyModule_tandem___graph__internal);
            Py_CLEAR(modname);
            Py_CLEAR(CPyType_graph___DeduplicationGraph);
            return -1;
        }
        static struct PyModuleDef graphmodule = {
            PyModuleDef_HEAD_INIT,
            "tandem.graph",
            NULL, /* docstring */
            0,       /* size of per-interpreter state of the module */
            graphmodule_methods,
            NULL,
        };
        
        PyObject *CPyInitOnly_tandem___graph(void)
        {
            if (CPyModule_tandem___graph__internal) {
                Py_INCREF(CPyModule_tandem___graph__internal);
                return CPyModule_tandem___graph__internal;
            }
            CPyModule_tandem___graph__internal = PyModule_Create(&graphmodule);
            return CPyModule_tandem___graph__internal;
        }
        
        PyObject *CPyInit_tandem___graph(void)
        {
            PyObject* modname = NULL;
            if (CPyModule_tandem___graph__internal) {
                Py_INCREF(CPyModule_tandem___graph__internal);
                return CPyModule_tandem___graph__internal;
            }
            CPyModule_tandem___graph__internal = PyModule_Create(&graphmodule);
            if (unlikely(CPyModule_tandem___graph__internal == NULL))
                goto fail;
            modname = PyUnicode_FromString("tandem.graph");
            if (modname == NULL) CPyError_OutOfMemory();
            if (PyObject_SetItem(PyImport_GetModuleDict(), modname, CPyModule_tandem___graph__internal) < 0)
                goto fail;
            Py_CLEAR(modname);
            if (CPyExec_tandem___graph(CPyModule_tandem___graph__internal) != 0)
                goto fail;
            return CPyModule_tandem___graph__internal;
            fail:
            {
                    PyObject *exc_type, *exc_val, *exc_tb;
                    PyErr_Fetch(&exc_type, &exc_val, &exc_tb);
                    if (modname == NULL) {
                            modname = PyUnicode_FromString("tandem.graph");
                            if (modname == NULL) CPyError_OutOfMemory();
                        }
                        PyObject_DelItem(PyImport_GetModuleDict(), modname);
                        PyErr_Clear();
                        Py_DECREF(modname);
                        Py_CLEAR(CPyModule_tandem___graph__internal);
                        PyErr_Restore(exc_type, exc_val, exc_tb);
                }
                return NULL;
            }
            
char CPyDef_graph___DeduplicationGraph_____init__(PyObject *cpy_r_self, PyObject *cpy_r_store) {
    CPy_INCREF(cpy_r_store);
    ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store = cpy_r_store;
    return 1;
}
            
            PyObject *CPyPy_graph___DeduplicationGraph_____init__(PyObject *self, PyObject *args, PyObject *kw) {
                PyObject *obj_self = self;
                static const char * const kwlist[] = {"store", 0};
                PyObject *obj_store;
                if (!CPyArg_ParseTupleAndKeywords(args, kw, "O", "__init__", kwlist, &obj_store)) {
                    return NULL;
                }
                PyObject *arg_self;
                if (likely(Py_TYPE(obj_self) == CPyType_graph___DeduplicationGraph))
                    arg_self = obj_self;
                else {
                    CPy_TypeError("tandem.graph.DeduplicationGraph", obj_self); 
                    goto fail;
                }
                PyObject *arg_store = obj_store;
                char retval = CPyDef_graph___DeduplicationGraph_____init__(arg_self, arg_store);
                if (retval == 2) {
                    return NULL;
                }
                PyObject *retbox = Py_None;
                CPy_INCREF(retbox);
                return retbox;
fail: ;
                CPy_AddTraceback("tandem/graph.py", "__init__", 48, CPyStatic_graph___globals);
                return NULL;
            }
            
tuple_T2IO CPyDef_graph___DeduplicationGraph___bfs_to_root(PyObject *cpy_r_self, PyObject *cpy_r_word) {
    PyObject *cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject **cpy_r_r7;
    PyObject *cpy_r_r8;
    CPyTagged cpy_r_r9;
    int64_t cpy_r_r10;
    char cpy_r_r11;
    int64_t cpy_r_r12;
    char cpy_r_r13;
    char cpy_r_r14;
    char cpy_r_r15;
    char cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_path;
    tuple_T2IO cpy_r_r18;
    char cpy_r_r19;
    PyObject *cpy_r_r20;
    CPyTagged cpy_r_r21;
    CPyTagged cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject **cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    CPyPtr cpy_r_r31;
    CPyPtr cpy_r_r32;
    tuple_T2IO cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    PyObject *cpy_r_r36;
    PyObject *cpy_r_r37;
    PyObject *cpy_r_r38;
    tuple_T2II cpy_r_r39;
    CPyTagged cpy_r_r40;
    CPyTagged cpy_r_r41;
    tuple_T3III cpy_r_r42;
    PyObject *cpy_r_r43;
    PyObject *cpy_r_r44;
    PyObject **cpy_r_r46;
    PyObject *cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject *cpy_r_r49;
    int32_t cpy_r_r50;
    char cpy_r_r51;
    PyObject *cpy_r_r52;
    PyObject *cpy_r_found_key;
    CPyTagged cpy_r_found_dist;
    int32_t cpy_r_r53;
    char cpy_r_r54;
    char cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject **cpy_r_r58;
    PyObject *cpy_r_r59;
    tuple_T3III cpy_r_r60;
    CPyTagged cpy_r_r61;
    CPyTagged cpy_r_r62;
    CPyTagged cpy_r_r63;
    CPyTagged cpy_r_r64;
    CPyTagged cpy_r_r65;
    CPyTagged cpy_r_r66;
    PyObject *cpy_r_r67;
    PyObject *cpy_r_r68;
    int64_t cpy_r_r69;
    CPyPtr cpy_r_r70;
    int64_t cpy_r_r71;
    char cpy_r_r72;
    CPyPtr cpy_r_r73;
    CPyPtr cpy_r_r74;
    int64_t cpy_r_r75;
    CPyPtr cpy_r_r76;
    PyObject *cpy_r_r77;
    PyObject *cpy_r_r78;
    tuple_T2II cpy_r_r79;
    PyObject *cpy_r_r80;
    int32_t cpy_r_r81;
    char cpy_r_r82;
    char cpy_r_r83;
    PyObject *cpy_r_r84;
    int32_t cpy_r_r85;
    char cpy_r_r86;
    tuple_T2II cpy_r_r87;
    PyObject *cpy_r_r88;
    PyObject *cpy_r_r89;
    int32_t cpy_r_r90;
    char cpy_r_r91;
    char cpy_r_r92;
    PyObject *cpy_r_r93;
    CPyTagged cpy_r_r94;
    CPyTagged cpy_r_r95;
    CPyTagged cpy_r_r96;
    CPyTagged cpy_r_r97;
    tuple_T3III cpy_r_r98;
    PyObject *cpy_r_r99;
    PyObject *cpy_r_r100;
    PyObject **cpy_r_r102;
    PyObject *cpy_r_r103;
    int64_t cpy_r_r104;
    PyObject *cpy_r_r105;
    char cpy_r_r106;
    PyObject *cpy_r_r107;
    char cpy_r_r108;
    PyObject *cpy_r_r109;
    tuple_T2IO cpy_r_r110;
    PyObject *cpy_r_r111;
    tuple_T2II cpy_r_r112;
    tuple_T2II cpy_r_k;
    CPyTagged cpy_r_r113;
    CPyTagged cpy_r_r114;
    CPyTagged cpy_r_r115;
    CPyTagged cpy_r_r116;
    int64_t cpy_r_r117;
    char cpy_r_r118;
    char cpy_r_r119;
    char cpy_r_r120;
    char cpy_r_r121;
    char cpy_r_r122;
    int64_t cpy_r_r123;
    char cpy_r_r124;
    char cpy_r_r125;
    char cpy_r_r126;
    char cpy_r_r127;
    char cpy_r_r128;
    PyObject *cpy_r_r129;
    int32_t cpy_r_r130;
    char cpy_r_r131;
    PyObject *cpy_r_r132;
    PyObject *cpy_r_r133;
    tuple_T2II cpy_r_r134;
    PyObject *cpy_r_r135;
    int32_t cpy_r_r136;
    char cpy_r_r137;
    int32_t cpy_r_r138;
    char cpy_r_r139;
    CPyTagged cpy_r_r140;
    int64_t cpy_r_r141;
    CPyPtr cpy_r_r142;
    int64_t cpy_r_r143;
    char cpy_r_r144;
    CPyTagged cpy_r_i;
    CPyPtr cpy_r_r145;
    CPyPtr cpy_r_r146;
    int64_t cpy_r_r147;
    CPyPtr cpy_r_r148;
    PyObject *cpy_r_r149;
    tuple_T2II cpy_r_r150;
    CPyTagged cpy_r_r151;
    CPyTagged cpy_r_r152;
    CPyPtr cpy_r_r153;
    int64_t cpy_r_r154;
    CPyTagged cpy_r_r155;
    CPyTagged cpy_r_r156;
    CPyTagged cpy_r_r157;
    CPyTagged cpy_r_r158;
    PyObject *cpy_r_r159;
    PyObject *cpy_r_r160;
    PyObject *cpy_r_r161;
    PyObject *cpy_r_r162;
    PyObject *cpy_r_r163;
    PyObject **cpy_r_r165;
    PyObject *cpy_r_r166;
    CPyTagged cpy_r_r167;
    int64_t cpy_r_r168;
    CPyPtr cpy_r_r169;
    int64_t cpy_r_r170;
    PyObject *cpy_r_r171;
    int64_t cpy_r_r172;
    CPyPtr cpy_r_r173;
    int64_t cpy_r_r174;
    char cpy_r_r175;
    CPyPtr cpy_r_r176;
    CPyPtr cpy_r_r177;
    int64_t cpy_r_r178;
    CPyPtr cpy_r_r179;
    PyObject *cpy_r_r180;
    tuple_T2II cpy_r_r181;
    CPyTagged cpy_r_r182;
    CPyTagged cpy_r_r183;
    PyObject *cpy_r_r184;
    int64_t cpy_r_r185;
    tuple_T2IO cpy_r_r186;
    tuple_T2IO cpy_r_r187;
    cpy_r_r0 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r0);
    cpy_r_r1 = ((tandem___binary___BinaryWordObject *)cpy_r_word)->_val;
    CPyTagged_INCREF(cpy_r_r1);
    cpy_r_r2 = ((tandem___binary___BinaryWordObject *)cpy_r_word)->_n;
    CPyTagged_INCREF(cpy_r_r2);
    cpy_r_r3 = CPyStatics[49]; /* 'get_distance' */
    cpy_r_r4 = CPyTagged_StealAsObject(cpy_r_r1);
    cpy_r_r5 = CPyTagged_StealAsObject(cpy_r_r2);
    PyObject *cpy_r_r6[3] = {cpy_r_r0, cpy_r_r4, cpy_r_r5};
    cpy_r_r7 = (PyObject **)&cpy_r_r6;
    cpy_r_r8 = PyObject_VectorcallMethod(cpy_r_r3, cpy_r_r7, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 67, CPyStatic_graph___globals);
        goto CPyL79;
    }
    CPy_DECREF(cpy_r_r0);
    CPy_DECREF(cpy_r_r4);
    CPy_DECREF(cpy_r_r5);
    if (likely(PyLong_Check(cpy_r_r8)))
        cpy_r_r9 = CPyTagged_FromObject(cpy_r_r8);
    else {
        CPy_TypeError("int", cpy_r_r8); cpy_r_r9 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r8);
    if (unlikely(cpy_r_r9 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 67, CPyStatic_graph___globals);
        goto CPyL78;
    }
    cpy_r_r10 = cpy_r_r9 & 1;
    cpy_r_r11 = cpy_r_r10 != 0;
    if (cpy_r_r11) goto CPyL4;
    cpy_r_r12 = 0 & 1;
    cpy_r_r13 = cpy_r_r12 != 0;
    if (!cpy_r_r13) goto CPyL5;
CPyL4: ;
    cpy_r_r14 = CPyTagged_IsLt_(cpy_r_r9, 0);
    cpy_r_r15 = cpy_r_r14 ^ 1;
    if (cpy_r_r15) {
        goto CPyL6;
    } else
        goto CPyL80;
CPyL5: ;
    cpy_r_r16 = (Py_ssize_t)cpy_r_r9 >= (Py_ssize_t)0;
    if (!cpy_r_r16) goto CPyL80;
CPyL6: ;
    cpy_r_r17 = CPyDef_graph___DeduplicationGraph____reconstruct_path(cpy_r_self, cpy_r_word);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 70, CPyStatic_graph___globals);
        goto CPyL81;
    }
    cpy_r_path = cpy_r_r17;
    cpy_r_r18.f0 = cpy_r_r9;
    cpy_r_r18.f1 = cpy_r_path;
    return cpy_r_r18;
CPyL8: ;
    cpy_r_r19 = CPyDef_binary___BinaryWord___is_square_free(cpy_r_word);
    if (unlikely(cpy_r_r19 == 2)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 73, CPyStatic_graph___globals);
        goto CPyL78;
    }
CPyL9: ;
    if (!cpy_r_r19) goto CPyL13;
CPyL10: ;
    cpy_r_r20 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r20);
    cpy_r_r21 = ((tandem___binary___BinaryWordObject *)cpy_r_word)->_val;
    CPyTagged_INCREF(cpy_r_r21);
    cpy_r_r22 = ((tandem___binary___BinaryWordObject *)cpy_r_word)->_n;
    CPyTagged_INCREF(cpy_r_r22);
    cpy_r_r23 = CPyStatics[50]; /* 'set_distance' */
    cpy_r_r24 = CPyTagged_StealAsObject(cpy_r_r21);
    cpy_r_r25 = CPyTagged_StealAsObject(cpy_r_r22);
    cpy_r_r26 = CPyStatics[203]; /* 0 */
    PyObject *cpy_r_r27[4] = {cpy_r_r20, cpy_r_r24, cpy_r_r25, cpy_r_r26};
    cpy_r_r28 = (PyObject **)&cpy_r_r27;
    cpy_r_r29 = PyObject_VectorcallMethod(cpy_r_r23, cpy_r_r28, 9223372036854775812ULL, 0);
    if (unlikely(cpy_r_r29 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 74, CPyStatic_graph___globals);
        goto CPyL82;
    } else
        goto CPyL83;
CPyL11: ;
    CPy_DECREF(cpy_r_r20);
    CPy_DECREF(cpy_r_r24);
    CPy_DECREF(cpy_r_r25);
    cpy_r_r30 = PyList_New(1);
    if (unlikely(cpy_r_r30 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 75, CPyStatic_graph___globals);
        goto CPyL78;
    }
    cpy_r_r31 = (CPyPtr)((CPyPtr)cpy_r_r30 + offsetof(PyListObject, ob_item));
    cpy_r_r32 = *(CPyPtr *)cpy_r_r31;
    CPy_INCREF_NO_IMM(cpy_r_word);
    *(PyObject * *)cpy_r_r32 = cpy_r_word;
    cpy_r_r33.f0 = 0;
    cpy_r_r33.f1 = cpy_r_r30;
    return cpy_r_r33;
CPyL13: ;
    cpy_r_r34 = CPyStatic_graph___globals;
    cpy_r_r35 = CPyStatics[51]; /* 'deque' */
    cpy_r_r36 = CPyDict_GetItem(cpy_r_r34, cpy_r_r35);
    if (unlikely(cpy_r_r36 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 79, CPyStatic_graph___globals);
        goto CPyL78;
    }
    cpy_r_r37 = PyObject_Vectorcall(cpy_r_r36, 0, 0, 0);
    CPy_DECREF(cpy_r_r36);
    if (unlikely(cpy_r_r37 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 79, CPyStatic_graph___globals);
        goto CPyL78;
    }
    cpy_r_r38 = PyDict_New();
    if (unlikely(cpy_r_r38 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 80, CPyStatic_graph___globals);
        goto CPyL84;
    }
    cpy_r_r39 = CPyDef_binary___BinaryWord___key(cpy_r_word);
    if (unlikely(cpy_r_r39.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 82, CPyStatic_graph___globals);
        goto CPyL85;
    }
CPyL17: ;
    cpy_r_r40 = ((tandem___binary___BinaryWordObject *)cpy_r_word)->_val;
    CPyTagged_INCREF(cpy_r_r40);
    cpy_r_r41 = ((tandem___binary___BinaryWordObject *)cpy_r_word)->_n;
    CPyTagged_INCREF(cpy_r_r41);
    cpy_r_r42.f0 = cpy_r_r40;
    cpy_r_r42.f1 = cpy_r_r41;
    cpy_r_r42.f2 = 0;
    cpy_r_r43 = CPyStatics[52]; /* 'append' */
    cpy_r_r44 = PyTuple_New(3);
    if (unlikely(cpy_r_r44 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp87 = CPyTagged_StealAsObject(cpy_r_r42.f0);
    PyTuple_SET_ITEM(cpy_r_r44, 0, __tmp87);
    PyObject *__tmp88 = CPyTagged_StealAsObject(cpy_r_r42.f1);
    PyTuple_SET_ITEM(cpy_r_r44, 1, __tmp88);
    PyObject *__tmp89 = CPyTagged_StealAsObject(cpy_r_r42.f2);
    PyTuple_SET_ITEM(cpy_r_r44, 2, __tmp89);
    PyObject *cpy_r_r45[2] = {cpy_r_r37, cpy_r_r44};
    cpy_r_r46 = (PyObject **)&cpy_r_r45;
    cpy_r_r47 = PyObject_VectorcallMethod(cpy_r_r43, cpy_r_r46, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r47 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 83, CPyStatic_graph___globals);
        goto CPyL86;
    } else
        goto CPyL87;
CPyL18: ;
    CPy_DECREF(cpy_r_r44);
    cpy_r_r48 = PySet_New(NULL);
    if (unlikely(cpy_r_r48 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 84, CPyStatic_graph___globals);
        goto CPyL88;
    }
    CPyTagged_INCREF(cpy_r_r39.f0);
    CPyTagged_INCREF(cpy_r_r39.f1);
    cpy_r_r49 = PyTuple_New(2);
    if (unlikely(cpy_r_r49 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp90 = CPyTagged_StealAsObject(cpy_r_r39.f0);
    PyTuple_SET_ITEM(cpy_r_r49, 0, __tmp90);
    PyObject *__tmp91 = CPyTagged_StealAsObject(cpy_r_r39.f1);
    PyTuple_SET_ITEM(cpy_r_r49, 1, __tmp91);
    cpy_r_r50 = PySet_Add(cpy_r_r48, cpy_r_r49);
    CPy_DECREF(cpy_r_r49);
    cpy_r_r51 = cpy_r_r50 >= 0;
    if (unlikely(!cpy_r_r51)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 84, CPyStatic_graph___globals);
        goto CPyL89;
    }
    cpy_r_r52 = Py_None;
    cpy_r_found_key = cpy_r_r52;
    cpy_r_found_dist = -2;
CPyL21: ;
    cpy_r_r53 = PyObject_IsTrue(cpy_r_r37);
    cpy_r_r54 = cpy_r_r53 >= 0;
    if (unlikely(!cpy_r_r54)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 79, CPyStatic_graph___globals);
        goto CPyL90;
    }
    cpy_r_r55 = cpy_r_r53;
    if (!cpy_r_r55) goto CPyL91;
    cpy_r_r56 = CPyStatics[53]; /* 'popleft' */
    PyObject *cpy_r_r57[1] = {cpy_r_r37};
    cpy_r_r58 = (PyObject **)&cpy_r_r57;
    cpy_r_r59 = PyObject_VectorcallMethod(cpy_r_r56, cpy_r_r58, 9223372036854775809ULL, 0);
    if (unlikely(cpy_r_r59 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 90, CPyStatic_graph___globals);
        goto CPyL90;
    }
    PyObject *__tmp92;
    if (unlikely(!(PyTuple_Check(cpy_r_r59) && PyTuple_GET_SIZE(cpy_r_r59) == 3))) {
        __tmp92 = NULL;
        goto __LL93;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r59, 0))))
        __tmp92 = PyTuple_GET_ITEM(cpy_r_r59, 0);
    else {
        __tmp92 = NULL;
    }
    if (__tmp92 == NULL) goto __LL93;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r59, 1))))
        __tmp92 = PyTuple_GET_ITEM(cpy_r_r59, 1);
    else {
        __tmp92 = NULL;
    }
    if (__tmp92 == NULL) goto __LL93;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r59, 2))))
        __tmp92 = PyTuple_GET_ITEM(cpy_r_r59, 2);
    else {
        __tmp92 = NULL;
    }
    if (__tmp92 == NULL) goto __LL93;
    __tmp92 = cpy_r_r59;
__LL93: ;
    if (unlikely(__tmp92 == NULL)) {
        CPy_TypeError("tuple[int, int, int]", cpy_r_r59); cpy_r_r60 = (tuple_T3III) { CPY_INT_TAG, CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp94 = PyTuple_GET_ITEM(cpy_r_r59, 0);
        CPyTagged __tmp95;
        if (likely(PyLong_Check(__tmp94)))
            __tmp95 = CPyTagged_FromObject(__tmp94);
        else {
            CPy_TypeError("int", __tmp94); __tmp95 = CPY_INT_TAG;
        }
        cpy_r_r60.f0 = __tmp95;
        PyObject *__tmp96 = PyTuple_GET_ITEM(cpy_r_r59, 1);
        CPyTagged __tmp97;
        if (likely(PyLong_Check(__tmp96)))
            __tmp97 = CPyTagged_FromObject(__tmp96);
        else {
            CPy_TypeError("int", __tmp96); __tmp97 = CPY_INT_TAG;
        }
        cpy_r_r60.f1 = __tmp97;
        PyObject *__tmp98 = PyTuple_GET_ITEM(cpy_r_r59, 2);
        CPyTagged __tmp99;
        if (likely(PyLong_Check(__tmp98)))
            __tmp99 = CPyTagged_FromObject(__tmp98);
        else {
            CPy_TypeError("int", __tmp98); __tmp99 = CPY_INT_TAG;
        }
        cpy_r_r60.f2 = __tmp99;
    }
    CPy_DECREF(cpy_r_r59);
    if (unlikely(cpy_r_r60.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 90, CPyStatic_graph___globals);
        goto CPyL90;
    }
    cpy_r_r61 = cpy_r_r60.f0;
    cpy_r_r62 = cpy_r_r60.f1;
    cpy_r_r63 = cpy_r_r60.f2;
    cpy_r_r64 = cpy_r_r61;
    cpy_r_r65 = cpy_r_r62;
    cpy_r_r66 = cpy_r_r63;
    cpy_r_r67 = CPyDef_binary___BinaryWord(cpy_r_r64, cpy_r_r65);
    if (unlikely(cpy_r_r67 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 91, CPyStatic_graph___globals);
        goto CPyL92;
    }
    cpy_r_r68 = CPyDef_binary___BinaryWord___all_deduplications(cpy_r_r67);
    CPy_DECREF_NO_IMM(cpy_r_r67);
    if (unlikely(cpy_r_r68 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 93, CPyStatic_graph___globals);
        goto CPyL92;
    }
    cpy_r_r69 = 0;
CPyL28: ;
    cpy_r_r70 = (CPyPtr)((CPyPtr)cpy_r_r68 + offsetof(PyVarObject, ob_size));
    cpy_r_r71 = *(int64_t *)cpy_r_r70;
    cpy_r_r72 = cpy_r_r69 < cpy_r_r71;
    if (!cpy_r_r72) goto CPyL93;
    cpy_r_r73 = (CPyPtr)((CPyPtr)cpy_r_r68 + offsetof(PyListObject, ob_item));
    cpy_r_r74 = *(CPyPtr *)cpy_r_r73;
    cpy_r_r75 = cpy_r_r69 * 8;
    cpy_r_r76 = cpy_r_r74 + cpy_r_r75;
    cpy_r_r77 = *(PyObject * *)cpy_r_r76;
    CPy_INCREF(cpy_r_r77);
    if (likely(Py_TYPE(cpy_r_r77) == CPyType_binary___BinaryWord))
        cpy_r_r78 = cpy_r_r77;
    else {
        CPy_TypeErrorTraceback("tandem/graph.py", "bfs_to_root", 93, CPyStatic_graph___globals, "tandem.binary.BinaryWord", cpy_r_r77);
        goto CPyL94;
    }
    cpy_r_r79 = CPyDef_binary___BinaryWord___key(cpy_r_r78);
    if (unlikely(cpy_r_r79.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 94, CPyStatic_graph___globals);
        goto CPyL95;
    }
CPyL31: ;
    CPyTagged_INCREF(cpy_r_r79.f0);
    CPyTagged_INCREF(cpy_r_r79.f1);
    cpy_r_r80 = PyTuple_New(2);
    if (unlikely(cpy_r_r80 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp100 = CPyTagged_StealAsObject(cpy_r_r79.f0);
    PyTuple_SET_ITEM(cpy_r_r80, 0, __tmp100);
    PyObject *__tmp101 = CPyTagged_StealAsObject(cpy_r_r79.f1);
    PyTuple_SET_ITEM(cpy_r_r80, 1, __tmp101);
    cpy_r_r81 = PySet_Contains(cpy_r_r48, cpy_r_r80);
    CPy_DECREF(cpy_r_r80);
    cpy_r_r82 = cpy_r_r81 >= 0;
    if (unlikely(!cpy_r_r82)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 95, CPyStatic_graph___globals);
        goto CPyL96;
    }
    cpy_r_r83 = cpy_r_r81;
    if (cpy_r_r83) goto CPyL97;
    CPyTagged_INCREF(cpy_r_r79.f0);
    CPyTagged_INCREF(cpy_r_r79.f1);
    cpy_r_r84 = PyTuple_New(2);
    if (unlikely(cpy_r_r84 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp102 = CPyTagged_StealAsObject(cpy_r_r79.f0);
    PyTuple_SET_ITEM(cpy_r_r84, 0, __tmp102);
    PyObject *__tmp103 = CPyTagged_StealAsObject(cpy_r_r79.f1);
    PyTuple_SET_ITEM(cpy_r_r84, 1, __tmp103);
    cpy_r_r85 = PySet_Add(cpy_r_r48, cpy_r_r84);
    CPy_DECREF(cpy_r_r84);
    cpy_r_r86 = cpy_r_r85 >= 0;
    if (unlikely(!cpy_r_r86)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 97, CPyStatic_graph___globals);
        goto CPyL96;
    }
    CPyTagged_INCREF(cpy_r_r64);
    CPyTagged_INCREF(cpy_r_r65);
    cpy_r_r87.f0 = cpy_r_r64;
    cpy_r_r87.f1 = cpy_r_r65;
    CPyTagged_INCREF(cpy_r_r79.f0);
    CPyTagged_INCREF(cpy_r_r79.f1);
    cpy_r_r88 = PyTuple_New(2);
    if (unlikely(cpy_r_r88 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp104 = CPyTagged_StealAsObject(cpy_r_r79.f0);
    PyTuple_SET_ITEM(cpy_r_r88, 0, __tmp104);
    PyObject *__tmp105 = CPyTagged_StealAsObject(cpy_r_r79.f1);
    PyTuple_SET_ITEM(cpy_r_r88, 1, __tmp105);
    cpy_r_r89 = PyTuple_New(2);
    if (unlikely(cpy_r_r89 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp106 = CPyTagged_StealAsObject(cpy_r_r87.f0);
    PyTuple_SET_ITEM(cpy_r_r89, 0, __tmp106);
    PyObject *__tmp107 = CPyTagged_StealAsObject(cpy_r_r87.f1);
    PyTuple_SET_ITEM(cpy_r_r89, 1, __tmp107);
    cpy_r_r90 = CPyDict_SetItem(cpy_r_r38, cpy_r_r88, cpy_r_r89);
    CPy_DECREF(cpy_r_r88);
    CPy_DECREF(cpy_r_r89);
    cpy_r_r91 = cpy_r_r90 >= 0;
    if (unlikely(!cpy_r_r91)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 98, CPyStatic_graph___globals);
        goto CPyL96;
    }
    cpy_r_r92 = CPyDef_binary___BinaryWord___is_square_free(cpy_r_r78);
    if (unlikely(cpy_r_r92 == 2)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 100, CPyStatic_graph___globals);
        goto CPyL96;
    }
CPyL36: ;
    if (cpy_r_r92) {
        goto CPyL98;
    } else
        goto CPyL99;
CPyL37: ;
    cpy_r_r93 = PyTuple_New(2);
    if (unlikely(cpy_r_r93 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp108 = CPyTagged_StealAsObject(cpy_r_r79.f0);
    PyTuple_SET_ITEM(cpy_r_r93, 0, __tmp108);
    PyObject *__tmp109 = CPyTagged_StealAsObject(cpy_r_r79.f1);
    PyTuple_SET_ITEM(cpy_r_r93, 1, __tmp109);
    cpy_r_found_key = cpy_r_r93;
    cpy_r_r94 = CPyTagged_Add(cpy_r_r66, 2);
    CPyTagged_DECREF(cpy_r_r66);
    cpy_r_found_dist = cpy_r_r94;
    goto CPyL41;
CPyL38: ;
    cpy_r_r95 = ((tandem___binary___BinaryWordObject *)cpy_r_r78)->_val;
    CPyTagged_INCREF(cpy_r_r95);
    cpy_r_r96 = ((tandem___binary___BinaryWordObject *)cpy_r_r78)->_n;
    CPyTagged_INCREF(cpy_r_r96);
    CPy_DECREF_NO_IMM(cpy_r_r78);
    cpy_r_r97 = CPyTagged_Add(cpy_r_r66, 2);
    cpy_r_r98.f0 = cpy_r_r95;
    cpy_r_r98.f1 = cpy_r_r96;
    cpy_r_r98.f2 = cpy_r_r97;
    cpy_r_r99 = CPyStatics[52]; /* 'append' */
    cpy_r_r100 = PyTuple_New(3);
    if (unlikely(cpy_r_r100 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp110 = CPyTagged_StealAsObject(cpy_r_r98.f0);
    PyTuple_SET_ITEM(cpy_r_r100, 0, __tmp110);
    PyObject *__tmp111 = CPyTagged_StealAsObject(cpy_r_r98.f1);
    PyTuple_SET_ITEM(cpy_r_r100, 1, __tmp111);
    PyObject *__tmp112 = CPyTagged_StealAsObject(cpy_r_r98.f2);
    PyTuple_SET_ITEM(cpy_r_r100, 2, __tmp112);
    PyObject *cpy_r_r101[2] = {cpy_r_r37, cpy_r_r100};
    cpy_r_r102 = (PyObject **)&cpy_r_r101;
    cpy_r_r103 = PyObject_VectorcallMethod(cpy_r_r99, cpy_r_r102, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r103 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 105, CPyStatic_graph___globals);
        goto CPyL100;
    } else
        goto CPyL101;
CPyL39: ;
    CPy_DECREF(cpy_r_r100);
CPyL40: ;
    cpy_r_r104 = cpy_r_r69 + 1;
    cpy_r_r69 = cpy_r_r104;
    goto CPyL28;
CPyL41: ;
    cpy_r_r105 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r106 = cpy_r_found_key != cpy_r_r105;
    if (cpy_r_r106) {
        goto CPyL91;
    } else
        goto CPyL21;
CPyL42: ;
    cpy_r_r107 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r108 = cpy_r_found_key == cpy_r_r107;
    if (cpy_r_r108) {
        goto CPyL102;
    } else
        goto CPyL45;
CPyL43: ;
    cpy_r_r109 = PyList_New(0);
    if (unlikely(cpy_r_r109 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 111, CPyStatic_graph___globals);
        goto CPyL78;
    }
    cpy_r_r110.f0 = -2;
    cpy_r_r110.f1 = cpy_r_r109;
    return cpy_r_r110;
CPyL45: ;
    cpy_r_r111 = PyList_New(0);
    if (unlikely(cpy_r_r111 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 114, CPyStatic_graph___globals);
        goto CPyL103;
    }
    PyObject *__tmp113;
    if (unlikely(!(PyTuple_Check(cpy_r_found_key) && PyTuple_GET_SIZE(cpy_r_found_key) == 2))) {
        __tmp113 = NULL;
        goto __LL114;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_found_key, 0))))
        __tmp113 = PyTuple_GET_ITEM(cpy_r_found_key, 0);
    else {
        __tmp113 = NULL;
    }
    if (__tmp113 == NULL) goto __LL114;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_found_key, 1))))
        __tmp113 = PyTuple_GET_ITEM(cpy_r_found_key, 1);
    else {
        __tmp113 = NULL;
    }
    if (__tmp113 == NULL) goto __LL114;
    __tmp113 = cpy_r_found_key;
__LL114: ;
    if (unlikely(__tmp113 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_found_key); cpy_r_r112 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp115 = PyTuple_GET_ITEM(cpy_r_found_key, 0);
        CPyTagged __tmp116;
        if (likely(PyLong_Check(__tmp115)))
            __tmp116 = CPyTagged_FromObject(__tmp115);
        else {
            CPy_TypeError("int", __tmp115); __tmp116 = CPY_INT_TAG;
        }
        cpy_r_r112.f0 = __tmp116;
        PyObject *__tmp117 = PyTuple_GET_ITEM(cpy_r_found_key, 1);
        CPyTagged __tmp118;
        if (likely(PyLong_Check(__tmp117)))
            __tmp118 = CPyTagged_FromObject(__tmp117);
        else {
            CPy_TypeError("int", __tmp117); __tmp118 = CPY_INT_TAG;
        }
        cpy_r_r112.f1 = __tmp118;
    }
    CPy_DECREF(cpy_r_found_key);
    if (unlikely(cpy_r_r112.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 115, CPyStatic_graph___globals);
        goto CPyL104;
    }
    cpy_r_k = cpy_r_r112;
CPyL48: ;
    cpy_r_r113 = cpy_r_k.f0;
    CPyTagged_INCREF(cpy_r_r113);
    cpy_r_r114 = cpy_r_k.f1;
    CPyTagged_INCREF(cpy_r_r114);
    cpy_r_r115 = cpy_r_r39.f0;
    CPyTagged_INCREF(cpy_r_r115);
    cpy_r_r116 = cpy_r_r39.f1;
    CPyTagged_INCREF(cpy_r_r116);
    cpy_r_r117 = cpy_r_r113 & 1;
    cpy_r_r118 = cpy_r_r117 != 0;
    if (!cpy_r_r118) goto CPyL50;
    cpy_r_r119 = CPyTagged_IsEq_(cpy_r_r113, cpy_r_r115);
    cpy_r_r120 = cpy_r_r119 ^ 1;
    cpy_r_r121 = cpy_r_r120;
    goto CPyL51;
CPyL50: ;
    cpy_r_r122 = cpy_r_r113 != cpy_r_r115;
    cpy_r_r121 = cpy_r_r122;
CPyL51: ;
    CPyTagged_DECREF(cpy_r_r113);
    CPyTagged_DECREF(cpy_r_r115);
    if (cpy_r_r121) goto CPyL105;
    cpy_r_r123 = cpy_r_r114 & 1;
    cpy_r_r124 = cpy_r_r123 != 0;
    if (!cpy_r_r124) goto CPyL54;
    cpy_r_r125 = CPyTagged_IsEq_(cpy_r_r114, cpy_r_r116);
    cpy_r_r126 = cpy_r_r125 ^ 1;
    cpy_r_r127 = cpy_r_r126;
    goto CPyL55;
CPyL54: ;
    cpy_r_r128 = cpy_r_r114 != cpy_r_r116;
    cpy_r_r127 = cpy_r_r128;
CPyL55: ;
    CPyTagged_DECREF(cpy_r_r114);
    CPyTagged_DECREF(cpy_r_r116);
    if (cpy_r_r127) goto CPyL57;
    if (0) {
        goto CPyL58;
    } else
        goto CPyL106;
CPyL57: ;
    if (!1) goto CPyL106;
CPyL58: ;
    CPyTagged_INCREF(cpy_r_k.f0);
    CPyTagged_INCREF(cpy_r_k.f1);
    cpy_r_r129 = PyTuple_New(2);
    if (unlikely(cpy_r_r129 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp119 = CPyTagged_StealAsObject(cpy_r_k.f0);
    PyTuple_SET_ITEM(cpy_r_r129, 0, __tmp119);
    PyObject *__tmp120 = CPyTagged_StealAsObject(cpy_r_k.f1);
    PyTuple_SET_ITEM(cpy_r_r129, 1, __tmp120);
    cpy_r_r130 = PyList_Append(cpy_r_r111, cpy_r_r129);
    CPy_DECREF(cpy_r_r129);
    cpy_r_r131 = cpy_r_r130 >= 0;
    if (unlikely(!cpy_r_r131)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 117, CPyStatic_graph___globals);
        goto CPyL107;
    }
    cpy_r_r132 = PyTuple_New(2);
    if (unlikely(cpy_r_r132 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp121 = CPyTagged_StealAsObject(cpy_r_k.f0);
    PyTuple_SET_ITEM(cpy_r_r132, 0, __tmp121);
    PyObject *__tmp122 = CPyTagged_StealAsObject(cpy_r_k.f1);
    PyTuple_SET_ITEM(cpy_r_r132, 1, __tmp122);
    cpy_r_r133 = CPyDict_GetItem(cpy_r_r38, cpy_r_r132);
    CPy_DECREF(cpy_r_r132);
    if (unlikely(cpy_r_r133 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 118, CPyStatic_graph___globals);
        goto CPyL104;
    }
    PyObject *__tmp123;
    if (unlikely(!(PyTuple_Check(cpy_r_r133) && PyTuple_GET_SIZE(cpy_r_r133) == 2))) {
        __tmp123 = NULL;
        goto __LL124;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r133, 0))))
        __tmp123 = PyTuple_GET_ITEM(cpy_r_r133, 0);
    else {
        __tmp123 = NULL;
    }
    if (__tmp123 == NULL) goto __LL124;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r133, 1))))
        __tmp123 = PyTuple_GET_ITEM(cpy_r_r133, 1);
    else {
        __tmp123 = NULL;
    }
    if (__tmp123 == NULL) goto __LL124;
    __tmp123 = cpy_r_r133;
__LL124: ;
    if (unlikely(__tmp123 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_r133); cpy_r_r134 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp125 = PyTuple_GET_ITEM(cpy_r_r133, 0);
        CPyTagged __tmp126;
        if (likely(PyLong_Check(__tmp125)))
            __tmp126 = CPyTagged_FromObject(__tmp125);
        else {
            CPy_TypeError("int", __tmp125); __tmp126 = CPY_INT_TAG;
        }
        cpy_r_r134.f0 = __tmp126;
        PyObject *__tmp127 = PyTuple_GET_ITEM(cpy_r_r133, 1);
        CPyTagged __tmp128;
        if (likely(PyLong_Check(__tmp127)))
            __tmp128 = CPyTagged_FromObject(__tmp127);
        else {
            CPy_TypeError("int", __tmp127); __tmp128 = CPY_INT_TAG;
        }
        cpy_r_r134.f1 = __tmp128;
    }
    CPy_DECREF(cpy_r_r133);
    if (unlikely(cpy_r_r134.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 118, CPyStatic_graph___globals);
        goto CPyL104;
    }
    cpy_r_k = cpy_r_r134;
    goto CPyL48;
CPyL62: ;
    cpy_r_r135 = PyTuple_New(2);
    if (unlikely(cpy_r_r135 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp129 = CPyTagged_StealAsObject(cpy_r_r39.f0);
    PyTuple_SET_ITEM(cpy_r_r135, 0, __tmp129);
    PyObject *__tmp130 = CPyTagged_StealAsObject(cpy_r_r39.f1);
    PyTuple_SET_ITEM(cpy_r_r135, 1, __tmp130);
    cpy_r_r136 = PyList_Append(cpy_r_r111, cpy_r_r135);
    CPy_DECREF(cpy_r_r135);
    cpy_r_r137 = cpy_r_r136 >= 0;
    if (unlikely(!cpy_r_r137)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 119, CPyStatic_graph___globals);
        goto CPyL108;
    }
    cpy_r_r138 = PyList_Reverse(cpy_r_r111);
    cpy_r_r139 = cpy_r_r138 >= 0;
    if (unlikely(!cpy_r_r139)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 120, CPyStatic_graph___globals);
        goto CPyL108;
    }
    cpy_r_r140 = 0;
    cpy_r_r141 = 0;
CPyL65: ;
    cpy_r_r142 = (CPyPtr)((CPyPtr)cpy_r_r111 + offsetof(PyVarObject, ob_size));
    cpy_r_r143 = *(int64_t *)cpy_r_r142;
    cpy_r_r144 = cpy_r_r141 < cpy_r_r143;
    if (!cpy_r_r144) goto CPyL70;
    cpy_r_i = cpy_r_r140;
    cpy_r_r145 = (CPyPtr)((CPyPtr)cpy_r_r111 + offsetof(PyListObject, ob_item));
    cpy_r_r146 = *(CPyPtr *)cpy_r_r145;
    cpy_r_r147 = cpy_r_r141 * 8;
    cpy_r_r148 = cpy_r_r146 + cpy_r_r147;
    cpy_r_r149 = *(PyObject * *)cpy_r_r148;
    CPy_INCREF(cpy_r_r149);
    PyObject *__tmp131;
    if (unlikely(!(PyTuple_Check(cpy_r_r149) && PyTuple_GET_SIZE(cpy_r_r149) == 2))) {
        __tmp131 = NULL;
        goto __LL132;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r149, 0))))
        __tmp131 = PyTuple_GET_ITEM(cpy_r_r149, 0);
    else {
        __tmp131 = NULL;
    }
    if (__tmp131 == NULL) goto __LL132;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r149, 1))))
        __tmp131 = PyTuple_GET_ITEM(cpy_r_r149, 1);
    else {
        __tmp131 = NULL;
    }
    if (__tmp131 == NULL) goto __LL132;
    __tmp131 = cpy_r_r149;
__LL132: ;
    if (unlikely(__tmp131 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_r149); cpy_r_r150 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp133 = PyTuple_GET_ITEM(cpy_r_r149, 0);
        CPyTagged __tmp134;
        if (likely(PyLong_Check(__tmp133)))
            __tmp134 = CPyTagged_FromObject(__tmp133);
        else {
            CPy_TypeError("int", __tmp133); __tmp134 = CPY_INT_TAG;
        }
        cpy_r_r150.f0 = __tmp134;
        PyObject *__tmp135 = PyTuple_GET_ITEM(cpy_r_r149, 1);
        CPyTagged __tmp136;
        if (likely(PyLong_Check(__tmp135)))
            __tmp136 = CPyTagged_FromObject(__tmp135);
        else {
            CPy_TypeError("int", __tmp135); __tmp136 = CPY_INT_TAG;
        }
        cpy_r_r150.f1 = __tmp136;
    }
    CPy_DECREF(cpy_r_r149);
    if (unlikely(cpy_r_r150.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 123, CPyStatic_graph___globals);
        goto CPyL109;
    }
    cpy_r_r151 = cpy_r_r150.f0;
    CPyTagged_INCREF(cpy_r_r151);
    cpy_r_r152 = cpy_r_r150.f1;
    CPyTagged_INCREF(cpy_r_r152);
    CPyTagged_DECREF(cpy_r_r150.f0);
    CPyTagged_DECREF(cpy_r_r150.f1);
    cpy_r_r153 = (CPyPtr)((CPyPtr)cpy_r_r111 + offsetof(PyVarObject, ob_size));
    cpy_r_r154 = *(int64_t *)cpy_r_r153;
    cpy_r_r155 = cpy_r_r154 << 1;
    cpy_r_r156 = CPyTagged_Subtract(cpy_r_r155, 2);
    cpy_r_r157 = CPyTagged_Subtract(cpy_r_r156, cpy_r_i);
    CPyTagged_DECREF(cpy_r_r156);
    CPyTagged_DECREF(cpy_r_i);
    cpy_r_r158 = CPyTagged_Subtract(cpy_r_found_dist, cpy_r_r157);
    CPyTagged_DECREF(cpy_r_r157);
    cpy_r_r159 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r159);
    cpy_r_r160 = CPyStatics[50]; /* 'set_distance' */
    cpy_r_r161 = CPyTagged_StealAsObject(cpy_r_r151);
    cpy_r_r162 = CPyTagged_StealAsObject(cpy_r_r152);
    cpy_r_r163 = CPyTagged_StealAsObject(cpy_r_r158);
    PyObject *cpy_r_r164[4] = {cpy_r_r159, cpy_r_r161, cpy_r_r162, cpy_r_r163};
    cpy_r_r165 = (PyObject **)&cpy_r_r164;
    cpy_r_r166 = PyObject_VectorcallMethod(cpy_r_r160, cpy_r_r165, 9223372036854775812ULL, 0);
    if (unlikely(cpy_r_r166 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 125, CPyStatic_graph___globals);
        goto CPyL110;
    } else
        goto CPyL111;
CPyL68: ;
    CPy_DECREF(cpy_r_r159);
    CPy_DECREF(cpy_r_r161);
    CPy_DECREF(cpy_r_r162);
    CPy_DECREF(cpy_r_r163);
    cpy_r_r167 = cpy_r_r140 + 2;
    cpy_r_r140 = cpy_r_r167;
    cpy_r_r168 = cpy_r_r141 + 1;
    cpy_r_r141 = cpy_r_r168;
    goto CPyL65;
CPyL70: ;
    cpy_r_r169 = (CPyPtr)((CPyPtr)cpy_r_r111 + offsetof(PyVarObject, ob_size));
    cpy_r_r170 = *(int64_t *)cpy_r_r169;
    cpy_r_r171 = PyList_New(cpy_r_r170);
    if (unlikely(cpy_r_r171 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 127, CPyStatic_graph___globals);
        goto CPyL108;
    }
    cpy_r_r172 = 0;
CPyL72: ;
    cpy_r_r173 = (CPyPtr)((CPyPtr)cpy_r_r111 + offsetof(PyVarObject, ob_size));
    cpy_r_r174 = *(int64_t *)cpy_r_r173;
    cpy_r_r175 = cpy_r_r172 < cpy_r_r174;
    if (!cpy_r_r175) goto CPyL112;
    cpy_r_r176 = (CPyPtr)((CPyPtr)cpy_r_r111 + offsetof(PyListObject, ob_item));
    cpy_r_r177 = *(CPyPtr *)cpy_r_r176;
    cpy_r_r178 = cpy_r_r172 * 8;
    cpy_r_r179 = cpy_r_r177 + cpy_r_r178;
    cpy_r_r180 = *(PyObject * *)cpy_r_r179;
    CPy_INCREF(cpy_r_r180);
    PyObject *__tmp137;
    if (unlikely(!(PyTuple_Check(cpy_r_r180) && PyTuple_GET_SIZE(cpy_r_r180) == 2))) {
        __tmp137 = NULL;
        goto __LL138;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r180, 0))))
        __tmp137 = PyTuple_GET_ITEM(cpy_r_r180, 0);
    else {
        __tmp137 = NULL;
    }
    if (__tmp137 == NULL) goto __LL138;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r180, 1))))
        __tmp137 = PyTuple_GET_ITEM(cpy_r_r180, 1);
    else {
        __tmp137 = NULL;
    }
    if (__tmp137 == NULL) goto __LL138;
    __tmp137 = cpy_r_r180;
__LL138: ;
    if (unlikely(__tmp137 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_r180); cpy_r_r181 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp139 = PyTuple_GET_ITEM(cpy_r_r180, 0);
        CPyTagged __tmp140;
        if (likely(PyLong_Check(__tmp139)))
            __tmp140 = CPyTagged_FromObject(__tmp139);
        else {
            CPy_TypeError("int", __tmp139); __tmp140 = CPY_INT_TAG;
        }
        cpy_r_r181.f0 = __tmp140;
        PyObject *__tmp141 = PyTuple_GET_ITEM(cpy_r_r180, 1);
        CPyTagged __tmp142;
        if (likely(PyLong_Check(__tmp141)))
            __tmp142 = CPyTagged_FromObject(__tmp141);
        else {
            CPy_TypeError("int", __tmp141); __tmp142 = CPY_INT_TAG;
        }
        cpy_r_r181.f1 = __tmp142;
    }
    CPy_DECREF(cpy_r_r180);
    if (unlikely(cpy_r_r181.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 127, CPyStatic_graph___globals);
        goto CPyL113;
    }
    cpy_r_r182 = cpy_r_r181.f0;
    CPyTagged_INCREF(cpy_r_r182);
    cpy_r_r183 = cpy_r_r181.f1;
    CPyTagged_INCREF(cpy_r_r183);
    CPyTagged_DECREF(cpy_r_r181.f0);
    CPyTagged_DECREF(cpy_r_r181.f1);
    cpy_r_r184 = CPyDef_binary___BinaryWord(cpy_r_r182, cpy_r_r183);
    CPyTagged_DECREF(cpy_r_r182);
    CPyTagged_DECREF(cpy_r_r183);
    if (unlikely(cpy_r_r184 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 127, CPyStatic_graph___globals);
        goto CPyL113;
    }
    CPyList_SetItemUnsafe(cpy_r_r171, cpy_r_r172, cpy_r_r184);
    cpy_r_r185 = cpy_r_r172 + 1;
    cpy_r_r172 = cpy_r_r185;
    goto CPyL72;
CPyL77: ;
    cpy_r_path = cpy_r_r171;
    cpy_r_r186.f0 = cpy_r_found_dist;
    cpy_r_r186.f1 = cpy_r_path;
    return cpy_r_r186;
CPyL78: ;
    tuple_T2IO __tmp143 = { CPY_INT_TAG, NULL };
    cpy_r_r187 = __tmp143;
    return cpy_r_r187;
CPyL79: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    goto CPyL78;
CPyL80: ;
    CPyTagged_DECREF(cpy_r_r9);
    goto CPyL8;
CPyL81: ;
    CPyTagged_DecRef(cpy_r_r9);
    goto CPyL78;
CPyL82: ;
    CPy_DecRef(cpy_r_r20);
    CPy_DecRef(cpy_r_r24);
    CPy_DecRef(cpy_r_r25);
    goto CPyL78;
CPyL83: ;
    CPy_DECREF(cpy_r_r29);
    goto CPyL11;
CPyL84: ;
    CPy_DecRef(cpy_r_r37);
    goto CPyL78;
CPyL85: ;
    CPy_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r38);
    goto CPyL78;
CPyL86: ;
    CPy_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    CPy_DecRef(cpy_r_r44);
    goto CPyL78;
CPyL87: ;
    CPy_DECREF(cpy_r_r47);
    goto CPyL18;
CPyL88: ;
    CPy_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    goto CPyL78;
CPyL89: ;
    CPy_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    CPy_DecRef(cpy_r_r48);
    goto CPyL78;
CPyL90: ;
    CPy_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    CPy_DecRef(cpy_r_r48);
    CPy_DecRef(cpy_r_found_key);
    CPyTagged_DecRef(cpy_r_found_dist);
    goto CPyL78;
CPyL91: ;
    CPy_DECREF(cpy_r_r37);
    CPy_DECREF(cpy_r_r48);
    goto CPyL42;
CPyL92: ;
    CPy_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    CPy_DecRef(cpy_r_r48);
    CPy_DecRef(cpy_r_found_key);
    CPyTagged_DecRef(cpy_r_found_dist);
    CPyTagged_DecRef(cpy_r_r64);
    CPyTagged_DecRef(cpy_r_r65);
    CPyTagged_DecRef(cpy_r_r66);
    goto CPyL78;
CPyL93: ;
    CPyTagged_DECREF(cpy_r_r64);
    CPyTagged_DECREF(cpy_r_r65);
    CPyTagged_DECREF(cpy_r_r66);
    CPy_DECREF_NO_IMM(cpy_r_r68);
    goto CPyL41;
CPyL94: ;
    CPy_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    CPy_DecRef(cpy_r_r48);
    CPy_DecRef(cpy_r_found_key);
    CPyTagged_DecRef(cpy_r_found_dist);
    CPyTagged_DecRef(cpy_r_r64);
    CPyTagged_DecRef(cpy_r_r65);
    CPyTagged_DecRef(cpy_r_r66);
    CPy_DecRef(cpy_r_r68);
    goto CPyL78;
CPyL95: ;
    CPy_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    CPy_DecRef(cpy_r_r48);
    CPy_DecRef(cpy_r_found_key);
    CPyTagged_DecRef(cpy_r_found_dist);
    CPyTagged_DecRef(cpy_r_r64);
    CPyTagged_DecRef(cpy_r_r65);
    CPyTagged_DecRef(cpy_r_r66);
    CPy_DecRef(cpy_r_r68);
    CPy_DecRef(cpy_r_r78);
    goto CPyL78;
CPyL96: ;
    CPy_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    CPy_DecRef(cpy_r_r48);
    CPy_DecRef(cpy_r_found_key);
    CPyTagged_DecRef(cpy_r_found_dist);
    CPyTagged_DecRef(cpy_r_r64);
    CPyTagged_DecRef(cpy_r_r65);
    CPyTagged_DecRef(cpy_r_r66);
    CPy_DecRef(cpy_r_r68);
    CPy_DecRef(cpy_r_r78);
    CPyTagged_DecRef(cpy_r_r79.f0);
    CPyTagged_DecRef(cpy_r_r79.f1);
    goto CPyL78;
CPyL97: ;
    CPy_DECREF_NO_IMM(cpy_r_r78);
    CPyTagged_DECREF(cpy_r_r79.f0);
    CPyTagged_DECREF(cpy_r_r79.f1);
    goto CPyL40;
CPyL98: ;
    CPy_DECREF(cpy_r_found_key);
    CPyTagged_DECREF(cpy_r_found_dist);
    CPyTagged_DECREF(cpy_r_r64);
    CPyTagged_DECREF(cpy_r_r65);
    CPy_DECREF_NO_IMM(cpy_r_r68);
    CPy_DECREF_NO_IMM(cpy_r_r78);
    goto CPyL37;
CPyL99: ;
    CPyTagged_DECREF(cpy_r_r79.f0);
    CPyTagged_DECREF(cpy_r_r79.f1);
    goto CPyL38;
CPyL100: ;
    CPy_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    CPy_DecRef(cpy_r_r48);
    CPy_DecRef(cpy_r_found_key);
    CPyTagged_DecRef(cpy_r_found_dist);
    CPyTagged_DecRef(cpy_r_r64);
    CPyTagged_DecRef(cpy_r_r65);
    CPyTagged_DecRef(cpy_r_r66);
    CPy_DecRef(cpy_r_r68);
    CPy_DecRef(cpy_r_r100);
    goto CPyL78;
CPyL101: ;
    CPy_DECREF(cpy_r_r103);
    goto CPyL39;
CPyL102: ;
    CPy_DECREF(cpy_r_r38);
    CPyTagged_DECREF(cpy_r_r39.f0);
    CPyTagged_DECREF(cpy_r_r39.f1);
    CPy_DECREF(cpy_r_found_key);
    CPyTagged_DECREF(cpy_r_found_dist);
    goto CPyL43;
CPyL103: ;
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    CPy_DecRef(cpy_r_found_key);
    CPyTagged_DecRef(cpy_r_found_dist);
    goto CPyL78;
CPyL104: ;
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    CPyTagged_DecRef(cpy_r_found_dist);
    CPy_DecRef(cpy_r_r111);
    goto CPyL78;
CPyL105: ;
    CPyTagged_DECREF(cpy_r_r114);
    CPyTagged_DECREF(cpy_r_r116);
    goto CPyL57;
CPyL106: ;
    CPy_DECREF(cpy_r_r38);
    CPyTagged_DECREF(cpy_r_k.f0);
    CPyTagged_DECREF(cpy_r_k.f1);
    goto CPyL62;
CPyL107: ;
    CPy_DecRef(cpy_r_r38);
    CPyTagged_DecRef(cpy_r_r39.f0);
    CPyTagged_DecRef(cpy_r_r39.f1);
    CPyTagged_DecRef(cpy_r_found_dist);
    CPy_DecRef(cpy_r_r111);
    CPyTagged_DecRef(cpy_r_k.f0);
    CPyTagged_DecRef(cpy_r_k.f1);
    goto CPyL78;
CPyL108: ;
    CPyTagged_DecRef(cpy_r_found_dist);
    CPy_DecRef(cpy_r_r111);
    goto CPyL78;
CPyL109: ;
    CPyTagged_DecRef(cpy_r_found_dist);
    CPy_DecRef(cpy_r_r111);
    CPyTagged_DecRef(cpy_r_i);
    goto CPyL78;
CPyL110: ;
    CPyTagged_DecRef(cpy_r_found_dist);
    CPy_DecRef(cpy_r_r111);
    CPy_DecRef(cpy_r_r159);
    CPy_DecRef(cpy_r_r161);
    CPy_DecRef(cpy_r_r162);
    CPy_DecRef(cpy_r_r163);
    goto CPyL78;
CPyL111: ;
    CPy_DECREF(cpy_r_r166);
    goto CPyL68;
CPyL112: ;
    CPy_DECREF_NO_IMM(cpy_r_r111);
    goto CPyL77;
CPyL113: ;
    CPyTagged_DecRef(cpy_r_found_dist);
    CPy_DecRef(cpy_r_r111);
    CPy_DecRef(cpy_r_r171);
    goto CPyL78;
}
            
            PyObject *CPyPy_graph___DeduplicationGraph___bfs_to_root(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                PyObject *obj_self = self;
                static const char * const kwlist[] = {"word", 0};
                static CPyArg_Parser parser = {"O:bfs_to_root", kwlist, 0};
                PyObject *obj_word;
                if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_word)) {
                    return NULL;
                }
                PyObject *arg_self;
                if (likely(Py_TYPE(obj_self) == CPyType_graph___DeduplicationGraph))
                    arg_self = obj_self;
                else {
                    CPy_TypeError("tandem.graph.DeduplicationGraph", obj_self); 
                    goto fail;
                }
                PyObject *arg_word;
                if (likely(Py_TYPE(obj_word) == CPyType_binary___BinaryWord))
                    arg_word = obj_word;
                else {
                    CPy_TypeError("tandem.binary.BinaryWord", obj_word); 
                    goto fail;
                }
                tuple_T2IO retval = CPyDef_graph___DeduplicationGraph___bfs_to_root(arg_self, arg_word);
                if (retval.f0 == CPY_INT_TAG) {
                    return NULL;
                }
                PyObject *retbox = PyTuple_New(2);
                if (unlikely(retbox == NULL))
                    CPyError_OutOfMemory();
                PyObject *__tmp144 = CPyTagged_StealAsObject(retval.f0);
                PyTuple_SET_ITEM(retbox, 0, __tmp144);
                PyObject *__tmp145 = retval.f1;
                PyTuple_SET_ITEM(retbox, 1, __tmp145);
                return retbox;
fail: ;
                CPy_AddTraceback("tandem/graph.py", "bfs_to_root", 55, CPyStatic_graph___globals);
                return NULL;
            }
            
PyObject *CPyDef_graph___DeduplicationGraph____reconstruct_path(PyObject *cpy_r_self, PyObject *cpy_r_word) {
    PyObject *cpy_r_r0;
    CPyPtr cpy_r_r1;
    CPyPtr cpy_r_r2;
    PyObject *cpy_r_current;
    PyObject *cpy_r_r3;
    CPyTagged cpy_r_r4;
    CPyTagged cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject **cpy_r_r10;
    PyObject *cpy_r_r11;
    CPyTagged cpy_r_r12;
    int64_t cpy_r_r13;
    char cpy_r_r14;
    int64_t cpy_r_r15;
    char cpy_r_r16;
    char cpy_r_r17;
    char cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_found;
    PyObject *cpy_r_r20;
    int64_t cpy_r_r21;
    CPyPtr cpy_r_r22;
    int64_t cpy_r_r23;
    char cpy_r_r24;
    CPyPtr cpy_r_r25;
    CPyPtr cpy_r_r26;
    int64_t cpy_r_r27;
    CPyPtr cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject *cpy_r_r31;
    CPyTagged cpy_r_r32;
    CPyTagged cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    PyObject *cpy_r_r36;
    PyObject **cpy_r_r38;
    PyObject *cpy_r_r39;
    CPyTagged cpy_r_r40;
    CPyTagged cpy_r_r41;
    int64_t cpy_r_r42;
    char cpy_r_r43;
    char cpy_r_r44;
    char cpy_r_r45;
    char cpy_r_r46;
    int32_t cpy_r_r47;
    char cpy_r_r48;
    int64_t cpy_r_r49;
    PyObject *cpy_r_r50;
    cpy_r_r0 = PyList_New(1);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_reconstruct_path", 136, CPyStatic_graph___globals);
        goto CPyL24;
    }
    cpy_r_r1 = (CPyPtr)((CPyPtr)cpy_r_r0 + offsetof(PyListObject, ob_item));
    cpy_r_r2 = *(CPyPtr *)cpy_r_r1;
    CPy_INCREF_NO_IMM(cpy_r_word);
    *(PyObject * *)cpy_r_r2 = cpy_r_word;
    CPy_INCREF_NO_IMM(cpy_r_word);
    cpy_r_current = cpy_r_word;
CPyL2: ;
    if (!1) goto CPyL25;
    cpy_r_r3 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r3);
    cpy_r_r4 = ((tandem___binary___BinaryWordObject *)cpy_r_current)->_val;
    CPyTagged_INCREF(cpy_r_r4);
    cpy_r_r5 = ((tandem___binary___BinaryWordObject *)cpy_r_current)->_n;
    CPyTagged_INCREF(cpy_r_r5);
    cpy_r_r6 = CPyStatics[49]; /* 'get_distance' */
    cpy_r_r7 = CPyTagged_StealAsObject(cpy_r_r4);
    cpy_r_r8 = CPyTagged_StealAsObject(cpy_r_r5);
    PyObject *cpy_r_r9[3] = {cpy_r_r3, cpy_r_r7, cpy_r_r8};
    cpy_r_r10 = (PyObject **)&cpy_r_r9;
    cpy_r_r11 = PyObject_VectorcallMethod(cpy_r_r6, cpy_r_r10, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r11 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_reconstruct_path", 139, CPyStatic_graph___globals);
        goto CPyL26;
    }
    CPy_DECREF(cpy_r_r3);
    CPy_DECREF(cpy_r_r7);
    CPy_DECREF(cpy_r_r8);
    if (likely(PyLong_Check(cpy_r_r11)))
        cpy_r_r12 = CPyTagged_FromObject(cpy_r_r11);
    else {
        CPy_TypeError("int", cpy_r_r11); cpy_r_r12 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r11);
    if (unlikely(cpy_r_r12 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "_reconstruct_path", 139, CPyStatic_graph___globals);
        goto CPyL27;
    }
    cpy_r_r13 = cpy_r_r12 & 1;
    cpy_r_r14 = cpy_r_r13 != 0;
    if (cpy_r_r14) goto CPyL7;
    cpy_r_r15 = 0 & 1;
    cpy_r_r16 = cpy_r_r15 != 0;
    if (!cpy_r_r16) goto CPyL8;
CPyL7: ;
    cpy_r_r17 = CPyTagged_IsLt_(0, cpy_r_r12);
    cpy_r_r18 = cpy_r_r17 ^ 1;
    if (cpy_r_r18) {
        goto CPyL28;
    } else
        goto CPyL9;
CPyL8: ;
    cpy_r_r19 = (Py_ssize_t)cpy_r_r12 <= (Py_ssize_t)0;
    if (cpy_r_r19) goto CPyL28;
CPyL9: ;
    cpy_r_found = 0;
    cpy_r_r20 = CPyDef_binary___BinaryWord___all_deduplications(cpy_r_current);
    if (unlikely(cpy_r_r20 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_reconstruct_path", 144, CPyStatic_graph___globals);
        goto CPyL29;
    }
    cpy_r_r21 = 0;
CPyL11: ;
    cpy_r_r22 = (CPyPtr)((CPyPtr)cpy_r_r20 + offsetof(PyVarObject, ob_size));
    cpy_r_r23 = *(int64_t *)cpy_r_r22;
    cpy_r_r24 = cpy_r_r21 < cpy_r_r23;
    if (!cpy_r_r24) goto CPyL30;
    cpy_r_r25 = (CPyPtr)((CPyPtr)cpy_r_r20 + offsetof(PyListObject, ob_item));
    cpy_r_r26 = *(CPyPtr *)cpy_r_r25;
    cpy_r_r27 = cpy_r_r21 * 8;
    cpy_r_r28 = cpy_r_r26 + cpy_r_r27;
    cpy_r_r29 = *(PyObject * *)cpy_r_r28;
    CPy_INCREF(cpy_r_r29);
    if (likely(Py_TYPE(cpy_r_r29) == CPyType_binary___BinaryWord))
        cpy_r_r30 = cpy_r_r29;
    else {
        CPy_TypeErrorTraceback("tandem/graph.py", "_reconstruct_path", 144, CPyStatic_graph___globals, "tandem.binary.BinaryWord", cpy_r_r29);
        goto CPyL31;
    }
    cpy_r_r31 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r31);
    cpy_r_r32 = ((tandem___binary___BinaryWordObject *)cpy_r_r30)->_val;
    CPyTagged_INCREF(cpy_r_r32);
    cpy_r_r33 = ((tandem___binary___BinaryWordObject *)cpy_r_r30)->_n;
    CPyTagged_INCREF(cpy_r_r33);
    cpy_r_r34 = CPyStatics[49]; /* 'get_distance' */
    cpy_r_r35 = CPyTagged_StealAsObject(cpy_r_r32);
    cpy_r_r36 = CPyTagged_StealAsObject(cpy_r_r33);
    PyObject *cpy_r_r37[3] = {cpy_r_r31, cpy_r_r35, cpy_r_r36};
    cpy_r_r38 = (PyObject **)&cpy_r_r37;
    cpy_r_r39 = PyObject_VectorcallMethod(cpy_r_r34, cpy_r_r38, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r39 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_reconstruct_path", 145, CPyStatic_graph___globals);
        goto CPyL32;
    }
    CPy_DECREF(cpy_r_r31);
    CPy_DECREF(cpy_r_r35);
    CPy_DECREF(cpy_r_r36);
    if (likely(PyLong_Check(cpy_r_r39)))
        cpy_r_r40 = CPyTagged_FromObject(cpy_r_r39);
    else {
        CPy_TypeError("int", cpy_r_r39); cpy_r_r40 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r39);
    if (unlikely(cpy_r_r40 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "_reconstruct_path", 145, CPyStatic_graph___globals);
        goto CPyL33;
    }
    cpy_r_r41 = CPyTagged_Subtract(cpy_r_r12, 2);
    cpy_r_r42 = cpy_r_r40 & 1;
    cpy_r_r43 = cpy_r_r42 != 0;
    if (!cpy_r_r43) goto CPyL17;
    cpy_r_r44 = CPyTagged_IsEq_(cpy_r_r40, cpy_r_r41);
    cpy_r_r45 = cpy_r_r44;
    goto CPyL18;
CPyL17: ;
    cpy_r_r46 = cpy_r_r40 == cpy_r_r41;
    cpy_r_r45 = cpy_r_r46;
CPyL18: ;
    CPyTagged_DECREF(cpy_r_r40);
    CPyTagged_DECREF(cpy_r_r41);
    if (cpy_r_r45) {
        goto CPyL34;
    } else
        goto CPyL35;
CPyL19: ;
    cpy_r_r47 = PyList_Append(cpy_r_r0, cpy_r_r30);
    cpy_r_r48 = cpy_r_r47 >= 0;
    if (unlikely(!cpy_r_r48)) {
        CPy_AddTraceback("tandem/graph.py", "_reconstruct_path", 147, CPyStatic_graph___globals);
        goto CPyL36;
    }
    cpy_r_current = cpy_r_r30;
    cpy_r_found = 1;
    goto CPyL22;
CPyL21: ;
    cpy_r_r49 = cpy_r_r21 + 1;
    cpy_r_r21 = cpy_r_r49;
    goto CPyL11;
CPyL22: ;
    if (cpy_r_found) {
        goto CPyL2;
    } else
        goto CPyL25;
CPyL23: ;
    return cpy_r_r0;
CPyL24: ;
    cpy_r_r50 = NULL;
    return cpy_r_r50;
CPyL25: ;
    CPy_DECREF_NO_IMM(cpy_r_current);
    goto CPyL23;
CPyL26: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r7);
    CPy_DecRef(cpy_r_r8);
    goto CPyL24;
CPyL27: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    goto CPyL24;
CPyL28: ;
    CPy_DECREF_NO_IMM(cpy_r_current);
    CPyTagged_DECREF(cpy_r_r12);
    goto CPyL23;
CPyL29: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    CPyTagged_DecRef(cpy_r_r12);
    goto CPyL24;
CPyL30: ;
    CPyTagged_DECREF(cpy_r_r12);
    CPy_DECREF_NO_IMM(cpy_r_r20);
    goto CPyL22;
CPyL31: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    CPyTagged_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r20);
    goto CPyL24;
CPyL32: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    CPyTagged_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r20);
    CPy_DecRef(cpy_r_r30);
    CPy_DecRef(cpy_r_r31);
    CPy_DecRef(cpy_r_r35);
    CPy_DecRef(cpy_r_r36);
    goto CPyL24;
CPyL33: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    CPyTagged_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r20);
    CPy_DecRef(cpy_r_r30);
    goto CPyL24;
CPyL34: ;
    CPy_DECREF_NO_IMM(cpy_r_current);
    CPyTagged_DECREF(cpy_r_r12);
    CPy_DECREF_NO_IMM(cpy_r_r20);
    goto CPyL19;
CPyL35: ;
    CPy_DECREF_NO_IMM(cpy_r_r30);
    goto CPyL21;
CPyL36: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r30);
    goto CPyL24;
}
            
            PyObject *CPyPy_graph___DeduplicationGraph____reconstruct_path(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                PyObject *obj_self = self;
                static const char * const kwlist[] = {"word", 0};
                static CPyArg_Parser parser = {"O:_reconstruct_path", kwlist, 0};
                PyObject *obj_word;
                if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_word)) {
                    return NULL;
                }
                PyObject *arg_self;
                if (likely(Py_TYPE(obj_self) == CPyType_graph___DeduplicationGraph))
                    arg_self = obj_self;
                else {
                    CPy_TypeError("tandem.graph.DeduplicationGraph", obj_self); 
                    goto fail;
                }
                PyObject *arg_word;
                if (likely(Py_TYPE(obj_word) == CPyType_binary___BinaryWord))
                    arg_word = obj_word;
                else {
                    CPy_TypeError("tandem.binary.BinaryWord", obj_word); 
                    goto fail;
                }
                PyObject *retval = CPyDef_graph___DeduplicationGraph____reconstruct_path(arg_self, arg_word);
                return retval;
fail: ;
                CPy_AddTraceback("tandem/graph.py", "_reconstruct_path", 130, CPyStatic_graph___globals);
                return NULL;
            }
            
PyObject *CPyDef_graph___DeduplicationGraph___explore_length(PyObject *cpy_r_self, CPyTagged cpy_r_n, PyObject *cpy_r_progress_callback) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject **cpy_r_r5;
    PyObject *cpy_r_r6;
    char cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject **cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_hist;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    int64_t cpy_r_r17;
    CPyTagged cpy_r_r18;
    char cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject **cpy_r_r25;
    PyObject *cpy_r_r26;
    CPyTagged cpy_r_r27;
    CPyTagged cpy_r_r28;
    PyObject *cpy_r_r29;
    CPyTagged cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    CPyTagged cpy_r_r36;
    CPyTagged cpy_r_f_n;
    CPyTagged cpy_r_explored;
    CPyTagged cpy_r_r37;
    CPyTagged cpy_r_val;
    int64_t cpy_r_r38;
    char cpy_r_r39;
    int64_t cpy_r_r40;
    char cpy_r_r41;
    char cpy_r_r42;
    char cpy_r_r43;
    PyObject *cpy_r_r44;
    PyObject *cpy_r_r45;
    PyObject *cpy_r_r46;
    PyObject *cpy_r_r47;
    PyObject **cpy_r_r49;
    PyObject *cpy_r_r50;
    char cpy_r_r51;
    PyObject *cpy_r_r52;
    PyObject *cpy_r_r53;
    PyObject *cpy_r_r54;
    PyObject *cpy_r_r55;
    PyObject **cpy_r_r57;
    PyObject *cpy_r_r58;
    CPyTagged cpy_r_r59;
    CPyTagged cpy_r_d;
    PyObject *cpy_r_r60;
    tuple_T2IO cpy_r_r61;
    CPyTagged cpy_r_r62;
    PyObject *cpy_r_r63;
    CPyTagged cpy_r_r64;
    PyObject *cpy_r_r65;
    PyObject *cpy_r__;
    int64_t cpy_r_r66;
    char cpy_r_r67;
    int64_t cpy_r_r68;
    char cpy_r_r69;
    char cpy_r_r70;
    char cpy_r_r71;
    CPyTagged cpy_r_r72;
    CPyTagged cpy_r_r73;
    PyObject *cpy_r_r74;
    char cpy_r_r75;
    PyObject *cpy_r_r76;
    int32_t cpy_r_r77;
    char cpy_r_r78;
    char cpy_r_r79;
    CPyTagged cpy_r_r80;
    char cpy_r_r81;
    PyObject *cpy_r_r82;
    PyObject *cpy_r_r83;
    PyObject **cpy_r_r85;
    PyObject *cpy_r_r86;
    CPyTagged cpy_r_r87;
    PyObject *cpy_r_r88;
    PyObject *cpy_r_r89;
    PyObject *cpy_r_r90;
    PyObject **cpy_r_r92;
    PyObject *cpy_r_r93;
    PyObject *cpy_r_r94;
    PyObject *cpy_r_r95;
    PyObject *cpy_r_r96;
    PyObject **cpy_r_r98;
    PyObject *cpy_r_r99;
    PyObject *cpy_r_r100;
    PyObject *cpy_r_r101;
    PyObject *cpy_r_r102;
    PyObject *cpy_r_r103;
    PyObject *cpy_r_r104;
    PyObject *cpy_r_r105;
    PyObject *cpy_r_r106;
    PyObject *cpy_r_r107;
    PyObject *cpy_r_r108;
    PyObject *cpy_r_r109;
    if (cpy_r_progress_callback != NULL) goto CPyL53;
    cpy_r_r0 = Py_None;
    cpy_r_progress_callback = cpy_r_r0;
CPyL2: ;
    cpy_r_r1 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r1);
    cpy_r_r2 = CPyStatics[54]; /* 'is_fully_explored' */
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r3 = CPyTagged_StealAsObject(cpy_r_n);
    PyObject *cpy_r_r4[2] = {cpy_r_r1, cpy_r_r3};
    cpy_r_r5 = (PyObject **)&cpy_r_r4;
    cpy_r_r6 = PyObject_VectorcallMethod(cpy_r_r2, cpy_r_r5, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r6 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 176, CPyStatic_graph___globals);
        goto CPyL54;
    }
    CPy_DECREF(cpy_r_r1);
    CPy_DECREF(cpy_r_r3);
    if (unlikely(!PyBool_Check(cpy_r_r6))) {
        CPy_TypeError("bool", cpy_r_r6); cpy_r_r7 = 2;
    } else
        cpy_r_r7 = cpy_r_r6 == Py_True;
    CPy_DECREF(cpy_r_r6);
    if (unlikely(cpy_r_r7 == 2)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 176, CPyStatic_graph___globals);
        goto CPyL55;
    }
    if (cpy_r_r7) {
        goto CPyL56;
    } else
        goto CPyL17;
CPyL5: ;
    cpy_r_r8 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r8);
    cpy_r_r9 = CPyStatics[55]; /* 'distance_histogram' */
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r10 = CPyTagged_StealAsObject(cpy_r_n);
    PyObject *cpy_r_r11[2] = {cpy_r_r8, cpy_r_r10};
    cpy_r_r12 = (PyObject **)&cpy_r_r11;
    cpy_r_r13 = PyObject_VectorcallMethod(cpy_r_r9, cpy_r_r12, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r13 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 177, CPyStatic_graph___globals);
        goto CPyL57;
    }
    CPy_DECREF(cpy_r_r8);
    CPy_DECREF(cpy_r_r10);
    if (likely(PyDict_Check(cpy_r_r13)))
        cpy_r_r14 = cpy_r_r13;
    else {
        CPy_TypeErrorTraceback("tandem/graph.py", "explore_length", 177, CPyStatic_graph___globals, "dict", cpy_r_r13);
        goto CPyL52;
    }
    cpy_r_hist = cpy_r_r14;
    cpy_r_r15 = CPyStatics[30]; /* 'n' */
    cpy_r_r16 = CPyStatics[56]; /* 'f_n' */
    cpy_r_r17 = PyDict_Size(cpy_r_hist);
    cpy_r_r18 = cpy_r_r17 << 1;
    cpy_r_r19 = cpy_r_r18 != 0;
    if (!cpy_r_r19) goto CPyL13;
    cpy_r_r20 = CPyDict_KeysView(cpy_r_hist);
    if (unlikely(cpy_r_r20 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 180, CPyStatic_graph___globals);
        goto CPyL58;
    }
    cpy_r_r21 = CPyModule_builtins;
    cpy_r_r22 = CPyStatics[33]; /* 'max' */
    cpy_r_r23 = CPyObject_GetAttr(cpy_r_r21, cpy_r_r22);
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 180, CPyStatic_graph___globals);
        goto CPyL59;
    }
    PyObject *cpy_r_r24[1] = {cpy_r_r20};
    cpy_r_r25 = (PyObject **)&cpy_r_r24;
    cpy_r_r26 = PyObject_Vectorcall(cpy_r_r23, cpy_r_r25, 1, 0);
    CPy_DECREF(cpy_r_r23);
    if (unlikely(cpy_r_r26 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 180, CPyStatic_graph___globals);
        goto CPyL59;
    }
    CPy_DECREF(cpy_r_r20);
    if (likely(PyLong_Check(cpy_r_r26)))
        cpy_r_r27 = CPyTagged_FromObject(cpy_r_r26);
    else {
        CPy_TypeError("int", cpy_r_r26); cpy_r_r27 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r26);
    if (unlikely(cpy_r_r27 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 180, CPyStatic_graph___globals);
        goto CPyL58;
    }
    cpy_r_r28 = cpy_r_r27;
    goto CPyL14;
CPyL13: ;
    cpy_r_r28 = 0;
CPyL14: ;
    cpy_r_r29 = CPyStatics[57]; /* 'count' */
    cpy_r_r30 = CPyTagged_Lshift(2, cpy_r_n);
    if (unlikely(cpy_r_r30 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 181, CPyStatic_graph___globals);
        goto CPyL60;
    }
    cpy_r_r31 = CPyStatics[58]; /* 'histogram' */
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r32 = CPyTagged_StealAsObject(cpy_r_n);
    cpy_r_r33 = CPyTagged_StealAsObject(cpy_r_r28);
    cpy_r_r34 = CPyTagged_StealAsObject(cpy_r_r30);
    cpy_r_r35 = CPyDict_Build(4, cpy_r_r15, cpy_r_r32, cpy_r_r16, cpy_r_r33, cpy_r_r29, cpy_r_r34, cpy_r_r31, cpy_r_hist);
    CPy_DECREF(cpy_r_r32);
    CPy_DECREF(cpy_r_r33);
    CPy_DECREF(cpy_r_r34);
    CPy_DECREF(cpy_r_hist);
    if (unlikely(cpy_r_r35 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 178, CPyStatic_graph___globals);
        goto CPyL52;
    }
    return cpy_r_r35;
CPyL17: ;
    cpy_r_r36 = CPyTagged_Lshift(2, cpy_r_n);
    if (unlikely(cpy_r_r36 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 185, CPyStatic_graph___globals);
        goto CPyL55;
    }
    cpy_r_f_n = 0;
    cpy_r_explored = 0;
    cpy_r_r37 = 0;
    CPyTagged_INCREF(cpy_r_r37);
    cpy_r_val = cpy_r_r37;
    CPyTagged_DECREF(cpy_r_val);
CPyL19: ;
    cpy_r_r38 = cpy_r_r37 & 1;
    cpy_r_r39 = cpy_r_r38 != 0;
    if (cpy_r_r39) goto CPyL21;
    cpy_r_r40 = cpy_r_r36 & 1;
    cpy_r_r41 = cpy_r_r40 != 0;
    if (!cpy_r_r41) goto CPyL22;
CPyL21: ;
    cpy_r_r42 = CPyTagged_IsLt_(cpy_r_r37, cpy_r_r36);
    if (cpy_r_r42) {
        goto CPyL23;
    } else
        goto CPyL61;
CPyL22: ;
    cpy_r_r43 = (Py_ssize_t)cpy_r_r37 < (Py_ssize_t)cpy_r_r36;
    if (!cpy_r_r43) goto CPyL61;
CPyL23: ;
    CPyTagged_INCREF(cpy_r_r37);
    cpy_r_val = cpy_r_r37;
    cpy_r_r44 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r44);
    cpy_r_r45 = CPyStatics[59]; /* 'contains' */
    CPyTagged_INCREF(cpy_r_val);
    cpy_r_r46 = CPyTagged_StealAsObject(cpy_r_val);
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r47 = CPyTagged_StealAsObject(cpy_r_n);
    PyObject *cpy_r_r48[3] = {cpy_r_r44, cpy_r_r46, cpy_r_r47};
    cpy_r_r49 = (PyObject **)&cpy_r_r48;
    cpy_r_r50 = PyObject_VectorcallMethod(cpy_r_r45, cpy_r_r49, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r50 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 190, CPyStatic_graph___globals);
        goto CPyL62;
    }
    CPy_DECREF(cpy_r_r44);
    CPy_DECREF(cpy_r_r46);
    CPy_DECREF(cpy_r_r47);
    if (unlikely(!PyBool_Check(cpy_r_r50))) {
        CPy_TypeError("bool", cpy_r_r50); cpy_r_r51 = 2;
    } else
        cpy_r_r51 = cpy_r_r50 == Py_True;
    CPy_DECREF(cpy_r_r50);
    if (unlikely(cpy_r_r51 == 2)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 190, CPyStatic_graph___globals);
        goto CPyL63;
    }
    if (!cpy_r_r51) goto CPyL29;
    cpy_r_r52 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r52);
    cpy_r_r53 = CPyStatics[49]; /* 'get_distance' */
    cpy_r_r54 = CPyTagged_StealAsObject(cpy_r_val);
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r55 = CPyTagged_StealAsObject(cpy_r_n);
    PyObject *cpy_r_r56[3] = {cpy_r_r52, cpy_r_r54, cpy_r_r55};
    cpy_r_r57 = (PyObject **)&cpy_r_r56;
    cpy_r_r58 = PyObject_VectorcallMethod(cpy_r_r53, cpy_r_r57, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r58 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 191, CPyStatic_graph___globals);
        goto CPyL64;
    }
    CPy_DECREF(cpy_r_r52);
    CPy_DECREF(cpy_r_r54);
    CPy_DECREF(cpy_r_r55);
    if (likely(PyLong_Check(cpy_r_r58)))
        cpy_r_r59 = CPyTagged_FromObject(cpy_r_r58);
    else {
        CPy_TypeError("int", cpy_r_r58); cpy_r_r59 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r58);
    if (unlikely(cpy_r_r59 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 191, CPyStatic_graph___globals);
        goto CPyL65;
    }
    cpy_r_d = cpy_r_r59;
    goto CPyL32;
CPyL29: ;
    cpy_r_r60 = CPyDef_binary___BinaryWord(cpy_r_val, cpy_r_n);
    CPyTagged_DECREF(cpy_r_val);
    if (unlikely(cpy_r_r60 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 193, CPyStatic_graph___globals);
        goto CPyL65;
    }
    cpy_r_r61 = CPyDef_graph___DeduplicationGraph___bfs_to_root(cpy_r_self, cpy_r_r60);
    CPy_DECREF_NO_IMM(cpy_r_r60);
    if (unlikely(cpy_r_r61.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 194, CPyStatic_graph___globals);
        goto CPyL65;
    }
    cpy_r_r62 = cpy_r_r61.f0;
    cpy_r_r63 = cpy_r_r61.f1;
    cpy_r_r64 = cpy_r_r62;
    cpy_r_d = cpy_r_r64;
    cpy_r_r65 = cpy_r_r63;
    cpy_r__ = cpy_r_r65;
    CPy_DECREF(cpy_r__);
CPyL32: ;
    cpy_r_r66 = cpy_r_d & 1;
    cpy_r_r67 = cpy_r_r66 != 0;
    if (cpy_r_r67) goto CPyL34;
    cpy_r_r68 = cpy_r_f_n & 1;
    cpy_r_r69 = cpy_r_r68 != 0;
    if (!cpy_r_r69) goto CPyL35;
CPyL34: ;
    cpy_r_r70 = CPyTagged_IsLt_(cpy_r_f_n, cpy_r_d);
    if (cpy_r_r70) {
        goto CPyL66;
    } else
        goto CPyL67;
CPyL35: ;
    cpy_r_r71 = (Py_ssize_t)cpy_r_d > (Py_ssize_t)cpy_r_f_n;
    if (cpy_r_r71) {
        goto CPyL66;
    } else
        goto CPyL67;
CPyL36: ;
    cpy_r_r72 = cpy_r_d;
    goto CPyL38;
CPyL37: ;
    cpy_r_r72 = cpy_r_f_n;
CPyL38: ;
    cpy_r_f_n = cpy_r_r72;
    cpy_r_r73 = CPyTagged_Add(cpy_r_explored, 2);
    CPyTagged_DECREF(cpy_r_explored);
    cpy_r_explored = cpy_r_r73;
    cpy_r_r74 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r75 = cpy_r_progress_callback != cpy_r_r74;
    if (!cpy_r_r75) goto CPyL46;
    CPy_INCREF(cpy_r_progress_callback);
    cpy_r_r76 = cpy_r_progress_callback;
    cpy_r_r77 = PyObject_IsTrue(cpy_r_r76);
    CPy_DECREF(cpy_r_r76);
    cpy_r_r78 = cpy_r_r77 >= 0;
    if (unlikely(!cpy_r_r78)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 162, CPyStatic_graph___globals);
        goto CPyL65;
    }
    cpy_r_r79 = cpy_r_r77;
    if (!cpy_r_r79) goto CPyL46;
    cpy_r_r80 = CPyTagged_Remainder(cpy_r_explored, 1000);
    if (unlikely(cpy_r_r80 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 197, CPyStatic_graph___globals);
        goto CPyL65;
    }
    cpy_r_r81 = cpy_r_r80 == 0;
    CPyTagged_DECREF(cpy_r_r80);
    if (!cpy_r_r81) goto CPyL46;
    CPyTagged_INCREF(cpy_r_explored);
    cpy_r_r82 = CPyTagged_StealAsObject(cpy_r_explored);
    CPyTagged_INCREF(cpy_r_r36);
    cpy_r_r83 = CPyTagged_StealAsObject(cpy_r_r36);
    PyObject *cpy_r_r84[2] = {cpy_r_r82, cpy_r_r83};
    cpy_r_r85 = (PyObject **)&cpy_r_r84;
    cpy_r_r86 = PyObject_Vectorcall(cpy_r_progress_callback, cpy_r_r85, 2, 0);
    if (unlikely(cpy_r_r86 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 198, CPyStatic_graph___globals);
        goto CPyL68;
    } else
        goto CPyL69;
CPyL45: ;
    CPy_DECREF(cpy_r_r82);
    CPy_DECREF(cpy_r_r83);
CPyL46: ;
    cpy_r_r87 = CPyTagged_Add(cpy_r_r37, 2);
    CPyTagged_DECREF(cpy_r_r37);
    cpy_r_r37 = cpy_r_r87;
    goto CPyL19;
CPyL47: ;
    cpy_r_r88 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r88);
    cpy_r_r89 = CPyStatics[60]; /* 'mark_fully_explored' */
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r90 = CPyTagged_StealAsObject(cpy_r_n);
    PyObject *cpy_r_r91[2] = {cpy_r_r88, cpy_r_r90};
    cpy_r_r92 = (PyObject **)&cpy_r_r91;
    cpy_r_r93 = PyObject_VectorcallMethod(cpy_r_r89, cpy_r_r92, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r93 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 200, CPyStatic_graph___globals);
        goto CPyL70;
    } else
        goto CPyL71;
CPyL48: ;
    CPy_DECREF(cpy_r_r88);
    CPy_DECREF(cpy_r_r90);
    cpy_r_r94 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r94);
    cpy_r_r95 = CPyStatics[55]; /* 'distance_histogram' */
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r96 = CPyTagged_StealAsObject(cpy_r_n);
    PyObject *cpy_r_r97[2] = {cpy_r_r94, cpy_r_r96};
    cpy_r_r98 = (PyObject **)&cpy_r_r97;
    cpy_r_r99 = PyObject_VectorcallMethod(cpy_r_r95, cpy_r_r98, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r99 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 202, CPyStatic_graph___globals);
        goto CPyL72;
    }
    CPy_DECREF(cpy_r_r94);
    CPy_DECREF(cpy_r_r96);
    if (likely(PyDict_Check(cpy_r_r99)))
        cpy_r_r100 = cpy_r_r99;
    else {
        CPy_TypeErrorTraceback("tandem/graph.py", "explore_length", 202, CPyStatic_graph___globals, "dict", cpy_r_r99);
        goto CPyL73;
    }
    cpy_r_hist = cpy_r_r100;
    cpy_r_r101 = CPyStatics[30]; /* 'n' */
    cpy_r_r102 = CPyStatics[56]; /* 'f_n' */
    cpy_r_r103 = CPyStatics[57]; /* 'count' */
    cpy_r_r104 = CPyStatics[58]; /* 'histogram' */
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r105 = CPyTagged_StealAsObject(cpy_r_n);
    cpy_r_r106 = CPyTagged_StealAsObject(cpy_r_f_n);
    cpy_r_r107 = CPyTagged_StealAsObject(cpy_r_r36);
    cpy_r_r108 = CPyDict_Build(4, cpy_r_r101, cpy_r_r105, cpy_r_r102, cpy_r_r106, cpy_r_r103, cpy_r_r107, cpy_r_r104, cpy_r_hist);
    CPy_DECREF(cpy_r_r105);
    CPy_DECREF(cpy_r_r106);
    CPy_DECREF(cpy_r_r107);
    CPy_DECREF(cpy_r_hist);
    if (unlikely(cpy_r_r108 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_length", 203, CPyStatic_graph___globals);
        goto CPyL52;
    }
    return cpy_r_r108;
CPyL52: ;
    cpy_r_r109 = NULL;
    return cpy_r_r109;
CPyL53: ;
    CPy_INCREF(cpy_r_progress_callback);
    goto CPyL2;
CPyL54: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r3);
    goto CPyL52;
CPyL55: ;
    CPy_DecRef(cpy_r_progress_callback);
    goto CPyL52;
CPyL56: ;
    CPy_DECREF(cpy_r_progress_callback);
    goto CPyL5;
CPyL57: ;
    CPy_DecRef(cpy_r_r8);
    CPy_DecRef(cpy_r_r10);
    goto CPyL52;
CPyL58: ;
    CPy_DecRef(cpy_r_hist);
    goto CPyL52;
CPyL59: ;
    CPy_DecRef(cpy_r_hist);
    CPy_DecRef(cpy_r_r20);
    goto CPyL52;
CPyL60: ;
    CPy_DecRef(cpy_r_hist);
    CPyTagged_DecRef(cpy_r_r28);
    goto CPyL52;
CPyL61: ;
    CPy_DECREF(cpy_r_progress_callback);
    CPyTagged_DECREF(cpy_r_explored);
    CPyTagged_DECREF(cpy_r_r37);
    goto CPyL47;
CPyL62: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPyTagged_DecRef(cpy_r_r36);
    CPyTagged_DecRef(cpy_r_f_n);
    CPyTagged_DecRef(cpy_r_explored);
    CPyTagged_DecRef(cpy_r_r37);
    CPyTagged_DecRef(cpy_r_val);
    CPy_DecRef(cpy_r_r44);
    CPy_DecRef(cpy_r_r46);
    CPy_DecRef(cpy_r_r47);
    goto CPyL52;
CPyL63: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPyTagged_DecRef(cpy_r_r36);
    CPyTagged_DecRef(cpy_r_f_n);
    CPyTagged_DecRef(cpy_r_explored);
    CPyTagged_DecRef(cpy_r_r37);
    CPyTagged_DecRef(cpy_r_val);
    goto CPyL52;
CPyL64: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPyTagged_DecRef(cpy_r_r36);
    CPyTagged_DecRef(cpy_r_f_n);
    CPyTagged_DecRef(cpy_r_explored);
    CPyTagged_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r52);
    CPy_DecRef(cpy_r_r54);
    CPy_DecRef(cpy_r_r55);
    goto CPyL52;
CPyL65: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPyTagged_DecRef(cpy_r_r36);
    CPyTagged_DecRef(cpy_r_f_n);
    CPyTagged_DecRef(cpy_r_explored);
    CPyTagged_DecRef(cpy_r_r37);
    goto CPyL52;
CPyL66: ;
    CPyTagged_DECREF(cpy_r_f_n);
    goto CPyL36;
CPyL67: ;
    CPyTagged_DECREF(cpy_r_d);
    goto CPyL37;
CPyL68: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPyTagged_DecRef(cpy_r_r36);
    CPyTagged_DecRef(cpy_r_f_n);
    CPyTagged_DecRef(cpy_r_explored);
    CPyTagged_DecRef(cpy_r_r37);
    CPy_DecRef(cpy_r_r82);
    CPy_DecRef(cpy_r_r83);
    goto CPyL52;
CPyL69: ;
    CPy_DECREF(cpy_r_r86);
    goto CPyL45;
CPyL70: ;
    CPyTagged_DecRef(cpy_r_r36);
    CPyTagged_DecRef(cpy_r_f_n);
    CPy_DecRef(cpy_r_r88);
    CPy_DecRef(cpy_r_r90);
    goto CPyL52;
CPyL71: ;
    CPy_DECREF(cpy_r_r93);
    goto CPyL48;
CPyL72: ;
    CPyTagged_DecRef(cpy_r_r36);
    CPyTagged_DecRef(cpy_r_f_n);
    CPy_DecRef(cpy_r_r94);
    CPy_DecRef(cpy_r_r96);
    goto CPyL52;
CPyL73: ;
    CPyTagged_DecRef(cpy_r_r36);
    CPyTagged_DecRef(cpy_r_f_n);
    goto CPyL52;
}
            
            PyObject *CPyPy_graph___DeduplicationGraph___explore_length(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                PyObject *obj_self = self;
                static const char * const kwlist[] = {"n", "progress_callback", 0};
                static CPyArg_Parser parser = {"O|O:explore_length", kwlist, 0};
                PyObject *obj_n;
                PyObject *obj_progress_callback = NULL;
                if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_n, &obj_progress_callback)) {
                    return NULL;
                }
                PyObject *arg_self;
                if (likely(Py_TYPE(obj_self) == CPyType_graph___DeduplicationGraph))
                    arg_self = obj_self;
                else {
                    CPy_TypeError("tandem.graph.DeduplicationGraph", obj_self); 
                    goto fail;
                }
                CPyTagged arg_n;
                if (likely(PyLong_Check(obj_n)))
                    arg_n = CPyTagged_BorrowFromObject(obj_n);
                else {
                    CPy_TypeError("int", obj_n); goto fail;
                }
                PyObject *arg_progress_callback;
                if (obj_progress_callback == NULL) {
                    arg_progress_callback = NULL;
                    goto __LL146;
                }
                arg_progress_callback = obj_progress_callback;
                if (arg_progress_callback != NULL) goto __LL146;
                if (obj_progress_callback == Py_None)
                    arg_progress_callback = obj_progress_callback;
                else {
                    arg_progress_callback = NULL;
                }
                if (arg_progress_callback != NULL) goto __LL146;
                CPy_TypeError("object or None", obj_progress_callback); 
                goto fail;
__LL146: ;
                PyObject *retval = CPyDef_graph___DeduplicationGraph___explore_length(arg_self, arg_n, arg_progress_callback);
                return retval;
fail: ;
                CPy_AddTraceback("tandem/graph.py", "explore_length", 159, CPyStatic_graph___globals);
                return NULL;
            }
            
PyObject *CPyDef_graph___DeduplicationGraph___explore_up_to(PyObject *cpy_r_self, CPyTagged cpy_r_max_n, PyObject *cpy_r_progress_callback) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    CPyTagged cpy_r_r2;
    CPyTagged cpy_r_r3;
    CPyTagged cpy_r_n;
    int64_t cpy_r_r4;
    char cpy_r_r5;
    int64_t cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    char cpy_r_r9;
    PyObject *cpy_r_r10;
    char cpy_r_r11;
    PyObject *cpy_r_r12;
    int32_t cpy_r_r13;
    char cpy_r_r14;
    char cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    CPyTagged cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject **cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    int32_t cpy_r_r31;
    char cpy_r_r32;
    CPyTagged cpy_r_r33;
    PyObject *cpy_r_r34;
    if (cpy_r_progress_callback != NULL) goto CPyL24;
    cpy_r_r0 = Py_None;
    cpy_r_progress_callback = cpy_r_r0;
CPyL2: ;
    cpy_r_r1 = PyDict_New();
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_up_to", 219, CPyStatic_graph___globals);
        goto CPyL25;
    }
    cpy_r_r2 = CPyTagged_Add(cpy_r_max_n, 2);
    cpy_r_r3 = 2;
    CPyTagged_INCREF(cpy_r_r3);
    cpy_r_n = cpy_r_r3;
    CPyTagged_DECREF(cpy_r_n);
CPyL4: ;
    cpy_r_r4 = cpy_r_r3 & 1;
    cpy_r_r5 = cpy_r_r4 != 0;
    if (cpy_r_r5) goto CPyL6;
    cpy_r_r6 = cpy_r_r2 & 1;
    cpy_r_r7 = cpy_r_r6 != 0;
    if (!cpy_r_r7) goto CPyL7;
CPyL6: ;
    cpy_r_r8 = CPyTagged_IsLt_(cpy_r_r3, cpy_r_r2);
    if (cpy_r_r8) {
        goto CPyL8;
    } else
        goto CPyL26;
CPyL7: ;
    cpy_r_r9 = (Py_ssize_t)cpy_r_r3 < (Py_ssize_t)cpy_r_r2;
    if (!cpy_r_r9) goto CPyL26;
CPyL8: ;
    CPyTagged_INCREF(cpy_r_r3);
    cpy_r_n = cpy_r_r3;
    cpy_r_r10 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r11 = cpy_r_progress_callback != cpy_r_r10;
    if (!cpy_r_r11) goto CPyL18;
    CPy_INCREF(cpy_r_progress_callback);
    cpy_r_r12 = cpy_r_progress_callback;
    cpy_r_r13 = PyObject_IsTrue(cpy_r_r12);
    CPy_DECREF(cpy_r_r12);
    cpy_r_r14 = cpy_r_r13 >= 0;
    if (unlikely(!cpy_r_r14)) {
        CPy_AddTraceback("tandem/graph.py", "explore_up_to", 213, CPyStatic_graph___globals);
        goto CPyL27;
    }
    cpy_r_r15 = cpy_r_r13;
    if (!cpy_r_r15) goto CPyL18;
    cpy_r_r16 = CPyStatics[61]; /* 'Exploring n=' */
    cpy_r_r17 = CPyTagged_Str(cpy_r_n);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_up_to", 222, CPyStatic_graph___globals);
        goto CPyL27;
    }
    cpy_r_r18 = CPyStatics[62]; /* ' (' */
    cpy_r_r19 = CPyTagged_Lshift(2, cpy_r_n);
    if (unlikely(cpy_r_r19 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_up_to", 222, CPyStatic_graph___globals);
        goto CPyL28;
    }
    cpy_r_r20 = CPyTagged_Str(cpy_r_r19);
    CPyTagged_DECREF(cpy_r_r19);
    if (unlikely(cpy_r_r20 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_up_to", 222, CPyStatic_graph___globals);
        goto CPyL28;
    }
    cpy_r_r21 = CPyStatics[63]; /* ' words)...' */
    cpy_r_r22 = CPyStr_Build(5, cpy_r_r16, cpy_r_r17, cpy_r_r18, cpy_r_r20, cpy_r_r21);
    CPy_DECREF(cpy_r_r17);
    CPy_DECREF(cpy_r_r20);
    if (unlikely(cpy_r_r22 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_up_to", 222, CPyStatic_graph___globals);
        goto CPyL27;
    }
    PyObject *cpy_r_r23[1] = {cpy_r_r22};
    cpy_r_r24 = (PyObject **)&cpy_r_r23;
    cpy_r_r25 = PyObject_Vectorcall(cpy_r_progress_callback, cpy_r_r24, 1, 0);
    if (unlikely(cpy_r_r25 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_up_to", 222, CPyStatic_graph___globals);
        goto CPyL29;
    } else
        goto CPyL30;
CPyL17: ;
    CPy_DECREF(cpy_r_r22);
CPyL18: ;
    cpy_r_r26 = NULL;
    cpy_r_r27 = CPyDef_graph___DeduplicationGraph___explore_length(cpy_r_self, cpy_r_n, cpy_r_r26);
    if (unlikely(cpy_r_r27 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_up_to", 223, CPyStatic_graph___globals);
        goto CPyL27;
    }
    cpy_r_r28 = CPyStatics[56]; /* 'f_n' */
    cpy_r_r29 = CPyDict_GetItem(cpy_r_r27, cpy_r_r28);
    CPy_DECREF(cpy_r_r27);
    if (unlikely(cpy_r_r29 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_up_to", 224, CPyStatic_graph___globals);
        goto CPyL27;
    }
    cpy_r_r30 = CPyTagged_StealAsObject(cpy_r_n);
    cpy_r_r31 = CPyDict_SetItem(cpy_r_r1, cpy_r_r30, cpy_r_r29);
    CPy_DECREF(cpy_r_r30);
    CPy_DECREF(cpy_r_r29);
    cpy_r_r32 = cpy_r_r31 >= 0;
    if (unlikely(!cpy_r_r32)) {
        CPy_AddTraceback("tandem/graph.py", "explore_up_to", 224, CPyStatic_graph___globals);
        goto CPyL31;
    }
    cpy_r_r33 = CPyTagged_Add(cpy_r_r3, 2);
    CPyTagged_DECREF(cpy_r_r3);
    cpy_r_r3 = cpy_r_r33;
    goto CPyL4;
CPyL22: ;
    return cpy_r_r1;
CPyL23: ;
    cpy_r_r34 = NULL;
    return cpy_r_r34;
CPyL24: ;
    CPy_INCREF(cpy_r_progress_callback);
    goto CPyL2;
CPyL25: ;
    CPy_DecRef(cpy_r_progress_callback);
    goto CPyL23;
CPyL26: ;
    CPy_DECREF(cpy_r_progress_callback);
    CPyTagged_DECREF(cpy_r_r2);
    CPyTagged_DECREF(cpy_r_r3);
    goto CPyL22;
CPyL27: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r3);
    CPyTagged_DecRef(cpy_r_n);
    goto CPyL23;
CPyL28: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r3);
    CPyTagged_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_r17);
    goto CPyL23;
CPyL29: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r3);
    CPyTagged_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_r22);
    goto CPyL23;
CPyL30: ;
    CPy_DECREF(cpy_r_r25);
    goto CPyL17;
CPyL31: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPyTagged_DecRef(cpy_r_r2);
    CPyTagged_DecRef(cpy_r_r3);
    goto CPyL23;
}
            
            PyObject *CPyPy_graph___DeduplicationGraph___explore_up_to(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                PyObject *obj_self = self;
                static const char * const kwlist[] = {"max_n", "progress_callback", 0};
                static CPyArg_Parser parser = {"O|O:explore_up_to", kwlist, 0};
                PyObject *obj_max_n;
                PyObject *obj_progress_callback = NULL;
                if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_max_n, &obj_progress_callback)) {
                    return NULL;
                }
                PyObject *arg_self;
                if (likely(Py_TYPE(obj_self) == CPyType_graph___DeduplicationGraph))
                    arg_self = obj_self;
                else {
                    CPy_TypeError("tandem.graph.DeduplicationGraph", obj_self); 
                    goto fail;
                }
                CPyTagged arg_max_n;
                if (likely(PyLong_Check(obj_max_n)))
                    arg_max_n = CPyTagged_BorrowFromObject(obj_max_n);
                else {
                    CPy_TypeError("int", obj_max_n); goto fail;
                }
                PyObject *arg_progress_callback;
                if (obj_progress_callback == NULL) {
                    arg_progress_callback = NULL;
                    goto __LL147;
                }
                arg_progress_callback = obj_progress_callback;
                if (arg_progress_callback != NULL) goto __LL147;
                if (obj_progress_callback == Py_None)
                    arg_progress_callback = obj_progress_callback;
                else {
                    arg_progress_callback = NULL;
                }
                if (arg_progress_callback != NULL) goto __LL147;
                CPy_TypeError("object or None", obj_progress_callback); 
                goto fail;
__LL147: ;
                PyObject *retval = CPyDef_graph___DeduplicationGraph___explore_up_to(arg_self, arg_max_n, arg_progress_callback);
                return retval;
fail: ;
                CPy_AddTraceback("tandem/graph.py", "explore_up_to", 210, CPyStatic_graph___globals);
                return NULL;
            }
            
CPyTagged CPyDef_graph___DeduplicationGraph___compute_f_n_m(PyObject *cpy_r_self, CPyTagged cpy_r_n, CPyTagged cpy_r_m) {
    CPyTagged cpy_r_worst;
    CPyTagged cpy_r_r0;
    CPyTagged cpy_r_r1;
    CPyTagged cpy_r_val;
    int64_t cpy_r_r2;
    char cpy_r_r3;
    int64_t cpy_r_r4;
    char cpy_r_r5;
    char cpy_r_r6;
    char cpy_r_r7;
    PyObject *cpy_r_r8;
    CPyTagged cpy_r_r9;
    int64_t cpy_r_r10;
    char cpy_r_r11;
    int64_t cpy_r_r12;
    char cpy_r_r13;
    char cpy_r_r14;
    char cpy_r_r15;
    CPyTagged cpy_r_r16;
    CPyTagged cpy_r_r17;
    CPyTagged cpy_r_r18;
    cpy_r_worst = 0;
    cpy_r_r0 = CPyTagged_Lshift(2, cpy_r_n);
    if (unlikely(cpy_r_r0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "compute_f_n_m", 241, CPyStatic_graph___globals);
        goto CPyL18;
    }
    cpy_r_r1 = 0;
    CPyTagged_INCREF(cpy_r_r1);
    cpy_r_val = cpy_r_r1;
    CPyTagged_DECREF(cpy_r_val);
CPyL2: ;
    cpy_r_r2 = cpy_r_r1 & 1;
    cpy_r_r3 = cpy_r_r2 != 0;
    if (cpy_r_r3) goto CPyL4;
    cpy_r_r4 = cpy_r_r0 & 1;
    cpy_r_r5 = cpy_r_r4 != 0;
    if (!cpy_r_r5) goto CPyL5;
CPyL4: ;
    cpy_r_r6 = CPyTagged_IsLt_(cpy_r_r1, cpy_r_r0);
    if (cpy_r_r6) {
        goto CPyL6;
    } else
        goto CPyL19;
CPyL5: ;
    cpy_r_r7 = (Py_ssize_t)cpy_r_r1 < (Py_ssize_t)cpy_r_r0;
    if (!cpy_r_r7) goto CPyL19;
CPyL6: ;
    CPyTagged_INCREF(cpy_r_r1);
    cpy_r_val = cpy_r_r1;
    cpy_r_r8 = CPyDef_binary___BinaryWord(cpy_r_val, cpy_r_n);
    CPyTagged_DECREF(cpy_r_val);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "compute_f_n_m", 242, CPyStatic_graph___globals);
        goto CPyL20;
    }
    cpy_r_r9 = CPyDef_graph___DeduplicationGraph____bfs_to_length(cpy_r_self, cpy_r_r8, cpy_r_m);
    CPy_DECREF_NO_IMM(cpy_r_r8);
    if (unlikely(cpy_r_r9 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "compute_f_n_m", 243, CPyStatic_graph___globals);
        goto CPyL20;
    }
    cpy_r_r10 = cpy_r_r9 & 1;
    cpy_r_r11 = cpy_r_r10 != 0;
    if (cpy_r_r11) goto CPyL10;
    cpy_r_r12 = cpy_r_worst & 1;
    cpy_r_r13 = cpy_r_r12 != 0;
    if (!cpy_r_r13) goto CPyL11;
CPyL10: ;
    cpy_r_r14 = CPyTagged_IsLt_(cpy_r_worst, cpy_r_r9);
    if (cpy_r_r14) {
        goto CPyL21;
    } else
        goto CPyL22;
CPyL11: ;
    cpy_r_r15 = (Py_ssize_t)cpy_r_r9 > (Py_ssize_t)cpy_r_worst;
    if (cpy_r_r15) {
        goto CPyL21;
    } else
        goto CPyL22;
CPyL12: ;
    cpy_r_r16 = cpy_r_r9;
    goto CPyL14;
CPyL13: ;
    cpy_r_r16 = cpy_r_worst;
CPyL14: ;
    cpy_r_worst = cpy_r_r16;
    cpy_r_r17 = CPyTagged_Add(cpy_r_r1, 2);
    CPyTagged_DECREF(cpy_r_r1);
    cpy_r_r1 = cpy_r_r17;
    goto CPyL2;
CPyL16: ;
    return cpy_r_worst;
CPyL17: ;
    cpy_r_r18 = CPY_INT_TAG;
    return cpy_r_r18;
CPyL18: ;
    CPyTagged_DecRef(cpy_r_worst);
    goto CPyL17;
CPyL19: ;
    CPyTagged_DECREF(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r1);
    goto CPyL16;
CPyL20: ;
    CPyTagged_DecRef(cpy_r_worst);
    CPyTagged_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    goto CPyL17;
CPyL21: ;
    CPyTagged_DECREF(cpy_r_worst);
    goto CPyL12;
CPyL22: ;
    CPyTagged_DECREF(cpy_r_r9);
    goto CPyL13;
}
            
            PyObject *CPyPy_graph___DeduplicationGraph___compute_f_n_m(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                PyObject *obj_self = self;
                static const char * const kwlist[] = {"n", "m", 0};
                static CPyArg_Parser parser = {"OO:compute_f_n_m", kwlist, 0};
                PyObject *obj_n;
                PyObject *obj_m;
                if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_n, &obj_m)) {
                    return NULL;
                }
                PyObject *arg_self;
                if (likely(Py_TYPE(obj_self) == CPyType_graph___DeduplicationGraph))
                    arg_self = obj_self;
                else {
                    CPy_TypeError("tandem.graph.DeduplicationGraph", obj_self); 
                    goto fail;
                }
                CPyTagged arg_n;
                if (likely(PyLong_Check(obj_n)))
                    arg_n = CPyTagged_BorrowFromObject(obj_n);
                else {
                    CPy_TypeError("int", obj_n); goto fail;
                }
                CPyTagged arg_m;
                if (likely(PyLong_Check(obj_m)))
                    arg_m = CPyTagged_BorrowFromObject(obj_m);
                else {
                    CPy_TypeError("int", obj_m); goto fail;
                }
                CPyTagged retval = CPyDef_graph___DeduplicationGraph___compute_f_n_m(arg_self, arg_n, arg_m);
                if (retval == CPY_INT_TAG) {
                    return NULL;
                }
                PyObject *retbox = CPyTagged_StealAsObject(retval);
                return retbox;
fail: ;
                CPy_AddTraceback("tandem/graph.py", "compute_f_n_m", 231, CPyStatic_graph___globals);
                return NULL;
            }
            
CPyTagged CPyDef_graph___DeduplicationGraph____bfs_to_length(PyObject *cpy_r_self, PyObject *cpy_r_word, CPyTagged cpy_r_target_len) {
    CPyTagged cpy_r_r0;
    int64_t cpy_r_r1;
    char cpy_r_r2;
    int64_t cpy_r_r3;
    char cpy_r_r4;
    char cpy_r_r5;
    char cpy_r_r6;
    char cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_r14;
    tuple_T3III cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject **cpy_r_r19;
    PyObject *cpy_r_r20;
    tuple_T2II cpy_r_r21;
    PyObject *cpy_r_r22;
    int32_t cpy_r_r23;
    char cpy_r_r24;
    int32_t cpy_r_r25;
    char cpy_r_r26;
    char cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject **cpy_r_r30;
    PyObject *cpy_r_r31;
    tuple_T3III cpy_r_r32;
    CPyTagged cpy_r_r33;
    CPyTagged cpy_r_r34;
    CPyTagged cpy_r_r35;
    CPyTagged cpy_r_r36;
    CPyTagged cpy_r_r37;
    CPyTagged cpy_r_r38;
    PyObject *cpy_r_r39;
    PyObject *cpy_r_r40;
    int64_t cpy_r_r41;
    CPyPtr cpy_r_r42;
    int64_t cpy_r_r43;
    char cpy_r_r44;
    CPyPtr cpy_r_r45;
    CPyPtr cpy_r_r46;
    int64_t cpy_r_r47;
    CPyPtr cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    tuple_T2II cpy_r_r51;
    PyObject *cpy_r_r52;
    int32_t cpy_r_r53;
    char cpy_r_r54;
    char cpy_r_r55;
    PyObject *cpy_r_r56;
    int32_t cpy_r_r57;
    char cpy_r_r58;
    CPyTagged cpy_r_r59;
    int64_t cpy_r_r60;
    char cpy_r_r61;
    int64_t cpy_r_r62;
    char cpy_r_r63;
    char cpy_r_r64;
    char cpy_r_r65;
    char cpy_r_r66;
    CPyTagged cpy_r_r67;
    CPyTagged cpy_r_r68;
    CPyTagged cpy_r_r69;
    CPyTagged cpy_r_r70;
    tuple_T3III cpy_r_r71;
    PyObject *cpy_r_r72;
    PyObject *cpy_r_r73;
    PyObject **cpy_r_r75;
    PyObject *cpy_r_r76;
    int64_t cpy_r_r77;
    CPyTagged cpy_r_r78;
    cpy_r_r0 = ((tandem___binary___BinaryWordObject *)cpy_r_word)->_n;
    cpy_r_r1 = cpy_r_r0 & 1;
    cpy_r_r2 = cpy_r_r1 != 0;
    if (cpy_r_r2) goto CPyL2;
    cpy_r_r3 = cpy_r_target_len & 1;
    cpy_r_r4 = cpy_r_r3 != 0;
    if (!cpy_r_r4) goto CPyL3;
CPyL2: ;
    cpy_r_r5 = CPyTagged_IsLt_(cpy_r_target_len, cpy_r_r0);
    cpy_r_r6 = cpy_r_r5 ^ 1;
    if (cpy_r_r6) {
        goto CPyL4;
    } else
        goto CPyL5;
CPyL3: ;
    cpy_r_r7 = (Py_ssize_t)cpy_r_r0 <= (Py_ssize_t)cpy_r_target_len;
    if (!cpy_r_r7) goto CPyL5;
CPyL4: ;
    return 0;
CPyL5: ;
    cpy_r_r8 = CPyStatic_graph___globals;
    cpy_r_r9 = CPyStatics[51]; /* 'deque' */
    cpy_r_r10 = CPyDict_GetItem(cpy_r_r8, cpy_r_r9);
    if (unlikely(cpy_r_r10 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 252, CPyStatic_graph___globals);
        goto CPyL33;
    }
    cpy_r_r11 = PyObject_Vectorcall(cpy_r_r10, 0, 0, 0);
    CPy_DECREF(cpy_r_r10);
    if (unlikely(cpy_r_r11 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 252, CPyStatic_graph___globals);
        goto CPyL33;
    }
    cpy_r_r12 = PySet_New(NULL);
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 253, CPyStatic_graph___globals);
        goto CPyL34;
    }
    cpy_r_r13 = ((tandem___binary___BinaryWordObject *)cpy_r_word)->_val;
    CPyTagged_INCREF(cpy_r_r13);
    cpy_r_r14 = ((tandem___binary___BinaryWordObject *)cpy_r_word)->_n;
    CPyTagged_INCREF(cpy_r_r14);
    cpy_r_r15.f0 = cpy_r_r13;
    cpy_r_r15.f1 = cpy_r_r14;
    cpy_r_r15.f2 = 0;
    cpy_r_r16 = CPyStatics[52]; /* 'append' */
    cpy_r_r17 = PyTuple_New(3);
    if (unlikely(cpy_r_r17 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp148 = CPyTagged_StealAsObject(cpy_r_r15.f0);
    PyTuple_SET_ITEM(cpy_r_r17, 0, __tmp148);
    PyObject *__tmp149 = CPyTagged_StealAsObject(cpy_r_r15.f1);
    PyTuple_SET_ITEM(cpy_r_r17, 1, __tmp149);
    PyObject *__tmp150 = CPyTagged_StealAsObject(cpy_r_r15.f2);
    PyTuple_SET_ITEM(cpy_r_r17, 2, __tmp150);
    PyObject *cpy_r_r18[2] = {cpy_r_r11, cpy_r_r17};
    cpy_r_r19 = (PyObject **)&cpy_r_r18;
    cpy_r_r20 = PyObject_VectorcallMethod(cpy_r_r16, cpy_r_r19, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r20 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 255, CPyStatic_graph___globals);
        goto CPyL35;
    } else
        goto CPyL36;
CPyL9: ;
    CPy_DECREF(cpy_r_r17);
    cpy_r_r21 = CPyDef_binary___BinaryWord___key(cpy_r_word);
    if (unlikely(cpy_r_r21.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 256, CPyStatic_graph___globals);
        goto CPyL37;
    }
CPyL10: ;
    cpy_r_r22 = PyTuple_New(2);
    if (unlikely(cpy_r_r22 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp151 = CPyTagged_StealAsObject(cpy_r_r21.f0);
    PyTuple_SET_ITEM(cpy_r_r22, 0, __tmp151);
    PyObject *__tmp152 = CPyTagged_StealAsObject(cpy_r_r21.f1);
    PyTuple_SET_ITEM(cpy_r_r22, 1, __tmp152);
    cpy_r_r23 = PySet_Add(cpy_r_r12, cpy_r_r22);
    CPy_DECREF(cpy_r_r22);
    cpy_r_r24 = cpy_r_r23 >= 0;
    if (unlikely(!cpy_r_r24)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 256, CPyStatic_graph___globals);
        goto CPyL37;
    }
CPyL11: ;
    cpy_r_r25 = PyObject_IsTrue(cpy_r_r11);
    cpy_r_r26 = cpy_r_r25 >= 0;
    if (unlikely(!cpy_r_r26)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 252, CPyStatic_graph___globals);
        goto CPyL37;
    }
    cpy_r_r27 = cpy_r_r25;
    if (!cpy_r_r27) goto CPyL38;
    cpy_r_r28 = CPyStatics[53]; /* 'popleft' */
    PyObject *cpy_r_r29[1] = {cpy_r_r11};
    cpy_r_r30 = (PyObject **)&cpy_r_r29;
    cpy_r_r31 = PyObject_VectorcallMethod(cpy_r_r28, cpy_r_r30, 9223372036854775809ULL, 0);
    if (unlikely(cpy_r_r31 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 259, CPyStatic_graph___globals);
        goto CPyL37;
    }
    PyObject *__tmp153;
    if (unlikely(!(PyTuple_Check(cpy_r_r31) && PyTuple_GET_SIZE(cpy_r_r31) == 3))) {
        __tmp153 = NULL;
        goto __LL154;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r31, 0))))
        __tmp153 = PyTuple_GET_ITEM(cpy_r_r31, 0);
    else {
        __tmp153 = NULL;
    }
    if (__tmp153 == NULL) goto __LL154;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r31, 1))))
        __tmp153 = PyTuple_GET_ITEM(cpy_r_r31, 1);
    else {
        __tmp153 = NULL;
    }
    if (__tmp153 == NULL) goto __LL154;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r31, 2))))
        __tmp153 = PyTuple_GET_ITEM(cpy_r_r31, 2);
    else {
        __tmp153 = NULL;
    }
    if (__tmp153 == NULL) goto __LL154;
    __tmp153 = cpy_r_r31;
__LL154: ;
    if (unlikely(__tmp153 == NULL)) {
        CPy_TypeError("tuple[int, int, int]", cpy_r_r31); cpy_r_r32 = (tuple_T3III) { CPY_INT_TAG, CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp155 = PyTuple_GET_ITEM(cpy_r_r31, 0);
        CPyTagged __tmp156;
        if (likely(PyLong_Check(__tmp155)))
            __tmp156 = CPyTagged_FromObject(__tmp155);
        else {
            CPy_TypeError("int", __tmp155); __tmp156 = CPY_INT_TAG;
        }
        cpy_r_r32.f0 = __tmp156;
        PyObject *__tmp157 = PyTuple_GET_ITEM(cpy_r_r31, 1);
        CPyTagged __tmp158;
        if (likely(PyLong_Check(__tmp157)))
            __tmp158 = CPyTagged_FromObject(__tmp157);
        else {
            CPy_TypeError("int", __tmp157); __tmp158 = CPY_INT_TAG;
        }
        cpy_r_r32.f1 = __tmp158;
        PyObject *__tmp159 = PyTuple_GET_ITEM(cpy_r_r31, 2);
        CPyTagged __tmp160;
        if (likely(PyLong_Check(__tmp159)))
            __tmp160 = CPyTagged_FromObject(__tmp159);
        else {
            CPy_TypeError("int", __tmp159); __tmp160 = CPY_INT_TAG;
        }
        cpy_r_r32.f2 = __tmp160;
    }
    CPy_DECREF(cpy_r_r31);
    if (unlikely(cpy_r_r32.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 259, CPyStatic_graph___globals);
        goto CPyL37;
    }
    cpy_r_r33 = cpy_r_r32.f0;
    cpy_r_r34 = cpy_r_r32.f1;
    cpy_r_r35 = cpy_r_r32.f2;
    cpy_r_r36 = cpy_r_r33;
    cpy_r_r37 = cpy_r_r34;
    cpy_r_r38 = cpy_r_r35;
    cpy_r_r39 = CPyDef_binary___BinaryWord(cpy_r_r36, cpy_r_r37);
    CPyTagged_DECREF(cpy_r_r36);
    CPyTagged_DECREF(cpy_r_r37);
    if (unlikely(cpy_r_r39 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 260, CPyStatic_graph___globals);
        goto CPyL39;
    }
    cpy_r_r40 = CPyDef_binary___BinaryWord___all_deduplications(cpy_r_r39);
    CPy_DECREF_NO_IMM(cpy_r_r39);
    if (unlikely(cpy_r_r40 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 262, CPyStatic_graph___globals);
        goto CPyL39;
    }
    cpy_r_r41 = 0;
CPyL18: ;
    cpy_r_r42 = (CPyPtr)((CPyPtr)cpy_r_r40 + offsetof(PyVarObject, ob_size));
    cpy_r_r43 = *(int64_t *)cpy_r_r42;
    cpy_r_r44 = cpy_r_r41 < cpy_r_r43;
    if (!cpy_r_r44) goto CPyL40;
    cpy_r_r45 = (CPyPtr)((CPyPtr)cpy_r_r40 + offsetof(PyListObject, ob_item));
    cpy_r_r46 = *(CPyPtr *)cpy_r_r45;
    cpy_r_r47 = cpy_r_r41 * 8;
    cpy_r_r48 = cpy_r_r46 + cpy_r_r47;
    cpy_r_r49 = *(PyObject * *)cpy_r_r48;
    CPy_INCREF(cpy_r_r49);
    if (likely(Py_TYPE(cpy_r_r49) == CPyType_binary___BinaryWord))
        cpy_r_r50 = cpy_r_r49;
    else {
        CPy_TypeErrorTraceback("tandem/graph.py", "_bfs_to_length", 262, CPyStatic_graph___globals, "tandem.binary.BinaryWord", cpy_r_r49);
        goto CPyL41;
    }
    cpy_r_r51 = CPyDef_binary___BinaryWord___key(cpy_r_r50);
    if (unlikely(cpy_r_r51.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 263, CPyStatic_graph___globals);
        goto CPyL42;
    }
CPyL21: ;
    CPyTagged_INCREF(cpy_r_r51.f0);
    CPyTagged_INCREF(cpy_r_r51.f1);
    cpy_r_r52 = PyTuple_New(2);
    if (unlikely(cpy_r_r52 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp161 = CPyTagged_StealAsObject(cpy_r_r51.f0);
    PyTuple_SET_ITEM(cpy_r_r52, 0, __tmp161);
    PyObject *__tmp162 = CPyTagged_StealAsObject(cpy_r_r51.f1);
    PyTuple_SET_ITEM(cpy_r_r52, 1, __tmp162);
    cpy_r_r53 = PySet_Contains(cpy_r_r12, cpy_r_r52);
    CPy_DECREF(cpy_r_r52);
    cpy_r_r54 = cpy_r_r53 >= 0;
    if (unlikely(!cpy_r_r54)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 264, CPyStatic_graph___globals);
        goto CPyL43;
    }
    cpy_r_r55 = cpy_r_r53;
    if (cpy_r_r55) goto CPyL44;
    cpy_r_r56 = PyTuple_New(2);
    if (unlikely(cpy_r_r56 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp163 = CPyTagged_StealAsObject(cpy_r_r51.f0);
    PyTuple_SET_ITEM(cpy_r_r56, 0, __tmp163);
    PyObject *__tmp164 = CPyTagged_StealAsObject(cpy_r_r51.f1);
    PyTuple_SET_ITEM(cpy_r_r56, 1, __tmp164);
    cpy_r_r57 = PySet_Add(cpy_r_r12, cpy_r_r56);
    CPy_DECREF(cpy_r_r56);
    cpy_r_r58 = cpy_r_r57 >= 0;
    if (unlikely(!cpy_r_r58)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 266, CPyStatic_graph___globals);
        goto CPyL42;
    }
    cpy_r_r59 = ((tandem___binary___BinaryWordObject *)cpy_r_r50)->_n;
    cpy_r_r60 = cpy_r_r59 & 1;
    cpy_r_r61 = cpy_r_r60 != 0;
    if (cpy_r_r61) goto CPyL26;
    cpy_r_r62 = cpy_r_target_len & 1;
    cpy_r_r63 = cpy_r_r62 != 0;
    if (!cpy_r_r63) goto CPyL27;
CPyL26: ;
    cpy_r_r64 = CPyTagged_IsLt_(cpy_r_target_len, cpy_r_r59);
    cpy_r_r65 = cpy_r_r64 ^ 1;
    if (cpy_r_r65) {
        goto CPyL45;
    } else
        goto CPyL29;
CPyL27: ;
    cpy_r_r66 = (Py_ssize_t)cpy_r_r59 <= (Py_ssize_t)cpy_r_target_len;
    if (cpy_r_r66) {
        goto CPyL45;
    } else
        goto CPyL29;
CPyL28: ;
    cpy_r_r67 = CPyTagged_Add(cpy_r_r38, 2);
    CPyTagged_DECREF(cpy_r_r38);
    return cpy_r_r67;
CPyL29: ;
    cpy_r_r68 = ((tandem___binary___BinaryWordObject *)cpy_r_r50)->_val;
    CPyTagged_INCREF(cpy_r_r68);
    cpy_r_r69 = ((tandem___binary___BinaryWordObject *)cpy_r_r50)->_n;
    CPyTagged_INCREF(cpy_r_r69);
    CPy_DECREF_NO_IMM(cpy_r_r50);
    cpy_r_r70 = CPyTagged_Add(cpy_r_r38, 2);
    cpy_r_r71.f0 = cpy_r_r68;
    cpy_r_r71.f1 = cpy_r_r69;
    cpy_r_r71.f2 = cpy_r_r70;
    cpy_r_r72 = CPyStatics[52]; /* 'append' */
    cpy_r_r73 = PyTuple_New(3);
    if (unlikely(cpy_r_r73 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp165 = CPyTagged_StealAsObject(cpy_r_r71.f0);
    PyTuple_SET_ITEM(cpy_r_r73, 0, __tmp165);
    PyObject *__tmp166 = CPyTagged_StealAsObject(cpy_r_r71.f1);
    PyTuple_SET_ITEM(cpy_r_r73, 1, __tmp166);
    PyObject *__tmp167 = CPyTagged_StealAsObject(cpy_r_r71.f2);
    PyTuple_SET_ITEM(cpy_r_r73, 2, __tmp167);
    PyObject *cpy_r_r74[2] = {cpy_r_r11, cpy_r_r73};
    cpy_r_r75 = (PyObject **)&cpy_r_r74;
    cpy_r_r76 = PyObject_VectorcallMethod(cpy_r_r72, cpy_r_r75, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r76 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 271, CPyStatic_graph___globals);
        goto CPyL46;
    } else
        goto CPyL47;
CPyL30: ;
    CPy_DECREF(cpy_r_r73);
CPyL31: ;
    cpy_r_r77 = cpy_r_r41 + 1;
    cpy_r_r41 = cpy_r_r77;
    goto CPyL18;
CPyL32: ;
    return -2;
CPyL33: ;
    cpy_r_r78 = CPY_INT_TAG;
    return cpy_r_r78;
CPyL34: ;
    CPy_DecRef(cpy_r_r11);
    goto CPyL33;
CPyL35: ;
    CPy_DecRef(cpy_r_r11);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r17);
    goto CPyL33;
CPyL36: ;
    CPy_DECREF(cpy_r_r20);
    goto CPyL9;
CPyL37: ;
    CPy_DecRef(cpy_r_r11);
    CPy_DecRef(cpy_r_r12);
    goto CPyL33;
CPyL38: ;
    CPy_DECREF(cpy_r_r11);
    CPy_DECREF(cpy_r_r12);
    goto CPyL32;
CPyL39: ;
    CPy_DecRef(cpy_r_r11);
    CPy_DecRef(cpy_r_r12);
    CPyTagged_DecRef(cpy_r_r38);
    goto CPyL33;
CPyL40: ;
    CPyTagged_DECREF(cpy_r_r38);
    CPy_DECREF_NO_IMM(cpy_r_r40);
    goto CPyL11;
CPyL41: ;
    CPy_DecRef(cpy_r_r11);
    CPy_DecRef(cpy_r_r12);
    CPyTagged_DecRef(cpy_r_r38);
    CPy_DecRef(cpy_r_r40);
    goto CPyL33;
CPyL42: ;
    CPy_DecRef(cpy_r_r11);
    CPy_DecRef(cpy_r_r12);
    CPyTagged_DecRef(cpy_r_r38);
    CPy_DecRef(cpy_r_r40);
    CPy_DecRef(cpy_r_r50);
    goto CPyL33;
CPyL43: ;
    CPy_DecRef(cpy_r_r11);
    CPy_DecRef(cpy_r_r12);
    CPyTagged_DecRef(cpy_r_r38);
    CPy_DecRef(cpy_r_r40);
    CPy_DecRef(cpy_r_r50);
    CPyTagged_DecRef(cpy_r_r51.f0);
    CPyTagged_DecRef(cpy_r_r51.f1);
    goto CPyL33;
CPyL44: ;
    CPy_DECREF_NO_IMM(cpy_r_r50);
    CPyTagged_DECREF(cpy_r_r51.f0);
    CPyTagged_DECREF(cpy_r_r51.f1);
    goto CPyL31;
CPyL45: ;
    CPy_DECREF(cpy_r_r11);
    CPy_DECREF(cpy_r_r12);
    CPy_DECREF_NO_IMM(cpy_r_r40);
    CPy_DECREF_NO_IMM(cpy_r_r50);
    goto CPyL28;
CPyL46: ;
    CPy_DecRef(cpy_r_r11);
    CPy_DecRef(cpy_r_r12);
    CPyTagged_DecRef(cpy_r_r38);
    CPy_DecRef(cpy_r_r40);
    CPy_DecRef(cpy_r_r73);
    goto CPyL33;
CPyL47: ;
    CPy_DECREF(cpy_r_r76);
    goto CPyL30;
}
            
            PyObject *CPyPy_graph___DeduplicationGraph____bfs_to_length(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                PyObject *obj_self = self;
                static const char * const kwlist[] = {"word", "target_len", 0};
                static CPyArg_Parser parser = {"OO:_bfs_to_length", kwlist, 0};
                PyObject *obj_word;
                PyObject *obj_target_len;
                if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_word, &obj_target_len)) {
                    return NULL;
                }
                PyObject *arg_self;
                if (likely(Py_TYPE(obj_self) == CPyType_graph___DeduplicationGraph))
                    arg_self = obj_self;
                else {
                    CPy_TypeError("tandem.graph.DeduplicationGraph", obj_self); 
                    goto fail;
                }
                PyObject *arg_word;
                if (likely(Py_TYPE(obj_word) == CPyType_binary___BinaryWord))
                    arg_word = obj_word;
                else {
                    CPy_TypeError("tandem.binary.BinaryWord", obj_word); 
                    goto fail;
                }
                CPyTagged arg_target_len;
                if (likely(PyLong_Check(obj_target_len)))
                    arg_target_len = CPyTagged_BorrowFromObject(obj_target_len);
                else {
                    CPy_TypeError("int", obj_target_len); goto fail;
                }
                CPyTagged retval = CPyDef_graph___DeduplicationGraph____bfs_to_length(arg_self, arg_word, arg_target_len);
                if (retval == CPY_INT_TAG) {
                    return NULL;
                }
                PyObject *retbox = CPyTagged_StealAsObject(retval);
                return retbox;
fail: ;
                CPy_AddTraceback("tandem/graph.py", "_bfs_to_length", 247, CPyStatic_graph___globals);
                return NULL;
            }
            
tuple_T2IO CPyDef_graph___DeduplicationGraph___normal_deduplication(PyObject *cpy_r_self, PyObject *cpy_r_word) {
    PyObject *cpy_r_r0;
    CPyPtr cpy_r_r1;
    CPyPtr cpy_r_r2;
    PyObject *cpy_r_current;
    char cpy_r_r3;
    PyObject *cpy_r_r4;
    CPyPtr cpy_r_r5;
    int64_t cpy_r_r6;
    CPyTagged cpy_r_r7;
    char cpy_r_r8;
    CPyPtr cpy_r_r9;
    int64_t cpy_r_r10;
    PyObject *cpy_r_r11;
    int64_t cpy_r_r12;
    CPyPtr cpy_r_r13;
    int64_t cpy_r_r14;
    char cpy_r_r15;
    CPyPtr cpy_r_r16;
    CPyPtr cpy_r_r17;
    int64_t cpy_r_r18;
    CPyPtr cpy_r_r19;
    PyObject *cpy_r_r20;
    tuple_T2II cpy_r_r21;
    CPyTagged cpy_r_r22;
    PyObject *cpy_r_r23;
    CPyTagged cpy_r_r24;
    PyObject *cpy_r_r25;
    int64_t cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject **cpy_r_r31;
    PyObject *cpy_r_r32;
    CPyTagged cpy_r_r33;
    PyObject *cpy_r_r34;
    int64_t cpy_r_r35;
    CPyPtr cpy_r_r36;
    int64_t cpy_r_r37;
    char cpy_r_r38;
    CPyPtr cpy_r_r39;
    CPyPtr cpy_r_r40;
    int64_t cpy_r_r41;
    CPyPtr cpy_r_r42;
    PyObject *cpy_r_r43;
    tuple_T2II cpy_r_r44;
    CPyTagged cpy_r_r45;
    CPyTagged cpy_r_r46;
    int64_t cpy_r_r47;
    char cpy_r_r48;
    char cpy_r_r49;
    char cpy_r_r50;
    char cpy_r_r51;
    PyObject *cpy_r_r52;
    int32_t cpy_r_r53;
    char cpy_r_r54;
    int64_t cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject *cpy_r_r57;
    PyObject *cpy_r_r58;
    PyObject **cpy_r_r60;
    PyObject *cpy_r_r61;
    CPyTagged cpy_r_r62;
    PyObject *cpy_r_r63;
    int32_t cpy_r_r64;
    char cpy_r_r65;
    CPyPtr cpy_r_r66;
    int64_t cpy_r_r67;
    CPyTagged cpy_r_r68;
    CPyTagged cpy_r_r69;
    tuple_T2IO cpy_r_r70;
    tuple_T2IO cpy_r_r71;
    cpy_r_r0 = PyList_New(1);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 290, CPyStatic_graph___globals);
        goto CPyL31;
    }
    cpy_r_r1 = (CPyPtr)((CPyPtr)cpy_r_r0 + offsetof(PyListObject, ob_item));
    cpy_r_r2 = *(CPyPtr *)cpy_r_r1;
    CPy_INCREF_NO_IMM(cpy_r_word);
    *(PyObject * *)cpy_r_r2 = cpy_r_word;
    CPy_INCREF_NO_IMM(cpy_r_word);
    cpy_r_current = cpy_r_word;
CPyL2: ;
    cpy_r_r3 = CPyDef_binary___BinaryWord___is_square_free(cpy_r_current);
    if (unlikely(cpy_r_r3 == 2)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 293, CPyStatic_graph___globals);
        goto CPyL32;
    }
CPyL3: ;
    if (cpy_r_r3) goto CPyL33;
CPyL4: ;
    cpy_r_r4 = CPyDef_binary___BinaryWord___tandem_repeats(cpy_r_current);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 294, CPyStatic_graph___globals);
        goto CPyL32;
    }
    cpy_r_r5 = (CPyPtr)((CPyPtr)cpy_r_r4 + offsetof(PyVarObject, ob_size));
    cpy_r_r6 = *(int64_t *)cpy_r_r5;
    cpy_r_r7 = cpy_r_r6 << 1;
    cpy_r_r8 = cpy_r_r7 != 0;
    if (!cpy_r_r8) goto CPyL34;
    cpy_r_r9 = (CPyPtr)((CPyPtr)cpy_r_r4 + offsetof(PyVarObject, ob_size));
    cpy_r_r10 = *(int64_t *)cpy_r_r9;
    cpy_r_r11 = PyList_New(cpy_r_r10);
    if (unlikely(cpy_r_r11 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 299, CPyStatic_graph___globals);
        goto CPyL35;
    }
    cpy_r_r12 = 0;
CPyL8: ;
    cpy_r_r13 = (CPyPtr)((CPyPtr)cpy_r_r4 + offsetof(PyVarObject, ob_size));
    cpy_r_r14 = *(int64_t *)cpy_r_r13;
    cpy_r_r15 = cpy_r_r12 < cpy_r_r14;
    if (!cpy_r_r15) goto CPyL12;
    cpy_r_r16 = (CPyPtr)((CPyPtr)cpy_r_r4 + offsetof(PyListObject, ob_item));
    cpy_r_r17 = *(CPyPtr *)cpy_r_r16;
    cpy_r_r18 = cpy_r_r12 * 8;
    cpy_r_r19 = cpy_r_r17 + cpy_r_r18;
    cpy_r_r20 = *(PyObject * *)cpy_r_r19;
    CPy_INCREF(cpy_r_r20);
    PyObject *__tmp168;
    if (unlikely(!(PyTuple_Check(cpy_r_r20) && PyTuple_GET_SIZE(cpy_r_r20) == 2))) {
        __tmp168 = NULL;
        goto __LL169;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r20, 0))))
        __tmp168 = PyTuple_GET_ITEM(cpy_r_r20, 0);
    else {
        __tmp168 = NULL;
    }
    if (__tmp168 == NULL) goto __LL169;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r20, 1))))
        __tmp168 = PyTuple_GET_ITEM(cpy_r_r20, 1);
    else {
        __tmp168 = NULL;
    }
    if (__tmp168 == NULL) goto __LL169;
    __tmp168 = cpy_r_r20;
__LL169: ;
    if (unlikely(__tmp168 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_r20); cpy_r_r21 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp170 = PyTuple_GET_ITEM(cpy_r_r20, 0);
        CPyTagged __tmp171;
        if (likely(PyLong_Check(__tmp170)))
            __tmp171 = CPyTagged_FromObject(__tmp170);
        else {
            CPy_TypeError("int", __tmp170); __tmp171 = CPY_INT_TAG;
        }
        cpy_r_r21.f0 = __tmp171;
        PyObject *__tmp172 = PyTuple_GET_ITEM(cpy_r_r20, 1);
        CPyTagged __tmp173;
        if (likely(PyLong_Check(__tmp172)))
            __tmp173 = CPyTagged_FromObject(__tmp172);
        else {
            CPy_TypeError("int", __tmp172); __tmp173 = CPY_INT_TAG;
        }
        cpy_r_r21.f1 = __tmp173;
    }
    CPy_DECREF(cpy_r_r20);
    if (unlikely(cpy_r_r21.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 299, CPyStatic_graph___globals);
        goto CPyL36;
    }
    cpy_r_r22 = cpy_r_r21.f0;
    CPyTagged_INCREF(cpy_r_r22);
    cpy_r_r23 = CPyTagged_StealAsObject(cpy_r_r22);
    CPy_DECREF(cpy_r_r23);
    cpy_r_r24 = cpy_r_r21.f1;
    CPyTagged_INCREF(cpy_r_r24);
    CPyTagged_DECREF(cpy_r_r21.f0);
    CPyTagged_DECREF(cpy_r_r21.f1);
    cpy_r_r25 = CPyTagged_StealAsObject(cpy_r_r24);
    CPyList_SetItemUnsafe(cpy_r_r11, cpy_r_r12, cpy_r_r25);
    cpy_r_r26 = cpy_r_r12 + 1;
    cpy_r_r12 = cpy_r_r26;
    goto CPyL8;
CPyL12: ;
    cpy_r_r27 = CPyModule_builtins;
    cpy_r_r28 = CPyStatics[64]; /* 'min' */
    cpy_r_r29 = CPyObject_GetAttr(cpy_r_r27, cpy_r_r28);
    if (unlikely(cpy_r_r29 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 299, CPyStatic_graph___globals);
        goto CPyL36;
    }
    PyObject *cpy_r_r30[1] = {cpy_r_r11};
    cpy_r_r31 = (PyObject **)&cpy_r_r30;
    cpy_r_r32 = PyObject_Vectorcall(cpy_r_r29, cpy_r_r31, 1, 0);
    CPy_DECREF(cpy_r_r29);
    if (unlikely(cpy_r_r32 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 299, CPyStatic_graph___globals);
        goto CPyL36;
    }
    CPy_DECREF_NO_IMM(cpy_r_r11);
    if (likely(PyLong_Check(cpy_r_r32)))
        cpy_r_r33 = CPyTagged_FromObject(cpy_r_r32);
    else {
        CPy_TypeError("int", cpy_r_r32); cpy_r_r33 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r32);
    if (unlikely(cpy_r_r33 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 299, CPyStatic_graph___globals);
        goto CPyL35;
    }
    cpy_r_r34 = PyList_New(0);
    if (unlikely(cpy_r_r34 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 300, CPyStatic_graph___globals);
        goto CPyL37;
    }
    cpy_r_r35 = 0;
CPyL17: ;
    cpy_r_r36 = (CPyPtr)((CPyPtr)cpy_r_r4 + offsetof(PyVarObject, ob_size));
    cpy_r_r37 = *(int64_t *)cpy_r_r36;
    cpy_r_r38 = cpy_r_r35 < cpy_r_r37;
    if (!cpy_r_r38) goto CPyL38;
    cpy_r_r39 = (CPyPtr)((CPyPtr)cpy_r_r4 + offsetof(PyListObject, ob_item));
    cpy_r_r40 = *(CPyPtr *)cpy_r_r39;
    cpy_r_r41 = cpy_r_r35 * 8;
    cpy_r_r42 = cpy_r_r40 + cpy_r_r41;
    cpy_r_r43 = *(PyObject * *)cpy_r_r42;
    CPy_INCREF(cpy_r_r43);
    PyObject *__tmp174;
    if (unlikely(!(PyTuple_Check(cpy_r_r43) && PyTuple_GET_SIZE(cpy_r_r43) == 2))) {
        __tmp174 = NULL;
        goto __LL175;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r43, 0))))
        __tmp174 = PyTuple_GET_ITEM(cpy_r_r43, 0);
    else {
        __tmp174 = NULL;
    }
    if (__tmp174 == NULL) goto __LL175;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r43, 1))))
        __tmp174 = PyTuple_GET_ITEM(cpy_r_r43, 1);
    else {
        __tmp174 = NULL;
    }
    if (__tmp174 == NULL) goto __LL175;
    __tmp174 = cpy_r_r43;
__LL175: ;
    if (unlikely(__tmp174 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_r43); cpy_r_r44 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp176 = PyTuple_GET_ITEM(cpy_r_r43, 0);
        CPyTagged __tmp177;
        if (likely(PyLong_Check(__tmp176)))
            __tmp177 = CPyTagged_FromObject(__tmp176);
        else {
            CPy_TypeError("int", __tmp176); __tmp177 = CPY_INT_TAG;
        }
        cpy_r_r44.f0 = __tmp177;
        PyObject *__tmp178 = PyTuple_GET_ITEM(cpy_r_r43, 1);
        CPyTagged __tmp179;
        if (likely(PyLong_Check(__tmp178)))
            __tmp179 = CPyTagged_FromObject(__tmp178);
        else {
            CPy_TypeError("int", __tmp178); __tmp179 = CPY_INT_TAG;
        }
        cpy_r_r44.f1 = __tmp179;
    }
    CPy_DECREF(cpy_r_r43);
    if (unlikely(cpy_r_r44.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 300, CPyStatic_graph___globals);
        goto CPyL39;
    }
    cpy_r_r45 = cpy_r_r44.f0;
    CPyTagged_INCREF(cpy_r_r45);
    cpy_r_r46 = cpy_r_r44.f1;
    CPyTagged_INCREF(cpy_r_r46);
    CPyTagged_DECREF(cpy_r_r44.f0);
    CPyTagged_DECREF(cpy_r_r44.f1);
    cpy_r_r47 = cpy_r_r46 & 1;
    cpy_r_r48 = cpy_r_r47 != 0;
    if (!cpy_r_r48) goto CPyL21;
    cpy_r_r49 = CPyTagged_IsEq_(cpy_r_r46, cpy_r_r33);
    cpy_r_r50 = cpy_r_r49;
    goto CPyL22;
CPyL21: ;
    cpy_r_r51 = cpy_r_r46 == cpy_r_r33;
    cpy_r_r50 = cpy_r_r51;
CPyL22: ;
    CPyTagged_DECREF(cpy_r_r46);
    if (!cpy_r_r50) goto CPyL40;
    cpy_r_r52 = CPyTagged_StealAsObject(cpy_r_r45);
    cpy_r_r53 = PyList_Append(cpy_r_r34, cpy_r_r52);
    CPy_DECREF(cpy_r_r52);
    cpy_r_r54 = cpy_r_r53 >= 0;
    if (unlikely(!cpy_r_r54)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 300, CPyStatic_graph___globals);
        goto CPyL39;
    }
CPyL24: ;
    cpy_r_r55 = cpy_r_r35 + 1;
    cpy_r_r35 = cpy_r_r55;
    goto CPyL17;
CPyL25: ;
    cpy_r_r56 = CPyModule_builtins;
    cpy_r_r57 = CPyStatics[64]; /* 'min' */
    cpy_r_r58 = CPyObject_GetAttr(cpy_r_r56, cpy_r_r57);
    if (unlikely(cpy_r_r58 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 300, CPyStatic_graph___globals);
        goto CPyL41;
    }
    PyObject *cpy_r_r59[1] = {cpy_r_r34};
    cpy_r_r60 = (PyObject **)&cpy_r_r59;
    cpy_r_r61 = PyObject_Vectorcall(cpy_r_r58, cpy_r_r60, 1, 0);
    CPy_DECREF(cpy_r_r58);
    if (unlikely(cpy_r_r61 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 300, CPyStatic_graph___globals);
        goto CPyL41;
    }
    CPy_DECREF_NO_IMM(cpy_r_r34);
    if (likely(PyLong_Check(cpy_r_r61)))
        cpy_r_r62 = CPyTagged_FromObject(cpy_r_r61);
    else {
        CPy_TypeError("int", cpy_r_r61); cpy_r_r62 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r61);
    if (unlikely(cpy_r_r62 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 300, CPyStatic_graph___globals);
        goto CPyL42;
    }
    cpy_r_r63 = CPyDef_binary___BinaryWord___deduplicate(cpy_r_current, cpy_r_r62, cpy_r_r33);
    CPyTagged_DECREF(cpy_r_r62);
    CPyTagged_DECREF(cpy_r_r33);
    CPy_DECREF_NO_IMM(cpy_r_current);
    if (unlikely(cpy_r_r63 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 302, CPyStatic_graph___globals);
        goto CPyL43;
    }
    cpy_r_current = cpy_r_r63;
    cpy_r_r64 = PyList_Append(cpy_r_r0, cpy_r_current);
    cpy_r_r65 = cpy_r_r64 >= 0;
    if (unlikely(!cpy_r_r65)) {
        CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 303, CPyStatic_graph___globals);
        goto CPyL32;
    } else
        goto CPyL2;
CPyL30: ;
    cpy_r_r66 = (CPyPtr)((CPyPtr)cpy_r_r0 + offsetof(PyVarObject, ob_size));
    cpy_r_r67 = *(int64_t *)cpy_r_r66;
    cpy_r_r68 = cpy_r_r67 << 1;
    cpy_r_r69 = CPyTagged_Subtract(cpy_r_r68, 2);
    cpy_r_r70.f0 = cpy_r_r69;
    cpy_r_r70.f1 = cpy_r_r0;
    return cpy_r_r70;
CPyL31: ;
    tuple_T2IO __tmp180 = { CPY_INT_TAG, NULL };
    cpy_r_r71 = __tmp180;
    return cpy_r_r71;
CPyL32: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    goto CPyL31;
CPyL33: ;
    CPy_DECREF_NO_IMM(cpy_r_current);
    goto CPyL30;
CPyL34: ;
    CPy_DECREF_NO_IMM(cpy_r_current);
    CPy_DECREF_NO_IMM(cpy_r_r4);
    goto CPyL30;
CPyL35: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    CPy_DecRef(cpy_r_r4);
    goto CPyL31;
CPyL36: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r11);
    goto CPyL31;
CPyL37: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    CPy_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r33);
    goto CPyL31;
CPyL38: ;
    CPy_DECREF_NO_IMM(cpy_r_r4);
    goto CPyL25;
CPyL39: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    CPy_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r34);
    goto CPyL31;
CPyL40: ;
    CPyTagged_DECREF(cpy_r_r45);
    goto CPyL24;
CPyL41: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    CPyTagged_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r34);
    goto CPyL31;
CPyL42: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_current);
    CPyTagged_DecRef(cpy_r_r33);
    goto CPyL31;
CPyL43: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL31;
}
            
            PyObject *CPyPy_graph___DeduplicationGraph___normal_deduplication(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                PyObject *obj_self = self;
                static const char * const kwlist[] = {"word", 0};
                static CPyArg_Parser parser = {"O:normal_deduplication", kwlist, 0};
                PyObject *obj_word;
                if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_word)) {
                    return NULL;
                }
                PyObject *arg_self;
                if (likely(Py_TYPE(obj_self) == CPyType_graph___DeduplicationGraph))
                    arg_self = obj_self;
                else {
                    CPy_TypeError("tandem.graph.DeduplicationGraph", obj_self); 
                    goto fail;
                }
                PyObject *arg_word;
                if (likely(Py_TYPE(obj_word) == CPyType_binary___BinaryWord))
                    arg_word = obj_word;
                else {
                    CPy_TypeError("tandem.binary.BinaryWord", obj_word); 
                    goto fail;
                }
                tuple_T2IO retval = CPyDef_graph___DeduplicationGraph___normal_deduplication(arg_self, arg_word);
                if (retval.f0 == CPY_INT_TAG) {
                    return NULL;
                }
                PyObject *retbox = PyTuple_New(2);
                if (unlikely(retbox == NULL))
                    CPyError_OutOfMemory();
                PyObject *__tmp181 = CPyTagged_StealAsObject(retval.f0);
                PyTuple_SET_ITEM(retbox, 0, __tmp181);
                PyObject *__tmp182 = retval.f1;
                PyTuple_SET_ITEM(retbox, 1, __tmp182);
                return retbox;
fail: ;
                CPy_AddTraceback("tandem/graph.py", "normal_deduplication", 279, CPyStatic_graph___globals);
                return NULL;
            }
            
PyObject *CPyDef_graph___DeduplicationGraph___explore_from_roots(PyObject *cpy_r_self, CPyTagged cpy_r_max_length, PyObject *cpy_r_max_steps) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    tuple_T2II cpy_r_r12;
    CPyTagged cpy_r_r13;
    CPyTagged cpy_r_val;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_n;
    int64_t cpy_r_r15;
    char cpy_r_r16;
    int64_t cpy_r_r17;
    char cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    char cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject **cpy_r_r27;
    PyObject *cpy_r_r28;
    char cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject **cpy_r_r36;
    PyObject *cpy_r_r37;
    tuple_T3III cpy_r_r38;
    PyObject *cpy_r_r39;
    PyObject *cpy_r_r40;
    PyObject **cpy_r_r42;
    PyObject *cpy_r_r43;
    PyObject *cpy_r_r44;
    PyObject *cpy_r_r45;
    PyObject *cpy_r_r46;
    CPyTagged cpy_r_r47;
    CPyTagged cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    int32_t cpy_r_r51;
    char cpy_r_r52;
    char cpy_r_r53;
    CPyTagged cpy_r_r54;
    CPyTagged cpy_r_total;
    int32_t cpy_r_r55;
    char cpy_r_r56;
    char cpy_r_r57;
    PyObject *cpy_r_r58;
    PyObject **cpy_r_r60;
    PyObject *cpy_r_r61;
    tuple_T3III cpy_r_r62;
    CPyTagged cpy_r_r63;
    CPyTagged cpy_r_r64;
    CPyTagged cpy_r_r65;
    CPyTagged cpy_r_r66;
    CPyTagged cpy_r_r67;
    CPyTagged cpy_r_r68;
    PyObject *cpy_r_r69;
    char cpy_r_r70;
    CPyTagged cpy_r_r71;
    int64_t cpy_r_r72;
    char cpy_r_r73;
    int64_t cpy_r_r74;
    char cpy_r_r75;
    char cpy_r_r76;
    char cpy_r_r77;
    char cpy_r_r78;
    char cpy_r_r79;
    PyObject *cpy_r_r80;
    PyObject *cpy_r_r81;
    PyObject *cpy_r_r82;
    int64_t cpy_r_r83;
    CPyPtr cpy_r_r84;
    int64_t cpy_r_r85;
    char cpy_r_r86;
    CPyPtr cpy_r_r87;
    CPyPtr cpy_r_r88;
    int64_t cpy_r_r89;
    CPyPtr cpy_r_r90;
    PyObject *cpy_r_r91;
    PyObject *cpy_r_r92;
    PyObject *cpy_r_r93;
    CPyTagged cpy_r_r94;
    CPyTagged cpy_r_r95;
    PyObject *cpy_r_r96;
    PyObject *cpy_r_r97;
    PyObject *cpy_r_r98;
    PyObject **cpy_r_r100;
    PyObject *cpy_r_r101;
    char cpy_r_r102;
    CPyTagged cpy_r_r103;
    PyObject *cpy_r_r104;
    CPyTagged cpy_r_r105;
    CPyTagged cpy_r_r106;
    PyObject *cpy_r_r107;
    PyObject *cpy_r_r108;
    PyObject *cpy_r_r109;
    PyObject *cpy_r_r110;
    PyObject **cpy_r_r112;
    PyObject *cpy_r_r113;
    CPyTagged cpy_r_r114;
    CPyTagged cpy_r_r115;
    tuple_T3III cpy_r_r116;
    PyObject *cpy_r_r117;
    PyObject *cpy_r_r118;
    PyObject **cpy_r_r120;
    PyObject *cpy_r_r121;
    CPyTagged cpy_r_r122;
    PyObject *cpy_r_r123;
    PyObject *cpy_r_r124;
    PyObject *cpy_r_r125;
    CPyTagged cpy_r_r126;
    CPyTagged cpy_r_r127;
    PyObject *cpy_r_r128;
    PyObject *cpy_r_r129;
    int32_t cpy_r_r130;
    char cpy_r_r131;
    int64_t cpy_r_r132;
    PyObject *cpy_r_r133;
    PyObject *cpy_r_r134;
    PyObject *cpy_r_r135;
    PyObject *cpy_r_r136;
    PyObject *cpy_r_r137;
    PyObject *cpy_r_r138;
    PyObject *cpy_r_r139;
    if (cpy_r_max_steps != NULL) goto CPyL53;
    cpy_r_r0 = Py_None;
    cpy_r_max_steps = cpy_r_r0;
CPyL2: ;
    cpy_r_r1 = CPyStatic_graph___globals;
    cpy_r_r2 = CPyStatics[51]; /* 'deque' */
    cpy_r_r3 = CPyDict_GetItem(cpy_r_r1, cpy_r_r2);
    if (unlikely(cpy_r_r3 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 323, CPyStatic_graph___globals);
        goto CPyL54;
    }
    cpy_r_r4 = PyObject_Vectorcall(cpy_r_r3, 0, 0, 0);
    CPy_DECREF(cpy_r_r3);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 323, CPyStatic_graph___globals);
        goto CPyL54;
    }
    cpy_r_r5 = PyDict_New();
    if (unlikely(cpy_r_r5 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 324, CPyStatic_graph___globals);
        goto CPyL55;
    }
    cpy_r_r6 = CPyStatic_graph___globals;
    cpy_r_r7 = CPyStatics[10]; /* 'BINARY_ROOT_SET' */
    cpy_r_r8 = CPyDict_GetItem(cpy_r_r6, cpy_r_r7);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 327, CPyStatic_graph___globals);
        goto CPyL56;
    }
    if (likely(PySet_Check(cpy_r_r8)))
        cpy_r_r9 = cpy_r_r8;
    else {
        CPy_TypeErrorTraceback("tandem/graph.py", "explore_from_roots", 327, CPyStatic_graph___globals, "set", cpy_r_r8);
        goto CPyL56;
    }
    cpy_r_r10 = PyObject_GetIter(cpy_r_r9);
    CPy_DECREF(cpy_r_r9);
    if (unlikely(cpy_r_r10 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 327, CPyStatic_graph___globals);
        goto CPyL56;
    }
CPyL8: ;
    cpy_r_r11 = PyIter_Next(cpy_r_r10);
    if (cpy_r_r11 == NULL) goto CPyL57;
    PyObject *__tmp183;
    if (unlikely(!(PyTuple_Check(cpy_r_r11) && PyTuple_GET_SIZE(cpy_r_r11) == 2))) {
        __tmp183 = NULL;
        goto __LL184;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r11, 0))))
        __tmp183 = PyTuple_GET_ITEM(cpy_r_r11, 0);
    else {
        __tmp183 = NULL;
    }
    if (__tmp183 == NULL) goto __LL184;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r11, 1))))
        __tmp183 = PyTuple_GET_ITEM(cpy_r_r11, 1);
    else {
        __tmp183 = NULL;
    }
    if (__tmp183 == NULL) goto __LL184;
    __tmp183 = cpy_r_r11;
__LL184: ;
    if (unlikely(__tmp183 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_r11); cpy_r_r12 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp185 = PyTuple_GET_ITEM(cpy_r_r11, 0);
        CPyTagged __tmp186;
        if (likely(PyLong_Check(__tmp185)))
            __tmp186 = CPyTagged_FromObject(__tmp185);
        else {
            CPy_TypeError("int", __tmp185); __tmp186 = CPY_INT_TAG;
        }
        cpy_r_r12.f0 = __tmp186;
        PyObject *__tmp187 = PyTuple_GET_ITEM(cpy_r_r11, 1);
        CPyTagged __tmp188;
        if (likely(PyLong_Check(__tmp187)))
            __tmp188 = CPyTagged_FromObject(__tmp187);
        else {
            CPy_TypeError("int", __tmp187); __tmp188 = CPY_INT_TAG;
        }
        cpy_r_r12.f1 = __tmp188;
    }
    CPy_DECREF(cpy_r_r11);
    if (unlikely(cpy_r_r12.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 327, CPyStatic_graph___globals);
        goto CPyL58;
    }
    cpy_r_r13 = cpy_r_r12.f0;
    CPyTagged_INCREF(cpy_r_r13);
    cpy_r_val = cpy_r_r13;
    cpy_r_r14 = cpy_r_r12.f1;
    CPyTagged_INCREF(cpy_r_r14);
    CPyTagged_DECREF(cpy_r_r12.f0);
    CPyTagged_DECREF(cpy_r_r12.f1);
    cpy_r_n = cpy_r_r14;
    cpy_r_r15 = cpy_r_n & 1;
    cpy_r_r16 = cpy_r_r15 != 0;
    if (cpy_r_r16) goto CPyL12;
    cpy_r_r17 = cpy_r_max_length & 1;
    cpy_r_r18 = cpy_r_r17 != 0;
    if (!cpy_r_r18) goto CPyL13;
CPyL12: ;
    cpy_r_r19 = CPyTagged_IsLt_(cpy_r_max_length, cpy_r_n);
    cpy_r_r20 = cpy_r_r19 ^ 1;
    if (cpy_r_r20) {
        goto CPyL14;
    } else
        goto CPyL59;
CPyL13: ;
    cpy_r_r21 = (Py_ssize_t)cpy_r_n <= (Py_ssize_t)cpy_r_max_length;
    if (!cpy_r_r21) goto CPyL59;
CPyL14: ;
    cpy_r_r22 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r22);
    cpy_r_r23 = CPyStatics[59]; /* 'contains' */
    CPyTagged_INCREF(cpy_r_val);
    cpy_r_r24 = CPyTagged_StealAsObject(cpy_r_val);
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r25 = CPyTagged_StealAsObject(cpy_r_n);
    PyObject *cpy_r_r26[3] = {cpy_r_r22, cpy_r_r24, cpy_r_r25};
    cpy_r_r27 = (PyObject **)&cpy_r_r26;
    cpy_r_r28 = PyObject_VectorcallMethod(cpy_r_r23, cpy_r_r27, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r28 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 329, CPyStatic_graph___globals);
        goto CPyL60;
    }
    CPy_DECREF(cpy_r_r22);
    CPy_DECREF(cpy_r_r24);
    CPy_DECREF(cpy_r_r25);
    if (unlikely(!PyBool_Check(cpy_r_r28))) {
        CPy_TypeError("bool", cpy_r_r28); cpy_r_r29 = 2;
    } else
        cpy_r_r29 = cpy_r_r28 == Py_True;
    CPy_DECREF(cpy_r_r28);
    if (unlikely(cpy_r_r29 == 2)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 329, CPyStatic_graph___globals);
        goto CPyL61;
    }
    if (cpy_r_r29) goto CPyL59;
    cpy_r_r30 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r30);
    cpy_r_r31 = CPyStatics[50]; /* 'set_distance' */
    CPyTagged_INCREF(cpy_r_val);
    cpy_r_r32 = CPyTagged_StealAsObject(cpy_r_val);
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r33 = CPyTagged_StealAsObject(cpy_r_n);
    cpy_r_r34 = CPyStatics[203]; /* 0 */
    PyObject *cpy_r_r35[4] = {cpy_r_r30, cpy_r_r32, cpy_r_r33, cpy_r_r34};
    cpy_r_r36 = (PyObject **)&cpy_r_r35;
    cpy_r_r37 = PyObject_VectorcallMethod(cpy_r_r31, cpy_r_r36, 9223372036854775812ULL, 0);
    if (unlikely(cpy_r_r37 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 330, CPyStatic_graph___globals);
        goto CPyL62;
    } else
        goto CPyL63;
CPyL18: ;
    CPy_DECREF(cpy_r_r30);
    CPy_DECREF(cpy_r_r32);
    CPy_DECREF(cpy_r_r33);
    cpy_r_r38.f0 = cpy_r_val;
    cpy_r_r38.f1 = cpy_r_n;
    cpy_r_r38.f2 = 0;
    cpy_r_r39 = CPyStatics[52]; /* 'append' */
    cpy_r_r40 = PyTuple_New(3);
    if (unlikely(cpy_r_r40 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp189 = CPyTagged_StealAsObject(cpy_r_r38.f0);
    PyTuple_SET_ITEM(cpy_r_r40, 0, __tmp189);
    PyObject *__tmp190 = CPyTagged_StealAsObject(cpy_r_r38.f1);
    PyTuple_SET_ITEM(cpy_r_r40, 1, __tmp190);
    PyObject *__tmp191 = CPyTagged_StealAsObject(cpy_r_r38.f2);
    PyTuple_SET_ITEM(cpy_r_r40, 2, __tmp191);
    PyObject *cpy_r_r41[2] = {cpy_r_r4, cpy_r_r40};
    cpy_r_r42 = (PyObject **)&cpy_r_r41;
    cpy_r_r43 = PyObject_VectorcallMethod(cpy_r_r39, cpy_r_r42, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r43 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 331, CPyStatic_graph___globals);
        goto CPyL64;
    } else
        goto CPyL65;
CPyL19: ;
    CPy_DECREF(cpy_r_r40);
    cpy_r_r44 = CPyStatics[203]; /* 0 */
    cpy_r_r45 = CPyStatics[203]; /* 0 */
    cpy_r_r46 = CPyDict_Get(cpy_r_r5, cpy_r_r44, cpy_r_r45);
    if (unlikely(cpy_r_r46 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 332, CPyStatic_graph___globals);
        goto CPyL58;
    }
    if (likely(PyLong_Check(cpy_r_r46)))
        cpy_r_r47 = CPyTagged_FromObject(cpy_r_r46);
    else {
        CPy_TypeError("int", cpy_r_r46); cpy_r_r47 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r46);
    if (unlikely(cpy_r_r47 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 332, CPyStatic_graph___globals);
        goto CPyL58;
    }
    cpy_r_r48 = CPyTagged_Add(cpy_r_r47, 2);
    CPyTagged_DECREF(cpy_r_r47);
    cpy_r_r49 = CPyStatics[203]; /* 0 */
    cpy_r_r50 = CPyTagged_StealAsObject(cpy_r_r48);
    cpy_r_r51 = CPyDict_SetItem(cpy_r_r5, cpy_r_r49, cpy_r_r50);
    CPy_DECREF(cpy_r_r50);
    cpy_r_r52 = cpy_r_r51 >= 0;
    if (unlikely(!cpy_r_r52)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 332, CPyStatic_graph___globals);
        goto CPyL58;
    } else
        goto CPyL8;
CPyL22: ;
    cpy_r_r53 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r53)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 327, CPyStatic_graph___globals);
        goto CPyL56;
    }
    cpy_r_r54 = CPyObject_Size(cpy_r_r4);
    if (unlikely(cpy_r_r54 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 334, CPyStatic_graph___globals);
        goto CPyL56;
    }
    cpy_r_total = cpy_r_r54;
CPyL25: ;
    cpy_r_r55 = PyObject_IsTrue(cpy_r_r4);
    cpy_r_r56 = cpy_r_r55 >= 0;
    if (unlikely(!cpy_r_r56)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 323, CPyStatic_graph___globals);
        goto CPyL66;
    }
    cpy_r_r57 = cpy_r_r55;
    if (!cpy_r_r57) goto CPyL67;
    cpy_r_r58 = CPyStatics[53]; /* 'popleft' */
    PyObject *cpy_r_r59[1] = {cpy_r_r4};
    cpy_r_r60 = (PyObject **)&cpy_r_r59;
    cpy_r_r61 = PyObject_VectorcallMethod(cpy_r_r58, cpy_r_r60, 9223372036854775809ULL, 0);
    if (unlikely(cpy_r_r61 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 336, CPyStatic_graph___globals);
        goto CPyL66;
    }
    PyObject *__tmp192;
    if (unlikely(!(PyTuple_Check(cpy_r_r61) && PyTuple_GET_SIZE(cpy_r_r61) == 3))) {
        __tmp192 = NULL;
        goto __LL193;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r61, 0))))
        __tmp192 = PyTuple_GET_ITEM(cpy_r_r61, 0);
    else {
        __tmp192 = NULL;
    }
    if (__tmp192 == NULL) goto __LL193;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r61, 1))))
        __tmp192 = PyTuple_GET_ITEM(cpy_r_r61, 1);
    else {
        __tmp192 = NULL;
    }
    if (__tmp192 == NULL) goto __LL193;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r61, 2))))
        __tmp192 = PyTuple_GET_ITEM(cpy_r_r61, 2);
    else {
        __tmp192 = NULL;
    }
    if (__tmp192 == NULL) goto __LL193;
    __tmp192 = cpy_r_r61;
__LL193: ;
    if (unlikely(__tmp192 == NULL)) {
        CPy_TypeError("tuple[int, int, int]", cpy_r_r61); cpy_r_r62 = (tuple_T3III) { CPY_INT_TAG, CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp194 = PyTuple_GET_ITEM(cpy_r_r61, 0);
        CPyTagged __tmp195;
        if (likely(PyLong_Check(__tmp194)))
            __tmp195 = CPyTagged_FromObject(__tmp194);
        else {
            CPy_TypeError("int", __tmp194); __tmp195 = CPY_INT_TAG;
        }
        cpy_r_r62.f0 = __tmp195;
        PyObject *__tmp196 = PyTuple_GET_ITEM(cpy_r_r61, 1);
        CPyTagged __tmp197;
        if (likely(PyLong_Check(__tmp196)))
            __tmp197 = CPyTagged_FromObject(__tmp196);
        else {
            CPy_TypeError("int", __tmp196); __tmp197 = CPY_INT_TAG;
        }
        cpy_r_r62.f1 = __tmp197;
        PyObject *__tmp198 = PyTuple_GET_ITEM(cpy_r_r61, 2);
        CPyTagged __tmp199;
        if (likely(PyLong_Check(__tmp198)))
            __tmp199 = CPyTagged_FromObject(__tmp198);
        else {
            CPy_TypeError("int", __tmp198); __tmp199 = CPY_INT_TAG;
        }
        cpy_r_r62.f2 = __tmp199;
    }
    CPy_DECREF(cpy_r_r61);
    if (unlikely(cpy_r_r62.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 336, CPyStatic_graph___globals);
        goto CPyL66;
    }
    cpy_r_r63 = cpy_r_r62.f0;
    cpy_r_r64 = cpy_r_r62.f1;
    cpy_r_r65 = cpy_r_r62.f2;
    cpy_r_r66 = cpy_r_r63;
    cpy_r_val = cpy_r_r66;
    cpy_r_r67 = cpy_r_r64;
    cpy_r_n = cpy_r_r67;
    cpy_r_r68 = cpy_r_r65;
    cpy_r_r69 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r70 = cpy_r_max_steps != cpy_r_r69;
    if (!cpy_r_r70) goto CPyL36;
    if (likely(PyLong_Check(cpy_r_max_steps)))
        cpy_r_r71 = CPyTagged_FromObject(cpy_r_max_steps);
    else {
        CPy_TypeError("int", cpy_r_max_steps); cpy_r_r71 = CPY_INT_TAG;
    }
    if (unlikely(cpy_r_r71 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 337, CPyStatic_graph___globals);
        goto CPyL68;
    }
    cpy_r_r72 = cpy_r_r68 & 1;
    cpy_r_r73 = cpy_r_r72 != 0;
    if (cpy_r_r73) goto CPyL33;
    cpy_r_r74 = cpy_r_r71 & 1;
    cpy_r_r75 = cpy_r_r74 != 0;
    if (!cpy_r_r75) goto CPyL34;
CPyL33: ;
    cpy_r_r76 = CPyTagged_IsLt_(cpy_r_r68, cpy_r_r71);
    cpy_r_r77 = cpy_r_r76 ^ 1;
    cpy_r_r78 = cpy_r_r77;
    goto CPyL35;
CPyL34: ;
    cpy_r_r79 = (Py_ssize_t)cpy_r_r68 >= (Py_ssize_t)cpy_r_r71;
    cpy_r_r78 = cpy_r_r79;
CPyL35: ;
    CPyTagged_DECREF(cpy_r_r71);
    if (cpy_r_r78) goto CPyL69;
CPyL36: ;
    cpy_r_r80 = CPyDef_binary___BinaryWord(cpy_r_val, cpy_r_n);
    CPyTagged_DECREF(cpy_r_val);
    CPyTagged_DECREF(cpy_r_n);
    if (unlikely(cpy_r_r80 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 340, CPyStatic_graph___globals);
        goto CPyL70;
    }
    CPyTagged_INCREF(cpy_r_max_length);
    cpy_r_r81 = CPyTagged_StealAsObject(cpy_r_max_length);
    cpy_r_r82 = CPyDef_binary___BinaryWord___all_duplications(cpy_r_r80, cpy_r_r81);
    CPy_DECREF(cpy_r_r81);
    CPy_DECREF_NO_IMM(cpy_r_r80);
    if (unlikely(cpy_r_r82 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 341, CPyStatic_graph___globals);
        goto CPyL70;
    }
    cpy_r_r83 = 0;
CPyL39: ;
    cpy_r_r84 = (CPyPtr)((CPyPtr)cpy_r_r82 + offsetof(PyVarObject, ob_size));
    cpy_r_r85 = *(int64_t *)cpy_r_r84;
    cpy_r_r86 = cpy_r_r83 < cpy_r_r85;
    if (!cpy_r_r86) goto CPyL71;
    cpy_r_r87 = (CPyPtr)((CPyPtr)cpy_r_r82 + offsetof(PyListObject, ob_item));
    cpy_r_r88 = *(CPyPtr *)cpy_r_r87;
    cpy_r_r89 = cpy_r_r83 * 8;
    cpy_r_r90 = cpy_r_r88 + cpy_r_r89;
    cpy_r_r91 = *(PyObject * *)cpy_r_r90;
    CPy_INCREF(cpy_r_r91);
    if (likely(Py_TYPE(cpy_r_r91) == CPyType_binary___BinaryWord))
        cpy_r_r92 = cpy_r_r91;
    else {
        CPy_TypeErrorTraceback("tandem/graph.py", "explore_from_roots", 341, CPyStatic_graph___globals, "tandem.binary.BinaryWord", cpy_r_r91);
        goto CPyL72;
    }
    cpy_r_r93 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r93);
    cpy_r_r94 = ((tandem___binary___BinaryWordObject *)cpy_r_r92)->_val;
    CPyTagged_INCREF(cpy_r_r94);
    cpy_r_r95 = ((tandem___binary___BinaryWordObject *)cpy_r_r92)->_n;
    CPyTagged_INCREF(cpy_r_r95);
    cpy_r_r96 = CPyStatics[59]; /* 'contains' */
    cpy_r_r97 = CPyTagged_StealAsObject(cpy_r_r94);
    cpy_r_r98 = CPyTagged_StealAsObject(cpy_r_r95);
    PyObject *cpy_r_r99[3] = {cpy_r_r93, cpy_r_r97, cpy_r_r98};
    cpy_r_r100 = (PyObject **)&cpy_r_r99;
    cpy_r_r101 = PyObject_VectorcallMethod(cpy_r_r96, cpy_r_r100, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r101 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 342, CPyStatic_graph___globals);
        goto CPyL73;
    }
    CPy_DECREF(cpy_r_r93);
    CPy_DECREF(cpy_r_r97);
    CPy_DECREF(cpy_r_r98);
    if (unlikely(!PyBool_Check(cpy_r_r101))) {
        CPy_TypeError("bool", cpy_r_r101); cpy_r_r102 = 2;
    } else
        cpy_r_r102 = cpy_r_r101 == Py_True;
    CPy_DECREF(cpy_r_r101);
    if (unlikely(cpy_r_r102 == 2)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 342, CPyStatic_graph___globals);
        goto CPyL74;
    }
    if (cpy_r_r102) goto CPyL75;
    cpy_r_r103 = CPyTagged_Add(cpy_r_r68, 2);
    cpy_r_r104 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r104);
    cpy_r_r105 = ((tandem___binary___BinaryWordObject *)cpy_r_r92)->_val;
    CPyTagged_INCREF(cpy_r_r105);
    cpy_r_r106 = ((tandem___binary___BinaryWordObject *)cpy_r_r92)->_n;
    CPyTagged_INCREF(cpy_r_r106);
    cpy_r_r107 = CPyStatics[50]; /* 'set_distance' */
    cpy_r_r108 = CPyTagged_StealAsObject(cpy_r_r105);
    cpy_r_r109 = CPyTagged_StealAsObject(cpy_r_r106);
    CPyTagged_INCREF(cpy_r_r103);
    cpy_r_r110 = CPyTagged_StealAsObject(cpy_r_r103);
    PyObject *cpy_r_r111[4] = {cpy_r_r104, cpy_r_r108, cpy_r_r109, cpy_r_r110};
    cpy_r_r112 = (PyObject **)&cpy_r_r111;
    cpy_r_r113 = PyObject_VectorcallMethod(cpy_r_r107, cpy_r_r112, 9223372036854775812ULL, 0);
    if (unlikely(cpy_r_r113 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 344, CPyStatic_graph___globals);
        goto CPyL76;
    } else
        goto CPyL77;
CPyL45: ;
    CPy_DECREF(cpy_r_r104);
    CPy_DECREF(cpy_r_r108);
    CPy_DECREF(cpy_r_r109);
    CPy_DECREF(cpy_r_r110);
    cpy_r_r114 = ((tandem___binary___BinaryWordObject *)cpy_r_r92)->_val;
    CPyTagged_INCREF(cpy_r_r114);
    cpy_r_r115 = ((tandem___binary___BinaryWordObject *)cpy_r_r92)->_n;
    CPyTagged_INCREF(cpy_r_r115);
    CPy_DECREF_NO_IMM(cpy_r_r92);
    CPyTagged_INCREF(cpy_r_r103);
    cpy_r_r116.f0 = cpy_r_r114;
    cpy_r_r116.f1 = cpy_r_r115;
    cpy_r_r116.f2 = cpy_r_r103;
    cpy_r_r117 = CPyStatics[52]; /* 'append' */
    cpy_r_r118 = PyTuple_New(3);
    if (unlikely(cpy_r_r118 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp200 = CPyTagged_StealAsObject(cpy_r_r116.f0);
    PyTuple_SET_ITEM(cpy_r_r118, 0, __tmp200);
    PyObject *__tmp201 = CPyTagged_StealAsObject(cpy_r_r116.f1);
    PyTuple_SET_ITEM(cpy_r_r118, 1, __tmp201);
    PyObject *__tmp202 = CPyTagged_StealAsObject(cpy_r_r116.f2);
    PyTuple_SET_ITEM(cpy_r_r118, 2, __tmp202);
    PyObject *cpy_r_r119[2] = {cpy_r_r4, cpy_r_r118};
    cpy_r_r120 = (PyObject **)&cpy_r_r119;
    cpy_r_r121 = PyObject_VectorcallMethod(cpy_r_r117, cpy_r_r120, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r121 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 345, CPyStatic_graph___globals);
        goto CPyL78;
    } else
        goto CPyL79;
CPyL46: ;
    CPy_DECREF(cpy_r_r118);
    cpy_r_r122 = CPyTagged_Add(cpy_r_total, 2);
    CPyTagged_DECREF(cpy_r_total);
    cpy_r_total = cpy_r_r122;
    CPyTagged_INCREF(cpy_r_r103);
    cpy_r_r123 = CPyTagged_StealAsObject(cpy_r_r103);
    cpy_r_r124 = CPyStatics[203]; /* 0 */
    cpy_r_r125 = CPyDict_Get(cpy_r_r5, cpy_r_r123, cpy_r_r124);
    CPy_DECREF(cpy_r_r123);
    if (unlikely(cpy_r_r125 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 347, CPyStatic_graph___globals);
        goto CPyL80;
    }
    if (likely(PyLong_Check(cpy_r_r125)))
        cpy_r_r126 = CPyTagged_FromObject(cpy_r_r125);
    else {
        CPy_TypeError("int", cpy_r_r125); cpy_r_r126 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r125);
    if (unlikely(cpy_r_r126 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 347, CPyStatic_graph___globals);
        goto CPyL80;
    }
    cpy_r_r127 = CPyTagged_Add(cpy_r_r126, 2);
    CPyTagged_DECREF(cpy_r_r126);
    cpy_r_r128 = CPyTagged_StealAsObject(cpy_r_r103);
    cpy_r_r129 = CPyTagged_StealAsObject(cpy_r_r127);
    cpy_r_r130 = CPyDict_SetItem(cpy_r_r5, cpy_r_r128, cpy_r_r129);
    CPy_DECREF(cpy_r_r128);
    CPy_DECREF(cpy_r_r129);
    cpy_r_r131 = cpy_r_r130 >= 0;
    if (unlikely(!cpy_r_r131)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 347, CPyStatic_graph___globals);
        goto CPyL72;
    }
CPyL49: ;
    cpy_r_r132 = cpy_r_r83 + 1;
    cpy_r_r83 = cpy_r_r132;
    goto CPyL39;
CPyL50: ;
    cpy_r_r133 = CPyStatics[65]; /* 'total_explored' */
    cpy_r_r134 = CPyStatics[66]; /* 'by_distance' */
    cpy_r_r135 = CPyStatics[67]; /* 'max_length' */
    cpy_r_r136 = CPyTagged_StealAsObject(cpy_r_total);
    CPyTagged_INCREF(cpy_r_max_length);
    cpy_r_r137 = CPyTagged_StealAsObject(cpy_r_max_length);
    cpy_r_r138 = CPyDict_Build(3, cpy_r_r133, cpy_r_r136, cpy_r_r134, cpy_r_r5, cpy_r_r135, cpy_r_r137);
    CPy_DECREF(cpy_r_r136);
    CPy_DECREF(cpy_r_r5);
    CPy_DECREF(cpy_r_r137);
    if (unlikely(cpy_r_r138 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 349, CPyStatic_graph___globals);
        goto CPyL52;
    }
    return cpy_r_r138;
CPyL52: ;
    cpy_r_r139 = NULL;
    return cpy_r_r139;
CPyL53: ;
    CPy_INCREF(cpy_r_max_steps);
    goto CPyL2;
CPyL54: ;
    CPy_DecRef(cpy_r_max_steps);
    goto CPyL52;
CPyL55: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    goto CPyL52;
CPyL56: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    goto CPyL52;
CPyL57: ;
    CPy_DECREF(cpy_r_r10);
    goto CPyL22;
CPyL58: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPy_DecRef(cpy_r_r10);
    goto CPyL52;
CPyL59: ;
    CPyTagged_DECREF(cpy_r_val);
    CPyTagged_DECREF(cpy_r_n);
    goto CPyL8;
CPyL60: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPy_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_val);
    CPyTagged_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r24);
    CPy_DecRef(cpy_r_r25);
    goto CPyL52;
CPyL61: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPy_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_val);
    CPyTagged_DecRef(cpy_r_n);
    goto CPyL52;
CPyL62: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPy_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_val);
    CPyTagged_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_r30);
    CPy_DecRef(cpy_r_r32);
    CPy_DecRef(cpy_r_r33);
    goto CPyL52;
CPyL63: ;
    CPy_DECREF(cpy_r_r37);
    goto CPyL18;
CPyL64: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPy_DecRef(cpy_r_r10);
    CPy_DecRef(cpy_r_r40);
    goto CPyL52;
CPyL65: ;
    CPy_DECREF(cpy_r_r43);
    goto CPyL19;
CPyL66: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_total);
    goto CPyL52;
CPyL67: ;
    CPy_DECREF(cpy_r_max_steps);
    CPy_DECREF(cpy_r_r4);
    goto CPyL50;
CPyL68: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_val);
    CPyTagged_DecRef(cpy_r_n);
    CPyTagged_DecRef(cpy_r_total);
    CPyTagged_DecRef(cpy_r_r68);
    goto CPyL52;
CPyL69: ;
    CPyTagged_DECREF(cpy_r_val);
    CPyTagged_DECREF(cpy_r_n);
    CPyTagged_DECREF(cpy_r_r68);
    goto CPyL25;
CPyL70: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_total);
    CPyTagged_DecRef(cpy_r_r68);
    goto CPyL52;
CPyL71: ;
    CPyTagged_DECREF(cpy_r_r68);
    CPy_DECREF_NO_IMM(cpy_r_r82);
    goto CPyL25;
CPyL72: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_total);
    CPyTagged_DecRef(cpy_r_r68);
    CPy_DecRef(cpy_r_r82);
    goto CPyL52;
CPyL73: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_total);
    CPyTagged_DecRef(cpy_r_r68);
    CPy_DecRef(cpy_r_r82);
    CPy_DecRef(cpy_r_r92);
    CPy_DecRef(cpy_r_r93);
    CPy_DecRef(cpy_r_r97);
    CPy_DecRef(cpy_r_r98);
    goto CPyL52;
CPyL74: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_total);
    CPyTagged_DecRef(cpy_r_r68);
    CPy_DecRef(cpy_r_r82);
    CPy_DecRef(cpy_r_r92);
    goto CPyL52;
CPyL75: ;
    CPy_DECREF_NO_IMM(cpy_r_r92);
    goto CPyL49;
CPyL76: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_total);
    CPyTagged_DecRef(cpy_r_r68);
    CPy_DecRef(cpy_r_r82);
    CPy_DecRef(cpy_r_r92);
    CPyTagged_DecRef(cpy_r_r103);
    CPy_DecRef(cpy_r_r104);
    CPy_DecRef(cpy_r_r108);
    CPy_DecRef(cpy_r_r109);
    CPy_DecRef(cpy_r_r110);
    goto CPyL52;
CPyL77: ;
    CPy_DECREF(cpy_r_r113);
    goto CPyL45;
CPyL78: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_total);
    CPyTagged_DecRef(cpy_r_r68);
    CPy_DecRef(cpy_r_r82);
    CPyTagged_DecRef(cpy_r_r103);
    CPy_DecRef(cpy_r_r118);
    goto CPyL52;
CPyL79: ;
    CPy_DECREF(cpy_r_r121);
    goto CPyL46;
CPyL80: ;
    CPy_DecRef(cpy_r_max_steps);
    CPy_DecRef(cpy_r_r4);
    CPy_DecRef(cpy_r_r5);
    CPyTagged_DecRef(cpy_r_total);
    CPyTagged_DecRef(cpy_r_r68);
    CPy_DecRef(cpy_r_r82);
    CPyTagged_DecRef(cpy_r_r103);
    goto CPyL52;
}
            
            PyObject *CPyPy_graph___DeduplicationGraph___explore_from_roots(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                PyObject *obj_self = self;
                static const char * const kwlist[] = {"max_length", "max_steps", 0};
                static CPyArg_Parser parser = {"O|O:explore_from_roots", kwlist, 0};
                PyObject *obj_max_length;
                PyObject *obj_max_steps = NULL;
                if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_max_length, &obj_max_steps)) {
                    return NULL;
                }
                PyObject *arg_self;
                if (likely(Py_TYPE(obj_self) == CPyType_graph___DeduplicationGraph))
                    arg_self = obj_self;
                else {
                    CPy_TypeError("tandem.graph.DeduplicationGraph", obj_self); 
                    goto fail;
                }
                CPyTagged arg_max_length;
                if (likely(PyLong_Check(obj_max_length)))
                    arg_max_length = CPyTagged_BorrowFromObject(obj_max_length);
                else {
                    CPy_TypeError("int", obj_max_length); goto fail;
                }
                PyObject *arg_max_steps;
                if (obj_max_steps == NULL) {
                    arg_max_steps = NULL;
                    goto __LL203;
                }
                if (PyLong_Check(obj_max_steps))
                    arg_max_steps = obj_max_steps;
                else {
                    arg_max_steps = NULL;
                }
                if (arg_max_steps != NULL) goto __LL203;
                if (obj_max_steps == Py_None)
                    arg_max_steps = obj_max_steps;
                else {
                    arg_max_steps = NULL;
                }
                if (arg_max_steps != NULL) goto __LL203;
                CPy_TypeError("int or None", obj_max_steps); 
                goto fail;
__LL203: ;
                PyObject *retval = CPyDef_graph___DeduplicationGraph___explore_from_roots(arg_self, arg_max_length, arg_max_steps);
                return retval;
fail: ;
                CPy_AddTraceback("tandem/graph.py", "explore_from_roots", 311, CPyStatic_graph___globals);
                return NULL;
            }
            
char CPyDef_graph_____top_level__(void) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    char cpy_r_r15;
    void *cpy_r_r16;
    void *cpy_r_r17;
    PyObject **cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    PyObject *cpy_r_r36;
    PyObject *cpy_r_r37;
    PyObject *cpy_r_r38;
    char cpy_r_r39;
    char cpy_r_r40;
    PyObject *cpy_r_r41;
    PyObject *cpy_r_r42;
    PyObject *cpy_r_r43;
    int32_t cpy_r_r44;
    char cpy_r_r45;
    PyObject *cpy_r_r46;
    PyObject *cpy_r_r47;
    int32_t cpy_r_r48;
    char cpy_r_r49;
    char cpy_r_r50;
    char cpy_r_r51;
    cpy_r_r0 = CPyModule_builtins;
    cpy_r_r1 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r2 = cpy_r_r0 != cpy_r_r1;
    if (cpy_r_r2) goto CPyL3;
    cpy_r_r3 = CPyStatics[21]; /* 'builtins' */
    cpy_r_r4 = PyImport_Import(cpy_r_r3);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 1, CPyStatic_graph___globals);
        goto CPyL20;
    }
    CPyModule_builtins = cpy_r_r4;
    CPy_INCREF(CPyModule_builtins);
    CPy_DECREF(cpy_r_r4);
CPyL3: ;
    cpy_r_r5 = CPyStatics[223]; /* ('deque',) */
    cpy_r_r6 = CPyStatics[68]; /* 'collections' */
    cpy_r_r7 = CPyStatic_graph___globals;
    cpy_r_r8 = CPyImport_ImportFromMany(cpy_r_r6, cpy_r_r5, cpy_r_r5, cpy_r_r7);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 33, CPyStatic_graph___globals);
        goto CPyL20;
    }
    CPyModule_collections = cpy_r_r8;
    CPy_INCREF(CPyModule_collections);
    CPy_DECREF(cpy_r_r8);
    cpy_r_r9 = CPyStatics[224]; /* ('Callable', 'Dict', 'List', 'Optional', 'Set', 'Tuple') */
    cpy_r_r10 = CPyStatics[26]; /* 'typing' */
    cpy_r_r11 = CPyStatic_graph___globals;
    cpy_r_r12 = CPyImport_ImportFromMany(cpy_r_r10, cpy_r_r9, cpy_r_r9, cpy_r_r11);
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 34, CPyStatic_graph___globals);
        goto CPyL20;
    }
    CPyModule_typing = cpy_r_r12;
    CPy_INCREF(CPyModule_typing);
    CPy_DECREF(cpy_r_r12);
    cpy_r_r13 = CPyModule_tandem___binary;
    cpy_r_r14 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r15 = cpy_r_r13 != cpy_r_r14;
    if (cpy_r_r15) goto CPyL10;
    cpy_r_r16 = CPyInitOnly_tandem___binary;
    cpy_r_r17 = CPyExec_tandem___binary;
    cpy_r_r18 = (PyObject **)&CPyModule_tandem___binary__internal;
    cpy_r_r19 = PyImport_GetModuleDict();
    cpy_r_r20 = CPyStatics[70]; /* '9f2397d6071bc66567c8__mypyc' */
    cpy_r_r21 = CPyDict_GetItem(cpy_r_r19, cpy_r_r20);
    if (unlikely(cpy_r_r21 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 36, CPyStatic_graph___globals);
        goto CPyL20;
    }
    cpy_r_r22 = CPyStatics[71]; /* '__file__' */
    cpy_r_r23 = CPyObject_GetAttr(cpy_r_r21, cpy_r_r22);
    CPy_DECREF(cpy_r_r21);
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 36, CPyStatic_graph___globals);
        goto CPyL20;
    }
    cpy_r_r24 = CPyStatics[72]; /* '.cpython-314-x86_64-linux-gnu.so' */
    cpy_r_r25 = CPyStatics[27]; /* 'tandem.binary' */
    cpy_r_r26 = CPyImport_ImportNative(cpy_r_r25, cpy_r_r16, cpy_r_r17, cpy_r_r18, cpy_r_r23, cpy_r_r24, 0);
    CPy_DECREF(cpy_r_r23);
    if (unlikely(cpy_r_r26 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 36, CPyStatic_graph___globals);
        goto CPyL20;
    }
    CPyModule_tandem___binary = cpy_r_r26;
    CPy_INCREF(CPyModule_tandem___binary);
    CPy_DECREF(cpy_r_r26);
CPyL10: ;
    cpy_r_r27 = CPyStatics[225]; /* ('BinaryWord', 'BINARY_ROOT_SET') */
    cpy_r_r28 = CPyStatics[27]; /* 'tandem.binary' */
    cpy_r_r29 = CPyStatic_graph___globals;
    cpy_r_r30 = CPyImport_GetNativeAttrs(cpy_r_r28, cpy_r_r27, cpy_r_r27, cpy_r_r29);
    if (unlikely(cpy_r_r30 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 36, CPyStatic_graph___globals);
        goto CPyL20;
    } else
        goto CPyL21;
CPyL11: ;
    cpy_r_r31 = CPyStatics[226]; /* ('DeduplicationStorage',) */
    cpy_r_r32 = CPyStatics[74]; /* 'tandem.storage' */
    cpy_r_r33 = CPyStatic_graph___globals;
    cpy_r_r34 = CPyImport_ImportFromMany(cpy_r_r32, cpy_r_r31, cpy_r_r31, cpy_r_r33);
    if (unlikely(cpy_r_r34 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 37, CPyStatic_graph___globals);
        goto CPyL20;
    }
    CPyModule_tandem___storage = cpy_r_r34;
    CPy_INCREF(CPyModule_tandem___storage);
    CPy_DECREF(cpy_r_r34);
    cpy_r_r35 = NULL;
    cpy_r_r36 = CPyStatics[75]; /* 'tandem.graph' */
    cpy_r_r37 = (PyObject *)CPyType_graph___DeduplicationGraph_template;
    cpy_r_r38 = CPyType_FromTemplate(cpy_r_r37, cpy_r_r35, cpy_r_r36);
    if (unlikely(cpy_r_r38 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 40, CPyStatic_graph___globals);
        goto CPyL20;
    }
    cpy_r_r39 = CPyDef_graph___DeduplicationGraph_trait_vtable_setup();
    if (unlikely(cpy_r_r39 == 2)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 40, CPyStatic_graph___globals);
        goto CPyL22;
    }
    cpy_r_r40 = CPyDef_graph___DeduplicationGraph_coroutine_setup(cpy_r_r38);
    if (unlikely(cpy_r_r40 == 2)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 40, CPyStatic_graph___globals);
        goto CPyL22;
    }
    cpy_r_r41 = CPyStatics[28]; /* '__mypyc_attrs__' */
    cpy_r_r42 = CPyStatics[76]; /* 'store' */
    cpy_r_r43 = PyTuple_Pack(1, cpy_r_r42);
    if (unlikely(cpy_r_r43 == NULL)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 40, CPyStatic_graph___globals);
        goto CPyL22;
    }
    cpy_r_r44 = PyObject_SetAttr(cpy_r_r38, cpy_r_r41, cpy_r_r43);
    CPy_DECREF(cpy_r_r43);
    cpy_r_r45 = cpy_r_r44 >= 0;
    if (unlikely(!cpy_r_r45)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 40, CPyStatic_graph___globals);
        goto CPyL22;
    }
    CPyType_graph___DeduplicationGraph = (PyTypeObject *)cpy_r_r38;
    CPy_INCREF(CPyType_graph___DeduplicationGraph);
    cpy_r_r46 = CPyStatic_graph___globals;
    cpy_r_r47 = CPyStatics[77]; /* 'DeduplicationGraph' */
    cpy_r_r48 = PyDict_SetItem(cpy_r_r46, cpy_r_r47, cpy_r_r38);
    cpy_r_r49 = cpy_r_r48 >= 0;
    if (unlikely(!cpy_r_r49)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 40, CPyStatic_graph___globals);
        goto CPyL22;
    }
    cpy_r_r50 = CPy_InitSubclass(cpy_r_r38);
    CPy_DECREF(cpy_r_r38);
    if (unlikely(!cpy_r_r50)) {
        CPy_AddTraceback("tandem/graph.py", "<module>", 40, CPyStatic_graph___globals);
        goto CPyL20;
    }
    return 1;
CPyL20: ;
    cpy_r_r51 = 2;
    return cpy_r_r51;
CPyL21: ;
    CPy_DECREF(cpy_r_r30);
    goto CPyL11;
CPyL22: ;
    CPy_DecRef(cpy_r_r38);
    goto CPyL20;
}
            
            static int
            analysis___Analysis_init(PyObject *self, PyObject *args, PyObject *kwds)
            {
                return 0;
            }
            PyObject *CPyDef_analysis_____mypyc__Analysis_setup(PyObject *cpy_r_type);
            PyObject *CPyDef_analysis___Analysis(PyObject *cpy_r_graph);
            
            static PyObject *
            analysis___Analysis_new(PyTypeObject *type, PyObject *args, PyObject *kwds)
            {
                if (type != CPyType_analysis___Analysis) {
                    PyErr_SetString(PyExc_TypeError, "interpreted classes cannot inherit from compiled");
                    return NULL;
                }
                PyObject *self = CPyDef_analysis_____mypyc__Analysis_setup((PyObject*)type);
                if (self == NULL)
                    return NULL;
                PyObject *ret = CPyPy_analysis___Analysis_____init__(self, args, kwds);
                if (ret == NULL)
                    return NULL;
                return self;
            }
            
            static int
            analysis___Analysis_traverse(tandem___analysis___AnalysisObject *self, visitproc visit, void *arg)
            {
                Py_VISIT(self->_graph);
                Py_VISIT(self->_store);
                return 0;
            }
            
            static int
            analysis___Analysis_clear(tandem___analysis___AnalysisObject *self)
            {
                Py_CLEAR(self->_graph);
                Py_CLEAR(self->_store);
                return 0;
            }
            
            static void
            analysis___Analysis_dealloc(tandem___analysis___AnalysisObject *self)
            {
                PyObject_GC_UnTrack(self);
                CPy_TRASHCAN_BEGIN(self, analysis___Analysis_dealloc)
                analysis___Analysis_clear(self);
                Py_TYPE(self)->tp_free((PyObject *)self);
                CPy_TRASHCAN_END(self)
                done: ;
            }
            
            static CPyVTableItem analysis___Analysis_vtable[14];
            static bool
            CPyDef_analysis___Analysis_trait_vtable_setup(void)
            {
                CPyVTableItem analysis___Analysis_vtable_scratch[] = {
                    (CPyVTableItem)CPyDef_analysis___Analysis_____init__,
                    (CPyVTableItem)CPyDef_analysis___Analysis___theorem1_bounds,
                    (CPyVTableItem)CPyDef_analysis___Analysis___upper_bound_via_f_n_m,
                    (CPyVTableItem)CPyDef_analysis___Analysis___compute_upper_bound_table,
                    (CPyVTableItem)CPyDef_analysis___Analysis___lower_bound_counting,
                    (CPyVTableItem)CPyDef_analysis___Analysis___lower_bound_table,
                    (CPyVTableItem)CPyDef_analysis___Analysis___subadditivity_check,
                    (CPyVTableItem)CPyDef_analysis___Analysis___de_bruijn_analysis,
                    (CPyVTableItem)CPyDef_analysis___Analysis___estimate_constant,
                    (CPyVTableItem)CPyDef_analysis___Analysis____compute_f_n_m_from_store,
                    (CPyVTableItem)CPyDef_analysis___Analysis___constant_quick,
                    (CPyVTableItem)CPyDef_analysis___Analysis___full_report,
                    (CPyVTableItem)CPyDef_analysis___Analysis___format_f_table,
                    (CPyVTableItem)CPyDef_analysis___Analysis___format_report,
                };
                memcpy(analysis___Analysis_vtable, analysis___Analysis_vtable_scratch, sizeof(analysis___Analysis_vtable));
                return 1;
            }
            
            static bool
            CPyDef_analysis___Analysis_coroutine_setup(PyObject *type)
            {
                return 1;
            }
            
            static PyObject *
            analysis___Analysis_get_graph(tandem___analysis___AnalysisObject *self, void *closure);
            static int
            analysis___Analysis_set_graph(tandem___analysis___AnalysisObject *self, PyObject *value, void *closure);
            static PyObject *
            analysis___Analysis_get_store(tandem___analysis___AnalysisObject *self, void *closure);
            static int
            analysis___Analysis_set_store(tandem___analysis___AnalysisObject *self, PyObject *value, void *closure);
            
            static PyGetSetDef analysis___Analysis_getseters[] = {
                {"graph",
                 (getter)analysis___Analysis_get_graph, (setter)analysis___Analysis_set_graph,
                 NULL, NULL},
                {"store",
                 (getter)analysis___Analysis_get_store, (setter)analysis___Analysis_set_store,
                 NULL, NULL},
                {NULL}  /* Sentinel */
            };
            
            static PyMethodDef analysis___Analysis_methods[] = {
                {"__internal_mypyc_setup", (PyCFunction)CPyDef_analysis_____mypyc__Analysis_setup, METH_O, NULL},
                {"__init__",
                 (PyCFunction)CPyPy_analysis___Analysis_____init__,
                 METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("__init__($self, graph)\n--\n\n")},
                {"theorem1_bounds",
                 (PyCFunction)CPyPy_analysis___Analysis___theorem1_bounds,
                 METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("theorem1_bounds()\n--\n\n")},
                {"upper_bound_via_f_n_m",
                 (PyCFunction)CPyPy_analysis___Analysis___upper_bound_via_f_n_m,
                 METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("upper_bound_via_f_n_m($self, n, m, progress_callback=None)\n--\n\n")},
                {"compute_upper_bound_table",
                 (PyCFunction)CPyPy_analysis___Analysis___compute_upper_bound_table,
                 METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("compute_upper_bound_table($self, pairs=None, progress_callback=None)\n--\n\n")},
                {"lower_bound_counting",
                 (PyCFunction)CPyPy_analysis___Analysis___lower_bound_counting,
                 METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("lower_bound_counting(n)\n--\n\n")},
                {"lower_bound_table",
                 (PyCFunction)CPyPy_analysis___Analysis___lower_bound_table,
                 METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("lower_bound_table(lengths=None)\n--\n\n")},
                {"subadditivity_check",
                 (PyCFunction)CPyPy_analysis___Analysis___subadditivity_check,
                 METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("subadditivity_check($self, max_n)\n--\n\n")},
                {"de_bruijn_analysis",
                 (PyCFunction)CPyPy_analysis___Analysis___de_bruijn_analysis,
                 METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("de_bruijn_analysis(n)\n--\n\n")},
                {"estimate_constant",
                 (PyCFunction)CPyPy_analysis___Analysis___estimate_constant,
                 METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("estimate_constant($self, max_n=20, num_threads=1, progress_callback=None)\n--\n\n")},
                {"_compute_f_n_m_from_store",
                 (PyCFunction)CPyPy_analysis___Analysis____compute_f_n_m_from_store,
                 METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("_compute_f_n_m_from_store($self, n, m)\n--\n\n")},
                {"constant_quick",
                 (PyCFunction)CPyPy_analysis___Analysis___constant_quick,
                 METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("constant_quick($self, max_n=16, num_threads=1)\n--\n\n")},
                {"full_report",
                 (PyCFunction)CPyPy_analysis___Analysis___full_report,
                 METH_FASTCALL | METH_KEYWORDS, PyDoc_STR("full_report($self, max_n=14, progress_callback=None)\n--\n\n")},
                {"format_f_table",
                 (PyCFunction)CPyPy_analysis___Analysis___format_f_table,
                 METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("format_f_table(f_table)\n--\n\n")},
                {"format_report",
                 (PyCFunction)CPyPy_analysis___Analysis___format_report,
                 METH_FASTCALL | METH_KEYWORDS | METH_STATIC, PyDoc_STR("format_report(report)\n--\n\n")},
                {"__setstate__", (PyCFunction)CPyPickle_SetState, METH_O, NULL},
                {"__getstate__", (PyCFunction)CPyPickle_GetState, METH_NOARGS, NULL},
                {NULL}  /* Sentinel */
            };
            
            static PyTypeObject CPyType_analysis___Analysis_template_ = {
                PyVarObject_HEAD_INIT(NULL, 0)
                .tp_name = "Analysis",
                .tp_new = analysis___Analysis_new,
                .tp_dealloc = (destructor)analysis___Analysis_dealloc,
                .tp_traverse = (traverseproc)analysis___Analysis_traverse,
                .tp_clear = (inquiry)analysis___Analysis_clear,
                .tp_getset = analysis___Analysis_getseters,
                .tp_methods = analysis___Analysis_methods,
                .tp_init = analysis___Analysis_init,
                .tp_basicsize = sizeof(tandem___analysis___AnalysisObject),
                .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_HEAPTYPE | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_HAVE_GC,
                .tp_doc = PyDoc_STR("Analysis(graph)\n--\n\n"),
            };
            static PyTypeObject *CPyType_analysis___Analysis_template = &CPyType_analysis___Analysis_template_;
            
            PyObject *CPyDef_analysis_____mypyc__Analysis_setup(PyObject *cpy_r_type)
            {
                PyTypeObject *type = (PyTypeObject*)cpy_r_type;
                tandem___analysis___AnalysisObject *self;
                self = (tandem___analysis___AnalysisObject *)type->tp_alloc(type, 0);
                if (self == NULL)
                    return NULL;
                self->vtable = analysis___Analysis_vtable;
                return (PyObject *)self;
            }
            
            PyObject *CPyDef_analysis___Analysis(PyObject *cpy_r_graph)
            {
                PyObject *self = CPyDef_analysis_____mypyc__Analysis_setup((PyObject *)CPyType_analysis___Analysis);
                if (self == NULL)
                    return NULL;
                char res = CPyDef_analysis___Analysis_____init__(self, cpy_r_graph);
                if (res == 2) {
                    Py_DECREF(self);
                    return NULL;
                }
                return self;
            }
            
            static PyObject *
            analysis___Analysis_get_graph(tandem___analysis___AnalysisObject *self, void *closure)
            {
                if (unlikely(self->_graph == NULL)) {
                    PyErr_SetString(PyExc_AttributeError,
                        "attribute 'graph' of 'Analysis' undefined");
                    return NULL;
                }
                CPy_INCREF_NO_IMM(self->_graph);
                PyObject *retval = self->_graph;
                return retval;
            }
            
            static int
            analysis___Analysis_set_graph(tandem___analysis___AnalysisObject *self, PyObject *value, void *closure)
            {
                if (value == NULL) {
                    PyErr_SetString(PyExc_AttributeError,
                        "'Analysis' object attribute 'graph' cannot be deleted");
                    return -1;
                }
                if (self->_graph != NULL) {
                    CPy_DECREF_NO_IMM(self->_graph);
                }
                PyObject *tmp;
                if (likely(Py_TYPE(value) == CPyType_graph___DeduplicationGraph))
                    tmp = value;
                else {
                    CPy_TypeError("tandem.graph.DeduplicationGraph", value); 
                    tmp = NULL;
                }
                if (!tmp)
                    return -1;
                CPy_INCREF_NO_IMM(tmp);
                self->_graph = tmp;
                return 0;
            }
            
            static PyObject *
            analysis___Analysis_get_store(tandem___analysis___AnalysisObject *self, void *closure)
            {
                if (unlikely(self->_store == NULL)) {
                    PyErr_SetString(PyExc_AttributeError,
                        "attribute 'store' of 'Analysis' undefined");
                    return NULL;
                }
                CPy_INCREF(self->_store);
                PyObject *retval = self->_store;
                return retval;
            }
            
            static int
            analysis___Analysis_set_store(tandem___analysis___AnalysisObject *self, PyObject *value, void *closure)
            {
                if (value == NULL) {
                    PyErr_SetString(PyExc_AttributeError,
                        "'Analysis' object attribute 'store' cannot be deleted");
                    return -1;
                }
                if (self->_store != NULL) {
                    CPy_DECREF(self->_store);
                }
                PyObject *tmp = value;
                CPy_INCREF(tmp);
                self->_store = tmp;
                return 0;
            }
            static PyMethodDef analysismodule_methods[] = {
                {NULL, NULL, 0, NULL}
            };
            
            int CPyExec_tandem___analysis(PyObject *module)
            {
                intern_strings();
                PyObject* modname = NULL;
                modname = PyObject_GetAttrString((PyObject *)CPyModule_tandem___analysis__internal, "__name__");
                CPyStatic_analysis___globals = PyModule_GetDict(CPyModule_tandem___analysis__internal);
                if (unlikely(CPyStatic_analysis___globals == NULL))
                    goto fail;
                if (CPyGlobalsInit() < 0)
                    goto fail;
                char result = CPyDef_analysis_____top_level__();
                if (result == 2)
                    goto fail;
                Py_DECREF(modname);
                return 0;
                fail:
                Py_CLEAR(CPyModule_tandem___analysis__internal);
                Py_CLEAR(modname);
                Py_CLEAR(CPyType_analysis___Analysis);
                return -1;
            }
            static struct PyModuleDef analysismodule = {
                PyModuleDef_HEAD_INIT,
                "tandem.analysis",
                NULL, /* docstring */
                0,       /* size of per-interpreter state of the module */
                analysismodule_methods,
                NULL,
            };
            
            PyObject *CPyInitOnly_tandem___analysis(void)
            {
                if (CPyModule_tandem___analysis__internal) {
                    Py_INCREF(CPyModule_tandem___analysis__internal);
                    return CPyModule_tandem___analysis__internal;
                }
                CPyModule_tandem___analysis__internal = PyModule_Create(&analysismodule);
                return CPyModule_tandem___analysis__internal;
            }
            
            PyObject *CPyInit_tandem___analysis(void)
            {
                PyObject* modname = NULL;
                if (CPyModule_tandem___analysis__internal) {
                    Py_INCREF(CPyModule_tandem___analysis__internal);
                    return CPyModule_tandem___analysis__internal;
                }
                CPyModule_tandem___analysis__internal = PyModule_Create(&analysismodule);
                if (unlikely(CPyModule_tandem___analysis__internal == NULL))
                    goto fail;
                modname = PyUnicode_FromString("tandem.analysis");
                if (modname == NULL) CPyError_OutOfMemory();
                if (PyObject_SetItem(PyImport_GetModuleDict(), modname, CPyModule_tandem___analysis__internal) < 0)
                    goto fail;
                Py_CLEAR(modname);
                if (CPyExec_tandem___analysis(CPyModule_tandem___analysis__internal) != 0)
                    goto fail;
                return CPyModule_tandem___analysis__internal;
                fail:
                {
                        PyObject *exc_type, *exc_val, *exc_tb;
                        PyErr_Fetch(&exc_type, &exc_val, &exc_tb);
                        if (modname == NULL) {
                                modname = PyUnicode_FromString("tandem.analysis");
                                if (modname == NULL) CPyError_OutOfMemory();
                            }
                            PyObject_DelItem(PyImport_GetModuleDict(), modname);
                            PyErr_Clear();
                            Py_DECREF(modname);
                            Py_CLEAR(CPyModule_tandem___analysis__internal);
                            PyErr_Restore(exc_type, exc_val, exc_tb);
                    }
                    return NULL;
                }
                
char CPyDef_analysis___Analysis_____init__(PyObject *cpy_r_self, PyObject *cpy_r_graph) {
    PyObject *cpy_r_r0;
    CPy_INCREF_NO_IMM(cpy_r_graph);
    ((tandem___analysis___AnalysisObject *)cpy_r_self)->_graph = cpy_r_graph;
    cpy_r_r0 = ((tandem___graph___DeduplicationGraphObject *)cpy_r_graph)->_store;
    CPy_INCREF(cpy_r_r0);
    ((tandem___analysis___AnalysisObject *)cpy_r_self)->_store = cpy_r_r0;
    return 1;
}
                
                PyObject *CPyPy_analysis___Analysis_____init__(PyObject *self, PyObject *args, PyObject *kw) {
                    PyObject *obj_self = self;
                    static const char * const kwlist[] = {"graph", 0};
                    PyObject *obj_graph;
                    if (!CPyArg_ParseTupleAndKeywords(args, kw, "O", "__init__", kwlist, &obj_graph)) {
                        return NULL;
                    }
                    PyObject *arg_self;
                    if (likely(Py_TYPE(obj_self) == CPyType_analysis___Analysis))
                        arg_self = obj_self;
                    else {
                        CPy_TypeError("tandem.analysis.Analysis", obj_self); 
                        goto fail;
                    }
                    PyObject *arg_graph;
                    if (likely(Py_TYPE(obj_graph) == CPyType_graph___DeduplicationGraph))
                        arg_graph = obj_graph;
                    else {
                        CPy_TypeError("tandem.graph.DeduplicationGraph", obj_graph); 
                        goto fail;
                    }
                    char retval = CPyDef_analysis___Analysis_____init__(arg_self, arg_graph);
                    if (retval == 2) {
                        return NULL;
                    }
                    PyObject *retbox = Py_None;
                    CPy_INCREF(retbox);
                    return retbox;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "__init__", 52, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis___theorem1_bounds(void) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    cpy_r_r0 = CPyStatics[78]; /* 'constant' */
    cpy_r_r1 = CPyStatics[79]; /* 'c_2' */
    cpy_r_r2 = CPyStatics[80]; /* 'definition' */
    cpy_r_r3 = CPyStatics[81]; /* 'lim f(n)/n  as  n → ∞' */
    cpy_r_r4 = CPyStatics[82]; /* 'lower_bound' */
    cpy_r_r5 = CPyStatics[83]; /* 'upper_bound' */
    cpy_r_r6 = CPyStatics[84]; /* 'upper_bound_fraction' */
    cpy_r_r7 = CPyStatics[85]; /* '2/5' */
    cpy_r_r8 = CPyStatics[86]; /* 'upper_source' */
    cpy_r_r9 = CPyStatics[87]; /* 'f(32,12) = 8  →  8 / (32 - 12) = 2/5' */
    cpy_r_r10 = CPyStatics[88]; /* 'lower_source' */
    cpy_r_r11 = CPyStatics[89]; /* 'Counting argument (Theorem 6)' */
    cpy_r_r12 = CPyStatics[90]; /* 'existence' */
    cpy_r_r13 = CPyStatics[91]; /* "Fekete's Lemma: g(n) = f(n) + 2 is subadditive (Claim 10)" */
    cpy_r_r14 = PyFloat_FromDouble(0.045);
    cpy_r_r15 = PyFloat_FromDouble(0.4);
    cpy_r_r16 = CPyDict_Build(8, cpy_r_r0, cpy_r_r1, cpy_r_r2, cpy_r_r3, cpy_r_r4, cpy_r_r14, cpy_r_r5, cpy_r_r15, cpy_r_r6, cpy_r_r7, cpy_r_r8, cpy_r_r9, cpy_r_r10, cpy_r_r11, cpy_r_r12, cpy_r_r13);
    CPy_DECREF(cpy_r_r14);
    CPy_DECREF(cpy_r_r15);
    if (unlikely(cpy_r_r16 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "theorem1_bounds", 69, CPyStatic_analysis___globals);
        goto CPyL2;
    }
    return cpy_r_r16;
CPyL2: ;
    cpy_r_r17 = NULL;
    return cpy_r_r17;
}
                
                PyObject *CPyPy_analysis___Analysis___theorem1_bounds(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    static const char * const kwlist[] = {0};
                    static CPyArg_Parser parser = {":theorem1_bounds", kwlist, 0};
                    if (!CPyArg_ParseStackAndKeywordsNoArgs(args, nargs, kwnames, &parser)) {
                        return NULL;
                    }
                    PyObject *retval = CPyDef_analysis___Analysis___theorem1_bounds();
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "theorem1_bounds", 61, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis___upper_bound_via_f_n_m(PyObject *cpy_r_self, CPyTagged cpy_r_n, CPyTagged cpy_r_m, PyObject *cpy_r_progress_callback) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    int32_t cpy_r_r4;
    char cpy_r_r5;
    char cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject **cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    CPyTagged cpy_r_r17;
    int64_t cpy_r_r18;
    char cpy_r_r19;
    int64_t cpy_r_r20;
    char cpy_r_r21;
    char cpy_r_r22;
    char cpy_r_r23;
    CPyTagged cpy_r_r24;
    double cpy_r_r25;
    char cpy_r_r26;
    double cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    double cpy_r_r31;
    char cpy_r_r32;
    PyObject *cpy_r_r33;
    double cpy_r_bound;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    PyObject *cpy_r_r36;
    PyObject *cpy_r_r37;
    PyObject *cpy_r_r38;
    int64_t cpy_r_r39;
    char cpy_r_r40;
    int64_t cpy_r_r41;
    char cpy_r_r42;
    char cpy_r_r43;
    char cpy_r_r44;
    PyObject *cpy_r_r45;
    PyObject *cpy_r_r46;
    CPyTagged cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject *cpy_r_r51;
    PyObject *cpy_r_r52;
    PyObject *cpy_r_r53;
    PyObject *cpy_r_r54;
    PyObject *cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject *cpy_r_r57;
    if (cpy_r_progress_callback != NULL) goto CPyL35;
    cpy_r_r0 = Py_None;
    cpy_r_progress_callback = cpy_r_r0;
CPyL2: ;
    cpy_r_r1 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r2 = cpy_r_progress_callback != cpy_r_r1;
    if (!cpy_r_r2) goto CPyL36;
    CPy_INCREF(cpy_r_progress_callback);
    cpy_r_r3 = cpy_r_progress_callback;
    cpy_r_r4 = PyObject_IsTrue(cpy_r_r3);
    CPy_DECREF(cpy_r_r3);
    cpy_r_r5 = cpy_r_r4 >= 0;
    if (unlikely(!cpy_r_r5)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 86, CPyStatic_analysis___globals);
        goto CPyL37;
    }
    cpy_r_r6 = cpy_r_r4;
    if (!cpy_r_r6) goto CPyL36;
    cpy_r_r7 = CPyStatics[92]; /* 'Computing f(' */
    cpy_r_r8 = CPyTagged_Str(cpy_r_n);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 97, CPyStatic_analysis___globals);
        goto CPyL37;
    }
    cpy_r_r9 = CPyStatics[93]; /* ', ' */
    cpy_r_r10 = CPyTagged_Str(cpy_r_m);
    if (unlikely(cpy_r_r10 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 97, CPyStatic_analysis___globals);
        goto CPyL38;
    }
    cpy_r_r11 = CPyStatics[94]; /* ')...' */
    cpy_r_r12 = CPyStr_Build(5, cpy_r_r7, cpy_r_r8, cpy_r_r9, cpy_r_r10, cpy_r_r11);
    CPy_DECREF(cpy_r_r8);
    CPy_DECREF(cpy_r_r10);
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 97, CPyStatic_analysis___globals);
        goto CPyL37;
    }
    PyObject *cpy_r_r13[1] = {cpy_r_r12};
    cpy_r_r14 = (PyObject **)&cpy_r_r13;
    cpy_r_r15 = PyObject_Vectorcall(cpy_r_progress_callback, cpy_r_r14, 1, 0);
    CPy_DECREF(cpy_r_progress_callback);
    if (unlikely(cpy_r_r15 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 97, CPyStatic_analysis___globals);
        goto CPyL39;
    } else
        goto CPyL40;
CPyL10: ;
    CPy_DECREF(cpy_r_r12);
CPyL11: ;
    cpy_r_r16 = ((tandem___analysis___AnalysisObject *)cpy_r_self)->_graph;
    CPy_INCREF_NO_IMM(cpy_r_r16);
    cpy_r_r17 = CPyDef_graph___DeduplicationGraph___compute_f_n_m(cpy_r_r16, cpy_r_n, cpy_r_m);
    CPy_DECREF_NO_IMM(cpy_r_r16);
    if (unlikely(cpy_r_r17 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 99, CPyStatic_analysis___globals);
        goto CPyL34;
    }
    cpy_r_r18 = cpy_r_n & 1;
    cpy_r_r19 = cpy_r_r18 != 0;
    if (cpy_r_r19) goto CPyL14;
    cpy_r_r20 = cpy_r_m & 1;
    cpy_r_r21 = cpy_r_r20 != 0;
    if (!cpy_r_r21) goto CPyL15;
CPyL14: ;
    cpy_r_r22 = CPyTagged_IsLt_(cpy_r_m, cpy_r_n);
    if (cpy_r_r22) {
        goto CPyL16;
    } else
        goto CPyL19;
CPyL15: ;
    cpy_r_r23 = (Py_ssize_t)cpy_r_n > (Py_ssize_t)cpy_r_m;
    if (!cpy_r_r23) goto CPyL19;
CPyL16: ;
    cpy_r_r24 = CPyTagged_Subtract(cpy_r_n, cpy_r_m);
    cpy_r_r25 = CPyTagged_TrueDivide(cpy_r_r17, cpy_r_r24);
    CPyTagged_DECREF(cpy_r_r24);
    cpy_r_r26 = cpy_r_r25 == -113.0;
    if (unlikely(cpy_r_r26)) goto CPyL18;
CPyL17: ;
    cpy_r_r27 = cpy_r_r25;
    goto CPyL23;
CPyL18: ;
    cpy_r_r28 = PyErr_Occurred();
    if (unlikely(cpy_r_r28 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 100, CPyStatic_analysis___globals);
        goto CPyL41;
    } else
        goto CPyL17;
CPyL19: ;
    cpy_r_r29 = CPyStatics[95]; /* 'inf' */
    cpy_r_r30 = PyFloat_FromString(cpy_r_r29);
    if (unlikely(cpy_r_r30 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 100, CPyStatic_analysis___globals);
        goto CPyL41;
    }
    cpy_r_r31 = PyFloat_AsDouble(cpy_r_r30);
    if (cpy_r_r31 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r30); cpy_r_r31 = -113.0;
    }
    CPy_DECREF(cpy_r_r30);
    cpy_r_r32 = cpy_r_r31 == -113.0;
    if (unlikely(cpy_r_r32)) goto CPyL22;
CPyL21: ;
    cpy_r_r27 = cpy_r_r31;
    goto CPyL23;
CPyL22: ;
    cpy_r_r33 = PyErr_Occurred();
    if (unlikely(cpy_r_r33 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 100, CPyStatic_analysis___globals);
        goto CPyL41;
    } else
        goto CPyL21;
CPyL23: ;
    cpy_r_bound = cpy_r_r27;
    cpy_r_r34 = CPyStatics[30]; /* 'n' */
    cpy_r_r35 = CPyStatics[96]; /* 'm' */
    cpy_r_r36 = CPyStatics[97]; /* 'f_n_m' */
    cpy_r_r37 = CPyStatics[98]; /* 'bound' */
    cpy_r_r38 = CPyStatics[99]; /* 'bound_str' */
    cpy_r_r39 = cpy_r_n & 1;
    cpy_r_r40 = cpy_r_r39 != 0;
    if (cpy_r_r40) goto CPyL25;
    cpy_r_r41 = cpy_r_m & 1;
    cpy_r_r42 = cpy_r_r41 != 0;
    if (!cpy_r_r42) goto CPyL26;
CPyL25: ;
    cpy_r_r43 = CPyTagged_IsLt_(cpy_r_m, cpy_r_n);
    if (cpy_r_r43) {
        goto CPyL27;
    } else
        goto CPyL31;
CPyL26: ;
    cpy_r_r44 = (Py_ssize_t)cpy_r_n > (Py_ssize_t)cpy_r_m;
    if (!cpy_r_r44) goto CPyL31;
CPyL27: ;
    cpy_r_r45 = CPyTagged_Str(cpy_r_r17);
    if (unlikely(cpy_r_r45 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 107, CPyStatic_analysis___globals);
        goto CPyL41;
    }
    cpy_r_r46 = CPyStatics[100]; /* '/' */
    cpy_r_r47 = CPyTagged_Subtract(cpy_r_n, cpy_r_m);
    cpy_r_r48 = CPyTagged_Str(cpy_r_r47);
    CPyTagged_DECREF(cpy_r_r47);
    if (unlikely(cpy_r_r48 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 107, CPyStatic_analysis___globals);
        goto CPyL42;
    }
    cpy_r_r49 = CPyStr_Build(3, cpy_r_r45, cpy_r_r46, cpy_r_r48);
    CPy_DECREF(cpy_r_r45);
    CPy_DECREF(cpy_r_r48);
    if (unlikely(cpy_r_r49 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 107, CPyStatic_analysis___globals);
        goto CPyL41;
    }
    cpy_r_r50 = cpy_r_r49;
    goto CPyL32;
CPyL31: ;
    cpy_r_r51 = CPyStatics[95]; /* 'inf' */
    CPy_INCREF(cpy_r_r51);
    cpy_r_r50 = cpy_r_r51;
CPyL32: ;
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r52 = CPyTagged_StealAsObject(cpy_r_n);
    CPyTagged_INCREF(cpy_r_m);
    cpy_r_r53 = CPyTagged_StealAsObject(cpy_r_m);
    cpy_r_r54 = CPyTagged_StealAsObject(cpy_r_r17);
    cpy_r_r55 = PyFloat_FromDouble(cpy_r_bound);
    cpy_r_r56 = CPyDict_Build(5, cpy_r_r34, cpy_r_r52, cpy_r_r35, cpy_r_r53, cpy_r_r36, cpy_r_r54, cpy_r_r37, cpy_r_r55, cpy_r_r38, cpy_r_r50);
    CPy_DECREF(cpy_r_r52);
    CPy_DECREF(cpy_r_r53);
    CPy_DECREF(cpy_r_r54);
    CPy_DECREF(cpy_r_r55);
    CPy_DECREF(cpy_r_r50);
    if (unlikely(cpy_r_r56 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 102, CPyStatic_analysis___globals);
        goto CPyL34;
    }
    return cpy_r_r56;
CPyL34: ;
    cpy_r_r57 = NULL;
    return cpy_r_r57;
CPyL35: ;
    CPy_INCREF(cpy_r_progress_callback);
    goto CPyL2;
CPyL36: ;
    CPy_DECREF(cpy_r_progress_callback);
    goto CPyL11;
CPyL37: ;
    CPy_DecRef(cpy_r_progress_callback);
    goto CPyL34;
CPyL38: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r8);
    goto CPyL34;
CPyL39: ;
    CPy_DecRef(cpy_r_r12);
    goto CPyL34;
CPyL40: ;
    CPy_DECREF(cpy_r_r15);
    goto CPyL10;
CPyL41: ;
    CPyTagged_DecRef(cpy_r_r17);
    goto CPyL34;
CPyL42: ;
    CPyTagged_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r45);
    goto CPyL34;
}
                
                PyObject *CPyPy_analysis___Analysis___upper_bound_via_f_n_m(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    PyObject *obj_self = self;
                    static const char * const kwlist[] = {"n", "m", "progress_callback", 0};
                    static CPyArg_Parser parser = {"OO|O:upper_bound_via_f_n_m", kwlist, 0};
                    PyObject *obj_n;
                    PyObject *obj_m;
                    PyObject *obj_progress_callback = NULL;
                    if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_n, &obj_m, &obj_progress_callback)) {
                        return NULL;
                    }
                    PyObject *arg_self;
                    if (likely(Py_TYPE(obj_self) == CPyType_analysis___Analysis))
                        arg_self = obj_self;
                    else {
                        CPy_TypeError("tandem.analysis.Analysis", obj_self); 
                        goto fail;
                    }
                    CPyTagged arg_n;
                    if (likely(PyLong_Check(obj_n)))
                        arg_n = CPyTagged_BorrowFromObject(obj_n);
                    else {
                        CPy_TypeError("int", obj_n); goto fail;
                    }
                    CPyTagged arg_m;
                    if (likely(PyLong_Check(obj_m)))
                        arg_m = CPyTagged_BorrowFromObject(obj_m);
                    else {
                        CPy_TypeError("int", obj_m); goto fail;
                    }
                    PyObject *arg_progress_callback;
                    if (obj_progress_callback == NULL) {
                        arg_progress_callback = NULL;
                        goto __LL204;
                    }
                    arg_progress_callback = obj_progress_callback;
                    if (arg_progress_callback != NULL) goto __LL204;
                    if (obj_progress_callback == Py_None)
                        arg_progress_callback = obj_progress_callback;
                    else {
                        arg_progress_callback = NULL;
                    }
                    if (arg_progress_callback != NULL) goto __LL204;
                    CPy_TypeError("object or None", obj_progress_callback); 
                    goto fail;
__LL204: ;
                    PyObject *retval = CPyDef_analysis___Analysis___upper_bound_via_f_n_m(arg_self, arg_n, arg_m, arg_progress_callback);
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "upper_bound_via_f_n_m", 84, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis___compute_upper_bound_table(PyObject *cpy_r_self, PyObject *cpy_r_pairs, PyObject *cpy_r_progress_callback) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    char cpy_r_r3;
    PyObject *cpy_r_r4;
    CPyTagged cpy_r_r5;
    CPyTagged cpy_r_n;
    char cpy_r_r6;
    CPyTagged cpy_r_r7;
    tuple_T2II cpy_r_r8;
    PyObject *cpy_r_r9;
    int32_t cpy_r_r10;
    char cpy_r_r11;
    CPyTagged cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    int64_t cpy_r_r15;
    CPyPtr cpy_r_r16;
    int64_t cpy_r_r17;
    char cpy_r_r18;
    CPyPtr cpy_r_r19;
    CPyPtr cpy_r_r20;
    int64_t cpy_r_r21;
    CPyPtr cpy_r_r22;
    PyObject *cpy_r_r23;
    tuple_T2II cpy_r_r24;
    CPyTagged cpy_r_r25;
    CPyTagged cpy_r_r26;
    PyObject *cpy_r_r27;
    tuple_T2II cpy_r_r28;
    PyObject *cpy_r_r29;
    int32_t cpy_r_r30;
    char cpy_r_r31;
    int64_t cpy_r_r32;
    PyObject *cpy_r_r33;
    CPyTagged cpy_r_r34;
    int64_t cpy_r_r35;
    PyObject *cpy_r_r36;
    tuple_T3CIO cpy_r_r37;
    CPyTagged cpy_r_r38;
    char cpy_r_r39;
    PyObject *cpy_r_r40;
    PyObject *cpy_r_r41;
    PyObject *cpy_r_r42;
    PyObject *cpy_r_r43;
    int32_t cpy_r_r44;
    char cpy_r_r45;
    char cpy_r_r46;
    char cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject **cpy_r_r52;
    PyObject *cpy_r_r53;
    PyObject *cpy_r_r54;
    PyObject *cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject *cpy_r_r57;
    if (cpy_r_pairs != NULL) goto CPyL33;
    cpy_r_r0 = Py_None;
    cpy_r_pairs = cpy_r_r0;
CPyL2: ;
    if (cpy_r_progress_callback != NULL) goto CPyL34;
    cpy_r_r1 = Py_None;
    cpy_r_progress_callback = cpy_r_r1;
CPyL4: ;
    cpy_r_r2 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r3 = cpy_r_pairs == cpy_r_r2;
    if (cpy_r_r3) {
        goto CPyL35;
    } else
        goto CPyL12;
CPyL5: ;
    cpy_r_r4 = PyList_New(0);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 120, CPyStatic_analysis___globals);
        goto CPyL36;
    }
    cpy_r_r5 = 8;
    cpy_r_n = cpy_r_r5;
    CPyTagged_DECREF(cpy_r_n);
CPyL7: ;
    cpy_r_r6 = (Py_ssize_t)cpy_r_r5 < (Py_ssize_t)36;
    if (!cpy_r_r6) goto CPyL11;
    cpy_r_n = cpy_r_r5;
    cpy_r_r7 = CPyTagged_Rshift(cpy_r_n, 2);
    if (unlikely(cpy_r_r7 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 120, CPyStatic_analysis___globals);
        goto CPyL37;
    }
    cpy_r_r8.f0 = cpy_r_n;
    cpy_r_r8.f1 = cpy_r_r7;
    cpy_r_r9 = PyTuple_New(2);
    if (unlikely(cpy_r_r9 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp205 = CPyTagged_StealAsObject(cpy_r_r8.f0);
    PyTuple_SET_ITEM(cpy_r_r9, 0, __tmp205);
    PyObject *__tmp206 = CPyTagged_StealAsObject(cpy_r_r8.f1);
    PyTuple_SET_ITEM(cpy_r_r9, 1, __tmp206);
    cpy_r_r10 = PyList_Append(cpy_r_r4, cpy_r_r9);
    CPy_DECREF(cpy_r_r9);
    cpy_r_r11 = cpy_r_r10 >= 0;
    if (unlikely(!cpy_r_r11)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 120, CPyStatic_analysis___globals);
        goto CPyL38;
    }
    cpy_r_r12 = cpy_r_r5 + 4;
    cpy_r_r5 = cpy_r_r12;
    goto CPyL7;
CPyL11: ;
    cpy_r_pairs = cpy_r_r4;
CPyL12: ;
    cpy_r_r13 = PyDict_New();
    if (unlikely(cpy_r_r13 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 122, CPyStatic_analysis___globals);
        goto CPyL39;
    }
    if (likely(cpy_r_pairs != Py_None))
        cpy_r_r14 = cpy_r_pairs;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "compute_upper_bound_table", 123, CPyStatic_analysis___globals, "list", cpy_r_pairs);
        goto CPyL40;
    }
    cpy_r_r15 = 0;
CPyL15: ;
    cpy_r_r16 = (CPyPtr)((CPyPtr)cpy_r_r14 + offsetof(PyVarObject, ob_size));
    cpy_r_r17 = *(int64_t *)cpy_r_r16;
    cpy_r_r18 = cpy_r_r15 < cpy_r_r17;
    if (!cpy_r_r18) goto CPyL41;
    cpy_r_r19 = (CPyPtr)((CPyPtr)cpy_r_r14 + offsetof(PyListObject, ob_item));
    cpy_r_r20 = *(CPyPtr *)cpy_r_r19;
    cpy_r_r21 = cpy_r_r15 * 8;
    cpy_r_r22 = cpy_r_r20 + cpy_r_r21;
    cpy_r_r23 = *(PyObject * *)cpy_r_r22;
    CPy_INCREF(cpy_r_r23);
    PyObject *__tmp207;
    if (unlikely(!(PyTuple_Check(cpy_r_r23) && PyTuple_GET_SIZE(cpy_r_r23) == 2))) {
        __tmp207 = NULL;
        goto __LL208;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r23, 0))))
        __tmp207 = PyTuple_GET_ITEM(cpy_r_r23, 0);
    else {
        __tmp207 = NULL;
    }
    if (__tmp207 == NULL) goto __LL208;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r23, 1))))
        __tmp207 = PyTuple_GET_ITEM(cpy_r_r23, 1);
    else {
        __tmp207 = NULL;
    }
    if (__tmp207 == NULL) goto __LL208;
    __tmp207 = cpy_r_r23;
__LL208: ;
    if (unlikely(__tmp207 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_r23); cpy_r_r24 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp209 = PyTuple_GET_ITEM(cpy_r_r23, 0);
        CPyTagged __tmp210;
        if (likely(PyLong_Check(__tmp209)))
            __tmp210 = CPyTagged_FromObject(__tmp209);
        else {
            CPy_TypeError("int", __tmp209); __tmp210 = CPY_INT_TAG;
        }
        cpy_r_r24.f0 = __tmp210;
        PyObject *__tmp211 = PyTuple_GET_ITEM(cpy_r_r23, 1);
        CPyTagged __tmp212;
        if (likely(PyLong_Check(__tmp211)))
            __tmp212 = CPyTagged_FromObject(__tmp211);
        else {
            CPy_TypeError("int", __tmp211); __tmp212 = CPY_INT_TAG;
        }
        cpy_r_r24.f1 = __tmp212;
    }
    CPy_DECREF(cpy_r_r23);
    if (unlikely(cpy_r_r24.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 123, CPyStatic_analysis___globals);
        goto CPyL42;
    }
    cpy_r_r25 = cpy_r_r24.f0;
    CPyTagged_INCREF(cpy_r_r25);
    cpy_r_r26 = cpy_r_r24.f1;
    CPyTagged_INCREF(cpy_r_r26);
    CPyTagged_DECREF(cpy_r_r24.f0);
    CPyTagged_DECREF(cpy_r_r24.f1);
    cpy_r_r27 = CPyDef_analysis___Analysis___upper_bound_via_f_n_m(cpy_r_self, cpy_r_r25, cpy_r_r26, cpy_r_progress_callback);
    if (unlikely(cpy_r_r27 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 124, CPyStatic_analysis___globals);
        goto CPyL43;
    }
    cpy_r_r28.f0 = cpy_r_r25;
    cpy_r_r28.f1 = cpy_r_r26;
    cpy_r_r29 = PyTuple_New(2);
    if (unlikely(cpy_r_r29 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp213 = CPyTagged_StealAsObject(cpy_r_r28.f0);
    PyTuple_SET_ITEM(cpy_r_r29, 0, __tmp213);
    PyObject *__tmp214 = CPyTagged_StealAsObject(cpy_r_r28.f1);
    PyTuple_SET_ITEM(cpy_r_r29, 1, __tmp214);
    cpy_r_r30 = CPyDict_SetItem(cpy_r_r13, cpy_r_r29, cpy_r_r27);
    CPy_DECREF(cpy_r_r29);
    CPy_DECREF(cpy_r_r27);
    cpy_r_r31 = cpy_r_r30 >= 0;
    if (unlikely(!cpy_r_r31)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 125, CPyStatic_analysis___globals);
        goto CPyL42;
    }
    cpy_r_r32 = cpy_r_r15 + 1;
    cpy_r_r15 = cpy_r_r32;
    goto CPyL15;
CPyL20: ;
    cpy_r_r33 = PyList_New(0);
    if (unlikely(cpy_r_r33 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 127, CPyStatic_analysis___globals);
        goto CPyL44;
    }
    cpy_r_r34 = 0;
    cpy_r_r35 = PyDict_Size(cpy_r_r13);
    cpy_r_r36 = CPyDict_GetValuesIter(cpy_r_r13);
    if (unlikely(cpy_r_r36 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 127, CPyStatic_analysis___globals);
        goto CPyL45;
    }
CPyL22: ;
    cpy_r_r37 = CPyDict_NextValue(cpy_r_r36, cpy_r_r34);
    cpy_r_r38 = cpy_r_r37.f1;
    cpy_r_r34 = cpy_r_r38;
    cpy_r_r39 = cpy_r_r37.f0;
    if (!cpy_r_r39) goto CPyL46;
    cpy_r_r40 = cpy_r_r37.f2;
    CPy_INCREF(cpy_r_r40);
    CPy_DECREF(cpy_r_r37.f2);
    if (likely(PyDict_Check(cpy_r_r40)))
        cpy_r_r41 = cpy_r_r40;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "compute_upper_bound_table", 127, CPyStatic_analysis___globals, "dict", cpy_r_r40);
        goto CPyL47;
    }
    cpy_r_r42 = CPyStatics[98]; /* 'bound' */
    cpy_r_r43 = CPyDict_GetItem(cpy_r_r41, cpy_r_r42);
    CPy_DECREF(cpy_r_r41);
    if (unlikely(cpy_r_r43 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 127, CPyStatic_analysis___globals);
        goto CPyL47;
    }
    cpy_r_r44 = PyList_Append(cpy_r_r33, cpy_r_r43);
    CPy_DECREF(cpy_r_r43);
    cpy_r_r45 = cpy_r_r44 >= 0;
    if (unlikely(!cpy_r_r45)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 127, CPyStatic_analysis___globals);
        goto CPyL47;
    }
    cpy_r_r46 = CPyDict_CheckSize(cpy_r_r13, cpy_r_r35);
    if (unlikely(!cpy_r_r46)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 127, CPyStatic_analysis___globals);
        goto CPyL47;
    } else
        goto CPyL22;
CPyL27: ;
    cpy_r_r47 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r47)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 127, CPyStatic_analysis___globals);
        goto CPyL45;
    }
    cpy_r_r48 = CPyModule_builtins;
    cpy_r_r49 = CPyStatics[64]; /* 'min' */
    cpy_r_r50 = CPyObject_GetAttr(cpy_r_r48, cpy_r_r49);
    if (unlikely(cpy_r_r50 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 127, CPyStatic_analysis___globals);
        goto CPyL45;
    }
    PyObject *cpy_r_r51[1] = {cpy_r_r33};
    cpy_r_r52 = (PyObject **)&cpy_r_r51;
    cpy_r_r53 = PyObject_Vectorcall(cpy_r_r50, cpy_r_r52, 1, 0);
    CPy_DECREF(cpy_r_r50);
    if (unlikely(cpy_r_r53 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 127, CPyStatic_analysis___globals);
        goto CPyL45;
    }
    CPy_DECREF_NO_IMM(cpy_r_r33);
    cpy_r_r54 = CPyStatics[101]; /* 'pairs' */
    cpy_r_r55 = CPyStatics[102]; /* 'best_bound' */
    cpy_r_r56 = CPyDict_Build(2, cpy_r_r54, cpy_r_r13, cpy_r_r55, cpy_r_r53);
    CPy_DECREF(cpy_r_r13);
    CPy_DECREF(cpy_r_r53);
    if (unlikely(cpy_r_r56 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 128, CPyStatic_analysis___globals);
        goto CPyL32;
    }
    return cpy_r_r56;
CPyL32: ;
    cpy_r_r57 = NULL;
    return cpy_r_r57;
CPyL33: ;
    CPy_INCREF(cpy_r_pairs);
    goto CPyL2;
CPyL34: ;
    CPy_INCREF(cpy_r_progress_callback);
    goto CPyL4;
CPyL35: ;
    CPy_DECREF(cpy_r_pairs);
    goto CPyL5;
CPyL36: ;
    CPy_DecRef(cpy_r_progress_callback);
    goto CPyL32;
CPyL37: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_n);
    goto CPyL32;
CPyL38: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r4);
    goto CPyL32;
CPyL39: ;
    CPy_DecRef(cpy_r_pairs);
    CPy_DecRef(cpy_r_progress_callback);
    goto CPyL32;
CPyL40: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r13);
    goto CPyL32;
CPyL41: ;
    CPy_DECREF(cpy_r_progress_callback);
    CPy_DECREF_NO_IMM(cpy_r_r14);
    goto CPyL20;
CPyL42: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r13);
    CPy_DecRef(cpy_r_r14);
    goto CPyL32;
CPyL43: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r13);
    CPy_DecRef(cpy_r_r14);
    CPyTagged_DecRef(cpy_r_r25);
    CPyTagged_DecRef(cpy_r_r26);
    goto CPyL32;
CPyL44: ;
    CPy_DecRef(cpy_r_r13);
    goto CPyL32;
CPyL45: ;
    CPy_DecRef(cpy_r_r13);
    CPy_DecRef(cpy_r_r33);
    goto CPyL32;
CPyL46: ;
    CPy_DECREF(cpy_r_r36);
    CPy_DECREF(cpy_r_r37.f2);
    goto CPyL27;
CPyL47: ;
    CPy_DecRef(cpy_r_r13);
    CPy_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r36);
    goto CPyL32;
}
                
                PyObject *CPyPy_analysis___Analysis___compute_upper_bound_table(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    PyObject *obj_self = self;
                    static const char * const kwlist[] = {"pairs", "progress_callback", 0};
                    static CPyArg_Parser parser = {"|OO:compute_upper_bound_table", kwlist, 0};
                    PyObject *obj_pairs = NULL;
                    PyObject *obj_progress_callback = NULL;
                    if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_pairs, &obj_progress_callback)) {
                        return NULL;
                    }
                    PyObject *arg_self;
                    if (likely(Py_TYPE(obj_self) == CPyType_analysis___Analysis))
                        arg_self = obj_self;
                    else {
                        CPy_TypeError("tandem.analysis.Analysis", obj_self); 
                        goto fail;
                    }
                    PyObject *arg_pairs;
                    if (obj_pairs == NULL) {
                        arg_pairs = NULL;
                        goto __LL215;
                    }
                    if (PyList_Check(obj_pairs))
                        arg_pairs = obj_pairs;
                    else {
                        arg_pairs = NULL;
                    }
                    if (arg_pairs != NULL) goto __LL215;
                    if (obj_pairs == Py_None)
                        arg_pairs = obj_pairs;
                    else {
                        arg_pairs = NULL;
                    }
                    if (arg_pairs != NULL) goto __LL215;
                    CPy_TypeError("list or None", obj_pairs); 
                    goto fail;
__LL215: ;
                    PyObject *arg_progress_callback;
                    if (obj_progress_callback == NULL) {
                        arg_progress_callback = NULL;
                        goto __LL216;
                    }
                    arg_progress_callback = obj_progress_callback;
                    if (arg_progress_callback != NULL) goto __LL216;
                    if (obj_progress_callback == Py_None)
                        arg_progress_callback = obj_progress_callback;
                    else {
                        arg_progress_callback = NULL;
                    }
                    if (arg_progress_callback != NULL) goto __LL216;
                    CPy_TypeError("object or None", obj_progress_callback); 
                    goto fail;
__LL216: ;
                    PyObject *retval = CPyDef_analysis___Analysis___compute_upper_bound_table(arg_self, arg_pairs, arg_progress_callback);
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "compute_upper_bound_table", 110, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis___lower_bound_counting(CPyTagged cpy_r_n) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    double cpy_r_cumsum;
    CPyTagged cpy_r_r5;
    CPyTagged cpy_r_min_f;
    CPyTagged cpy_r_r6;
    CPyTagged cpy_r_k;
    int64_t cpy_r_r7;
    char cpy_r_r8;
    int64_t cpy_r_r9;
    char cpy_r_r10;
    char cpy_r_r11;
    char cpy_r_r12;
    CPyTagged cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject **cpy_r_r20;
    PyObject *cpy_r_r21;
    CPyTagged cpy_r_r22;
    double cpy_r_r23;
    char cpy_r_r24;
    double cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    int32_t cpy_r_r29;
    char cpy_r_r30;
    char cpy_r_r31;
    CPyTagged cpy_r_r32;
    int64_t cpy_r_r33;
    char cpy_r_r34;
    int64_t cpy_r_r35;
    char cpy_r_r36;
    char cpy_r_r37;
    char cpy_r_r38;
    double cpy_r_r39;
    char cpy_r_r40;
    double cpy_r_r41;
    PyObject *cpy_r_r42;
    double cpy_r_ratio;
    PyObject *cpy_r_r43;
    PyObject *cpy_r_r44;
    PyObject *cpy_r_r45;
    PyObject *cpy_r_r46;
    PyObject *cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject **cpy_r_r52;
    PyObject *cpy_r_r53;
    double cpy_r_r54;
    char cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject *cpy_r_r57;
    PyObject *cpy_r_r58;
    PyObject *cpy_r_r59;
    PyObject *cpy_r_r60;
    PyObject *cpy_r_r61;
    PyObject *cpy_r_r62;
    CPyTagged cpy_r_r63;
    PyObject *cpy_r_r64;
    PyObject *cpy_r_r65;
    PyObject *cpy_r_r66;
    PyObject *cpy_r_r67;
    PyObject *cpy_r_r68;
    PyObject *cpy_r_r69;
    PyObject *cpy_r_r70;
    PyObject *cpy_r_r71;
    PyObject *cpy_r_r72;
    PyObject *cpy_r_r73;
    cpy_r_r0 = CPyStatics[204]; /* 2 */
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r1 = CPyTagged_StealAsObject(cpy_r_n);
    cpy_r_r2 = CPyNumber_Power(cpy_r_r0, cpy_r_r1);
    CPy_DECREF(cpy_r_r1);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 148, CPyStatic_analysis___globals);
        goto CPyL35;
    }
    cpy_r_r3 = PyFloat_FromDouble(6.0);
    cpy_r_r4 = PyNumber_TrueDivide(cpy_r_r2, cpy_r_r3);
    CPy_DECREF(cpy_r_r2);
    CPy_DECREF(cpy_r_r3);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 148, CPyStatic_analysis___globals);
        goto CPyL35;
    }
    cpy_r_cumsum = 0.0;
    cpy_r_r5 = CPyTagged_Subtract(cpy_r_n, 2);
    cpy_r_min_f = cpy_r_r5;
    cpy_r_r6 = 0;
    CPyTagged_INCREF(cpy_r_r6);
    cpy_r_k = cpy_r_r6;
    CPyTagged_DECREF(cpy_r_k);
CPyL3: ;
    cpy_r_r7 = cpy_r_r6 & 1;
    cpy_r_r8 = cpy_r_r7 != 0;
    if (cpy_r_r8) goto CPyL5;
    cpy_r_r9 = cpy_r_n & 1;
    cpy_r_r10 = cpy_r_r9 != 0;
    if (!cpy_r_r10) goto CPyL6;
CPyL5: ;
    cpy_r_r11 = CPyTagged_IsLt_(cpy_r_r6, cpy_r_n);
    if (cpy_r_r11) {
        goto CPyL7;
    } else
        goto CPyL36;
CPyL6: ;
    cpy_r_r12 = (Py_ssize_t)cpy_r_r6 < (Py_ssize_t)cpy_r_n;
    if (!cpy_r_r12) goto CPyL36;
CPyL7: ;
    CPyTagged_INCREF(cpy_r_r6);
    cpy_r_k = cpy_r_r6;
    cpy_r_r13 = CPyTagged_Subtract(cpy_r_n, 2);
    cpy_r_r14 = CPyModule_math;
    cpy_r_r15 = CPyStatics[103]; /* 'comb' */
    cpy_r_r16 = CPyObject_GetAttr(cpy_r_r14, cpy_r_r15);
    if (unlikely(cpy_r_r16 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 152, CPyStatic_analysis___globals);
        goto CPyL37;
    }
    cpy_r_r17 = CPyTagged_StealAsObject(cpy_r_r13);
    CPyTagged_INCREF(cpy_r_k);
    cpy_r_r18 = CPyTagged_StealAsObject(cpy_r_k);
    PyObject *cpy_r_r19[2] = {cpy_r_r17, cpy_r_r18};
    cpy_r_r20 = (PyObject **)&cpy_r_r19;
    cpy_r_r21 = PyObject_Vectorcall(cpy_r_r16, cpy_r_r20, 2, 0);
    CPy_DECREF(cpy_r_r16);
    if (unlikely(cpy_r_r21 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 152, CPyStatic_analysis___globals);
        goto CPyL38;
    }
    CPy_DECREF(cpy_r_r17);
    CPy_DECREF(cpy_r_r18);
    if (likely(PyLong_Check(cpy_r_r21)))
        cpy_r_r22 = CPyTagged_FromObject(cpy_r_r21);
    else {
        CPy_TypeError("int", cpy_r_r21); cpy_r_r22 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r21);
    if (unlikely(cpy_r_r22 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 152, CPyStatic_analysis___globals);
        goto CPyL39;
    }
    cpy_r_r23 = CPyFloat_FromTagged(cpy_r_r22);
    CPyTagged_DECREF(cpy_r_r22);
    cpy_r_r24 = cpy_r_r23 == -113.0;
    if (unlikely(cpy_r_r24)) goto CPyL12;
CPyL11: ;
    cpy_r_r25 = cpy_r_cumsum + cpy_r_r23;
    cpy_r_cumsum = cpy_r_r25;
    cpy_r_r26 = PyFloat_FromDouble(cpy_r_cumsum);
    cpy_r_r27 = PyObject_RichCompare(cpy_r_r26, cpy_r_r4, 5);
    CPy_DECREF(cpy_r_r26);
    if (unlikely(cpy_r_r27 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 153, CPyStatic_analysis___globals);
        goto CPyL39;
    } else
        goto CPyL13;
CPyL12: ;
    cpy_r_r28 = PyErr_Occurred();
    if (unlikely(cpy_r_r28 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 152, CPyStatic_analysis___globals);
        goto CPyL39;
    } else
        goto CPyL11;
CPyL13: ;
    cpy_r_r29 = PyObject_IsTrue(cpy_r_r27);
    CPy_DECREF(cpy_r_r27);
    cpy_r_r30 = cpy_r_r29 >= 0;
    if (unlikely(!cpy_r_r30)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 153, CPyStatic_analysis___globals);
        goto CPyL39;
    }
    cpy_r_r31 = cpy_r_r29;
    if (cpy_r_r31) {
        goto CPyL40;
    } else
        goto CPyL41;
CPyL15: ;
    cpy_r_min_f = cpy_r_k;
    goto CPyL17;
CPyL16: ;
    cpy_r_r32 = CPyTagged_Add(cpy_r_r6, 2);
    CPyTagged_DECREF(cpy_r_r6);
    cpy_r_r6 = cpy_r_r32;
    goto CPyL3;
CPyL17: ;
    cpy_r_r33 = cpy_r_n & 1;
    cpy_r_r34 = cpy_r_r33 != 0;
    if (cpy_r_r34) goto CPyL19;
    cpy_r_r35 = 0 & 1;
    cpy_r_r36 = cpy_r_r35 != 0;
    if (!cpy_r_r36) goto CPyL20;
CPyL19: ;
    cpy_r_r37 = CPyTagged_IsLt_(0, cpy_r_n);
    if (cpy_r_r37) {
        goto CPyL21;
    } else
        goto CPyL24;
CPyL20: ;
    cpy_r_r38 = (Py_ssize_t)cpy_r_n > (Py_ssize_t)0;
    if (!cpy_r_r38) goto CPyL24;
CPyL21: ;
    cpy_r_r39 = CPyTagged_TrueDivide(cpy_r_min_f, cpy_r_n);
    cpy_r_r40 = cpy_r_r39 == -113.0;
    if (unlikely(cpy_r_r40)) goto CPyL23;
CPyL22: ;
    cpy_r_r41 = cpy_r_r39;
    goto CPyL25;
CPyL23: ;
    cpy_r_r42 = PyErr_Occurred();
    if (unlikely(cpy_r_r42 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 157, CPyStatic_analysis___globals);
        goto CPyL42;
    } else
        goto CPyL22;
CPyL24: ;
    cpy_r_r41 = 0.0;
CPyL25: ;
    cpy_r_ratio = cpy_r_r41;
    cpy_r_r43 = CPyStatics[30]; /* 'n' */
    cpy_r_r44 = CPyStatics[104]; /* 'lower_bound_f_n' */
    cpy_r_r45 = CPyStatics[105]; /* 'ratio' */
    cpy_r_r46 = CPyModule_builtins;
    cpy_r_r47 = CPyStatics[106]; /* 'round' */
    cpy_r_r48 = CPyObject_GetAttr(cpy_r_r46, cpy_r_r47);
    if (unlikely(cpy_r_r48 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 161, CPyStatic_analysis___globals);
        goto CPyL42;
    }
    cpy_r_r49 = PyFloat_FromDouble(cpy_r_ratio);
    cpy_r_r50 = CPyStatics[205]; /* 6 */
    PyObject *cpy_r_r51[2] = {cpy_r_r49, cpy_r_r50};
    cpy_r_r52 = (PyObject **)&cpy_r_r51;
    cpy_r_r53 = PyObject_Vectorcall(cpy_r_r48, cpy_r_r52, 2, 0);
    CPy_DECREF(cpy_r_r48);
    if (unlikely(cpy_r_r53 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 161, CPyStatic_analysis___globals);
        goto CPyL43;
    }
    CPy_DECREF(cpy_r_r49);
    cpy_r_r54 = PyFloat_AsDouble(cpy_r_r53);
    if (cpy_r_r54 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r53); cpy_r_r54 = -113.0;
    }
    CPy_DECREF(cpy_r_r53);
    cpy_r_r55 = cpy_r_r54 == -113.0;
    if (unlikely(cpy_r_r55)) goto CPyL29;
CPyL28: ;
    cpy_r_r56 = CPyStatics[107]; /* 'formula' */
    cpy_r_r57 = CPyStatics[108]; /* '2^' */
    cpy_r_r58 = CPyTagged_Str(cpy_r_n);
    if (unlikely(cpy_r_r58 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 162, CPyStatic_analysis___globals);
        goto CPyL42;
    } else
        goto CPyL30;
CPyL29: ;
    cpy_r_r59 = PyErr_Occurred();
    if (unlikely(cpy_r_r59 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 161, CPyStatic_analysis___globals);
        goto CPyL42;
    } else
        goto CPyL28;
CPyL30: ;
    cpy_r_r60 = CPyStatics[109]; /* ' <= 6 * Σ_{k=0}^{' */
    cpy_r_r61 = CPyTagged_Str(cpy_r_min_f);
    if (unlikely(cpy_r_r61 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 162, CPyStatic_analysis___globals);
        goto CPyL44;
    }
    cpy_r_r62 = CPyStatics[110]; /* '} C(' */
    cpy_r_r63 = CPyTagged_Subtract(cpy_r_n, 2);
    cpy_r_r64 = CPyTagged_Str(cpy_r_r63);
    CPyTagged_DECREF(cpy_r_r63);
    if (unlikely(cpy_r_r64 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 162, CPyStatic_analysis___globals);
        goto CPyL45;
    }
    cpy_r_r65 = CPyStatics[111]; /* ', k)' */
    cpy_r_r66 = CPyStr_Build(7, cpy_r_r57, cpy_r_r58, cpy_r_r60, cpy_r_r61, cpy_r_r62, cpy_r_r64, cpy_r_r65);
    CPy_DECREF(cpy_r_r58);
    CPy_DECREF(cpy_r_r61);
    CPy_DECREF(cpy_r_r64);
    if (unlikely(cpy_r_r66 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 162, CPyStatic_analysis___globals);
        goto CPyL42;
    }
    cpy_r_r67 = CPyStatics[112]; /* 'paper_asymptotic' */
    cpy_r_r68 = CPyStatics[113]; /* 'c_2 >= 0.045' */
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r69 = CPyTagged_StealAsObject(cpy_r_n);
    cpy_r_r70 = CPyTagged_StealAsObject(cpy_r_min_f);
    cpy_r_r71 = PyFloat_FromDouble(cpy_r_r54);
    cpy_r_r72 = CPyDict_Build(5, cpy_r_r43, cpy_r_r69, cpy_r_r44, cpy_r_r70, cpy_r_r45, cpy_r_r71, cpy_r_r56, cpy_r_r66, cpy_r_r67, cpy_r_r68);
    CPy_DECREF(cpy_r_r69);
    CPy_DECREF(cpy_r_r70);
    CPy_DECREF(cpy_r_r71);
    CPy_DECREF(cpy_r_r66);
    if (unlikely(cpy_r_r72 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 158, CPyStatic_analysis___globals);
        goto CPyL35;
    }
    return cpy_r_r72;
CPyL35: ;
    cpy_r_r73 = NULL;
    return cpy_r_r73;
CPyL36: ;
    CPy_DECREF(cpy_r_r4);
    CPyTagged_DECREF(cpy_r_r6);
    goto CPyL17;
CPyL37: ;
    CPy_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_min_f);
    CPyTagged_DecRef(cpy_r_r6);
    CPyTagged_DecRef(cpy_r_k);
    CPyTagged_DecRef(cpy_r_r13);
    goto CPyL35;
CPyL38: ;
    CPy_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_min_f);
    CPyTagged_DecRef(cpy_r_r6);
    CPyTagged_DecRef(cpy_r_k);
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    goto CPyL35;
CPyL39: ;
    CPy_DecRef(cpy_r_r4);
    CPyTagged_DecRef(cpy_r_min_f);
    CPyTagged_DecRef(cpy_r_r6);
    CPyTagged_DecRef(cpy_r_k);
    goto CPyL35;
CPyL40: ;
    CPy_DECREF(cpy_r_r4);
    CPyTagged_DECREF(cpy_r_min_f);
    CPyTagged_DECREF(cpy_r_r6);
    goto CPyL15;
CPyL41: ;
    CPyTagged_DECREF(cpy_r_k);
    goto CPyL16;
CPyL42: ;
    CPyTagged_DecRef(cpy_r_min_f);
    goto CPyL35;
CPyL43: ;
    CPyTagged_DecRef(cpy_r_min_f);
    CPy_DecRef(cpy_r_r49);
    goto CPyL35;
CPyL44: ;
    CPyTagged_DecRef(cpy_r_min_f);
    CPy_DecRef(cpy_r_r58);
    goto CPyL35;
CPyL45: ;
    CPyTagged_DecRef(cpy_r_min_f);
    CPy_DecRef(cpy_r_r58);
    CPy_DecRef(cpy_r_r61);
    goto CPyL35;
}
                
                PyObject *CPyPy_analysis___Analysis___lower_bound_counting(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    static const char * const kwlist[] = {"n", 0};
                    static CPyArg_Parser parser = {"O:lower_bound_counting", kwlist, 0};
                    PyObject *obj_n;
                    if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_n)) {
                        return NULL;
                    }
                    CPyTagged arg_n;
                    if (likely(PyLong_Check(obj_n)))
                        arg_n = CPyTagged_BorrowFromObject(obj_n);
                    else {
                        CPy_TypeError("int", obj_n); goto fail;
                    }
                    PyObject *retval = CPyDef_analysis___Analysis___lower_bound_counting(arg_n);
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "lower_bound_counting", 135, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis___lower_bound_table(PyObject *cpy_r_lengths) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject *cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    CPyPtr cpy_r_r11;
    CPyPtr cpy_r_r12;
    CPyPtr cpy_r_r13;
    CPyPtr cpy_r_r14;
    CPyPtr cpy_r_r15;
    CPyPtr cpy_r_r16;
    CPyPtr cpy_r_r17;
    CPyPtr cpy_r_r18;
    PyObject *cpy_r_r19;
    CPyPtr cpy_r_r20;
    int64_t cpy_r_r21;
    PyObject *cpy_r_r22;
    int64_t cpy_r_r23;
    CPyPtr cpy_r_r24;
    int64_t cpy_r_r25;
    char cpy_r_r26;
    CPyPtr cpy_r_r27;
    CPyPtr cpy_r_r28;
    int64_t cpy_r_r29;
    CPyPtr cpy_r_r30;
    PyObject *cpy_r_r31;
    CPyTagged cpy_r_r32;
    PyObject *cpy_r_r33;
    int64_t cpy_r_r34;
    PyObject *cpy_r_r35;
    if (cpy_r_lengths != NULL) goto CPyL15;
    cpy_r_r0 = Py_None;
    cpy_r_lengths = cpy_r_r0;
CPyL2: ;
    cpy_r_r1 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r2 = cpy_r_lengths == cpy_r_r1;
    if (cpy_r_r2) {
        goto CPyL16;
    } else
        goto CPyL5;
CPyL3: ;
    cpy_r_r3 = PyList_New(7);
    if (unlikely(cpy_r_r3 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_table", 170, CPyStatic_analysis___globals);
        goto CPyL14;
    }
    cpy_r_r4 = CPyStatics[206]; /* 10 */
    cpy_r_r5 = CPyStatics[207]; /* 20 */
    cpy_r_r6 = CPyStatics[208]; /* 50 */
    cpy_r_r7 = CPyStatics[209]; /* 100 */
    cpy_r_r8 = CPyStatics[210]; /* 200 */
    cpy_r_r9 = CPyStatics[211]; /* 500 */
    cpy_r_r10 = CPyStatics[212]; /* 1000 */
    cpy_r_r11 = (CPyPtr)((CPyPtr)cpy_r_r3 + offsetof(PyListObject, ob_item));
    cpy_r_r12 = *(CPyPtr *)cpy_r_r11;
    *(PyObject * *)cpy_r_r12 = cpy_r_r4;
    cpy_r_r13 = cpy_r_r12 + 8;
    *(PyObject * *)cpy_r_r13 = cpy_r_r5;
    cpy_r_r14 = cpy_r_r12 + 16;
    *(PyObject * *)cpy_r_r14 = cpy_r_r6;
    cpy_r_r15 = cpy_r_r12 + 24;
    *(PyObject * *)cpy_r_r15 = cpy_r_r7;
    cpy_r_r16 = cpy_r_r12 + 32;
    *(PyObject * *)cpy_r_r16 = cpy_r_r8;
    CPy_INCREF(cpy_r_r9);
    cpy_r_r17 = cpy_r_r12 + 40;
    *(PyObject * *)cpy_r_r17 = cpy_r_r9;
    CPy_INCREF(cpy_r_r10);
    cpy_r_r18 = cpy_r_r12 + 48;
    *(PyObject * *)cpy_r_r18 = cpy_r_r10;
    cpy_r_lengths = cpy_r_r3;
CPyL5: ;
    if (likely(cpy_r_lengths != Py_None))
        cpy_r_r19 = cpy_r_lengths;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "lower_bound_table", 171, CPyStatic_analysis___globals, "list", cpy_r_lengths);
        goto CPyL14;
    }
    cpy_r_r20 = (CPyPtr)((CPyPtr)cpy_r_r19 + offsetof(PyVarObject, ob_size));
    cpy_r_r21 = *(int64_t *)cpy_r_r20;
    cpy_r_r22 = PyList_New(cpy_r_r21);
    if (unlikely(cpy_r_r22 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_table", 171, CPyStatic_analysis___globals);
        goto CPyL17;
    }
    cpy_r_r23 = 0;
CPyL8: ;
    cpy_r_r24 = (CPyPtr)((CPyPtr)cpy_r_r19 + offsetof(PyVarObject, ob_size));
    cpy_r_r25 = *(int64_t *)cpy_r_r24;
    cpy_r_r26 = cpy_r_r23 < cpy_r_r25;
    if (!cpy_r_r26) goto CPyL18;
    cpy_r_r27 = (CPyPtr)((CPyPtr)cpy_r_r19 + offsetof(PyListObject, ob_item));
    cpy_r_r28 = *(CPyPtr *)cpy_r_r27;
    cpy_r_r29 = cpy_r_r23 * 8;
    cpy_r_r30 = cpy_r_r28 + cpy_r_r29;
    cpy_r_r31 = *(PyObject * *)cpy_r_r30;
    CPy_INCREF(cpy_r_r31);
    if (likely(PyLong_Check(cpy_r_r31)))
        cpy_r_r32 = CPyTagged_FromObject(cpy_r_r31);
    else {
        CPy_TypeError("int", cpy_r_r31); cpy_r_r32 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r31);
    if (unlikely(cpy_r_r32 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_table", 171, CPyStatic_analysis___globals);
        goto CPyL19;
    }
    cpy_r_r33 = CPyDef_analysis___Analysis___lower_bound_counting(cpy_r_r32);
    CPyTagged_DECREF(cpy_r_r32);
    if (unlikely(cpy_r_r33 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "lower_bound_table", 171, CPyStatic_analysis___globals);
        goto CPyL19;
    }
    CPyList_SetItemUnsafe(cpy_r_r22, cpy_r_r23, cpy_r_r33);
    cpy_r_r34 = cpy_r_r23 + 1;
    cpy_r_r23 = cpy_r_r34;
    goto CPyL8;
CPyL13: ;
    return cpy_r_r22;
CPyL14: ;
    cpy_r_r35 = NULL;
    return cpy_r_r35;
CPyL15: ;
    CPy_INCREF(cpy_r_lengths);
    goto CPyL2;
CPyL16: ;
    CPy_DECREF(cpy_r_lengths);
    goto CPyL3;
CPyL17: ;
    CPy_DecRef(cpy_r_r19);
    goto CPyL14;
CPyL18: ;
    CPy_DECREF_NO_IMM(cpy_r_r19);
    goto CPyL13;
CPyL19: ;
    CPy_DecRef(cpy_r_r19);
    CPy_DecRef(cpy_r_r22);
    goto CPyL14;
}
                
                PyObject *CPyPy_analysis___Analysis___lower_bound_table(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    static const char * const kwlist[] = {"lengths", 0};
                    static CPyArg_Parser parser = {"|O:lower_bound_table", kwlist, 0};
                    PyObject *obj_lengths = NULL;
                    if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_lengths)) {
                        return NULL;
                    }
                    PyObject *arg_lengths;
                    if (obj_lengths == NULL) {
                        arg_lengths = NULL;
                        goto __LL217;
                    }
                    if (PyList_Check(obj_lengths))
                        arg_lengths = obj_lengths;
                    else {
                        arg_lengths = NULL;
                    }
                    if (arg_lengths != NULL) goto __LL217;
                    if (obj_lengths == Py_None)
                        arg_lengths = obj_lengths;
                    else {
                        arg_lengths = NULL;
                    }
                    if (arg_lengths != NULL) goto __LL217;
                    CPy_TypeError("list or None", obj_lengths); 
                    goto fail;
__LL217: ;
                    PyObject *retval = CPyDef_analysis___Analysis___lower_bound_table(arg_lengths);
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "lower_bound_table", 167, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis___subadditivity_check(PyObject *cpy_r_self, CPyTagged cpy_r_max_n) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    CPyTagged cpy_r_r4;
    int64_t cpy_r_r5;
    PyObject *cpy_r_r6;
    tuple_T3CIO cpy_r_r7;
    CPyTagged cpy_r_r8;
    char cpy_r_r9;
    PyObject *cpy_r_r10;
    CPyTagged cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    CPyTagged cpy_r_r14;
    CPyTagged cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    int32_t cpy_r_r18;
    char cpy_r_r19;
    char cpy_r_r20;
    char cpy_r_r21;
    PyObject *cpy_r_r22;
    CPyTagged cpy_r_r23;
    CPyTagged cpy_r_r24;
    CPyTagged cpy_r_a;
    int64_t cpy_r_r25;
    char cpy_r_r26;
    int64_t cpy_r_r27;
    char cpy_r_r28;
    char cpy_r_r29;
    char cpy_r_r30;
    CPyTagged cpy_r_r31;
    CPyTagged cpy_r_r32;
    CPyTagged cpy_r_r33;
    CPyTagged cpy_r_b;
    int64_t cpy_r_r34;
    char cpy_r_r35;
    int64_t cpy_r_r36;
    char cpy_r_r37;
    char cpy_r_r38;
    char cpy_r_r39;
    CPyTagged cpy_r_r40;
    PyObject *cpy_r_r41;
    int32_t cpy_r_r42;
    char cpy_r_r43;
    char cpy_r_r44;
    PyObject *cpy_r_r45;
    PyObject *cpy_r_r46;
    CPyTagged cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject *cpy_r_r49;
    CPyTagged cpy_r_r50;
    PyObject *cpy_r_r51;
    PyObject *cpy_r_r52;
    CPyTagged cpy_r_r53;
    CPyTagged cpy_r_r54;
    int64_t cpy_r_r55;
    char cpy_r_r56;
    int64_t cpy_r_r57;
    char cpy_r_r58;
    char cpy_r_r59;
    char cpy_r_r60;
    char cpy_r_r61;
    PyObject *cpy_r_r62;
    PyObject *cpy_r_r63;
    CPyTagged cpy_r_r64;
    PyObject *cpy_r_r65;
    PyObject *cpy_r_r66;
    CPyTagged cpy_r_r67;
    PyObject *cpy_r_r68;
    PyObject *cpy_r_r69;
    CPyTagged cpy_r_r70;
    CPyTagged cpy_r_r71;
    tuple_T4IIII cpy_r_r72;
    PyObject *cpy_r_r73;
    int32_t cpy_r_r74;
    char cpy_r_r75;
    CPyTagged cpy_r_r76;
    CPyTagged cpy_r_r77;
    PyObject *cpy_r_r78;
    CPyTagged cpy_r_r79;
    int64_t cpy_r_r80;
    PyObject *cpy_r_r81;
    tuple_T3CIO cpy_r_r82;
    CPyTagged cpy_r_r83;
    char cpy_r_r84;
    PyObject *cpy_r_r85;
    CPyTagged cpy_r_r86;
    PyObject *cpy_r_r87;
    PyObject *cpy_r_r88;
    CPyTagged cpy_r_r89;
    double cpy_r_r90;
    char cpy_r_r91;
    PyObject *cpy_r_r92;
    PyObject *cpy_r_r93;
    int32_t cpy_r_r94;
    char cpy_r_r95;
    PyObject *cpy_r_r96;
    char cpy_r_r97;
    char cpy_r_r98;
    int64_t cpy_r_r99;
    CPyTagged cpy_r_r100;
    char cpy_r_r101;
    PyObject *cpy_r_r102;
    PyObject *cpy_r_r103;
    PyObject *cpy_r_r104;
    PyObject *cpy_r_r105;
    PyObject **cpy_r_r107;
    PyObject *cpy_r_r108;
    double cpy_r_r109;
    char cpy_r_r110;
    double cpy_r_r111;
    PyObject *cpy_r_r112;
    PyObject *cpy_r_r113;
    PyObject *cpy_r_r114;
    double cpy_r_r115;
    char cpy_r_r116;
    PyObject *cpy_r_r117;
    double cpy_r_inf_ratio;
    PyObject *cpy_r_r118;
    PyObject *cpy_r_r119;
    PyObject *cpy_r_r120;
    CPyPtr cpy_r_r121;
    int64_t cpy_r_r122;
    CPyTagged cpy_r_r123;
    char cpy_r_r124;
    PyObject *cpy_r_r125;
    PyObject *cpy_r_r126;
    PyObject *cpy_r_r127;
    CPyTagged cpy_r_r128;
    int64_t cpy_r_r129;
    PyObject *cpy_r_r130;
    tuple_T4CIOO cpy_r_r131;
    CPyTagged cpy_r_r132;
    char cpy_r_r133;
    PyObject *cpy_r_r134;
    PyObject *cpy_r_r135;
    CPyTagged cpy_r_r136;
    double cpy_r_r137;
    char cpy_r_r138;
    PyObject *cpy_r_r139;
    PyObject *cpy_r_r140;
    PyObject *cpy_r_r141;
    PyObject *cpy_r_r142;
    PyObject *cpy_r_r143;
    PyObject *cpy_r_r144;
    PyObject **cpy_r_r146;
    PyObject *cpy_r_r147;
    double cpy_r_r148;
    char cpy_r_r149;
    PyObject *cpy_r_r150;
    PyObject *cpy_r_r151;
    int32_t cpy_r_r152;
    char cpy_r_r153;
    PyObject *cpy_r_r154;
    char cpy_r_r155;
    char cpy_r_r156;
    PyObject *cpy_r_r157;
    PyObject *cpy_r_r158;
    PyObject *cpy_r_r159;
    PyObject *cpy_r_r160;
    PyObject *cpy_r_r161;
    PyObject *cpy_r_r162;
    PyObject **cpy_r_r164;
    PyObject *cpy_r_r165;
    double cpy_r_r166;
    char cpy_r_r167;
    PyObject *cpy_r_r168;
    PyObject *cpy_r_r169;
    PyObject *cpy_r_r170;
    PyObject *cpy_r_r171;
    PyObject *cpy_r_r172;
    PyObject *cpy_r_r173;
    PyObject *cpy_r_r174;
    PyObject **cpy_r_r176;
    PyObject *cpy_r_r177;
    double cpy_r_r178;
    char cpy_r_r179;
    PyObject *cpy_r_r180;
    PyObject *cpy_r_r181;
    PyObject *cpy_r_r182;
    PyObject *cpy_r_r183;
    PyObject *cpy_r_r184;
    PyObject *cpy_r_r185;
    cpy_r_r0 = ((tandem___analysis___AnalysisObject *)cpy_r_self)->_graph;
    CPy_INCREF_NO_IMM(cpy_r_r0);
    cpy_r_r1 = NULL;
    cpy_r_r2 = CPyDef_graph___DeduplicationGraph___explore_up_to(cpy_r_r0, cpy_r_max_n, cpy_r_r1);
    CPy_DECREF_NO_IMM(cpy_r_r0);
    if (unlikely(cpy_r_r2 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 187, CPyStatic_analysis___globals);
        goto CPyL88;
    }
    cpy_r_r3 = PyDict_New();
    if (unlikely(cpy_r_r3 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 188, CPyStatic_analysis___globals);
        goto CPyL89;
    }
    cpy_r_r4 = 0;
    cpy_r_r5 = PyDict_Size(cpy_r_r2);
    cpy_r_r6 = CPyDict_GetKeysIter(cpy_r_r2);
    if (unlikely(cpy_r_r6 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 188, CPyStatic_analysis___globals);
        goto CPyL90;
    }
CPyL3: ;
    cpy_r_r7 = CPyDict_NextKey(cpy_r_r6, cpy_r_r4);
    cpy_r_r8 = cpy_r_r7.f1;
    cpy_r_r4 = cpy_r_r8;
    cpy_r_r9 = cpy_r_r7.f0;
    if (!cpy_r_r9) goto CPyL91;
    cpy_r_r10 = cpy_r_r7.f2;
    CPy_INCREF(cpy_r_r10);
    CPy_DECREF(cpy_r_r7.f2);
    if (likely(PyLong_Check(cpy_r_r10)))
        cpy_r_r11 = CPyTagged_FromObject(cpy_r_r10);
    else {
        CPy_TypeError("int", cpy_r_r10); cpy_r_r11 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r10);
    if (unlikely(cpy_r_r11 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 188, CPyStatic_analysis___globals);
        goto CPyL92;
    }
    CPyTagged_INCREF(cpy_r_r11);
    cpy_r_r12 = CPyTagged_StealAsObject(cpy_r_r11);
    cpy_r_r13 = CPyDict_GetItem(cpy_r_r2, cpy_r_r12);
    CPy_DECREF(cpy_r_r12);
    if (unlikely(cpy_r_r13 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 188, CPyStatic_analysis___globals);
        goto CPyL93;
    }
    if (likely(PyLong_Check(cpy_r_r13)))
        cpy_r_r14 = CPyTagged_FromObject(cpy_r_r13);
    else {
        CPy_TypeError("int", cpy_r_r13); cpy_r_r14 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r13);
    if (unlikely(cpy_r_r14 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 188, CPyStatic_analysis___globals);
        goto CPyL93;
    }
    cpy_r_r15 = CPyTagged_Add(cpy_r_r14, 4);
    CPyTagged_DECREF(cpy_r_r14);
    cpy_r_r16 = CPyTagged_StealAsObject(cpy_r_r11);
    cpy_r_r17 = CPyTagged_StealAsObject(cpy_r_r15);
    cpy_r_r18 = PyDict_SetItem(cpy_r_r3, cpy_r_r16, cpy_r_r17);
    CPy_DECREF(cpy_r_r16);
    CPy_DECREF(cpy_r_r17);
    cpy_r_r19 = cpy_r_r18 >= 0;
    if (unlikely(!cpy_r_r19)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 188, CPyStatic_analysis___globals);
        goto CPyL92;
    }
    cpy_r_r20 = CPyDict_CheckSize(cpy_r_r2, cpy_r_r5);
    if (unlikely(!cpy_r_r20)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 188, CPyStatic_analysis___globals);
        goto CPyL92;
    } else
        goto CPyL3;
CPyL9: ;
    cpy_r_r21 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r21)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 188, CPyStatic_analysis___globals);
        goto CPyL90;
    }
    cpy_r_r22 = PyList_New(0);
    if (unlikely(cpy_r_r22 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 190, CPyStatic_analysis___globals);
        goto CPyL94;
    }
    cpy_r_r23 = CPyTagged_Add(cpy_r_max_n, 2);
    cpy_r_r24 = 2;
    CPyTagged_INCREF(cpy_r_r24);
    cpy_r_a = cpy_r_r24;
    CPyTagged_DECREF(cpy_r_a);
CPyL12: ;
    cpy_r_r25 = cpy_r_r24 & 1;
    cpy_r_r26 = cpy_r_r25 != 0;
    if (cpy_r_r26) goto CPyL14;
    cpy_r_r27 = cpy_r_r23 & 1;
    cpy_r_r28 = cpy_r_r27 != 0;
    if (!cpy_r_r28) goto CPyL15;
CPyL14: ;
    cpy_r_r29 = CPyTagged_IsLt_(cpy_r_r24, cpy_r_r23);
    if (cpy_r_r29) {
        goto CPyL16;
    } else
        goto CPyL95;
CPyL15: ;
    cpy_r_r30 = (Py_ssize_t)cpy_r_r24 < (Py_ssize_t)cpy_r_r23;
    if (!cpy_r_r30) goto CPyL95;
CPyL16: ;
    CPyTagged_INCREF(cpy_r_r24);
    cpy_r_a = cpy_r_r24;
    cpy_r_r31 = CPyTagged_Add(cpy_r_max_n, 2);
    cpy_r_r32 = CPyTagged_Subtract(cpy_r_r31, cpy_r_a);
    CPyTagged_DECREF(cpy_r_r31);
    cpy_r_r33 = 2;
    CPyTagged_INCREF(cpy_r_r33);
    cpy_r_b = cpy_r_r33;
    CPyTagged_DECREF(cpy_r_b);
CPyL17: ;
    cpy_r_r34 = cpy_r_r33 & 1;
    cpy_r_r35 = cpy_r_r34 != 0;
    if (cpy_r_r35) goto CPyL19;
    cpy_r_r36 = cpy_r_r32 & 1;
    cpy_r_r37 = cpy_r_r36 != 0;
    if (!cpy_r_r37) goto CPyL20;
CPyL19: ;
    cpy_r_r38 = CPyTagged_IsLt_(cpy_r_r33, cpy_r_r32);
    if (cpy_r_r38) {
        goto CPyL21;
    } else
        goto CPyL96;
CPyL20: ;
    cpy_r_r39 = (Py_ssize_t)cpy_r_r33 < (Py_ssize_t)cpy_r_r32;
    if (!cpy_r_r39) goto CPyL96;
CPyL21: ;
    CPyTagged_INCREF(cpy_r_r33);
    cpy_r_b = cpy_r_r33;
    cpy_r_r40 = CPyTagged_Add(cpy_r_a, cpy_r_b);
    CPyTagged_INCREF(cpy_r_r40);
    cpy_r_r41 = CPyTagged_StealAsObject(cpy_r_r40);
    cpy_r_r42 = PyDict_Contains(cpy_r_r3, cpy_r_r41);
    CPy_DECREF(cpy_r_r41);
    cpy_r_r43 = cpy_r_r42 >= 0;
    if (unlikely(!cpy_r_r43)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 194, CPyStatic_analysis___globals);
        goto CPyL97;
    }
    cpy_r_r44 = cpy_r_r42;
    if (!cpy_r_r44) goto CPyL98;
    CPyTagged_INCREF(cpy_r_r40);
    cpy_r_r45 = CPyTagged_StealAsObject(cpy_r_r40);
    cpy_r_r46 = CPyDict_GetItem(cpy_r_r3, cpy_r_r45);
    CPy_DECREF(cpy_r_r45);
    if (unlikely(cpy_r_r46 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 194, CPyStatic_analysis___globals);
        goto CPyL97;
    }
    if (likely(PyLong_Check(cpy_r_r46)))
        cpy_r_r47 = CPyTagged_FromObject(cpy_r_r46);
    else {
        CPy_TypeError("int", cpy_r_r46); cpy_r_r47 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r46);
    if (unlikely(cpy_r_r47 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 194, CPyStatic_analysis___globals);
        goto CPyL97;
    }
    CPyTagged_INCREF(cpy_r_a);
    cpy_r_r48 = CPyTagged_StealAsObject(cpy_r_a);
    cpy_r_r49 = CPyDict_GetItem(cpy_r_r3, cpy_r_r48);
    CPy_DECREF(cpy_r_r48);
    if (unlikely(cpy_r_r49 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 194, CPyStatic_analysis___globals);
        goto CPyL99;
    }
    if (likely(PyLong_Check(cpy_r_r49)))
        cpy_r_r50 = CPyTagged_FromObject(cpy_r_r49);
    else {
        CPy_TypeError("int", cpy_r_r49); cpy_r_r50 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r49);
    if (unlikely(cpy_r_r50 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 194, CPyStatic_analysis___globals);
        goto CPyL99;
    }
    CPyTagged_INCREF(cpy_r_b);
    cpy_r_r51 = CPyTagged_StealAsObject(cpy_r_b);
    cpy_r_r52 = CPyDict_GetItem(cpy_r_r3, cpy_r_r51);
    CPy_DECREF(cpy_r_r51);
    if (unlikely(cpy_r_r52 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 194, CPyStatic_analysis___globals);
        goto CPyL100;
    }
    if (likely(PyLong_Check(cpy_r_r52)))
        cpy_r_r53 = CPyTagged_FromObject(cpy_r_r52);
    else {
        CPy_TypeError("int", cpy_r_r52); cpy_r_r53 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r52);
    if (unlikely(cpy_r_r53 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 194, CPyStatic_analysis___globals);
        goto CPyL100;
    }
    cpy_r_r54 = CPyTagged_Add(cpy_r_r50, cpy_r_r53);
    CPyTagged_DECREF(cpy_r_r50);
    CPyTagged_DECREF(cpy_r_r53);
    cpy_r_r55 = cpy_r_r47 & 1;
    cpy_r_r56 = cpy_r_r55 != 0;
    if (cpy_r_r56) goto CPyL31;
    cpy_r_r57 = cpy_r_r54 & 1;
    cpy_r_r58 = cpy_r_r57 != 0;
    if (!cpy_r_r58) goto CPyL32;
CPyL31: ;
    cpy_r_r59 = CPyTagged_IsLt_(cpy_r_r54, cpy_r_r47);
    cpy_r_r60 = cpy_r_r59;
    goto CPyL33;
CPyL32: ;
    cpy_r_r61 = (Py_ssize_t)cpy_r_r47 > (Py_ssize_t)cpy_r_r54;
    cpy_r_r60 = cpy_r_r61;
CPyL33: ;
    CPyTagged_DECREF(cpy_r_r47);
    CPyTagged_DECREF(cpy_r_r54);
    if (!cpy_r_r60) goto CPyL98;
    cpy_r_r62 = CPyTagged_StealAsObject(cpy_r_r40);
    cpy_r_r63 = CPyDict_GetItem(cpy_r_r3, cpy_r_r62);
    CPy_DECREF(cpy_r_r62);
    if (unlikely(cpy_r_r63 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 195, CPyStatic_analysis___globals);
        goto CPyL101;
    }
    if (likely(PyLong_Check(cpy_r_r63)))
        cpy_r_r64 = CPyTagged_FromObject(cpy_r_r63);
    else {
        CPy_TypeError("int", cpy_r_r63); cpy_r_r64 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r63);
    if (unlikely(cpy_r_r64 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 195, CPyStatic_analysis___globals);
        goto CPyL101;
    }
    CPyTagged_INCREF(cpy_r_a);
    cpy_r_r65 = CPyTagged_StealAsObject(cpy_r_a);
    cpy_r_r66 = CPyDict_GetItem(cpy_r_r3, cpy_r_r65);
    CPy_DECREF(cpy_r_r65);
    if (unlikely(cpy_r_r66 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 195, CPyStatic_analysis___globals);
        goto CPyL102;
    }
    if (likely(PyLong_Check(cpy_r_r66)))
        cpy_r_r67 = CPyTagged_FromObject(cpy_r_r66);
    else {
        CPy_TypeError("int", cpy_r_r66); cpy_r_r67 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r66);
    if (unlikely(cpy_r_r67 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 195, CPyStatic_analysis___globals);
        goto CPyL102;
    }
    CPyTagged_INCREF(cpy_r_b);
    cpy_r_r68 = CPyTagged_StealAsObject(cpy_r_b);
    cpy_r_r69 = CPyDict_GetItem(cpy_r_r3, cpy_r_r68);
    CPy_DECREF(cpy_r_r68);
    if (unlikely(cpy_r_r69 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 195, CPyStatic_analysis___globals);
        goto CPyL103;
    }
    if (likely(PyLong_Check(cpy_r_r69)))
        cpy_r_r70 = CPyTagged_FromObject(cpy_r_r69);
    else {
        CPy_TypeError("int", cpy_r_r69); cpy_r_r70 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r69);
    if (unlikely(cpy_r_r70 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 195, CPyStatic_analysis___globals);
        goto CPyL103;
    }
    cpy_r_r71 = CPyTagged_Add(cpy_r_r67, cpy_r_r70);
    CPyTagged_DECREF(cpy_r_r67);
    CPyTagged_DECREF(cpy_r_r70);
    CPyTagged_INCREF(cpy_r_a);
    cpy_r_r72.f0 = cpy_r_a;
    cpy_r_r72.f1 = cpy_r_b;
    cpy_r_r72.f2 = cpy_r_r64;
    cpy_r_r72.f3 = cpy_r_r71;
    cpy_r_r73 = PyTuple_New(4);
    if (unlikely(cpy_r_r73 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp218 = CPyTagged_StealAsObject(cpy_r_r72.f0);
    PyTuple_SET_ITEM(cpy_r_r73, 0, __tmp218);
    PyObject *__tmp219 = CPyTagged_StealAsObject(cpy_r_r72.f1);
    PyTuple_SET_ITEM(cpy_r_r73, 1, __tmp219);
    PyObject *__tmp220 = CPyTagged_StealAsObject(cpy_r_r72.f2);
    PyTuple_SET_ITEM(cpy_r_r73, 2, __tmp220);
    PyObject *__tmp221 = CPyTagged_StealAsObject(cpy_r_r72.f3);
    PyTuple_SET_ITEM(cpy_r_r73, 3, __tmp221);
    cpy_r_r74 = PyList_Append(cpy_r_r22, cpy_r_r73);
    CPy_DECREF(cpy_r_r73);
    cpy_r_r75 = cpy_r_r74 >= 0;
    if (unlikely(!cpy_r_r75)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 195, CPyStatic_analysis___globals);
        goto CPyL104;
    }
CPyL41: ;
    cpy_r_r76 = CPyTagged_Add(cpy_r_r33, 2);
    CPyTagged_DECREF(cpy_r_r33);
    cpy_r_r33 = cpy_r_r76;
    goto CPyL17;
CPyL42: ;
    cpy_r_r77 = CPyTagged_Add(cpy_r_r24, 2);
    CPyTagged_DECREF(cpy_r_r24);
    cpy_r_r24 = cpy_r_r77;
    goto CPyL12;
CPyL43: ;
    cpy_r_r78 = PyDict_New();
    if (unlikely(cpy_r_r78 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 197, CPyStatic_analysis___globals);
        goto CPyL105;
    }
    cpy_r_r79 = 0;
    cpy_r_r80 = PyDict_Size(cpy_r_r3);
    cpy_r_r81 = CPyDict_GetKeysIter(cpy_r_r3);
    if (unlikely(cpy_r_r81 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 197, CPyStatic_analysis___globals);
        goto CPyL106;
    }
CPyL45: ;
    cpy_r_r82 = CPyDict_NextKey(cpy_r_r81, cpy_r_r79);
    cpy_r_r83 = cpy_r_r82.f1;
    cpy_r_r79 = cpy_r_r83;
    cpy_r_r84 = cpy_r_r82.f0;
    if (!cpy_r_r84) goto CPyL107;
    cpy_r_r85 = cpy_r_r82.f2;
    CPy_INCREF(cpy_r_r85);
    CPy_DECREF(cpy_r_r82.f2);
    if (likely(PyLong_Check(cpy_r_r85)))
        cpy_r_r86 = CPyTagged_FromObject(cpy_r_r85);
    else {
        CPy_TypeError("int", cpy_r_r85); cpy_r_r86 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r85);
    if (unlikely(cpy_r_r86 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 197, CPyStatic_analysis___globals);
        goto CPyL108;
    }
    CPyTagged_INCREF(cpy_r_r86);
    cpy_r_r87 = CPyTagged_StealAsObject(cpy_r_r86);
    cpy_r_r88 = CPyDict_GetItem(cpy_r_r3, cpy_r_r87);
    CPy_DECREF(cpy_r_r87);
    if (unlikely(cpy_r_r88 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 197, CPyStatic_analysis___globals);
        goto CPyL109;
    }
    if (likely(PyLong_Check(cpy_r_r88)))
        cpy_r_r89 = CPyTagged_FromObject(cpy_r_r88);
    else {
        CPy_TypeError("int", cpy_r_r88); cpy_r_r89 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r88);
    if (unlikely(cpy_r_r89 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 197, CPyStatic_analysis___globals);
        goto CPyL109;
    }
    cpy_r_r90 = CPyTagged_TrueDivide(cpy_r_r89, cpy_r_r86);
    CPyTagged_DECREF(cpy_r_r89);
    cpy_r_r91 = cpy_r_r90 == -113.0;
    if (unlikely(cpy_r_r91)) goto CPyL51;
CPyL50: ;
    cpy_r_r92 = CPyTagged_StealAsObject(cpy_r_r86);
    cpy_r_r93 = PyFloat_FromDouble(cpy_r_r90);
    cpy_r_r94 = PyDict_SetItem(cpy_r_r78, cpy_r_r92, cpy_r_r93);
    CPy_DECREF(cpy_r_r92);
    CPy_DECREF(cpy_r_r93);
    cpy_r_r95 = cpy_r_r94 >= 0;
    if (unlikely(!cpy_r_r95)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 197, CPyStatic_analysis___globals);
        goto CPyL108;
    } else
        goto CPyL52;
CPyL51: ;
    cpy_r_r96 = PyErr_Occurred();
    if (unlikely(cpy_r_r96 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 197, CPyStatic_analysis___globals);
        goto CPyL109;
    } else
        goto CPyL50;
CPyL52: ;
    cpy_r_r97 = CPyDict_CheckSize(cpy_r_r3, cpy_r_r80);
    if (unlikely(!cpy_r_r97)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 197, CPyStatic_analysis___globals);
        goto CPyL108;
    } else
        goto CPyL45;
CPyL53: ;
    cpy_r_r98 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r98)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 197, CPyStatic_analysis___globals);
        goto CPyL106;
    }
    cpy_r_r99 = PyDict_Size(cpy_r_r78);
    cpy_r_r100 = cpy_r_r99 << 1;
    cpy_r_r101 = cpy_r_r100 != 0;
    if (!cpy_r_r101) goto CPyL61;
    cpy_r_r102 = CPyDict_ValuesView(cpy_r_r78);
    if (unlikely(cpy_r_r102 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 198, CPyStatic_analysis___globals);
        goto CPyL110;
    }
    cpy_r_r103 = CPyModule_builtins;
    cpy_r_r104 = CPyStatics[64]; /* 'min' */
    cpy_r_r105 = CPyObject_GetAttr(cpy_r_r103, cpy_r_r104);
    if (unlikely(cpy_r_r105 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 198, CPyStatic_analysis___globals);
        goto CPyL111;
    }
    PyObject *cpy_r_r106[1] = {cpy_r_r102};
    cpy_r_r107 = (PyObject **)&cpy_r_r106;
    cpy_r_r108 = PyObject_Vectorcall(cpy_r_r105, cpy_r_r107, 1, 0);
    CPy_DECREF(cpy_r_r105);
    if (unlikely(cpy_r_r108 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 198, CPyStatic_analysis___globals);
        goto CPyL111;
    }
    CPy_DECREF(cpy_r_r102);
    cpy_r_r109 = PyFloat_AsDouble(cpy_r_r108);
    if (cpy_r_r109 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r108); cpy_r_r109 = -113.0;
    }
    CPy_DECREF(cpy_r_r108);
    cpy_r_r110 = cpy_r_r109 == -113.0;
    if (unlikely(cpy_r_r110)) goto CPyL60;
CPyL59: ;
    cpy_r_r111 = cpy_r_r109;
    goto CPyL65;
CPyL60: ;
    cpy_r_r112 = PyErr_Occurred();
    if (unlikely(cpy_r_r112 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 198, CPyStatic_analysis___globals);
        goto CPyL110;
    } else
        goto CPyL59;
CPyL61: ;
    cpy_r_r113 = CPyStatics[95]; /* 'inf' */
    cpy_r_r114 = PyFloat_FromString(cpy_r_r113);
    if (unlikely(cpy_r_r114 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 198, CPyStatic_analysis___globals);
        goto CPyL110;
    }
    cpy_r_r115 = PyFloat_AsDouble(cpy_r_r114);
    if (cpy_r_r115 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r114); cpy_r_r115 = -113.0;
    }
    CPy_DECREF(cpy_r_r114);
    cpy_r_r116 = cpy_r_r115 == -113.0;
    if (unlikely(cpy_r_r116)) goto CPyL64;
CPyL63: ;
    cpy_r_r111 = cpy_r_r115;
    goto CPyL65;
CPyL64: ;
    cpy_r_r117 = PyErr_Occurred();
    if (unlikely(cpy_r_r117 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 198, CPyStatic_analysis___globals);
        goto CPyL110;
    } else
        goto CPyL63;
CPyL65: ;
    cpy_r_inf_ratio = cpy_r_r111;
    cpy_r_r118 = CPyStatics[114]; /* 'f_table' */
    cpy_r_r119 = CPyStatics[115]; /* 'g_table' */
    cpy_r_r120 = CPyStatics[116]; /* 'subadditive' */
    cpy_r_r121 = (CPyPtr)((CPyPtr)cpy_r_r22 + offsetof(PyVarObject, ob_size));
    cpy_r_r122 = *(int64_t *)cpy_r_r121;
    cpy_r_r123 = cpy_r_r122 << 1;
    cpy_r_r124 = cpy_r_r123 == 0;
    cpy_r_r125 = CPyStatics[117]; /* 'violations' */
    cpy_r_r126 = CPyStatics[118]; /* 'g_ratios' */
    cpy_r_r127 = PyDict_New();
    if (unlikely(cpy_r_r127 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 205, CPyStatic_analysis___globals);
        goto CPyL110;
    }
    cpy_r_r128 = 0;
    cpy_r_r129 = PyDict_Size(cpy_r_r78);
    cpy_r_r130 = CPyDict_GetItemsIter(cpy_r_r78);
    if (unlikely(cpy_r_r130 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 205, CPyStatic_analysis___globals);
        goto CPyL112;
    }
CPyL67: ;
    cpy_r_r131 = CPyDict_NextItem(cpy_r_r130, cpy_r_r128);
    cpy_r_r132 = cpy_r_r131.f1;
    cpy_r_r128 = cpy_r_r132;
    cpy_r_r133 = cpy_r_r131.f0;
    if (!cpy_r_r133) goto CPyL113;
    cpy_r_r134 = cpy_r_r131.f2;
    CPy_INCREF(cpy_r_r134);
    cpy_r_r135 = cpy_r_r131.f3;
    CPy_INCREF(cpy_r_r135);
    CPy_DECREF(cpy_r_r131.f2);
    CPy_DECREF(cpy_r_r131.f3);
    if (likely(PyLong_Check(cpy_r_r134)))
        cpy_r_r136 = CPyTagged_FromObject(cpy_r_r134);
    else {
        CPy_TypeError("int", cpy_r_r134); cpy_r_r136 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r134);
    if (unlikely(cpy_r_r136 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 205, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r137 = PyFloat_AsDouble(cpy_r_r135);
    if (cpy_r_r137 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r135); cpy_r_r137 = -113.0;
    }
    CPy_DECREF(cpy_r_r135);
    cpy_r_r138 = cpy_r_r137 == -113.0;
    if (unlikely(cpy_r_r138)) goto CPyL71;
CPyL70: ;
    cpy_r_r139 = CPyModule_builtins;
    cpy_r_r140 = CPyStatics[106]; /* 'round' */
    cpy_r_r141 = CPyObject_GetAttr(cpy_r_r139, cpy_r_r140);
    if (unlikely(cpy_r_r141 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 205, CPyStatic_analysis___globals);
        goto CPyL115;
    } else
        goto CPyL72;
CPyL71: ;
    cpy_r_r142 = PyErr_Occurred();
    if (unlikely(cpy_r_r142 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 205, CPyStatic_analysis___globals);
        goto CPyL116;
    } else
        goto CPyL70;
CPyL72: ;
    cpy_r_r143 = PyFloat_FromDouble(cpy_r_r137);
    cpy_r_r144 = CPyStatics[205]; /* 6 */
    PyObject *cpy_r_r145[2] = {cpy_r_r143, cpy_r_r144};
    cpy_r_r146 = (PyObject **)&cpy_r_r145;
    cpy_r_r147 = PyObject_Vectorcall(cpy_r_r141, cpy_r_r146, 2, 0);
    CPy_DECREF(cpy_r_r141);
    if (unlikely(cpy_r_r147 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 205, CPyStatic_analysis___globals);
        goto CPyL117;
    }
    CPy_DECREF(cpy_r_r143);
    cpy_r_r148 = PyFloat_AsDouble(cpy_r_r147);
    if (cpy_r_r148 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r147); cpy_r_r148 = -113.0;
    }
    CPy_DECREF(cpy_r_r147);
    cpy_r_r149 = cpy_r_r148 == -113.0;
    if (unlikely(cpy_r_r149)) goto CPyL75;
CPyL74: ;
    cpy_r_r150 = CPyTagged_StealAsObject(cpy_r_r136);
    cpy_r_r151 = PyFloat_FromDouble(cpy_r_r148);
    cpy_r_r152 = PyDict_SetItem(cpy_r_r127, cpy_r_r150, cpy_r_r151);
    CPy_DECREF(cpy_r_r150);
    CPy_DECREF(cpy_r_r151);
    cpy_r_r153 = cpy_r_r152 >= 0;
    if (unlikely(!cpy_r_r153)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 205, CPyStatic_analysis___globals);
        goto CPyL118;
    } else
        goto CPyL76;
CPyL75: ;
    cpy_r_r154 = PyErr_Occurred();
    if (unlikely(cpy_r_r154 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 205, CPyStatic_analysis___globals);
        goto CPyL115;
    } else
        goto CPyL74;
CPyL76: ;
    cpy_r_r155 = CPyDict_CheckSize(cpy_r_r78, cpy_r_r129);
    if (unlikely(!cpy_r_r155)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 205, CPyStatic_analysis___globals);
        goto CPyL118;
    } else
        goto CPyL67;
CPyL77: ;
    cpy_r_r156 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r156)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 205, CPyStatic_analysis___globals);
        goto CPyL119;
    }
    cpy_r_r157 = CPyStatics[119]; /* 'infimum_g_over_n' */
    cpy_r_r158 = CPyModule_builtins;
    cpy_r_r159 = CPyStatics[106]; /* 'round' */
    cpy_r_r160 = CPyObject_GetAttr(cpy_r_r158, cpy_r_r159);
    if (unlikely(cpy_r_r160 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 206, CPyStatic_analysis___globals);
        goto CPyL119;
    }
    cpy_r_r161 = PyFloat_FromDouble(cpy_r_inf_ratio);
    cpy_r_r162 = CPyStatics[205]; /* 6 */
    PyObject *cpy_r_r163[2] = {cpy_r_r161, cpy_r_r162};
    cpy_r_r164 = (PyObject **)&cpy_r_r163;
    cpy_r_r165 = PyObject_Vectorcall(cpy_r_r160, cpy_r_r164, 2, 0);
    CPy_DECREF(cpy_r_r160);
    if (unlikely(cpy_r_r165 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 206, CPyStatic_analysis___globals);
        goto CPyL120;
    }
    CPy_DECREF(cpy_r_r161);
    cpy_r_r166 = PyFloat_AsDouble(cpy_r_r165);
    if (cpy_r_r166 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r165); cpy_r_r166 = -113.0;
    }
    CPy_DECREF(cpy_r_r165);
    cpy_r_r167 = cpy_r_r166 == -113.0;
    if (unlikely(cpy_r_r167)) goto CPyL82;
CPyL81: ;
    cpy_r_r168 = CPyStatics[120]; /* 'estimated_constant' */
    cpy_r_r169 = CPyModule_builtins;
    cpy_r_r170 = CPyStatics[106]; /* 'round' */
    cpy_r_r171 = CPyObject_GetAttr(cpy_r_r169, cpy_r_r170);
    if (unlikely(cpy_r_r171 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 207, CPyStatic_analysis___globals);
        goto CPyL119;
    } else
        goto CPyL83;
CPyL82: ;
    cpy_r_r172 = PyErr_Occurred();
    if (unlikely(cpy_r_r172 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 206, CPyStatic_analysis___globals);
        goto CPyL119;
    } else
        goto CPyL81;
CPyL83: ;
    cpy_r_r173 = PyFloat_FromDouble(cpy_r_inf_ratio);
    cpy_r_r174 = CPyStatics[205]; /* 6 */
    PyObject *cpy_r_r175[2] = {cpy_r_r173, cpy_r_r174};
    cpy_r_r176 = (PyObject **)&cpy_r_r175;
    cpy_r_r177 = PyObject_Vectorcall(cpy_r_r171, cpy_r_r176, 2, 0);
    CPy_DECREF(cpy_r_r171);
    if (unlikely(cpy_r_r177 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 207, CPyStatic_analysis___globals);
        goto CPyL121;
    }
    CPy_DECREF(cpy_r_r173);
    cpy_r_r178 = PyFloat_AsDouble(cpy_r_r177);
    if (cpy_r_r178 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r177); cpy_r_r178 = -113.0;
    }
    CPy_DECREF(cpy_r_r177);
    cpy_r_r179 = cpy_r_r178 == -113.0;
    if (unlikely(cpy_r_r179)) goto CPyL86;
CPyL85: ;
    cpy_r_r180 = cpy_r_r124 ? Py_True : Py_False;
    cpy_r_r181 = PyFloat_FromDouble(cpy_r_r166);
    cpy_r_r182 = PyFloat_FromDouble(cpy_r_r178);
    cpy_r_r183 = CPyDict_Build(7, cpy_r_r118, cpy_r_r2, cpy_r_r119, cpy_r_r3, cpy_r_r120, cpy_r_r180, cpy_r_r125, cpy_r_r22, cpy_r_r126, cpy_r_r127, cpy_r_r157, cpy_r_r181, cpy_r_r168, cpy_r_r182);
    CPy_DECREF(cpy_r_r2);
    CPy_DECREF(cpy_r_r3);
    CPy_DECREF_NO_IMM(cpy_r_r22);
    CPy_DECREF(cpy_r_r127);
    CPy_DECREF(cpy_r_r181);
    CPy_DECREF(cpy_r_r182);
    if (unlikely(cpy_r_r183 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 200, CPyStatic_analysis___globals);
        goto CPyL88;
    } else
        goto CPyL87;
CPyL86: ;
    cpy_r_r184 = PyErr_Occurred();
    if (unlikely(cpy_r_r184 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 207, CPyStatic_analysis___globals);
        goto CPyL119;
    } else
        goto CPyL85;
CPyL87: ;
    return cpy_r_r183;
CPyL88: ;
    cpy_r_r185 = NULL;
    return cpy_r_r185;
CPyL89: ;
    CPy_DecRef(cpy_r_r2);
    goto CPyL88;
CPyL90: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    goto CPyL88;
CPyL91: ;
    CPy_DECREF(cpy_r_r6);
    CPy_DECREF(cpy_r_r7.f2);
    goto CPyL9;
CPyL92: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r6);
    goto CPyL88;
CPyL93: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r6);
    CPyTagged_DecRef(cpy_r_r11);
    goto CPyL88;
CPyL94: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    goto CPyL88;
CPyL95: ;
    CPyTagged_DECREF(cpy_r_r23);
    CPyTagged_DECREF(cpy_r_r24);
    goto CPyL43;
CPyL96: ;
    CPyTagged_DECREF(cpy_r_a);
    CPyTagged_DECREF(cpy_r_r32);
    CPyTagged_DECREF(cpy_r_r33);
    goto CPyL42;
CPyL97: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_r24);
    CPyTagged_DecRef(cpy_r_a);
    CPyTagged_DecRef(cpy_r_r32);
    CPyTagged_DecRef(cpy_r_r33);
    CPyTagged_DecRef(cpy_r_b);
    CPyTagged_DecRef(cpy_r_r40);
    goto CPyL88;
CPyL98: ;
    CPyTagged_DECREF(cpy_r_b);
    CPyTagged_DECREF(cpy_r_r40);
    goto CPyL41;
CPyL99: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_r24);
    CPyTagged_DecRef(cpy_r_a);
    CPyTagged_DecRef(cpy_r_r32);
    CPyTagged_DecRef(cpy_r_r33);
    CPyTagged_DecRef(cpy_r_b);
    CPyTagged_DecRef(cpy_r_r40);
    CPyTagged_DecRef(cpy_r_r47);
    goto CPyL88;
CPyL100: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_r24);
    CPyTagged_DecRef(cpy_r_a);
    CPyTagged_DecRef(cpy_r_r32);
    CPyTagged_DecRef(cpy_r_r33);
    CPyTagged_DecRef(cpy_r_b);
    CPyTagged_DecRef(cpy_r_r40);
    CPyTagged_DecRef(cpy_r_r47);
    CPyTagged_DecRef(cpy_r_r50);
    goto CPyL88;
CPyL101: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_r24);
    CPyTagged_DecRef(cpy_r_a);
    CPyTagged_DecRef(cpy_r_r32);
    CPyTagged_DecRef(cpy_r_r33);
    CPyTagged_DecRef(cpy_r_b);
    goto CPyL88;
CPyL102: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_r24);
    CPyTagged_DecRef(cpy_r_a);
    CPyTagged_DecRef(cpy_r_r32);
    CPyTagged_DecRef(cpy_r_r33);
    CPyTagged_DecRef(cpy_r_b);
    CPyTagged_DecRef(cpy_r_r64);
    goto CPyL88;
CPyL103: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_r24);
    CPyTagged_DecRef(cpy_r_a);
    CPyTagged_DecRef(cpy_r_r32);
    CPyTagged_DecRef(cpy_r_r33);
    CPyTagged_DecRef(cpy_r_b);
    CPyTagged_DecRef(cpy_r_r64);
    CPyTagged_DecRef(cpy_r_r67);
    goto CPyL88;
CPyL104: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_r24);
    CPyTagged_DecRef(cpy_r_a);
    CPyTagged_DecRef(cpy_r_r32);
    CPyTagged_DecRef(cpy_r_r33);
    goto CPyL88;
CPyL105: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    goto CPyL88;
CPyL106: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r78);
    goto CPyL88;
CPyL107: ;
    CPy_DECREF(cpy_r_r81);
    CPy_DECREF(cpy_r_r82.f2);
    goto CPyL53;
CPyL108: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r78);
    CPy_DecRef(cpy_r_r81);
    goto CPyL88;
CPyL109: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r78);
    CPy_DecRef(cpy_r_r81);
    CPyTagged_DecRef(cpy_r_r86);
    goto CPyL88;
CPyL110: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r78);
    goto CPyL88;
CPyL111: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r78);
    CPy_DecRef(cpy_r_r102);
    goto CPyL88;
CPyL112: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r78);
    CPy_DecRef(cpy_r_r127);
    goto CPyL88;
CPyL113: ;
    CPy_DECREF(cpy_r_r78);
    CPy_DECREF(cpy_r_r130);
    CPy_DECREF(cpy_r_r131.f2);
    CPy_DECREF(cpy_r_r131.f3);
    goto CPyL77;
CPyL114: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r78);
    CPy_DecRef(cpy_r_r127);
    CPy_DecRef(cpy_r_r130);
    CPy_DecRef(cpy_r_r135);
    goto CPyL88;
CPyL115: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r78);
    CPy_DecRef(cpy_r_r127);
    CPy_DecRef(cpy_r_r130);
    CPyTagged_DecRef(cpy_r_r136);
    goto CPyL88;
CPyL116: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r78);
    CPy_DecRef(cpy_r_r127);
    CPy_DecRef(cpy_r_r130);
    CPyTagged_DecRef(cpy_r_r136);
    goto CPyL88;
CPyL117: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r78);
    CPy_DecRef(cpy_r_r127);
    CPy_DecRef(cpy_r_r130);
    CPyTagged_DecRef(cpy_r_r136);
    CPy_DecRef(cpy_r_r143);
    goto CPyL88;
CPyL118: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r78);
    CPy_DecRef(cpy_r_r127);
    CPy_DecRef(cpy_r_r130);
    goto CPyL88;
CPyL119: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r127);
    goto CPyL88;
CPyL120: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r127);
    CPy_DecRef(cpy_r_r161);
    goto CPyL88;
CPyL121: ;
    CPy_DecRef(cpy_r_r2);
    CPy_DecRef(cpy_r_r3);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r127);
    CPy_DecRef(cpy_r_r173);
    goto CPyL88;
}
                
                PyObject *CPyPy_analysis___Analysis___subadditivity_check(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    PyObject *obj_self = self;
                    static const char * const kwlist[] = {"max_n", 0};
                    static CPyArg_Parser parser = {"O:subadditivity_check", kwlist, 0};
                    PyObject *obj_max_n;
                    if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_max_n)) {
                        return NULL;
                    }
                    PyObject *arg_self;
                    if (likely(Py_TYPE(obj_self) == CPyType_analysis___Analysis))
                        arg_self = obj_self;
                    else {
                        CPy_TypeError("tandem.analysis.Analysis", obj_self); 
                        goto fail;
                    }
                    CPyTagged arg_max_n;
                    if (likely(PyLong_Check(obj_max_n)))
                        arg_max_n = CPyTagged_BorrowFromObject(obj_max_n);
                    else {
                        CPy_TypeError("int", obj_max_n); goto fail;
                    }
                    PyObject *retval = CPyDef_analysis___Analysis___subadditivity_check(arg_self, arg_max_n);
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "subadditivity_check", 177, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis___de_bruijn_analysis(CPyTagged cpy_r_n) {
    PyObject *cpy_r_r0;
    CPyTagged cpy_r_r1;
    int64_t cpy_r_r2;
    char cpy_r_r3;
    int64_t cpy_r_r4;
    char cpy_r_r5;
    char cpy_r_r6;
    char cpy_r_r7;
    char cpy_r_r8;
    char cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    int64_t cpy_r_r13;
    char cpy_r_r14;
    int64_t cpy_r_r15;
    char cpy_r_r16;
    char cpy_r_r17;
    char cpy_r_r18;
    CPyTagged cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject *cpy_r_bound;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject **cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    int64_t cpy_r_r35;
    char cpy_r_r36;
    int64_t cpy_r_r37;
    char cpy_r_r38;
    char cpy_r_r39;
    char cpy_r_r40;
    PyObject *cpy_r_r41;
    PyObject *cpy_r_r42;
    PyObject *cpy_r_r43;
    PyObject *cpy_r_r44;
    PyObject *cpy_r_r45;
    PyObject *cpy_r_r46;
    PyObject **cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject *cpy_r_r51;
    PyObject *cpy_r_r52;
    PyObject *cpy_r_r53;
    PyObject *cpy_r_r54;
    PyObject *cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject *cpy_r_r57;
    PyObject **cpy_r_r59;
    PyObject *cpy_r_r60;
    PyObject *cpy_r_r61;
    PyObject *cpy_r_r62;
    PyObject *cpy_r_r63;
    PyObject *cpy_r_r64;
    PyObject *cpy_r_r65;
    PyObject *cpy_r_r66;
    PyObject **cpy_r_r68;
    PyObject *cpy_r_r69;
    PyObject *cpy_r_r70;
    PyObject *cpy_r_r71;
    PyObject *cpy_r_r72;
    PyObject *cpy_r_r73;
    PyObject *cpy_r_r74;
    PyObject **cpy_r_r76;
    PyObject *cpy_r_r77;
    PyObject *cpy_r_r78;
    PyObject *cpy_r_r79;
    CPyPtr cpy_r_r80;
    CPyPtr cpy_r_r81;
    CPyPtr cpy_r_r82;
    CPyPtr cpy_r_r83;
    CPyPtr cpy_r_r84;
    CPyPtr cpy_r_r85;
    CPyPtr cpy_r_r86;
    PyObject *cpy_r_r87;
    PyObject *cpy_r_r88;
    int64_t cpy_r_r89;
    char cpy_r_r90;
    int64_t cpy_r_r91;
    char cpy_r_r92;
    char cpy_r_r93;
    char cpy_r_r94;
    char cpy_r_r95;
    PyObject *cpy_r_r96;
    PyObject *cpy_r_r97;
    PyObject *cpy_r_r98;
    PyObject *cpy_r_r99;
    PyObject *cpy_r_r100;
    PyObject *cpy_r_r101;
    PyObject *cpy_r_r102;
    PyObject *cpy_r_r103;
    PyObject *cpy_r_r104;
    PyObject *cpy_r_r105;
    PyObject *cpy_r_r106;
    cpy_r_r0 = CPyDef_binary___BinaryWord___de_bruijn(cpy_r_n);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 222, CPyStatic_analysis___globals);
        goto CPyL48;
    }
    cpy_r_r1 = CPyDef_binary___BinaryWord_____len__(cpy_r_r0);
    if (unlikely(cpy_r_r1 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 223, CPyStatic_analysis___globals);
        goto CPyL49;
    }
    cpy_r_r2 = cpy_r_r1 & 1;
    cpy_r_r3 = cpy_r_r2 != 0;
    if (cpy_r_r3) goto CPyL4;
    cpy_r_r4 = 0 & 1;
    cpy_r_r5 = cpy_r_r4 != 0;
    if (!cpy_r_r5) goto CPyL5;
CPyL4: ;
    cpy_r_r6 = CPyTagged_IsLt_(cpy_r_r1, 0);
    cpy_r_r7 = cpy_r_r6 ^ 1;
    if (cpy_r_r7) {
        goto CPyL8;
    } else
        goto CPyL50;
CPyL5: ;
    cpy_r_r8 = (Py_ssize_t)cpy_r_r1 >= (Py_ssize_t)0;
    if (cpy_r_r8) {
        goto CPyL8;
    } else
        goto CPyL50;
CPyL6: ;
    PyErr_SetString(PyExc_ValueError, "__len__() should return >= 0");
    cpy_r_r9 = 0;
    if (unlikely(!cpy_r_r9)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 223, CPyStatic_analysis___globals);
        goto CPyL48;
    }
    CPy_Unreachable();
CPyL8: ;
    cpy_r_r10 = CPyStatics[204]; /* 2 */
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r11 = CPyTagged_StealAsObject(cpy_r_n);
    cpy_r_r12 = CPyNumber_Power(cpy_r_r10, cpy_r_r11);
    CPy_DECREF(cpy_r_r11);
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 224, CPyStatic_analysis___globals);
        goto CPyL51;
    }
    cpy_r_r13 = cpy_r_n & 1;
    cpy_r_r14 = cpy_r_r13 != 0;
    if (cpy_r_r14) goto CPyL11;
    cpy_r_r15 = 2 & 1;
    cpy_r_r16 = cpy_r_r15 != 0;
    if (!cpy_r_r16) goto CPyL12;
CPyL11: ;
    cpy_r_r17 = CPyTagged_IsLt_(2, cpy_r_n);
    if (cpy_r_r17) {
        goto CPyL13;
    } else
        goto CPyL15;
CPyL12: ;
    cpy_r_r18 = (Py_ssize_t)cpy_r_n > (Py_ssize_t)2;
    if (!cpy_r_r18) goto CPyL15;
CPyL13: ;
    cpy_r_r19 = CPyTagged_Subtract(cpy_r_n, 2);
    cpy_r_r20 = CPyTagged_StealAsObject(cpy_r_r19);
    cpy_r_r21 = PyNumber_TrueDivide(cpy_r_r12, cpy_r_r20);
    CPy_DECREF(cpy_r_r20);
    if (unlikely(cpy_r_r21 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 225, CPyStatic_analysis___globals);
        goto CPyL52;
    }
    cpy_r_r22 = cpy_r_r21;
    goto CPyL16;
CPyL15: ;
    CPy_INCREF(cpy_r_r12);
    cpy_r_r22 = cpy_r_r12;
CPyL16: ;
    cpy_r_bound = cpy_r_r22;
    cpy_r_r23 = CPyStatics[30]; /* 'n' */
    cpy_r_r24 = CPyStatics[121]; /* 'length' */
    cpy_r_r25 = CPyStatics[122]; /* 'N_n' */
    cpy_r_r26 = CPyStatics[123]; /* 'kmer_bound' */
    cpy_r_r27 = CPyModule_builtins;
    cpy_r_r28 = CPyStatics[106]; /* 'round' */
    cpy_r_r29 = CPyObject_GetAttr(cpy_r_r27, cpy_r_r28);
    if (unlikely(cpy_r_r29 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 231, CPyStatic_analysis___globals);
        goto CPyL53;
    }
    cpy_r_r30 = CPyStatics[213]; /* 4 */
    PyObject *cpy_r_r31[2] = {cpy_r_bound, cpy_r_r30};
    cpy_r_r32 = (PyObject **)&cpy_r_r31;
    cpy_r_r33 = PyObject_Vectorcall(cpy_r_r29, cpy_r_r32, 2, 0);
    CPy_DECREF(cpy_r_r29);
    if (unlikely(cpy_r_r33 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 231, CPyStatic_analysis___globals);
        goto CPyL53;
    }
    cpy_r_r34 = CPyStatics[124]; /* 'ratio_bound_over_L' */
    cpy_r_r35 = cpy_r_r1 & 1;
    cpy_r_r36 = cpy_r_r35 != 0;
    if (cpy_r_r36) goto CPyL20;
    cpy_r_r37 = 0 & 1;
    cpy_r_r38 = cpy_r_r37 != 0;
    if (!cpy_r_r38) goto CPyL21;
CPyL20: ;
    cpy_r_r39 = CPyTagged_IsLt_(0, cpy_r_r1);
    if (cpy_r_r39) {
        goto CPyL22;
    } else
        goto CPyL26;
CPyL21: ;
    cpy_r_r40 = (Py_ssize_t)cpy_r_r1 > (Py_ssize_t)0;
    if (!cpy_r_r40) goto CPyL26;
CPyL22: ;
    CPyTagged_INCREF(cpy_r_r1);
    cpy_r_r41 = CPyTagged_StealAsObject(cpy_r_r1);
    cpy_r_r42 = PyNumber_TrueDivide(cpy_r_bound, cpy_r_r41);
    CPy_DECREF(cpy_r_r41);
    if (unlikely(cpy_r_r42 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 232, CPyStatic_analysis___globals);
        goto CPyL54;
    }
    cpy_r_r43 = CPyModule_builtins;
    cpy_r_r44 = CPyStatics[106]; /* 'round' */
    cpy_r_r45 = CPyObject_GetAttr(cpy_r_r43, cpy_r_r44);
    if (unlikely(cpy_r_r45 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 232, CPyStatic_analysis___globals);
        goto CPyL55;
    }
    cpy_r_r46 = CPyStatics[205]; /* 6 */
    PyObject *cpy_r_r47[2] = {cpy_r_r42, cpy_r_r46};
    cpy_r_r48 = (PyObject **)&cpy_r_r47;
    cpy_r_r49 = PyObject_Vectorcall(cpy_r_r45, cpy_r_r48, 2, 0);
    CPy_DECREF(cpy_r_r45);
    if (unlikely(cpy_r_r49 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 232, CPyStatic_analysis___globals);
        goto CPyL55;
    }
    CPy_DECREF(cpy_r_r42);
    cpy_r_r50 = cpy_r_r49;
    goto CPyL27;
CPyL26: ;
    cpy_r_r51 = CPyStatics[203]; /* 0 */
    cpy_r_r50 = cpy_r_r51;
CPyL27: ;
    cpy_r_r52 = CPyStatics[107]; /* 'formula' */
    cpy_r_r53 = CPyStatics[6]; /* '' */
    cpy_r_r54 = CPyStatics[125]; /* 'f(B) >= ' */
    cpy_r_r55 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r56 = CPyStatics[6]; /* '' */
    cpy_r_r57 = CPyStatics[9]; /* 'format' */
    PyObject *cpy_r_r58[3] = {cpy_r_r55, cpy_r_r12, cpy_r_r56};
    cpy_r_r59 = (PyObject **)&cpy_r_r58;
    cpy_r_r60 = PyObject_VectorcallMethod(cpy_r_r57, cpy_r_r59, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r60 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 233, CPyStatic_analysis___globals);
        goto CPyL56;
    }
    if (likely(PyUnicode_Check(cpy_r_r60)))
        cpy_r_r61 = cpy_r_r60;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "de_bruijn_analysis", 233, CPyStatic_analysis___globals, "str", cpy_r_r60);
        goto CPyL56;
    }
    cpy_r_r62 = CPyStatics[127]; /* '/(' */
    cpy_r_r63 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r64 = CPyStatics[6]; /* '' */
    cpy_r_r65 = CPyStatics[9]; /* 'format' */
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r66 = CPyTagged_StealAsObject(cpy_r_n);
    PyObject *cpy_r_r67[3] = {cpy_r_r63, cpy_r_r66, cpy_r_r64};
    cpy_r_r68 = (PyObject **)&cpy_r_r67;
    cpy_r_r69 = PyObject_VectorcallMethod(cpy_r_r65, cpy_r_r68, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r69 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 233, CPyStatic_analysis___globals);
        goto CPyL57;
    }
    CPy_DECREF(cpy_r_r66);
    if (likely(PyUnicode_Check(cpy_r_r69)))
        cpy_r_r70 = cpy_r_r69;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "de_bruijn_analysis", 233, CPyStatic_analysis___globals, "str", cpy_r_r69);
        goto CPyL58;
    }
    cpy_r_r71 = CPyStatics[128]; /* '-1) = ' */
    cpy_r_r72 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r73 = CPyStatics[129]; /* '.2f' */
    cpy_r_r74 = CPyStatics[9]; /* 'format' */
    PyObject *cpy_r_r75[3] = {cpy_r_r72, cpy_r_bound, cpy_r_r73};
    cpy_r_r76 = (PyObject **)&cpy_r_r75;
    cpy_r_r77 = PyObject_VectorcallMethod(cpy_r_r74, cpy_r_r76, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r77 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 233, CPyStatic_analysis___globals);
        goto CPyL59;
    }
    CPy_DECREF(cpy_r_bound);
    if (likely(PyUnicode_Check(cpy_r_r77)))
        cpy_r_r78 = cpy_r_r77;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "de_bruijn_analysis", 233, CPyStatic_analysis___globals, "str", cpy_r_r77);
        goto CPyL60;
    }
    cpy_r_r79 = PyList_New(6);
    if (unlikely(cpy_r_r79 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 233, CPyStatic_analysis___globals);
        goto CPyL61;
    }
    cpy_r_r80 = (CPyPtr)((CPyPtr)cpy_r_r79 + offsetof(PyListObject, ob_item));
    cpy_r_r81 = *(CPyPtr *)cpy_r_r80;
    CPy_INCREF(cpy_r_r54);
    *(PyObject * *)cpy_r_r81 = cpy_r_r54;
    cpy_r_r82 = cpy_r_r81 + 8;
    *(PyObject * *)cpy_r_r82 = cpy_r_r61;
    CPy_INCREF(cpy_r_r62);
    cpy_r_r83 = cpy_r_r81 + 16;
    *(PyObject * *)cpy_r_r83 = cpy_r_r62;
    cpy_r_r84 = cpy_r_r81 + 24;
    *(PyObject * *)cpy_r_r84 = cpy_r_r70;
    CPy_INCREF(cpy_r_r71);
    cpy_r_r85 = cpy_r_r81 + 32;
    *(PyObject * *)cpy_r_r85 = cpy_r_r71;
    cpy_r_r86 = cpy_r_r81 + 40;
    *(PyObject * *)cpy_r_r86 = cpy_r_r78;
    cpy_r_r87 = PyUnicode_Join(cpy_r_r53, cpy_r_r79);
    CPy_DECREF_NO_IMM(cpy_r_r79);
    if (unlikely(cpy_r_r87 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 233, CPyStatic_analysis___globals);
        goto CPyL62;
    }
    cpy_r_r88 = CPyStatics[130]; /* 'word_preview' */
    cpy_r_r89 = cpy_r_r1 & 1;
    cpy_r_r90 = cpy_r_r89 != 0;
    if (cpy_r_r90) goto CPyL37;
    cpy_r_r91 = 128 & 1;
    cpy_r_r92 = cpy_r_r91 != 0;
    if (!cpy_r_r92) goto CPyL38;
CPyL37: ;
    cpy_r_r93 = CPyTagged_IsLt_(128, cpy_r_r1);
    cpy_r_r94 = cpy_r_r93 ^ 1;
    if (cpy_r_r94) {
        goto CPyL39;
    } else
        goto CPyL41;
CPyL38: ;
    cpy_r_r95 = (Py_ssize_t)cpy_r_r1 <= (Py_ssize_t)128;
    if (!cpy_r_r95) goto CPyL41;
CPyL39: ;
    cpy_r_r96 = PyObject_Str(cpy_r_r0);
    CPy_DECREF_NO_IMM(cpy_r_r0);
    if (unlikely(cpy_r_r96 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 234, CPyStatic_analysis___globals);
        goto CPyL63;
    }
    cpy_r_r97 = cpy_r_r96;
    goto CPyL46;
CPyL41: ;
    cpy_r_r98 = PyObject_Str(cpy_r_r0);
    CPy_DECREF_NO_IMM(cpy_r_r0);
    if (unlikely(cpy_r_r98 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 234, CPyStatic_analysis___globals);
        goto CPyL63;
    }
    cpy_r_r99 = CPyStr_GetSlice(cpy_r_r98, 0, 128);
    CPy_DECREF(cpy_r_r98);
    if (unlikely(cpy_r_r99 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 234, CPyStatic_analysis___globals);
        goto CPyL63;
    }
    if (likely(PyUnicode_Check(cpy_r_r99)))
        cpy_r_r100 = cpy_r_r99;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "de_bruijn_analysis", 234, CPyStatic_analysis___globals, "str", cpy_r_r99);
        goto CPyL63;
    }
    cpy_r_r101 = CPyStatics[131]; /* '...' */
    cpy_r_r102 = PyUnicode_Concat(cpy_r_r100, cpy_r_r101);
    CPy_DECREF(cpy_r_r100);
    if (unlikely(cpy_r_r102 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 234, CPyStatic_analysis___globals);
        goto CPyL63;
    }
    cpy_r_r97 = cpy_r_r102;
CPyL46: ;
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r103 = CPyTagged_StealAsObject(cpy_r_n);
    cpy_r_r104 = CPyTagged_StealAsObject(cpy_r_r1);
    cpy_r_r105 = CPyDict_Build(7, cpy_r_r23, cpy_r_r103, cpy_r_r24, cpy_r_r104, cpy_r_r25, cpy_r_r12, cpy_r_r26, cpy_r_r33, cpy_r_r34, cpy_r_r50, cpy_r_r52, cpy_r_r87, cpy_r_r88, cpy_r_r97);
    CPy_DECREF(cpy_r_r103);
    CPy_DECREF(cpy_r_r104);
    CPy_DECREF(cpy_r_r12);
    CPy_DECREF(cpy_r_r33);
    CPy_DECREF(cpy_r_r50);
    CPy_DECREF(cpy_r_r87);
    CPy_DECREF(cpy_r_r97);
    if (unlikely(cpy_r_r105 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 227, CPyStatic_analysis___globals);
        goto CPyL48;
    }
    return cpy_r_r105;
CPyL48: ;
    cpy_r_r106 = NULL;
    return cpy_r_r106;
CPyL49: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL48;
CPyL50: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    CPyTagged_DECREF(cpy_r_r1);
    goto CPyL6;
CPyL51: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    goto CPyL48;
CPyL52: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    goto CPyL48;
CPyL53: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_bound);
    goto CPyL48;
CPyL54: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_bound);
    CPy_DecRef(cpy_r_r33);
    goto CPyL48;
CPyL55: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_bound);
    CPy_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r42);
    goto CPyL48;
CPyL56: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_bound);
    CPy_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r50);
    goto CPyL48;
CPyL57: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_bound);
    CPy_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r50);
    CPy_DecRef(cpy_r_r61);
    CPy_DecRef(cpy_r_r66);
    goto CPyL48;
CPyL58: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_bound);
    CPy_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r50);
    CPy_DecRef(cpy_r_r61);
    goto CPyL48;
CPyL59: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_bound);
    CPy_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r50);
    CPy_DecRef(cpy_r_r61);
    CPy_DecRef(cpy_r_r70);
    goto CPyL48;
CPyL60: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r50);
    CPy_DecRef(cpy_r_r61);
    CPy_DecRef(cpy_r_r70);
    goto CPyL48;
CPyL61: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r50);
    CPy_DecRef(cpy_r_r61);
    CPy_DecRef(cpy_r_r70);
    CPy_DecRef(cpy_r_r78);
    goto CPyL48;
CPyL62: ;
    CPy_DecRef(cpy_r_r0);
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r50);
    goto CPyL48;
CPyL63: ;
    CPyTagged_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r33);
    CPy_DecRef(cpy_r_r50);
    CPy_DecRef(cpy_r_r87);
    goto CPyL48;
}
                
                PyObject *CPyPy_analysis___Analysis___de_bruijn_analysis(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    static const char * const kwlist[] = {"n", 0};
                    static CPyArg_Parser parser = {"O:de_bruijn_analysis", kwlist, 0};
                    PyObject *obj_n;
                    if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_n)) {
                        return NULL;
                    }
                    CPyTagged arg_n;
                    if (likely(PyLong_Check(obj_n)))
                        arg_n = CPyTagged_BorrowFromObject(obj_n);
                    else {
                        CPy_TypeError("int", obj_n); goto fail;
                    }
                    PyObject *retval = CPyDef_analysis___Analysis___de_bruijn_analysis(arg_n);
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "de_bruijn_analysis", 215, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis___estimate_constant(PyObject *cpy_r_self, CPyTagged cpy_r_max_n, CPyTagged cpy_r_num_threads, PyObject *cpy_r_progress_callback) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject *cpy_r_r5;
    PyObject **cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject **cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject **cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    char cpy_r_r27;
    PyObject *cpy_r_n;
    PyObject *cpy_r_r28;
    char cpy_r_r29;
    PyObject *cpy_r_r30;
    char cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    int32_t cpy_r_r35;
    char cpy_r_r36;
    char cpy_r_r37;
    int64_t cpy_r_r38;
    CPyTagged cpy_r_r39;
    char cpy_r_r40;
    PyObject *cpy_r_r41;
    PyObject *cpy_r_r42;
    PyObject *cpy_r_r43;
    PyObject *cpy_r_r44;
    PyObject **cpy_r_r46;
    PyObject *cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    double cpy_r_r51;
    char cpy_r_r52;
    PyObject *cpy_r_r53;
    PyObject *cpy_r_r54;
    PyObject *cpy_r_fekete;
    PyObject *cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject *cpy_r_r57;
    double cpy_r_r58;
    char cpy_r_r59;
    double cpy_r_best_upper;
    PyObject *cpy_r_r60;
    PyObject **cpy_r_r62;
    PyObject *cpy_r_r63;
    PyObject *cpy_r_r64;
    PyObject *cpy_r_r65;
    int64_t cpy_r_r66;
    CPyPtr cpy_r_r67;
    int64_t cpy_r_r68;
    char cpy_r_r69;
    CPyPtr cpy_r_r70;
    CPyPtr cpy_r_r71;
    int64_t cpy_r_r72;
    CPyPtr cpy_r_r73;
    PyObject *cpy_r_r74;
    PyObject *cpy_r_r75;
    PyObject *cpy_r_r76;
    int32_t cpy_r_r77;
    char cpy_r_r78;
    char cpy_r_r79;
    tuple_T2II cpy_r_r80;
    PyObject *cpy_r_r81;
    PyObject *cpy_r_r82;
    PyObject *cpy_r_r83;
    CPyTagged cpy_r_r84;
    PyObject *cpy_r_r85;
    PyObject *cpy_r_r86;
    PyObject *cpy_r_r87;
    PyObject *cpy_r_r88;
    int32_t cpy_r_r89;
    char cpy_r_r90;
    char cpy_r_r91;
    PyObject *cpy_r_r92;
    int32_t cpy_r_r93;
    char cpy_r_r94;
    char cpy_r_r95;
    CPyTagged cpy_r_r96;
    CPyTagged cpy_r_r97;
    PyObject *cpy_r_r98;
    PyObject *cpy_r_r99;
    char cpy_r_r100;
    CPyTagged cpy_r_r101;
    PyObject *cpy_r_r102;
    PyObject *cpy_r_r103;
    PyObject *cpy_r_r104;
    tuple_T2OO cpy_r_r105;
    PyObject *cpy_r_r106;
    int32_t cpy_r_r107;
    char cpy_r_r108;
    PyObject *cpy_r_r109;
    PyObject *cpy_r_r110;
    int32_t cpy_r_r111;
    char cpy_r_r112;
    char cpy_r_r113;
    double cpy_r_r114;
    char cpy_r_r115;
    PyObject *cpy_r_r116;
    char cpy_r_r117;
    int64_t cpy_r_r118;
    PyObject *cpy_r_r119;
    double cpy_r_best_lower;
    PyObject *cpy_r_r120;
    PyObject *cpy_r_r121;
    PyObject *cpy_r_r122;
    PyObject *cpy_r_r123;
    PyObject *cpy_r_r124;
    PyObject *cpy_r_r125;
    PyObject *cpy_r_r126;
    PyObject *cpy_r_r127;
    CPyPtr cpy_r_r128;
    CPyPtr cpy_r_r129;
    CPyPtr cpy_r_r130;
    CPyPtr cpy_r_r131;
    CPyPtr cpy_r_r132;
    CPyPtr cpy_r_r133;
    CPyPtr cpy_r_r134;
    CPyPtr cpy_r_r135;
    int64_t cpy_r_r136;
    CPyPtr cpy_r_r137;
    int64_t cpy_r_r138;
    char cpy_r_r139;
    CPyPtr cpy_r_r140;
    CPyPtr cpy_r_r141;
    int64_t cpy_r_r142;
    CPyPtr cpy_r_r143;
    PyObject *cpy_r_r144;
    CPyTagged cpy_r_r145;
    PyObject *cpy_r_r146;
    CPyTagged cpy_r_r147;
    PyObject *cpy_r_r148;
    PyObject *cpy_r_r149;
    PyObject *cpy_r_r150;
    CPyTagged cpy_r_r151;
    PyObject *cpy_r_r152;
    int32_t cpy_r_r153;
    char cpy_r_r154;
    PyObject *cpy_r_r155;
    PyObject *cpy_r_r156;
    PyObject *cpy_r_r157;
    PyObject *cpy_r_r158;
    int32_t cpy_r_r159;
    char cpy_r_r160;
    char cpy_r_r161;
    PyObject *cpy_r_r162;
    PyObject *cpy_r_r163;
    double cpy_r_r164;
    char cpy_r_r165;
    PyObject *cpy_r_r166;
    int64_t cpy_r_r167;
    PyObject *cpy_r_r168;
    PyObject *cpy_r_r169;
    PyObject **cpy_r_r171;
    PyObject *cpy_r_r172;
    PyObject *cpy_r_r173;
    PyObject *cpy_r_r174;
    PyObject *cpy_r_r175;
    PyObject *cpy_r_r176;
    char cpy_r_r177;
    PyObject *cpy_r_r178;
    char cpy_r_r179;
    PyObject *cpy_r_r180;
    char cpy_r_r181;
    PyObject *cpy_r_r182;
    PyObject *cpy_r_r183;
    int32_t cpy_r_r184;
    char cpy_r_r185;
    char cpy_r_r186;
    PyObject *cpy_r_r187;
    int32_t cpy_r_r188;
    char cpy_r_r189;
    char cpy_r_r190;
    PyObject *cpy_r_r191;
    PyObject *cpy_r_r192;
    PyObject *cpy_r_r193;
    PyObject *cpy_r_r194;
    PyObject **cpy_r_r196;
    PyObject *cpy_r_r197;
    PyObject *cpy_r_r198;
    PyObject *cpy_r_empirical_lower;
    PyObject *cpy_r_r199;
    PyObject *cpy_r_r200;
    int32_t cpy_r_r201;
    char cpy_r_r202;
    char cpy_r_r203;
    PyObject *cpy_r_r204;
    PyObject *cpy_r_r205;
    double cpy_r_r206;
    char cpy_r_r207;
    PyObject *cpy_r_r208;
    PyObject *cpy_r_r209;
    PyObject *cpy_r_r210;
    PyObject *cpy_r_r211;
    PyObject *cpy_r_r212;
    PyObject *cpy_r_r213;
    PyObject *cpy_r_r214;
    PyObject **cpy_r_r216;
    PyObject *cpy_r_r217;
    double cpy_r_r218;
    char cpy_r_r219;
    PyObject *cpy_r_r220;
    PyObject *cpy_r_r221;
    PyObject *cpy_r_r222;
    PyObject *cpy_r_r223;
    PyObject *cpy_r_r224;
    PyObject *cpy_r_r225;
    PyObject *cpy_r_r226;
    PyObject **cpy_r_r228;
    PyObject *cpy_r_r229;
    PyObject *cpy_r_r230;
    PyObject *cpy_r_r231;
    PyObject *cpy_r_r232;
    PyObject *cpy_r_r233;
    PyObject *cpy_r_r234;
    PyObject **cpy_r_r236;
    PyObject *cpy_r_r237;
    PyObject *cpy_r_r238;
    PyObject *cpy_r_r239;
    PyObject *cpy_r_r240;
    PyObject *cpy_r_r241;
    PyObject *cpy_r_r242;
    PyObject *cpy_r_r243;
    PyObject **cpy_r_r245;
    PyObject *cpy_r_r246;
    PyObject *cpy_r_r247;
    PyObject *cpy_r_r248;
    int32_t cpy_r_r249;
    char cpy_r_r250;
    char cpy_r_r251;
    PyObject *cpy_r_r252;
    PyObject *cpy_r_r253;
    PyObject *cpy_r_r254;
    PyObject *cpy_r_r255;
    PyObject *cpy_r_r256;
    PyObject *cpy_r_r257;
    PyObject **cpy_r_r259;
    PyObject *cpy_r_r260;
    tuple_T2OO cpy_r_r261;
    PyObject *cpy_r_r262;
    PyObject *cpy_r_r263;
    PyObject *cpy_r_r264;
    CPyTagged cpy_r_r265;
    int64_t cpy_r_r266;
    PyObject *cpy_r_r267;
    tuple_T4CIOO cpy_r_r268;
    CPyTagged cpy_r_r269;
    char cpy_r_r270;
    PyObject *cpy_r_r271;
    PyObject *cpy_r_r272;
    PyObject *cpy_r_r273;
    PyObject *cpy_r_r274;
    PyObject *cpy_r_r275;
    PyObject *cpy_r_r276;
    PyObject **cpy_r_r278;
    PyObject *cpy_r_r279;
    int32_t cpy_r_r280;
    char cpy_r_r281;
    char cpy_r_r282;
    char cpy_r_r283;
    PyObject *cpy_r_r284;
    PyObject *cpy_r_r285;
    CPyTagged cpy_r_r286;
    int64_t cpy_r_r287;
    PyObject *cpy_r_r288;
    tuple_T4CIOO cpy_r_r289;
    CPyTagged cpy_r_r290;
    char cpy_r_r291;
    PyObject *cpy_r_r292;
    PyObject *cpy_r_r293;
    tuple_T2II cpy_r_r294;
    double cpy_r_r295;
    char cpy_r_r296;
    CPyTagged cpy_r_r297;
    CPyTagged cpy_r_r298;
    PyObject *cpy_r_r299;
    PyObject *cpy_r_r300;
    PyObject *cpy_r_r301;
    PyObject *cpy_r_r302;
    PyObject *cpy_r_r303;
    PyObject *cpy_r_r304;
    PyObject *cpy_r_r305;
    PyObject *cpy_r_r306;
    PyObject *cpy_r_r307;
    PyObject *cpy_r_r308;
    PyObject *cpy_r_r309;
    PyObject *cpy_r_r310;
    PyObject **cpy_r_r312;
    PyObject *cpy_r_r313;
    double cpy_r_r314;
    char cpy_r_r315;
    PyObject *cpy_r_r316;
    int32_t cpy_r_r317;
    char cpy_r_r318;
    PyObject *cpy_r_r319;
    char cpy_r_r320;
    char cpy_r_r321;
    PyObject *cpy_r_r322;
    PyObject *cpy_r_r323;
    PyObject *cpy_r_r324;
    PyObject *cpy_r_r325;
    PyObject *cpy_r_r326;
    if (cpy_r_max_n != CPY_INT_TAG) goto CPyL167;
    cpy_r_max_n = 40;
CPyL2: ;
    if (cpy_r_num_threads != CPY_INT_TAG) goto CPyL168;
    cpy_r_num_threads = 2;
CPyL4: ;
    if (cpy_r_progress_callback != NULL) goto CPyL169;
    cpy_r_r0 = Py_None;
    cpy_r_progress_callback = cpy_r_r0;
CPyL6: ;
    cpy_r_r1 = ((tandem___analysis___AnalysisObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r1);
    cpy_r_r2 = CPyStatic_analysis___globals;
    cpy_r_r3 = CPyStatics[132]; /* 'LayeredStrategy' */
    cpy_r_r4 = CPyDict_GetItem(cpy_r_r2, cpy_r_r3);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 269, CPyStatic_analysis___globals);
        goto CPyL170;
    }
    cpy_r_r5 = CPyTagged_StealAsObject(cpy_r_num_threads);
    PyObject *cpy_r_r6[2] = {cpy_r_r1, cpy_r_r5};
    cpy_r_r7 = (PyObject **)&cpy_r_r6;
    cpy_r_r8 = PyObject_Vectorcall(cpy_r_r4, cpy_r_r7, 2, 0);
    CPy_DECREF(cpy_r_r4);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 269, CPyStatic_analysis___globals);
        goto CPyL171;
    }
    CPy_DECREF(cpy_r_r1);
    CPy_DECREF(cpy_r_r5);
    cpy_r_r9 = CPyStatics[133]; /* 'explore' */
    cpy_r_r10 = CPyTagged_StealAsObject(cpy_r_max_n);
    PyObject *cpy_r_r11[3] = {cpy_r_r8, cpy_r_r10, cpy_r_progress_callback};
    cpy_r_r12 = (PyObject **)&cpy_r_r11;
    cpy_r_r13 = CPyStatics[227]; /* ('max_n', 'progress_callback') */
    cpy_r_r14 = PyObject_VectorcallMethod(cpy_r_r9, cpy_r_r12, 9223372036854775809ULL, cpy_r_r13);
    if (unlikely(cpy_r_r14 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 270, CPyStatic_analysis___globals);
        goto CPyL172;
    }
    CPy_DECREF(cpy_r_r8);
    CPy_DECREF(cpy_r_r10);
    CPy_DECREF(cpy_r_progress_callback);
    if (likely(PyDict_Check(cpy_r_r14)))
        cpy_r_r15 = cpy_r_r14;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "estimate_constant", 270, CPyStatic_analysis___globals, "dict", cpy_r_r14);
        goto CPyL166;
    }
    cpy_r_r16 = CPyStatics[114]; /* 'f_table' */
    cpy_r_r17 = CPyDict_GetItem(cpy_r_r15, cpy_r_r16);
    CPy_DECREF(cpy_r_r15);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 274, CPyStatic_analysis___globals);
        goto CPyL166;
    }
    cpy_r_r18 = PyDict_New();
    if (unlikely(cpy_r_r18 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 277, CPyStatic_analysis___globals);
        goto CPyL173;
    }
    cpy_r_r19 = CPyStatics[136]; /* 'items' */
    PyObject *cpy_r_r20[1] = {cpy_r_r17};
    cpy_r_r21 = (PyObject **)&cpy_r_r20;
    cpy_r_r22 = PyObject_VectorcallMethod(cpy_r_r19, cpy_r_r21, 9223372036854775809ULL, 0);
    if (unlikely(cpy_r_r22 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 278, CPyStatic_analysis___globals);
        goto CPyL174;
    }
    cpy_r_r23 = PyObject_GetIter(cpy_r_r22);
    CPy_DECREF(cpy_r_r22);
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 278, CPyStatic_analysis___globals);
        goto CPyL174;
    }
CPyL14: ;
    cpy_r_r24 = PyIter_Next(cpy_r_r23);
    if (cpy_r_r24 == NULL) goto CPyL175;
    cpy_r_r25 = PyObject_GetIter(cpy_r_r24);
    CPy_DECREF(cpy_r_r24);
    if (unlikely(cpy_r_r25 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 278, CPyStatic_analysis___globals);
        goto CPyL176;
    }
    cpy_r_r26 = PyIter_Next(cpy_r_r25);
    if (cpy_r_r26 == NULL) {
        goto CPyL177;
    } else
        goto CPyL19;
CPyL17: ;
    PyErr_SetString(PyExc_ValueError, "not enough values to unpack");
    cpy_r_r27 = 0;
    if (unlikely(!cpy_r_r27)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 278, CPyStatic_analysis___globals);
        goto CPyL166;
    }
    CPy_Unreachable();
CPyL19: ;
    cpy_r_n = cpy_r_r26;
    cpy_r_r28 = PyIter_Next(cpy_r_r25);
    if (cpy_r_r28 == NULL) {
        goto CPyL178;
    } else
        goto CPyL22;
CPyL20: ;
    PyErr_SetString(PyExc_ValueError, "not enough values to unpack");
    cpy_r_r29 = 0;
    if (unlikely(!cpy_r_r29)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 278, CPyStatic_analysis___globals);
        goto CPyL166;
    }
    CPy_Unreachable();
CPyL22: ;
    cpy_r_r30 = PyIter_Next(cpy_r_r25);
    CPy_DECREF(cpy_r_r25);
    if (cpy_r_r30 == NULL) {
        goto CPyL25;
    } else
        goto CPyL179;
CPyL23: ;
    PyErr_SetString(PyExc_ValueError, "too many values to unpack");
    cpy_r_r31 = 0;
    if (unlikely(!cpy_r_r31)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 278, CPyStatic_analysis___globals);
        goto CPyL166;
    }
    CPy_Unreachable();
CPyL25: ;
    cpy_r_r32 = CPyStatics[204]; /* 2 */
    cpy_r_r33 = PyNumber_Add(cpy_r_r28, cpy_r_r32);
    CPy_DECREF(cpy_r_r28);
    if (unlikely(cpy_r_r33 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 279, CPyStatic_analysis___globals);
        goto CPyL180;
    }
    cpy_r_r34 = PyNumber_TrueDivide(cpy_r_r33, cpy_r_n);
    CPy_DECREF(cpy_r_r33);
    if (unlikely(cpy_r_r34 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 279, CPyStatic_analysis___globals);
        goto CPyL180;
    }
    cpy_r_r35 = CPyDict_SetItem(cpy_r_r18, cpy_r_n, cpy_r_r34);
    CPy_DECREF(cpy_r_n);
    CPy_DECREF(cpy_r_r34);
    cpy_r_r36 = cpy_r_r35 >= 0;
    if (unlikely(!cpy_r_r36)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 279, CPyStatic_analysis___globals);
        goto CPyL176;
    } else
        goto CPyL14;
CPyL28: ;
    cpy_r_r37 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r37)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 278, CPyStatic_analysis___globals);
        goto CPyL174;
    }
    cpy_r_r38 = PyDict_Size(cpy_r_r18);
    cpy_r_r39 = cpy_r_r38 << 1;
    cpy_r_r40 = cpy_r_r39 != 0;
    if (!cpy_r_r40) goto CPyL34;
    cpy_r_r41 = CPyDict_ValuesView(cpy_r_r18);
    if (unlikely(cpy_r_r41 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 280, CPyStatic_analysis___globals);
        goto CPyL174;
    }
    cpy_r_r42 = CPyModule_builtins;
    cpy_r_r43 = CPyStatics[64]; /* 'min' */
    cpy_r_r44 = CPyObject_GetAttr(cpy_r_r42, cpy_r_r43);
    if (unlikely(cpy_r_r44 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 280, CPyStatic_analysis___globals);
        goto CPyL181;
    }
    PyObject *cpy_r_r45[1] = {cpy_r_r41};
    cpy_r_r46 = (PyObject **)&cpy_r_r45;
    cpy_r_r47 = PyObject_Vectorcall(cpy_r_r44, cpy_r_r46, 1, 0);
    CPy_DECREF(cpy_r_r44);
    if (unlikely(cpy_r_r47 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 280, CPyStatic_analysis___globals);
        goto CPyL181;
    }
    CPy_DECREF(cpy_r_r41);
    cpy_r_r48 = cpy_r_r47;
    goto CPyL38;
CPyL34: ;
    cpy_r_r49 = CPyStatics[95]; /* 'inf' */
    cpy_r_r50 = PyFloat_FromString(cpy_r_r49);
    if (unlikely(cpy_r_r50 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 280, CPyStatic_analysis___globals);
        goto CPyL174;
    }
    cpy_r_r51 = PyFloat_AsDouble(cpy_r_r50);
    if (cpy_r_r51 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r50); cpy_r_r51 = -113.0;
    }
    CPy_DECREF(cpy_r_r50);
    cpy_r_r52 = cpy_r_r51 == -113.0;
    if (unlikely(cpy_r_r52)) goto CPyL37;
CPyL36: ;
    cpy_r_r53 = PyFloat_FromDouble(cpy_r_r51);
    cpy_r_r48 = cpy_r_r53;
    goto CPyL38;
CPyL37: ;
    cpy_r_r54 = PyErr_Occurred();
    if (unlikely(cpy_r_r54 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 280, CPyStatic_analysis___globals);
        goto CPyL174;
    } else
        goto CPyL36;
CPyL38: ;
    cpy_r_fekete = cpy_r_r48;
    cpy_r_r55 = PyDict_New();
    if (unlikely(cpy_r_r55 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 288, CPyStatic_analysis___globals);
        goto CPyL182;
    }
    cpy_r_r56 = CPyStatics[95]; /* 'inf' */
    cpy_r_r57 = PyFloat_FromString(cpy_r_r56);
    if (unlikely(cpy_r_r57 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 289, CPyStatic_analysis___globals);
        goto CPyL183;
    }
    cpy_r_r58 = PyFloat_AsDouble(cpy_r_r57);
    if (cpy_r_r58 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r57); cpy_r_r58 = -113.0;
    }
    CPy_DECREF(cpy_r_r57);
    cpy_r_r59 = cpy_r_r58 == -113.0;
    if (unlikely(cpy_r_r59)) goto CPyL42;
CPyL41: ;
    cpy_r_best_upper = cpy_r_r58;
    cpy_r_r60 = CPyStatics[137]; /* 'keys' */
    PyObject *cpy_r_r61[1] = {cpy_r_r17};
    cpy_r_r62 = (PyObject **)&cpy_r_r61;
    cpy_r_r63 = PyObject_VectorcallMethod(cpy_r_r60, cpy_r_r62, 9223372036854775809ULL, 0);
    if (unlikely(cpy_r_r63 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 292, CPyStatic_analysis___globals);
        goto CPyL183;
    } else
        goto CPyL43;
CPyL42: ;
    cpy_r_r64 = PyErr_Occurred();
    if (unlikely(cpy_r_r64 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 289, CPyStatic_analysis___globals);
        goto CPyL183;
    } else
        goto CPyL41;
CPyL43: ;
    cpy_r_r65 = CPySequence_Sort(cpy_r_r63);
    CPy_DECREF(cpy_r_r63);
    if (unlikely(cpy_r_r65 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 292, CPyStatic_analysis___globals);
        goto CPyL183;
    }
    cpy_r_r66 = 0;
CPyL45: ;
    cpy_r_r67 = (CPyPtr)((CPyPtr)cpy_r_r65 + offsetof(PyVarObject, ob_size));
    cpy_r_r68 = *(int64_t *)cpy_r_r67;
    cpy_r_r69 = cpy_r_r66 < cpy_r_r68;
    if (!cpy_r_r69) goto CPyL184;
    cpy_r_r70 = (CPyPtr)((CPyPtr)cpy_r_r65 + offsetof(PyListObject, ob_item));
    cpy_r_r71 = *(CPyPtr *)cpy_r_r70;
    cpy_r_r72 = cpy_r_r66 * 8;
    cpy_r_r73 = cpy_r_r71 + cpy_r_r72;
    cpy_r_r74 = *(PyObject * *)cpy_r_r73;
    CPy_INCREF(cpy_r_r74);
    cpy_r_n = cpy_r_r74;
    cpy_r_r75 = CPyStatics[213]; /* 4 */
    cpy_r_r76 = PyObject_RichCompare(cpy_r_n, cpy_r_r75, 0);
    if (unlikely(cpy_r_r76 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 293, CPyStatic_analysis___globals);
        goto CPyL185;
    }
    cpy_r_r77 = PyObject_IsTrue(cpy_r_r76);
    CPy_DECREF(cpy_r_r76);
    cpy_r_r78 = cpy_r_r77 >= 0;
    if (unlikely(!cpy_r_r78)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 293, CPyStatic_analysis___globals);
        goto CPyL185;
    }
    cpy_r_r79 = cpy_r_r77;
    if (cpy_r_r79) goto CPyL186;
    cpy_r_r80.f0 = 4;
    cpy_r_r80.f1 = 6;
    cpy_r_r81 = PyTuple_New(2);
    if (unlikely(cpy_r_r81 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp222 = CPyTagged_StealAsObject(cpy_r_r80.f0);
    PyTuple_SET_ITEM(cpy_r_r81, 0, __tmp222);
    PyObject *__tmp223 = CPyTagged_StealAsObject(cpy_r_r80.f1);
    PyTuple_SET_ITEM(cpy_r_r81, 1, __tmp223);
    cpy_r_r82 = PyObject_GetIter(cpy_r_r81);
    CPy_DECREF(cpy_r_r81);
    if (unlikely(cpy_r_r82 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 295, CPyStatic_analysis___globals);
        goto CPyL185;
    }
CPyL50: ;
    cpy_r_r83 = PyIter_Next(cpy_r_r82);
    if (cpy_r_r83 == NULL) goto CPyL187;
    if (likely(PyLong_Check(cpy_r_r83)))
        cpy_r_r84 = CPyTagged_FromObject(cpy_r_r83);
    else {
        CPy_TypeError("int", cpy_r_r83); cpy_r_r84 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r83);
    if (unlikely(cpy_r_r84 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 295, CPyStatic_analysis___globals);
        goto CPyL188;
    }
    cpy_r_r85 = CPyTagged_StealAsObject(cpy_r_r84);
    cpy_r_r86 = PyNumber_FloorDivide(cpy_r_n, cpy_r_r85);
    CPy_DECREF(cpy_r_r85);
    if (unlikely(cpy_r_r86 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 296, CPyStatic_analysis___globals);
        goto CPyL188;
    }
    cpy_r_r87 = CPyStatics[202]; /* 1 */
    cpy_r_r88 = PyObject_RichCompare(cpy_r_r86, cpy_r_r87, 0);
    if (unlikely(cpy_r_r88 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 297, CPyStatic_analysis___globals);
        goto CPyL189;
    }
    cpy_r_r89 = PyObject_IsTrue(cpy_r_r88);
    CPy_DECREF(cpy_r_r88);
    cpy_r_r90 = cpy_r_r89 >= 0;
    if (unlikely(!cpy_r_r90)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 297, CPyStatic_analysis___globals);
        goto CPyL189;
    }
    cpy_r_r91 = cpy_r_r89;
    if (cpy_r_r91) goto CPyL190;
    cpy_r_r92 = PyObject_RichCompare(cpy_r_r86, cpy_r_n, 5);
    if (unlikely(cpy_r_r92 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 297, CPyStatic_analysis___globals);
        goto CPyL189;
    }
    cpy_r_r93 = PyObject_IsTrue(cpy_r_r92);
    CPy_DECREF(cpy_r_r92);
    cpy_r_r94 = cpy_r_r93 >= 0;
    if (unlikely(!cpy_r_r94)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 297, CPyStatic_analysis___globals);
        goto CPyL189;
    }
    cpy_r_r95 = cpy_r_r93;
    if (cpy_r_r95) goto CPyL190;
    if (likely(PyLong_Check(cpy_r_n)))
        cpy_r_r96 = CPyTagged_FromObject(cpy_r_n);
    else {
        CPy_TypeError("int", cpy_r_n); cpy_r_r96 = CPY_INT_TAG;
    }
    if (unlikely(cpy_r_r96 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 299, CPyStatic_analysis___globals);
        goto CPyL189;
    }
    if (likely(PyLong_Check(cpy_r_r86)))
        cpy_r_r97 = CPyTagged_FromObject(cpy_r_r86);
    else {
        CPy_TypeError("int", cpy_r_r86); cpy_r_r97 = CPY_INT_TAG;
    }
    if (unlikely(cpy_r_r97 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 299, CPyStatic_analysis___globals);
        goto CPyL191;
    }
    cpy_r_r98 = CPyDef_analysis___Analysis____compute_f_n_m_from_store(cpy_r_self, cpy_r_r96, cpy_r_r97);
    CPyTagged_DECREF(cpy_r_r96);
    CPyTagged_DECREF(cpy_r_r97);
    if (unlikely(cpy_r_r98 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 299, CPyStatic_analysis___globals);
        goto CPyL189;
    }
    cpy_r_r99 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r100 = cpy_r_r98 != cpy_r_r99;
    if (!cpy_r_r100) goto CPyL192;
    if (likely(PyLong_Check(cpy_r_r98)))
        cpy_r_r101 = CPyTagged_FromObject(cpy_r_r98);
    else {
        CPy_TypeError("int", cpy_r_r98); cpy_r_r101 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r98);
    if (unlikely(cpy_r_r101 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 301, CPyStatic_analysis___globals);
        goto CPyL189;
    }
    cpy_r_r102 = PyNumber_Subtract(cpy_r_n, cpy_r_r86);
    if (unlikely(cpy_r_r102 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 301, CPyStatic_analysis___globals);
        goto CPyL193;
    }
    cpy_r_r103 = CPyTagged_StealAsObject(cpy_r_r101);
    cpy_r_r104 = PyNumber_TrueDivide(cpy_r_r103, cpy_r_r102);
    CPy_DECREF(cpy_r_r103);
    CPy_DECREF(cpy_r_r102);
    if (unlikely(cpy_r_r104 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 301, CPyStatic_analysis___globals);
        goto CPyL189;
    }
    CPy_INCREF(cpy_r_n);
    cpy_r_r105.f0 = cpy_r_n;
    cpy_r_r105.f1 = cpy_r_r86;
    cpy_r_r106 = PyTuple_New(2);
    if (unlikely(cpy_r_r106 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp224 = cpy_r_r105.f0;
    PyTuple_SET_ITEM(cpy_r_r106, 0, __tmp224);
    PyObject *__tmp225 = cpy_r_r105.f1;
    PyTuple_SET_ITEM(cpy_r_r106, 1, __tmp225);
    cpy_r_r107 = CPyDict_SetItem(cpy_r_r55, cpy_r_r106, cpy_r_r104);
    CPy_DECREF(cpy_r_r106);
    cpy_r_r108 = cpy_r_r107 >= 0;
    if (unlikely(!cpy_r_r108)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 302, CPyStatic_analysis___globals);
        goto CPyL194;
    }
    cpy_r_r109 = PyFloat_FromDouble(cpy_r_best_upper);
    cpy_r_r110 = PyObject_RichCompare(cpy_r_r104, cpy_r_r109, 0);
    CPy_DECREF(cpy_r_r109);
    if (unlikely(cpy_r_r110 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 303, CPyStatic_analysis___globals);
        goto CPyL194;
    }
    cpy_r_r111 = PyObject_IsTrue(cpy_r_r110);
    CPy_DECREF(cpy_r_r110);
    cpy_r_r112 = cpy_r_r111 >= 0;
    if (unlikely(!cpy_r_r112)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 303, CPyStatic_analysis___globals);
        goto CPyL194;
    }
    cpy_r_r113 = cpy_r_r111;
    if (!cpy_r_r113) goto CPyL195;
    cpy_r_r114 = PyFloat_AsDouble(cpy_r_r104);
    if (cpy_r_r114 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r104); cpy_r_r114 = -113.0;
    }
    CPy_DECREF(cpy_r_r104);
    cpy_r_r115 = cpy_r_r114 == -113.0;
    if (unlikely(cpy_r_r115)) goto CPyL72;
CPyL71: ;
    cpy_r_best_upper = cpy_r_r114;
    goto CPyL50;
CPyL72: ;
    cpy_r_r116 = PyErr_Occurred();
    if (unlikely(cpy_r_r116 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 304, CPyStatic_analysis___globals);
        goto CPyL188;
    } else
        goto CPyL71;
CPyL73: ;
    cpy_r_r117 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r117)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 295, CPyStatic_analysis___globals);
        goto CPyL196;
    }
CPyL74: ;
    cpy_r_r118 = cpy_r_r66 + 1;
    cpy_r_r66 = cpy_r_r118;
    goto CPyL45;
CPyL75: ;
    cpy_r_r119 = PyDict_New();
    if (unlikely(cpy_r_r119 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 307, CPyStatic_analysis___globals);
        goto CPyL183;
    }
    cpy_r_best_lower = 0.0;
    cpy_r_r120 = PyList_New(7);
    if (unlikely(cpy_r_r120 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 309, CPyStatic_analysis___globals);
        goto CPyL197;
    }
    cpy_r_r121 = CPyStatics[208]; /* 50 */
    cpy_r_r122 = CPyStatics[209]; /* 100 */
    cpy_r_r123 = CPyStatics[210]; /* 200 */
    cpy_r_r124 = CPyStatics[211]; /* 500 */
    cpy_r_r125 = CPyStatics[212]; /* 1000 */
    cpy_r_r126 = CPyStatics[214]; /* 5000 */
    cpy_r_r127 = CPyStatics[215]; /* 10000 */
    cpy_r_r128 = (CPyPtr)((CPyPtr)cpy_r_r120 + offsetof(PyListObject, ob_item));
    cpy_r_r129 = *(CPyPtr *)cpy_r_r128;
    *(PyObject * *)cpy_r_r129 = cpy_r_r121;
    cpy_r_r130 = cpy_r_r129 + 8;
    *(PyObject * *)cpy_r_r130 = cpy_r_r122;
    cpy_r_r131 = cpy_r_r129 + 16;
    *(PyObject * *)cpy_r_r131 = cpy_r_r123;
    CPy_INCREF(cpy_r_r124);
    cpy_r_r132 = cpy_r_r129 + 24;
    *(PyObject * *)cpy_r_r132 = cpy_r_r124;
    CPy_INCREF(cpy_r_r125);
    cpy_r_r133 = cpy_r_r129 + 32;
    *(PyObject * *)cpy_r_r133 = cpy_r_r125;
    CPy_INCREF(cpy_r_r126);
    cpy_r_r134 = cpy_r_r129 + 40;
    *(PyObject * *)cpy_r_r134 = cpy_r_r126;
    CPy_INCREF(cpy_r_r127);
    cpy_r_r135 = cpy_r_r129 + 48;
    *(PyObject * *)cpy_r_r135 = cpy_r_r127;
    cpy_r_r136 = 0;
CPyL78: ;
    cpy_r_r137 = (CPyPtr)((CPyPtr)cpy_r_r120 + offsetof(PyVarObject, ob_size));
    cpy_r_r138 = *(int64_t *)cpy_r_r137;
    cpy_r_r139 = cpy_r_r136 < cpy_r_r138;
    if (!cpy_r_r139) goto CPyL198;
    cpy_r_r140 = (CPyPtr)((CPyPtr)cpy_r_r120 + offsetof(PyListObject, ob_item));
    cpy_r_r141 = *(CPyPtr *)cpy_r_r140;
    cpy_r_r142 = cpy_r_r136 * 8;
    cpy_r_r143 = cpy_r_r141 + cpy_r_r142;
    cpy_r_r144 = *(PyObject * *)cpy_r_r143;
    CPy_INCREF(cpy_r_r144);
    if (likely(PyLong_Check(cpy_r_r144)))
        cpy_r_r145 = CPyTagged_FromObject(cpy_r_r144);
    else {
        CPy_TypeError("int", cpy_r_r144); cpy_r_r145 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r144);
    if (unlikely(cpy_r_r145 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 309, CPyStatic_analysis___globals);
        goto CPyL199;
    }
    cpy_r_r146 = CPyTagged_StealAsObject(cpy_r_r145);
    cpy_r_n = cpy_r_r146;
    if (likely(PyLong_Check(cpy_r_n)))
        cpy_r_r147 = CPyTagged_FromObject(cpy_r_n);
    else {
        CPy_TypeError("int", cpy_r_n); cpy_r_r147 = CPY_INT_TAG;
    }
    if (unlikely(cpy_r_r147 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 310, CPyStatic_analysis___globals);
        goto CPyL200;
    }
    cpy_r_r148 = CPyDef_analysis___Analysis___lower_bound_counting(cpy_r_r147);
    CPyTagged_DECREF(cpy_r_r147);
    if (unlikely(cpy_r_r148 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 310, CPyStatic_analysis___globals);
        goto CPyL200;
    }
    cpy_r_r149 = CPyStatics[105]; /* 'ratio' */
    cpy_r_r150 = CPyDict_GetItem(cpy_r_r148, cpy_r_r149);
    if (unlikely(cpy_r_r150 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 311, CPyStatic_analysis___globals);
        goto CPyL201;
    }
    if (likely(PyLong_Check(cpy_r_n)))
        cpy_r_r151 = CPyTagged_FromObject(cpy_r_n);
    else {
        CPy_TypeError("int", cpy_r_n); cpy_r_r151 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_n);
    if (unlikely(cpy_r_r151 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 311, CPyStatic_analysis___globals);
        goto CPyL202;
    }
    cpy_r_r152 = CPyTagged_StealAsObject(cpy_r_r151);
    cpy_r_r153 = CPyDict_SetItem(cpy_r_r119, cpy_r_r152, cpy_r_r150);
    CPy_DECREF(cpy_r_r152);
    CPy_DECREF(cpy_r_r150);
    cpy_r_r154 = cpy_r_r153 >= 0;
    if (unlikely(!cpy_r_r154)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 311, CPyStatic_analysis___globals);
        goto CPyL203;
    }
    cpy_r_r155 = CPyStatics[105]; /* 'ratio' */
    cpy_r_r156 = CPyDict_GetItem(cpy_r_r148, cpy_r_r155);
    if (unlikely(cpy_r_r156 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 312, CPyStatic_analysis___globals);
        goto CPyL203;
    }
    cpy_r_r157 = PyFloat_FromDouble(cpy_r_best_lower);
    cpy_r_r158 = PyObject_RichCompare(cpy_r_r156, cpy_r_r157, 4);
    CPy_DECREF(cpy_r_r156);
    CPy_DECREF(cpy_r_r157);
    if (unlikely(cpy_r_r158 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 312, CPyStatic_analysis___globals);
        goto CPyL203;
    }
    cpy_r_r159 = PyObject_IsTrue(cpy_r_r158);
    CPy_DECREF(cpy_r_r158);
    cpy_r_r160 = cpy_r_r159 >= 0;
    if (unlikely(!cpy_r_r160)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 312, CPyStatic_analysis___globals);
        goto CPyL203;
    }
    cpy_r_r161 = cpy_r_r159;
    if (!cpy_r_r161) goto CPyL204;
    cpy_r_r162 = CPyStatics[105]; /* 'ratio' */
    cpy_r_r163 = CPyDict_GetItem(cpy_r_r148, cpy_r_r162);
    CPy_DECREF(cpy_r_r148);
    if (unlikely(cpy_r_r163 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 313, CPyStatic_analysis___globals);
        goto CPyL199;
    }
    cpy_r_r164 = PyFloat_AsDouble(cpy_r_r163);
    if (cpy_r_r164 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r163); cpy_r_r164 = -113.0;
    }
    CPy_DECREF(cpy_r_r163);
    cpy_r_r165 = cpy_r_r164 == -113.0;
    if (unlikely(cpy_r_r165)) goto CPyL92;
CPyL91: ;
    cpy_r_best_lower = cpy_r_r164;
    goto CPyL93;
CPyL92: ;
    cpy_r_r166 = PyErr_Occurred();
    if (unlikely(cpy_r_r166 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 313, CPyStatic_analysis___globals);
        goto CPyL199;
    } else
        goto CPyL91;
CPyL93: ;
    cpy_r_r167 = cpy_r_r136 + 1;
    cpy_r_r136 = cpy_r_r167;
    goto CPyL78;
CPyL94: ;
    cpy_r_r168 = PyList_New(0);
    if (unlikely(cpy_r_r168 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL197;
    }
    cpy_r_r169 = CPyStatics[136]; /* 'items' */
    PyObject *cpy_r_r170[1] = {cpy_r_r17};
    cpy_r_r171 = (PyObject **)&cpy_r_r170;
    cpy_r_r172 = PyObject_VectorcallMethod(cpy_r_r169, cpy_r_r171, 9223372036854775809ULL, 0);
    if (unlikely(cpy_r_r172 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL205;
    }
    cpy_r_r173 = PyObject_GetIter(cpy_r_r172);
    CPy_DECREF(cpy_r_r172);
    if (unlikely(cpy_r_r173 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL205;
    }
CPyL97: ;
    cpy_r_r174 = PyIter_Next(cpy_r_r173);
    if (cpy_r_r174 == NULL) goto CPyL206;
    cpy_r_r175 = PyObject_GetIter(cpy_r_r174);
    CPy_DECREF(cpy_r_r174);
    if (unlikely(cpy_r_r175 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL207;
    }
    cpy_r_r176 = PyIter_Next(cpy_r_r175);
    if (cpy_r_r176 == NULL) {
        goto CPyL208;
    } else
        goto CPyL102;
CPyL100: ;
    PyErr_SetString(PyExc_ValueError, "not enough values to unpack");
    cpy_r_r177 = 0;
    if (unlikely(!cpy_r_r177)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL166;
    }
    CPy_Unreachable();
CPyL102: ;
    cpy_r_r178 = PyIter_Next(cpy_r_r175);
    if (cpy_r_r178 == NULL) {
        goto CPyL209;
    } else
        goto CPyL105;
CPyL103: ;
    PyErr_SetString(PyExc_ValueError, "not enough values to unpack");
    cpy_r_r179 = 0;
    if (unlikely(!cpy_r_r179)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL166;
    }
    CPy_Unreachable();
CPyL105: ;
    cpy_r_r180 = PyIter_Next(cpy_r_r175);
    CPy_DECREF(cpy_r_r175);
    if (cpy_r_r180 == NULL) {
        goto CPyL108;
    } else
        goto CPyL210;
CPyL106: ;
    PyErr_SetString(PyExc_ValueError, "too many values to unpack");
    cpy_r_r181 = 0;
    if (unlikely(!cpy_r_r181)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL166;
    }
    CPy_Unreachable();
CPyL108: ;
    cpy_r_r182 = CPyStatics[213]; /* 4 */
    cpy_r_r183 = PyObject_RichCompare(cpy_r_r176, cpy_r_r182, 5);
    if (unlikely(cpy_r_r183 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL211;
    }
    cpy_r_r184 = PyObject_IsTrue(cpy_r_r183);
    CPy_DECREF(cpy_r_r183);
    cpy_r_r185 = cpy_r_r184 >= 0;
    if (unlikely(!cpy_r_r185)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL211;
    }
    cpy_r_r186 = cpy_r_r184;
    if (!cpy_r_r186) goto CPyL212;
    cpy_r_r187 = PyNumber_TrueDivide(cpy_r_r178, cpy_r_r176);
    CPy_DECREF(cpy_r_r178);
    CPy_DECREF(cpy_r_r176);
    if (unlikely(cpy_r_r187 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL207;
    }
    cpy_r_r188 = PyList_Append(cpy_r_r168, cpy_r_r187);
    CPy_DECREF(cpy_r_r187);
    cpy_r_r189 = cpy_r_r188 >= 0;
    if (unlikely(!cpy_r_r189)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL207;
    } else
        goto CPyL97;
CPyL113: ;
    cpy_r_r190 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r190)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 317, CPyStatic_analysis___globals);
        goto CPyL205;
    }
    cpy_r_r191 = CPyModule_builtins;
    cpy_r_r192 = CPyStatics[33]; /* 'max' */
    cpy_r_r193 = CPyObject_GetAttr(cpy_r_r191, cpy_r_r192);
    if (unlikely(cpy_r_r193 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 316, CPyStatic_analysis___globals);
        goto CPyL205;
    }
    cpy_r_r194 = PyFloat_FromDouble(0.0);
    PyObject *cpy_r_r195[2] = {cpy_r_r168, cpy_r_r194};
    cpy_r_r196 = (PyObject **)&cpy_r_r195;
    cpy_r_r197 = CPyStatics[228]; /* ('default',) */
    cpy_r_r198 = PyObject_Vectorcall(cpy_r_r193, cpy_r_r196, 1, cpy_r_r197);
    CPy_DECREF(cpy_r_r193);
    if (unlikely(cpy_r_r198 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 316, CPyStatic_analysis___globals);
        goto CPyL213;
    }
    CPy_DECREF_NO_IMM(cpy_r_r168);
    CPy_DECREF(cpy_r_r194);
    cpy_r_empirical_lower = cpy_r_r198;
    cpy_r_r199 = PyFloat_FromDouble(cpy_r_best_lower);
    cpy_r_r200 = PyObject_RichCompare(cpy_r_empirical_lower, cpy_r_r199, 4);
    CPy_DECREF(cpy_r_r199);
    if (unlikely(cpy_r_r200 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 320, CPyStatic_analysis___globals);
        goto CPyL214;
    }
    cpy_r_r201 = PyObject_IsTrue(cpy_r_r200);
    CPy_DECREF(cpy_r_r200);
    cpy_r_r202 = cpy_r_r201 >= 0;
    if (unlikely(!cpy_r_r202)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 320, CPyStatic_analysis___globals);
        goto CPyL214;
    }
    cpy_r_r203 = cpy_r_r201;
    if (!cpy_r_r203) goto CPyL215;
    cpy_r_r204 = cpy_r_empirical_lower;
    goto CPyL121;
CPyL120: ;
    cpy_r_r205 = PyFloat_FromDouble(cpy_r_best_lower);
    cpy_r_r204 = cpy_r_r205;
CPyL121: ;
    cpy_r_r206 = PyFloat_AsDouble(cpy_r_r204);
    if (cpy_r_r206 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r204); cpy_r_r206 = -113.0;
    }
    CPy_DECREF(cpy_r_r204);
    cpy_r_r207 = cpy_r_r206 == -113.0;
    if (unlikely(cpy_r_r207)) goto CPyL123;
CPyL122: ;
    cpy_r_best_lower = cpy_r_r206;
    cpy_r_r208 = CPyStatics[139]; /* 'c2_upper' */
    cpy_r_r209 = CPyModule_builtins;
    cpy_r_r210 = CPyStatics[106]; /* 'round' */
    cpy_r_r211 = CPyObject_GetAttr(cpy_r_r209, cpy_r_r210);
    if (unlikely(cpy_r_r211 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 323, CPyStatic_analysis___globals);
        goto CPyL197;
    } else
        goto CPyL124;
CPyL123: ;
    cpy_r_r212 = PyErr_Occurred();
    if (unlikely(cpy_r_r212 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 320, CPyStatic_analysis___globals);
        goto CPyL197;
    } else
        goto CPyL122;
CPyL124: ;
    cpy_r_r213 = PyFloat_FromDouble(cpy_r_best_upper);
    cpy_r_r214 = CPyStatics[216]; /* 8 */
    PyObject *cpy_r_r215[2] = {cpy_r_r213, cpy_r_r214};
    cpy_r_r216 = (PyObject **)&cpy_r_r215;
    cpy_r_r217 = PyObject_Vectorcall(cpy_r_r211, cpy_r_r216, 2, 0);
    CPy_DECREF(cpy_r_r211);
    if (unlikely(cpy_r_r217 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 323, CPyStatic_analysis___globals);
        goto CPyL216;
    }
    CPy_DECREF(cpy_r_r213);
    cpy_r_r218 = PyFloat_AsDouble(cpy_r_r217);
    if (cpy_r_r218 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r217); cpy_r_r218 = -113.0;
    }
    CPy_DECREF(cpy_r_r217);
    cpy_r_r219 = cpy_r_r218 == -113.0;
    if (unlikely(cpy_r_r219)) goto CPyL127;
CPyL126: ;
    cpy_r_r220 = CPyStatics[140]; /* 'c2_lower' */
    cpy_r_r221 = PyFloat_FromDouble(cpy_r_best_lower);
    cpy_r_r222 = CPyModule_builtins;
    cpy_r_r223 = CPyStatics[106]; /* 'round' */
    cpy_r_r224 = CPyObject_GetAttr(cpy_r_r222, cpy_r_r223);
    if (unlikely(cpy_r_r224 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 324, CPyStatic_analysis___globals);
        goto CPyL217;
    } else
        goto CPyL128;
CPyL127: ;
    cpy_r_r225 = PyErr_Occurred();
    if (unlikely(cpy_r_r225 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 323, CPyStatic_analysis___globals);
        goto CPyL197;
    } else
        goto CPyL126;
CPyL128: ;
    cpy_r_r226 = CPyStatics[216]; /* 8 */
    PyObject *cpy_r_r227[2] = {cpy_r_r221, cpy_r_r226};
    cpy_r_r228 = (PyObject **)&cpy_r_r227;
    cpy_r_r229 = PyObject_Vectorcall(cpy_r_r224, cpy_r_r228, 2, 0);
    CPy_DECREF(cpy_r_r224);
    if (unlikely(cpy_r_r229 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 324, CPyStatic_analysis___globals);
        goto CPyL217;
    }
    CPy_DECREF(cpy_r_r221);
    cpy_r_r230 = CPyStatics[141]; /* 'c2_fekete' */
    cpy_r_r231 = CPyModule_builtins;
    cpy_r_r232 = CPyStatics[106]; /* 'round' */
    cpy_r_r233 = CPyObject_GetAttr(cpy_r_r231, cpy_r_r232);
    if (unlikely(cpy_r_r233 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 325, CPyStatic_analysis___globals);
        goto CPyL218;
    }
    cpy_r_r234 = CPyStatics[216]; /* 8 */
    PyObject *cpy_r_r235[2] = {cpy_r_fekete, cpy_r_r234};
    cpy_r_r236 = (PyObject **)&cpy_r_r235;
    cpy_r_r237 = PyObject_Vectorcall(cpy_r_r233, cpy_r_r236, 2, 0);
    CPy_DECREF(cpy_r_r233);
    if (unlikely(cpy_r_r237 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 325, CPyStatic_analysis___globals);
        goto CPyL218;
    }
    cpy_r_r238 = CPyStatics[142]; /* 'c2_interval' */
    cpy_r_r239 = PyFloat_FromDouble(cpy_r_best_lower);
    cpy_r_r240 = CPyModule_builtins;
    cpy_r_r241 = CPyStatics[106]; /* 'round' */
    cpy_r_r242 = CPyObject_GetAttr(cpy_r_r240, cpy_r_r241);
    if (unlikely(cpy_r_r242 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 326, CPyStatic_analysis___globals);
        goto CPyL219;
    }
    cpy_r_r243 = CPyStatics[216]; /* 8 */
    PyObject *cpy_r_r244[2] = {cpy_r_r239, cpy_r_r243};
    cpy_r_r245 = (PyObject **)&cpy_r_r244;
    cpy_r_r246 = PyObject_Vectorcall(cpy_r_r242, cpy_r_r245, 2, 0);
    CPy_DECREF(cpy_r_r242);
    if (unlikely(cpy_r_r246 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 326, CPyStatic_analysis___globals);
        goto CPyL219;
    }
    CPy_DECREF(cpy_r_r239);
    cpy_r_r247 = PyFloat_FromDouble(cpy_r_best_upper);
    cpy_r_r248 = PyObject_RichCompare(cpy_r_fekete, cpy_r_r247, 0);
    CPy_DECREF(cpy_r_r247);
    if (unlikely(cpy_r_r248 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 326, CPyStatic_analysis___globals);
        goto CPyL220;
    }
    cpy_r_r249 = PyObject_IsTrue(cpy_r_r248);
    CPy_DECREF(cpy_r_r248);
    cpy_r_r250 = cpy_r_r249 >= 0;
    if (unlikely(!cpy_r_r250)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 326, CPyStatic_analysis___globals);
        goto CPyL220;
    }
    cpy_r_r251 = cpy_r_r249;
    if (!cpy_r_r251) goto CPyL221;
    cpy_r_r252 = cpy_r_fekete;
    goto CPyL138;
CPyL137: ;
    cpy_r_r253 = PyFloat_FromDouble(cpy_r_best_upper);
    cpy_r_r252 = cpy_r_r253;
CPyL138: ;
    cpy_r_r254 = CPyModule_builtins;
    cpy_r_r255 = CPyStatics[106]; /* 'round' */
    cpy_r_r256 = CPyObject_GetAttr(cpy_r_r254, cpy_r_r255);
    if (unlikely(cpy_r_r256 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 326, CPyStatic_analysis___globals);
        goto CPyL222;
    }
    cpy_r_r257 = CPyStatics[216]; /* 8 */
    PyObject *cpy_r_r258[2] = {cpy_r_r252, cpy_r_r257};
    cpy_r_r259 = (PyObject **)&cpy_r_r258;
    cpy_r_r260 = PyObject_Vectorcall(cpy_r_r256, cpy_r_r259, 2, 0);
    CPy_DECREF(cpy_r_r256);
    if (unlikely(cpy_r_r260 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 326, CPyStatic_analysis___globals);
        goto CPyL222;
    }
    CPy_DECREF(cpy_r_r252);
    cpy_r_r261.f0 = cpy_r_r246;
    cpy_r_r261.f1 = cpy_r_r260;
    cpy_r_r262 = CPyStatics[114]; /* 'f_table' */
    cpy_r_r263 = CPyStatics[118]; /* 'g_ratios' */
    cpy_r_r264 = PyDict_New();
    if (unlikely(cpy_r_r264 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 328, CPyStatic_analysis___globals);
        goto CPyL223;
    }
    cpy_r_r265 = 0;
    cpy_r_r266 = PyDict_Size(cpy_r_r18);
    cpy_r_r267 = CPyDict_GetItemsIter(cpy_r_r18);
    if (unlikely(cpy_r_r267 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 328, CPyStatic_analysis___globals);
        goto CPyL224;
    }
CPyL142: ;
    cpy_r_r268 = CPyDict_NextItem(cpy_r_r267, cpy_r_r265);
    cpy_r_r269 = cpy_r_r268.f1;
    cpy_r_r265 = cpy_r_r269;
    cpy_r_r270 = cpy_r_r268.f0;
    if (!cpy_r_r270) goto CPyL225;
    cpy_r_r271 = cpy_r_r268.f2;
    CPy_INCREF(cpy_r_r271);
    cpy_r_r272 = cpy_r_r268.f3;
    CPy_INCREF(cpy_r_r272);
    CPy_DECREF(cpy_r_r268.f2);
    CPy_DECREF(cpy_r_r268.f3);
    cpy_r_r273 = CPyModule_builtins;
    cpy_r_r274 = CPyStatics[106]; /* 'round' */
    cpy_r_r275 = CPyObject_GetAttr(cpy_r_r273, cpy_r_r274);
    if (unlikely(cpy_r_r275 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 328, CPyStatic_analysis___globals);
        goto CPyL226;
    }
    cpy_r_r276 = CPyStatics[216]; /* 8 */
    PyObject *cpy_r_r277[2] = {cpy_r_r272, cpy_r_r276};
    cpy_r_r278 = (PyObject **)&cpy_r_r277;
    cpy_r_r279 = PyObject_Vectorcall(cpy_r_r275, cpy_r_r278, 2, 0);
    CPy_DECREF(cpy_r_r275);
    if (unlikely(cpy_r_r279 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 328, CPyStatic_analysis___globals);
        goto CPyL226;
    }
    CPy_DECREF(cpy_r_r272);
    cpy_r_r280 = PyDict_SetItem(cpy_r_r264, cpy_r_r271, cpy_r_r279);
    CPy_DECREF(cpy_r_r271);
    CPy_DECREF(cpy_r_r279);
    cpy_r_r281 = cpy_r_r280 >= 0;
    if (unlikely(!cpy_r_r281)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 328, CPyStatic_analysis___globals);
        goto CPyL227;
    }
    cpy_r_r282 = CPyDict_CheckSize(cpy_r_r18, cpy_r_r266);
    if (unlikely(!cpy_r_r282)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 328, CPyStatic_analysis___globals);
        goto CPyL227;
    } else
        goto CPyL142;
CPyL147: ;
    cpy_r_r283 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r283)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 328, CPyStatic_analysis___globals);
        goto CPyL228;
    }
    cpy_r_r284 = CPyStatics[143]; /* 'upper_bounds' */
    cpy_r_r285 = PyDict_New();
    if (unlikely(cpy_r_r285 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 329, CPyStatic_analysis___globals);
        goto CPyL228;
    }
    cpy_r_r286 = 0;
    cpy_r_r287 = PyDict_Size(cpy_r_r55);
    cpy_r_r288 = CPyDict_GetItemsIter(cpy_r_r55);
    if (unlikely(cpy_r_r288 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 329, CPyStatic_analysis___globals);
        goto CPyL229;
    }
CPyL150: ;
    cpy_r_r289 = CPyDict_NextItem(cpy_r_r288, cpy_r_r286);
    cpy_r_r290 = cpy_r_r289.f1;
    cpy_r_r286 = cpy_r_r290;
    cpy_r_r291 = cpy_r_r289.f0;
    if (!cpy_r_r291) goto CPyL230;
    cpy_r_r292 = cpy_r_r289.f2;
    CPy_INCREF(cpy_r_r292);
    cpy_r_r293 = cpy_r_r289.f3;
    CPy_INCREF(cpy_r_r293);
    CPy_DECREF(cpy_r_r289.f2);
    CPy_DECREF(cpy_r_r289.f3);
    PyObject *__tmp226;
    if (unlikely(!(PyTuple_Check(cpy_r_r292) && PyTuple_GET_SIZE(cpy_r_r292) == 2))) {
        __tmp226 = NULL;
        goto __LL227;
    }
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r292, 0))))
        __tmp226 = PyTuple_GET_ITEM(cpy_r_r292, 0);
    else {
        __tmp226 = NULL;
    }
    if (__tmp226 == NULL) goto __LL227;
    if (likely(PyLong_Check(PyTuple_GET_ITEM(cpy_r_r292, 1))))
        __tmp226 = PyTuple_GET_ITEM(cpy_r_r292, 1);
    else {
        __tmp226 = NULL;
    }
    if (__tmp226 == NULL) goto __LL227;
    __tmp226 = cpy_r_r292;
__LL227: ;
    if (unlikely(__tmp226 == NULL)) {
        CPy_TypeError("tuple[int, int]", cpy_r_r292); cpy_r_r294 = (tuple_T2II) { CPY_INT_TAG, CPY_INT_TAG };
    } else {
        PyObject *__tmp228 = PyTuple_GET_ITEM(cpy_r_r292, 0);
        CPyTagged __tmp229;
        if (likely(PyLong_Check(__tmp228)))
            __tmp229 = CPyTagged_FromObject(__tmp228);
        else {
            CPy_TypeError("int", __tmp228); __tmp229 = CPY_INT_TAG;
        }
        cpy_r_r294.f0 = __tmp229;
        PyObject *__tmp230 = PyTuple_GET_ITEM(cpy_r_r292, 1);
        CPyTagged __tmp231;
        if (likely(PyLong_Check(__tmp230)))
            __tmp231 = CPyTagged_FromObject(__tmp230);
        else {
            CPy_TypeError("int", __tmp230); __tmp231 = CPY_INT_TAG;
        }
        cpy_r_r294.f1 = __tmp231;
    }
    CPy_DECREF(cpy_r_r292);
    if (unlikely(cpy_r_r294.f0 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 329, CPyStatic_analysis___globals);
        goto CPyL231;
    }
    cpy_r_r295 = PyFloat_AsDouble(cpy_r_r293);
    if (cpy_r_r295 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r293); cpy_r_r295 = -113.0;
    }
    CPy_DECREF(cpy_r_r293);
    cpy_r_r296 = cpy_r_r295 == -113.0;
    if (unlikely(cpy_r_r296)) goto CPyL154;
CPyL153: ;
    cpy_r_r297 = cpy_r_r294.f0;
    CPyTagged_INCREF(cpy_r_r297);
    cpy_r_r298 = cpy_r_r294.f1;
    CPyTagged_INCREF(cpy_r_r298);
    CPyTagged_DECREF(cpy_r_r294.f0);
    CPyTagged_DECREF(cpy_r_r294.f1);
    cpy_r_r299 = CPyStatics[144]; /* '(' */
    cpy_r_r300 = CPyTagged_Str(cpy_r_r297);
    CPyTagged_DECREF(cpy_r_r297);
    if (unlikely(cpy_r_r300 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 330, CPyStatic_analysis___globals);
        goto CPyL232;
    } else
        goto CPyL155;
CPyL154: ;
    cpy_r_r301 = PyErr_Occurred();
    if (unlikely(cpy_r_r301 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 329, CPyStatic_analysis___globals);
        goto CPyL233;
    } else
        goto CPyL153;
CPyL155: ;
    cpy_r_r302 = CPyStatics[37]; /* ',' */
    cpy_r_r303 = CPyTagged_Str(cpy_r_r298);
    CPyTagged_DECREF(cpy_r_r298);
    if (unlikely(cpy_r_r303 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 330, CPyStatic_analysis___globals);
        goto CPyL234;
    }
    cpy_r_r304 = CPyStatics[5]; /* ')' */
    cpy_r_r305 = CPyStr_Build(5, cpy_r_r299, cpy_r_r300, cpy_r_r302, cpy_r_r303, cpy_r_r304);
    CPy_DECREF(cpy_r_r300);
    CPy_DECREF(cpy_r_r303);
    if (unlikely(cpy_r_r305 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 330, CPyStatic_analysis___globals);
        goto CPyL235;
    }
    cpy_r_r306 = CPyModule_builtins;
    cpy_r_r307 = CPyStatics[106]; /* 'round' */
    cpy_r_r308 = CPyObject_GetAttr(cpy_r_r306, cpy_r_r307);
    if (unlikely(cpy_r_r308 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 330, CPyStatic_analysis___globals);
        goto CPyL236;
    }
    cpy_r_r309 = PyFloat_FromDouble(cpy_r_r295);
    cpy_r_r310 = CPyStatics[216]; /* 8 */
    PyObject *cpy_r_r311[2] = {cpy_r_r309, cpy_r_r310};
    cpy_r_r312 = (PyObject **)&cpy_r_r311;
    cpy_r_r313 = PyObject_Vectorcall(cpy_r_r308, cpy_r_r312, 2, 0);
    CPy_DECREF(cpy_r_r308);
    if (unlikely(cpy_r_r313 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 330, CPyStatic_analysis___globals);
        goto CPyL237;
    }
    CPy_DECREF(cpy_r_r309);
    cpy_r_r314 = PyFloat_AsDouble(cpy_r_r313);
    if (cpy_r_r314 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r313); cpy_r_r314 = -113.0;
    }
    CPy_DECREF(cpy_r_r313);
    cpy_r_r315 = cpy_r_r314 == -113.0;
    if (unlikely(cpy_r_r315)) goto CPyL161;
CPyL160: ;
    cpy_r_r316 = PyFloat_FromDouble(cpy_r_r314);
    cpy_r_r317 = PyDict_SetItem(cpy_r_r285, cpy_r_r305, cpy_r_r316);
    CPy_DECREF(cpy_r_r305);
    CPy_DECREF(cpy_r_r316);
    cpy_r_r318 = cpy_r_r317 >= 0;
    if (unlikely(!cpy_r_r318)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 329, CPyStatic_analysis___globals);
        goto CPyL235;
    } else
        goto CPyL162;
CPyL161: ;
    cpy_r_r319 = PyErr_Occurred();
    if (unlikely(cpy_r_r319 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 330, CPyStatic_analysis___globals);
        goto CPyL236;
    } else
        goto CPyL160;
CPyL162: ;
    cpy_r_r320 = CPyDict_CheckSize(cpy_r_r55, cpy_r_r287);
    if (unlikely(!cpy_r_r320)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 329, CPyStatic_analysis___globals);
        goto CPyL235;
    } else
        goto CPyL150;
CPyL163: ;
    cpy_r_r321 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r321)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 329, CPyStatic_analysis___globals);
        goto CPyL238;
    }
    cpy_r_r322 = CPyStatics[145]; /* 'lower_bounds' */
    cpy_r_r323 = PyFloat_FromDouble(cpy_r_r218);
    cpy_r_r324 = PyTuple_New(2);
    if (unlikely(cpy_r_r324 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp232 = cpy_r_r261.f0;
    PyTuple_SET_ITEM(cpy_r_r324, 0, __tmp232);
    PyObject *__tmp233 = cpy_r_r261.f1;
    PyTuple_SET_ITEM(cpy_r_r324, 1, __tmp233);
    cpy_r_r325 = CPyDict_Build(8, cpy_r_r208, cpy_r_r323, cpy_r_r220, cpy_r_r229, cpy_r_r230, cpy_r_r237, cpy_r_r238, cpy_r_r324, cpy_r_r262, cpy_r_r17, cpy_r_r263, cpy_r_r264, cpy_r_r284, cpy_r_r285, cpy_r_r322, cpy_r_r119);
    CPy_DECREF(cpy_r_r323);
    CPy_DECREF(cpy_r_r229);
    CPy_DECREF(cpy_r_r237);
    CPy_DECREF(cpy_r_r324);
    CPy_DECREF(cpy_r_r17);
    CPy_DECREF(cpy_r_r264);
    CPy_DECREF(cpy_r_r285);
    CPy_DECREF(cpy_r_r119);
    if (unlikely(cpy_r_r325 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 322, CPyStatic_analysis___globals);
        goto CPyL166;
    }
    return cpy_r_r325;
CPyL166: ;
    cpy_r_r326 = NULL;
    return cpy_r_r326;
CPyL167: ;
    CPyTagged_INCREF(cpy_r_max_n);
    goto CPyL2;
CPyL168: ;
    CPyTagged_INCREF(cpy_r_num_threads);
    goto CPyL4;
CPyL169: ;
    CPy_INCREF(cpy_r_progress_callback);
    goto CPyL6;
CPyL170: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPyTagged_DecRef(cpy_r_num_threads);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    goto CPyL166;
CPyL171: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r5);
    goto CPyL166;
CPyL172: ;
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r8);
    CPy_DecRef(cpy_r_r10);
    goto CPyL166;
CPyL173: ;
    CPy_DecRef(cpy_r_r17);
    goto CPyL166;
CPyL174: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    goto CPyL166;
CPyL175: ;
    CPy_DECREF(cpy_r_r23);
    goto CPyL28;
CPyL176: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_r23);
    goto CPyL166;
CPyL177: ;
    CPy_DECREF(cpy_r_r17);
    CPy_DECREF(cpy_r_r18);
    CPy_DECREF(cpy_r_r23);
    CPy_DECREF(cpy_r_r25);
    goto CPyL17;
CPyL178: ;
    CPy_DECREF(cpy_r_r17);
    CPy_DECREF(cpy_r_r18);
    CPy_DECREF(cpy_r_r23);
    CPy_DECREF(cpy_r_r25);
    CPy_DECREF(cpy_r_n);
    goto CPyL20;
CPyL179: ;
    CPy_DECREF(cpy_r_r17);
    CPy_DECREF(cpy_r_r18);
    CPy_DECREF(cpy_r_r23);
    CPy_DECREF(cpy_r_n);
    CPy_DECREF(cpy_r_r28);
    CPy_DECREF(cpy_r_r30);
    goto CPyL23;
CPyL180: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_r23);
    CPy_DecRef(cpy_r_n);
    goto CPyL166;
CPyL181: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_r41);
    goto CPyL166;
CPyL182: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    goto CPyL166;
CPyL183: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    goto CPyL166;
CPyL184: ;
    CPy_DECREF_NO_IMM(cpy_r_r65);
    goto CPyL75;
CPyL185: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r65);
    goto CPyL166;
CPyL186: ;
    CPy_DECREF(cpy_r_n);
    goto CPyL74;
CPyL187: ;
    CPy_DECREF(cpy_r_n);
    CPy_DECREF(cpy_r_r82);
    goto CPyL73;
CPyL188: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r65);
    CPy_DecRef(cpy_r_r82);
    goto CPyL166;
CPyL189: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r65);
    CPy_DecRef(cpy_r_r82);
    CPy_DecRef(cpy_r_r86);
    goto CPyL166;
CPyL190: ;
    CPy_DECREF(cpy_r_r86);
    goto CPyL50;
CPyL191: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r65);
    CPy_DecRef(cpy_r_r82);
    CPy_DecRef(cpy_r_r86);
    CPyTagged_DecRef(cpy_r_r96);
    goto CPyL166;
CPyL192: ;
    CPy_DECREF(cpy_r_r86);
    CPy_DECREF(cpy_r_r98);
    goto CPyL50;
CPyL193: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r65);
    CPy_DecRef(cpy_r_r82);
    CPy_DecRef(cpy_r_r86);
    CPyTagged_DecRef(cpy_r_r101);
    goto CPyL166;
CPyL194: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r65);
    CPy_DecRef(cpy_r_r82);
    CPy_DecRef(cpy_r_r104);
    goto CPyL166;
CPyL195: ;
    CPy_DECREF(cpy_r_r104);
    goto CPyL50;
CPyL196: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r65);
    goto CPyL166;
CPyL197: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    goto CPyL166;
CPyL198: ;
    CPy_DECREF_NO_IMM(cpy_r_r120);
    goto CPyL94;
CPyL199: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r120);
    goto CPyL166;
CPyL200: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r120);
    goto CPyL166;
CPyL201: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_n);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r120);
    CPy_DecRef(cpy_r_r148);
    goto CPyL166;
CPyL202: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r120);
    CPy_DecRef(cpy_r_r148);
    CPy_DecRef(cpy_r_r150);
    goto CPyL166;
CPyL203: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r120);
    CPy_DecRef(cpy_r_r148);
    goto CPyL166;
CPyL204: ;
    CPy_DECREF(cpy_r_r148);
    goto CPyL93;
CPyL205: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r168);
    goto CPyL166;
CPyL206: ;
    CPy_DECREF(cpy_r_r173);
    goto CPyL113;
CPyL207: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r168);
    CPy_DecRef(cpy_r_r173);
    goto CPyL166;
CPyL208: ;
    CPy_DECREF(cpy_r_r17);
    CPy_DECREF(cpy_r_r18);
    CPy_DECREF(cpy_r_fekete);
    CPy_DECREF(cpy_r_r55);
    CPy_DECREF(cpy_r_r119);
    CPy_DECREF_NO_IMM(cpy_r_r168);
    CPy_DECREF(cpy_r_r173);
    CPy_DECREF(cpy_r_r175);
    goto CPyL100;
CPyL209: ;
    CPy_DECREF(cpy_r_r17);
    CPy_DECREF(cpy_r_r18);
    CPy_DECREF(cpy_r_fekete);
    CPy_DECREF(cpy_r_r55);
    CPy_DECREF(cpy_r_r119);
    CPy_DECREF_NO_IMM(cpy_r_r168);
    CPy_DECREF(cpy_r_r173);
    CPy_DECREF(cpy_r_r175);
    CPy_DECREF(cpy_r_r176);
    goto CPyL103;
CPyL210: ;
    CPy_DECREF(cpy_r_r17);
    CPy_DECREF(cpy_r_r18);
    CPy_DECREF(cpy_r_fekete);
    CPy_DECREF(cpy_r_r55);
    CPy_DECREF(cpy_r_r119);
    CPy_DECREF_NO_IMM(cpy_r_r168);
    CPy_DECREF(cpy_r_r173);
    CPy_DECREF(cpy_r_r176);
    CPy_DECREF(cpy_r_r178);
    CPy_DECREF(cpy_r_r180);
    goto CPyL106;
CPyL211: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r168);
    CPy_DecRef(cpy_r_r173);
    CPy_DecRef(cpy_r_r176);
    CPy_DecRef(cpy_r_r178);
    goto CPyL166;
CPyL212: ;
    CPy_DECREF(cpy_r_r176);
    CPy_DECREF(cpy_r_r178);
    goto CPyL97;
CPyL213: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r168);
    CPy_DecRef(cpy_r_r194);
    goto CPyL166;
CPyL214: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_empirical_lower);
    goto CPyL166;
CPyL215: ;
    CPy_DECREF(cpy_r_empirical_lower);
    goto CPyL120;
CPyL216: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r213);
    goto CPyL166;
CPyL217: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r221);
    goto CPyL166;
CPyL218: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    goto CPyL166;
CPyL219: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r239);
    goto CPyL166;
CPyL220: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_fekete);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r246);
    goto CPyL166;
CPyL221: ;
    CPy_DECREF(cpy_r_fekete);
    goto CPyL137;
CPyL222: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r246);
    CPy_DecRef(cpy_r_r252);
    goto CPyL166;
CPyL223: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    goto CPyL166;
CPyL224: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    goto CPyL166;
CPyL225: ;
    CPy_DECREF(cpy_r_r18);
    CPy_DECREF(cpy_r_r267);
    CPy_DECREF(cpy_r_r268.f2);
    CPy_DECREF(cpy_r_r268.f3);
    goto CPyL147;
CPyL226: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    CPy_DecRef(cpy_r_r267);
    CPy_DecRef(cpy_r_r271);
    CPy_DecRef(cpy_r_r272);
    goto CPyL166;
CPyL227: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r18);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    CPy_DecRef(cpy_r_r267);
    goto CPyL166;
CPyL228: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    goto CPyL166;
CPyL229: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    CPy_DecRef(cpy_r_r285);
    goto CPyL166;
CPyL230: ;
    CPy_DECREF(cpy_r_r55);
    CPy_DECREF(cpy_r_r288);
    CPy_DECREF(cpy_r_r289.f2);
    CPy_DECREF(cpy_r_r289.f3);
    goto CPyL163;
CPyL231: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    CPy_DecRef(cpy_r_r285);
    CPy_DecRef(cpy_r_r288);
    CPy_DecRef(cpy_r_r293);
    goto CPyL166;
CPyL232: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    CPy_DecRef(cpy_r_r285);
    CPy_DecRef(cpy_r_r288);
    CPyTagged_DecRef(cpy_r_r298);
    goto CPyL166;
CPyL233: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    CPy_DecRef(cpy_r_r285);
    CPy_DecRef(cpy_r_r288);
    CPyTagged_DecRef(cpy_r_r294.f0);
    CPyTagged_DecRef(cpy_r_r294.f1);
    goto CPyL166;
CPyL234: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    CPy_DecRef(cpy_r_r285);
    CPy_DecRef(cpy_r_r288);
    CPy_DecRef(cpy_r_r300);
    goto CPyL166;
CPyL235: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    CPy_DecRef(cpy_r_r285);
    CPy_DecRef(cpy_r_r288);
    goto CPyL166;
CPyL236: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    CPy_DecRef(cpy_r_r285);
    CPy_DecRef(cpy_r_r288);
    CPy_DecRef(cpy_r_r305);
    goto CPyL166;
CPyL237: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r55);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    CPy_DecRef(cpy_r_r285);
    CPy_DecRef(cpy_r_r288);
    CPy_DecRef(cpy_r_r305);
    CPy_DecRef(cpy_r_r309);
    goto CPyL166;
CPyL238: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r119);
    CPy_DecRef(cpy_r_r229);
    CPy_DecRef(cpy_r_r237);
    CPy_DecRef(cpy_r_r261.f0);
    CPy_DecRef(cpy_r_r261.f1);
    CPy_DecRef(cpy_r_r264);
    CPy_DecRef(cpy_r_r285);
    goto CPyL166;
}
                
                PyObject *CPyPy_analysis___Analysis___estimate_constant(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    PyObject *obj_self = self;
                    static const char * const kwlist[] = {"max_n", "num_threads", "progress_callback", 0};
                    static CPyArg_Parser parser = {"|OOO:estimate_constant", kwlist, 0};
                    PyObject *obj_max_n = NULL;
                    PyObject *obj_num_threads = NULL;
                    PyObject *obj_progress_callback = NULL;
                    if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_max_n, &obj_num_threads, &obj_progress_callback)) {
                        return NULL;
                    }
                    PyObject *arg_self;
                    if (likely(Py_TYPE(obj_self) == CPyType_analysis___Analysis))
                        arg_self = obj_self;
                    else {
                        CPy_TypeError("tandem.analysis.Analysis", obj_self); 
                        goto fail;
                    }
                    CPyTagged arg_max_n;
                    if (obj_max_n == NULL) {
                        arg_max_n = CPY_INT_TAG;
                    } else if (likely(PyLong_Check(obj_max_n)))
                        arg_max_n = CPyTagged_BorrowFromObject(obj_max_n);
                    else {
                        CPy_TypeError("int", obj_max_n); goto fail;
                    }
                    CPyTagged arg_num_threads;
                    if (obj_num_threads == NULL) {
                        arg_num_threads = CPY_INT_TAG;
                    } else if (likely(PyLong_Check(obj_num_threads)))
                        arg_num_threads = CPyTagged_BorrowFromObject(obj_num_threads);
                    else {
                        CPy_TypeError("int", obj_num_threads); goto fail;
                    }
                    PyObject *arg_progress_callback;
                    if (obj_progress_callback == NULL) {
                        arg_progress_callback = NULL;
                        goto __LL234;
                    }
                    arg_progress_callback = obj_progress_callback;
                    if (arg_progress_callback != NULL) goto __LL234;
                    if (obj_progress_callback == Py_None)
                        arg_progress_callback = obj_progress_callback;
                    else {
                        arg_progress_callback = NULL;
                    }
                    if (arg_progress_callback != NULL) goto __LL234;
                    CPy_TypeError("object or None", obj_progress_callback); 
                    goto fail;
__LL234: ;
                    PyObject *retval = CPyDef_analysis___Analysis___estimate_constant(arg_self, arg_max_n, arg_num_threads, arg_progress_callback);
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "estimate_constant", 241, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis____compute_f_n_m_from_store(PyObject *cpy_r_self, CPyTagged cpy_r_n, CPyTagged cpy_r_m) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject **cpy_r_r4;
    PyObject *cpy_r_r5;
    char cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    CPyTagged cpy_r_r9;
    CPyTagged cpy_r_r10;
    CPyTagged cpy_r_r11;
    CPyTagged cpy_r_ln;
    int64_t cpy_r_r12;
    char cpy_r_r13;
    int64_t cpy_r_r14;
    char cpy_r_r15;
    char cpy_r_r16;
    char cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    int32_t cpy_r_r20;
    char cpy_r_r21;
    CPyTagged cpy_r_r22;
    CPyTagged cpy_r_r23;
    CPyTagged cpy_r_val;
    int64_t cpy_r_r24;
    char cpy_r_r25;
    int64_t cpy_r_r26;
    char cpy_r_r27;
    char cpy_r_r28;
    char cpy_r_r29;
    PyObject *cpy_r_r30;
    char cpy_r_r31;
    int64_t cpy_r_r32;
    char cpy_r_r33;
    int64_t cpy_r_r34;
    char cpy_r_r35;
    char cpy_r_r36;
    char cpy_r_r37;
    char cpy_r_r38;
    PyObject *cpy_r_r39;
    PyObject *cpy_r_r40;
    PyObject *cpy_r_r41;
    PyObject *cpy_r_r42;
    PyObject *cpy_r_r43;
    int32_t cpy_r_r44;
    char cpy_r_r45;
    PyObject *cpy_r_r46;
    CPyPtr cpy_r_r47;
    int64_t cpy_r_r48;
    CPyTagged cpy_r_r49;
    char cpy_r_r50;
    PyObject *cpy_r_r51;
    PyObject *cpy_r_r52;
    PyObject *cpy_r_r53;
    PyObject *cpy_r_r54;
    PyObject *cpy_r_r55;
    int32_t cpy_r_r56;
    char cpy_r_r57;
    CPyTagged cpy_r_best;
    int64_t cpy_r_r58;
    CPyPtr cpy_r_r59;
    int64_t cpy_r_r60;
    char cpy_r_r61;
    CPyPtr cpy_r_r62;
    CPyPtr cpy_r_r63;
    int64_t cpy_r_r64;
    CPyPtr cpy_r_r65;
    PyObject *cpy_r_r66;
    PyObject *cpy_r_r67;
    CPyTagged cpy_r_r68;
    int64_t cpy_r_r69;
    char cpy_r_r70;
    int64_t cpy_r_r71;
    char cpy_r_r72;
    char cpy_r_r73;
    char cpy_r_r74;
    char cpy_r_r75;
    CPyTagged cpy_r_r76;
    PyObject *cpy_r_r77;
    PyObject *cpy_r_r78;
    PyObject *cpy_r_r79;
    PyObject *cpy_r_r80;
    CPyTagged cpy_r_r81;
    PyObject *cpy_r_r82;
    PyObject *cpy_r_r83;
    PyObject *cpy_r_r84;
    CPyTagged cpy_r_r85;
    CPyTagged cpy_r_r86;
    int64_t cpy_r_r87;
    char cpy_r_r88;
    int64_t cpy_r_r89;
    char cpy_r_r90;
    char cpy_r_r91;
    char cpy_r_r92;
    char cpy_r_r93;
    CPyTagged cpy_r_r94;
    int64_t cpy_r_r95;
    PyObject *cpy_r_r96;
    PyObject *cpy_r_r97;
    PyObject *cpy_r_r98;
    PyObject *cpy_r_r99;
    PyObject *cpy_r_r100;
    int32_t cpy_r_r101;
    char cpy_r_r102;
    CPyTagged cpy_r_r103;
    CPyTagged cpy_r_r104;
    PyObject *cpy_r_r105;
    int32_t cpy_r_r106;
    char cpy_r_r107;
    char cpy_r_r108;
    PyObject *cpy_r_r109;
    PyObject *cpy_r_r110;
    PyObject *cpy_r_r111;
    PyObject *cpy_r_r112;
    PyObject *cpy_r_r113;
    PyObject *cpy_r_r114;
    PyObject *cpy_r_r115;
    PyObject **cpy_r_r117;
    PyObject *cpy_r_r118;
    CPyTagged cpy_r_r119;
    PyObject *cpy_r_r120;
    PyObject *cpy_r_r121;
    PyObject *cpy_r_r122;
    cpy_r_r0 = ((tandem___analysis___AnalysisObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r0);
    cpy_r_r1 = CPyStatics[54]; /* 'is_fully_explored' */
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r2 = CPyTagged_StealAsObject(cpy_r_n);
    PyObject *cpy_r_r3[2] = {cpy_r_r0, cpy_r_r2};
    cpy_r_r4 = (PyObject **)&cpy_r_r3;
    cpy_r_r5 = PyObject_VectorcallMethod(cpy_r_r1, cpy_r_r4, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r5 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 349, CPyStatic_analysis___globals);
        goto CPyL69;
    }
    CPy_DECREF(cpy_r_r0);
    CPy_DECREF(cpy_r_r2);
    if (unlikely(!PyBool_Check(cpy_r_r5))) {
        CPy_TypeError("bool", cpy_r_r5); cpy_r_r6 = 2;
    } else
        cpy_r_r6 = cpy_r_r5 == Py_True;
    CPy_DECREF(cpy_r_r5);
    if (unlikely(cpy_r_r6 == 2)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 349, CPyStatic_analysis___globals);
        goto CPyL68;
    }
    if (cpy_r_r6) goto CPyL4;
    cpy_r_r7 = Py_None;
    return cpy_r_r7;
CPyL4: ;
    cpy_r_r8 = PyDict_New();
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 357, CPyStatic_analysis___globals);
        goto CPyL68;
    }
    cpy_r_r9 = CPyTagged_Add(cpy_r_m, 2);
    cpy_r_r10 = CPyTagged_Add(cpy_r_n, 2);
    cpy_r_r11 = cpy_r_r9;
    CPyTagged_INCREF(cpy_r_r11);
    cpy_r_ln = cpy_r_r11;
    CPyTagged_DECREF(cpy_r_ln);
CPyL6: ;
    cpy_r_r12 = cpy_r_r11 & 1;
    cpy_r_r13 = cpy_r_r12 != 0;
    if (cpy_r_r13) goto CPyL8;
    cpy_r_r14 = cpy_r_r10 & 1;
    cpy_r_r15 = cpy_r_r14 != 0;
    if (!cpy_r_r15) goto CPyL9;
CPyL8: ;
    cpy_r_r16 = CPyTagged_IsLt_(cpy_r_r11, cpy_r_r10);
    if (cpy_r_r16) {
        goto CPyL10;
    } else
        goto CPyL70;
CPyL9: ;
    cpy_r_r17 = (Py_ssize_t)cpy_r_r11 < (Py_ssize_t)cpy_r_r10;
    if (!cpy_r_r17) goto CPyL70;
CPyL10: ;
    CPyTagged_INCREF(cpy_r_r11);
    cpy_r_ln = cpy_r_r11;
    cpy_r_r18 = PyDict_New();
    if (unlikely(cpy_r_r18 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 360, CPyStatic_analysis___globals);
        goto CPyL71;
    }
    CPyTagged_INCREF(cpy_r_ln);
    cpy_r_r19 = CPyTagged_StealAsObject(cpy_r_ln);
    cpy_r_r20 = CPyDict_SetItem(cpy_r_r8, cpy_r_r19, cpy_r_r18);
    CPy_DECREF(cpy_r_r19);
    CPy_DECREF(cpy_r_r18);
    cpy_r_r21 = cpy_r_r20 >= 0;
    if (unlikely(!cpy_r_r21)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 360, CPyStatic_analysis___globals);
        goto CPyL71;
    }
    cpy_r_r22 = CPyTagged_Lshift(2, cpy_r_ln);
    if (unlikely(cpy_r_r22 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 361, CPyStatic_analysis___globals);
        goto CPyL71;
    }
    cpy_r_r23 = 0;
    CPyTagged_INCREF(cpy_r_r23);
    cpy_r_val = cpy_r_r23;
    CPyTagged_DECREF(cpy_r_val);
CPyL14: ;
    cpy_r_r24 = cpy_r_r23 & 1;
    cpy_r_r25 = cpy_r_r24 != 0;
    if (cpy_r_r25) goto CPyL16;
    cpy_r_r26 = cpy_r_r22 & 1;
    cpy_r_r27 = cpy_r_r26 != 0;
    if (!cpy_r_r27) goto CPyL17;
CPyL16: ;
    cpy_r_r28 = CPyTagged_IsLt_(cpy_r_r23, cpy_r_r22);
    if (cpy_r_r28) {
        goto CPyL18;
    } else
        goto CPyL72;
CPyL17: ;
    cpy_r_r29 = (Py_ssize_t)cpy_r_r23 < (Py_ssize_t)cpy_r_r22;
    if (!cpy_r_r29) goto CPyL72;
CPyL18: ;
    CPyTagged_INCREF(cpy_r_r23);
    cpy_r_val = cpy_r_r23;
    cpy_r_r30 = CPyDef_binary___BinaryWord(cpy_r_val, cpy_r_ln);
    if (unlikely(cpy_r_r30 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 362, CPyStatic_analysis___globals);
        goto CPyL73;
    }
    cpy_r_r31 = CPyDef_binary___BinaryWord___is_square_free(cpy_r_r30);
    if (unlikely(cpy_r_r31 == 2)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 363, CPyStatic_analysis___globals);
        goto CPyL74;
    }
CPyL20: ;
    if (!cpy_r_r31) goto CPyL28;
CPyL21: ;
    cpy_r_r32 = cpy_r_ln & 1;
    cpy_r_r33 = cpy_r_r32 != 0;
    if (cpy_r_r33) goto CPyL23;
    cpy_r_r34 = cpy_r_m & 1;
    cpy_r_r35 = cpy_r_r34 != 0;
    if (!cpy_r_r35) goto CPyL24;
CPyL23: ;
    cpy_r_r36 = CPyTagged_IsLt_(cpy_r_m, cpy_r_ln);
    cpy_r_r37 = cpy_r_r36 ^ 1;
    if (cpy_r_r37) {
        goto CPyL75;
    } else
        goto CPyL28;
CPyL24: ;
    cpy_r_r38 = (Py_ssize_t)cpy_r_ln <= (Py_ssize_t)cpy_r_m;
    if (cpy_r_r38) {
        goto CPyL75;
    } else
        goto CPyL28;
CPyL25: ;
    CPyTagged_INCREF(cpy_r_ln);
    cpy_r_r39 = CPyTagged_StealAsObject(cpy_r_ln);
    cpy_r_r40 = CPyDict_GetItem(cpy_r_r8, cpy_r_r39);
    CPy_DECREF(cpy_r_r39);
    if (unlikely(cpy_r_r40 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 364, CPyStatic_analysis___globals);
        goto CPyL73;
    }
    if (likely(PyDict_Check(cpy_r_r40)))
        cpy_r_r41 = cpy_r_r40;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 364, CPyStatic_analysis___globals, "dict", cpy_r_r40);
        goto CPyL73;
    }
    cpy_r_r42 = CPyTagged_StealAsObject(cpy_r_val);
    cpy_r_r43 = CPyStatics[203]; /* 0 */
    cpy_r_r44 = CPyDict_SetItem(cpy_r_r41, cpy_r_r42, cpy_r_r43);
    CPy_DECREF(cpy_r_r41);
    CPy_DECREF(cpy_r_r42);
    cpy_r_r45 = cpy_r_r44 >= 0;
    if (unlikely(!cpy_r_r45)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 364, CPyStatic_analysis___globals);
        goto CPyL76;
    } else
        goto CPyL56;
CPyL28: ;
    cpy_r_r46 = CPyDef_binary___BinaryWord___all_deduplications(cpy_r_r30);
    CPy_DECREF_NO_IMM(cpy_r_r30);
    if (unlikely(cpy_r_r46 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 367, CPyStatic_analysis___globals);
        goto CPyL73;
    }
    cpy_r_r47 = (CPyPtr)((CPyPtr)cpy_r_r46 + offsetof(PyVarObject, ob_size));
    cpy_r_r48 = *(int64_t *)cpy_r_r47;
    cpy_r_r49 = cpy_r_r48 << 1;
    cpy_r_r50 = cpy_r_r49 != 0;
    if (cpy_r_r50) {
        goto CPyL33;
    } else
        goto CPyL77;
CPyL30: ;
    CPyTagged_INCREF(cpy_r_ln);
    cpy_r_r51 = CPyTagged_StealAsObject(cpy_r_ln);
    cpy_r_r52 = CPyDict_GetItem(cpy_r_r8, cpy_r_r51);
    CPy_DECREF(cpy_r_r51);
    if (unlikely(cpy_r_r52 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 385, CPyStatic_analysis___globals);
        goto CPyL73;
    }
    if (likely(PyDict_Check(cpy_r_r52)))
        cpy_r_r53 = cpy_r_r52;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 385, CPyStatic_analysis___globals, "dict", cpy_r_r52);
        goto CPyL73;
    }
    cpy_r_r54 = CPyTagged_StealAsObject(cpy_r_val);
    cpy_r_r55 = CPyStatics[217]; /* 999 */
    cpy_r_r56 = CPyDict_SetItem(cpy_r_r53, cpy_r_r54, cpy_r_r55);
    CPy_DECREF(cpy_r_r53);
    CPy_DECREF(cpy_r_r54);
    cpy_r_r57 = cpy_r_r56 >= 0;
    if (unlikely(!cpy_r_r57)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 385, CPyStatic_analysis___globals);
        goto CPyL76;
    } else
        goto CPyL56;
CPyL33: ;
    cpy_r_best = 1998;
    cpy_r_r58 = 0;
CPyL34: ;
    cpy_r_r59 = (CPyPtr)((CPyPtr)cpy_r_r46 + offsetof(PyVarObject, ob_size));
    cpy_r_r60 = *(int64_t *)cpy_r_r59;
    cpy_r_r61 = cpy_r_r58 < cpy_r_r60;
    if (!cpy_r_r61) goto CPyL78;
    cpy_r_r62 = (CPyPtr)((CPyPtr)cpy_r_r46 + offsetof(PyListObject, ob_item));
    cpy_r_r63 = *(CPyPtr *)cpy_r_r62;
    cpy_r_r64 = cpy_r_r58 * 8;
    cpy_r_r65 = cpy_r_r63 + cpy_r_r64;
    cpy_r_r66 = *(PyObject * *)cpy_r_r65;
    CPy_INCREF(cpy_r_r66);
    if (likely(Py_TYPE(cpy_r_r66) == CPyType_binary___BinaryWord))
        cpy_r_r67 = cpy_r_r66;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 389, CPyStatic_analysis___globals, "tandem.binary.BinaryWord", cpy_r_r66);
        goto CPyL79;
    }
    cpy_r_r68 = ((tandem___binary___BinaryWordObject *)cpy_r_r67)->_n;
    cpy_r_r69 = cpy_r_r68 & 1;
    cpy_r_r70 = cpy_r_r69 != 0;
    if (cpy_r_r70) goto CPyL38;
    cpy_r_r71 = cpy_r_m & 1;
    cpy_r_r72 = cpy_r_r71 != 0;
    if (!cpy_r_r72) goto CPyL39;
CPyL38: ;
    cpy_r_r73 = CPyTagged_IsLt_(cpy_r_m, cpy_r_r68);
    cpy_r_r74 = cpy_r_r73 ^ 1;
    if (cpy_r_r74) {
        goto CPyL80;
    } else
        goto CPyL41;
CPyL39: ;
    cpy_r_r75 = (Py_ssize_t)cpy_r_r68 <= (Py_ssize_t)cpy_r_m;
    if (cpy_r_r75) {
        goto CPyL80;
    } else
        goto CPyL41;
CPyL40: ;
    cpy_r_best = 2;
    goto CPyL53;
CPyL41: ;
    cpy_r_r76 = ((tandem___binary___BinaryWordObject *)cpy_r_r67)->_n;
    CPyTagged_INCREF(cpy_r_r76);
    cpy_r_r77 = PyDict_New();
    if (unlikely(cpy_r_r77 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 393, CPyStatic_analysis___globals);
        goto CPyL81;
    }
    cpy_r_r78 = CPyTagged_StealAsObject(cpy_r_r76);
    cpy_r_r79 = CPyDict_Get(cpy_r_r8, cpy_r_r78, cpy_r_r77);
    CPy_DECREF(cpy_r_r78);
    CPy_DECREF(cpy_r_r77);
    if (unlikely(cpy_r_r79 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 393, CPyStatic_analysis___globals);
        goto CPyL82;
    }
    if (likely(PyDict_Check(cpy_r_r79)))
        cpy_r_r80 = cpy_r_r79;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 393, CPyStatic_analysis___globals, "dict", cpy_r_r79);
        goto CPyL82;
    }
    cpy_r_r81 = ((tandem___binary___BinaryWordObject *)cpy_r_r67)->_val;
    CPyTagged_INCREF(cpy_r_r81);
    CPy_DECREF_NO_IMM(cpy_r_r67);
    cpy_r_r82 = CPyTagged_StealAsObject(cpy_r_r81);
    cpy_r_r83 = CPyStatics[217]; /* 999 */
    cpy_r_r84 = CPyDict_Get(cpy_r_r80, cpy_r_r82, cpy_r_r83);
    CPy_DECREF(cpy_r_r80);
    CPy_DECREF(cpy_r_r82);
    if (unlikely(cpy_r_r84 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 393, CPyStatic_analysis___globals);
        goto CPyL79;
    }
    if (likely(PyLong_Check(cpy_r_r84)))
        cpy_r_r85 = CPyTagged_FromObject(cpy_r_r84);
    else {
        CPy_TypeError("int", cpy_r_r84); cpy_r_r85 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r84);
    if (unlikely(cpy_r_r85 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 393, CPyStatic_analysis___globals);
        goto CPyL79;
    }
    cpy_r_r86 = CPyTagged_Add(cpy_r_r85, 2);
    cpy_r_r87 = cpy_r_r86 & 1;
    cpy_r_r88 = cpy_r_r87 != 0;
    if (cpy_r_r88) goto CPyL48;
    cpy_r_r89 = cpy_r_best & 1;
    cpy_r_r90 = cpy_r_r89 != 0;
    if (!cpy_r_r90) goto CPyL49;
CPyL48: ;
    cpy_r_r91 = CPyTagged_IsLt_(cpy_r_r86, cpy_r_best);
    cpy_r_r92 = cpy_r_r91;
    goto CPyL50;
CPyL49: ;
    cpy_r_r93 = (Py_ssize_t)cpy_r_r86 < (Py_ssize_t)cpy_r_best;
    cpy_r_r92 = cpy_r_r93;
CPyL50: ;
    CPyTagged_DECREF(cpy_r_r86);
    if (cpy_r_r92) {
        goto CPyL83;
    } else
        goto CPyL84;
CPyL51: ;
    cpy_r_r94 = CPyTagged_Add(cpy_r_r85, 2);
    CPyTagged_DECREF(cpy_r_r85);
    cpy_r_best = cpy_r_r94;
CPyL52: ;
    cpy_r_r95 = cpy_r_r58 + 1;
    cpy_r_r58 = cpy_r_r95;
    goto CPyL34;
CPyL53: ;
    CPyTagged_INCREF(cpy_r_ln);
    cpy_r_r96 = CPyTagged_StealAsObject(cpy_r_ln);
    cpy_r_r97 = CPyDict_GetItem(cpy_r_r8, cpy_r_r96);
    CPy_DECREF(cpy_r_r96);
    if (unlikely(cpy_r_r97 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 396, CPyStatic_analysis___globals);
        goto CPyL85;
    }
    if (likely(PyDict_Check(cpy_r_r97)))
        cpy_r_r98 = cpy_r_r97;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 396, CPyStatic_analysis___globals, "dict", cpy_r_r97);
        goto CPyL85;
    }
    cpy_r_r99 = CPyTagged_StealAsObject(cpy_r_val);
    cpy_r_r100 = CPyTagged_StealAsObject(cpy_r_best);
    cpy_r_r101 = CPyDict_SetItem(cpy_r_r98, cpy_r_r99, cpy_r_r100);
    CPy_DECREF(cpy_r_r98);
    CPy_DECREF(cpy_r_r99);
    CPy_DECREF(cpy_r_r100);
    cpy_r_r102 = cpy_r_r101 >= 0;
    if (unlikely(!cpy_r_r102)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 396, CPyStatic_analysis___globals);
        goto CPyL76;
    }
CPyL56: ;
    cpy_r_r103 = CPyTagged_Add(cpy_r_r23, 2);
    CPyTagged_DECREF(cpy_r_r23);
    cpy_r_r23 = cpy_r_r103;
    goto CPyL14;
CPyL57: ;
    cpy_r_r104 = CPyTagged_Add(cpy_r_r11, 2);
    CPyTagged_DECREF(cpy_r_r11);
    cpy_r_r11 = cpy_r_r104;
    goto CPyL6;
CPyL58: ;
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r105 = CPyTagged_StealAsObject(cpy_r_n);
    cpy_r_r106 = PyDict_Contains(cpy_r_r8, cpy_r_r105);
    CPy_DECREF(cpy_r_r105);
    cpy_r_r107 = cpy_r_r106 >= 0;
    if (unlikely(!cpy_r_r107)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 399, CPyStatic_analysis___globals);
        goto CPyL86;
    }
    cpy_r_r108 = cpy_r_r106;
    if (!cpy_r_r108) goto CPyL87;
    CPyTagged_INCREF(cpy_r_n);
    cpy_r_r109 = CPyTagged_StealAsObject(cpy_r_n);
    cpy_r_r110 = CPyDict_GetItem(cpy_r_r8, cpy_r_r109);
    CPy_DECREF(cpy_r_r8);
    CPy_DECREF(cpy_r_r109);
    if (unlikely(cpy_r_r110 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 400, CPyStatic_analysis___globals);
        goto CPyL68;
    }
    if (likely(PyDict_Check(cpy_r_r110)))
        cpy_r_r111 = cpy_r_r110;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 400, CPyStatic_analysis___globals, "dict", cpy_r_r110);
        goto CPyL68;
    }
    cpy_r_r112 = CPyDict_ValuesView(cpy_r_r111);
    CPy_DECREF(cpy_r_r111);
    if (unlikely(cpy_r_r112 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 400, CPyStatic_analysis___globals);
        goto CPyL68;
    }
    cpy_r_r113 = CPyModule_builtins;
    cpy_r_r114 = CPyStatics[33]; /* 'max' */
    cpy_r_r115 = CPyObject_GetAttr(cpy_r_r113, cpy_r_r114);
    if (unlikely(cpy_r_r115 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 400, CPyStatic_analysis___globals);
        goto CPyL88;
    }
    PyObject *cpy_r_r116[1] = {cpy_r_r112};
    cpy_r_r117 = (PyObject **)&cpy_r_r116;
    cpy_r_r118 = PyObject_Vectorcall(cpy_r_r115, cpy_r_r117, 1, 0);
    CPy_DECREF(cpy_r_r115);
    if (unlikely(cpy_r_r118 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 400, CPyStatic_analysis___globals);
        goto CPyL88;
    }
    CPy_DECREF(cpy_r_r112);
    if (likely(PyLong_Check(cpy_r_r118)))
        cpy_r_r119 = CPyTagged_FromObject(cpy_r_r118);
    else {
        CPy_TypeError("int", cpy_r_r118); cpy_r_r119 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r118);
    if (unlikely(cpy_r_r119 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 400, CPyStatic_analysis___globals);
        goto CPyL68;
    }
    cpy_r_r120 = CPyTagged_StealAsObject(cpy_r_r119);
    return cpy_r_r120;
CPyL67: ;
    cpy_r_r121 = Py_None;
    return cpy_r_r121;
CPyL68: ;
    cpy_r_r122 = NULL;
    return cpy_r_r122;
CPyL69: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r2);
    goto CPyL68;
CPyL70: ;
    CPyTagged_DECREF(cpy_r_r10);
    CPyTagged_DECREF(cpy_r_r11);
    goto CPyL58;
CPyL71: ;
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    CPyTagged_DecRef(cpy_r_ln);
    goto CPyL68;
CPyL72: ;
    CPyTagged_DECREF(cpy_r_ln);
    CPyTagged_DECREF(cpy_r_r22);
    CPyTagged_DECREF(cpy_r_r23);
    goto CPyL57;
CPyL73: ;
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    CPyTagged_DecRef(cpy_r_ln);
    CPyTagged_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_val);
    goto CPyL68;
CPyL74: ;
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    CPyTagged_DecRef(cpy_r_ln);
    CPyTagged_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_val);
    CPy_DecRef(cpy_r_r30);
    goto CPyL68;
CPyL75: ;
    CPy_DECREF_NO_IMM(cpy_r_r30);
    goto CPyL25;
CPyL76: ;
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    CPyTagged_DecRef(cpy_r_ln);
    CPyTagged_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    goto CPyL68;
CPyL77: ;
    CPy_DECREF_NO_IMM(cpy_r_r46);
    goto CPyL30;
CPyL78: ;
    CPy_DECREF_NO_IMM(cpy_r_r46);
    goto CPyL53;
CPyL79: ;
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    CPyTagged_DecRef(cpy_r_ln);
    CPyTagged_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_val);
    CPy_DecRef(cpy_r_r46);
    CPyTagged_DecRef(cpy_r_best);
    goto CPyL68;
CPyL80: ;
    CPy_DECREF_NO_IMM(cpy_r_r46);
    CPyTagged_DECREF(cpy_r_best);
    CPy_DECREF_NO_IMM(cpy_r_r67);
    goto CPyL40;
CPyL81: ;
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    CPyTagged_DecRef(cpy_r_ln);
    CPyTagged_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_val);
    CPy_DecRef(cpy_r_r46);
    CPyTagged_DecRef(cpy_r_best);
    CPy_DecRef(cpy_r_r67);
    CPyTagged_DecRef(cpy_r_r76);
    goto CPyL68;
CPyL82: ;
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    CPyTagged_DecRef(cpy_r_ln);
    CPyTagged_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_val);
    CPy_DecRef(cpy_r_r46);
    CPyTagged_DecRef(cpy_r_best);
    CPy_DecRef(cpy_r_r67);
    goto CPyL68;
CPyL83: ;
    CPyTagged_DECREF(cpy_r_best);
    goto CPyL51;
CPyL84: ;
    CPyTagged_DECREF(cpy_r_r85);
    goto CPyL52;
CPyL85: ;
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r10);
    CPyTagged_DecRef(cpy_r_r11);
    CPyTagged_DecRef(cpy_r_ln);
    CPyTagged_DecRef(cpy_r_r22);
    CPyTagged_DecRef(cpy_r_r23);
    CPyTagged_DecRef(cpy_r_val);
    CPyTagged_DecRef(cpy_r_best);
    goto CPyL68;
CPyL86: ;
    CPy_DecRef(cpy_r_r8);
    goto CPyL68;
CPyL87: ;
    CPy_DECREF(cpy_r_r8);
    goto CPyL67;
CPyL88: ;
    CPy_DecRef(cpy_r_r112);
    goto CPyL68;
}
                
                PyObject *CPyPy_analysis___Analysis____compute_f_n_m_from_store(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    PyObject *obj_self = self;
                    static const char * const kwlist[] = {"n", "m", 0};
                    static CPyArg_Parser parser = {"OO:_compute_f_n_m_from_store", kwlist, 0};
                    PyObject *obj_n;
                    PyObject *obj_m;
                    if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_n, &obj_m)) {
                        return NULL;
                    }
                    PyObject *arg_self;
                    if (likely(Py_TYPE(obj_self) == CPyType_analysis___Analysis))
                        arg_self = obj_self;
                    else {
                        CPy_TypeError("tandem.analysis.Analysis", obj_self); 
                        goto fail;
                    }
                    CPyTagged arg_n;
                    if (likely(PyLong_Check(obj_n)))
                        arg_n = CPyTagged_BorrowFromObject(obj_n);
                    else {
                        CPy_TypeError("int", obj_n); goto fail;
                    }
                    CPyTagged arg_m;
                    if (likely(PyLong_Check(obj_m)))
                        arg_m = CPyTagged_BorrowFromObject(obj_m);
                    else {
                        CPy_TypeError("int", obj_m); goto fail;
                    }
                    PyObject *retval = CPyDef_analysis___Analysis____compute_f_n_m_from_store(arg_self, arg_n, arg_m);
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "_compute_f_n_m_from_store", 335, CPyStatic_analysis___globals);
                    return NULL;
                }
                
double CPyDef_analysis___Analysis___constant_quick(PyObject *cpy_r_self, CPyTagged cpy_r_max_n, CPyTagged cpy_r_num_threads) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject **cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject *cpy_r_r9;
    PyObject **cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject **cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    char cpy_r_r26;
    PyObject *cpy_r_r27;
    char cpy_r_r28;
    PyObject *cpy_r_r29;
    char cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    int32_t cpy_r_r34;
    char cpy_r_r35;
    char cpy_r_r36;
    PyObject *cpy_r_r37;
    PyObject *cpy_r_r38;
    PyObject *cpy_r_r39;
    PyObject **cpy_r_r41;
    PyObject *cpy_r_r42;
    double cpy_r_r43;
    char cpy_r_r44;
    PyObject *cpy_r_r45;
    double cpy_r_r46;
    if (cpy_r_max_n != CPY_INT_TAG) goto CPyL33;
    cpy_r_max_n = 32;
CPyL2: ;
    if (cpy_r_num_threads != CPY_INT_TAG) goto CPyL34;
    cpy_r_num_threads = 2;
CPyL4: ;
    cpy_r_r0 = ((tandem___analysis___AnalysisObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r0);
    cpy_r_r1 = CPyStatic_analysis___globals;
    cpy_r_r2 = CPyStatics[132]; /* 'LayeredStrategy' */
    cpy_r_r3 = CPyDict_GetItem(cpy_r_r1, cpy_r_r2);
    if (unlikely(cpy_r_r3 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 410, CPyStatic_analysis___globals);
        goto CPyL35;
    }
    cpy_r_r4 = CPyTagged_StealAsObject(cpy_r_num_threads);
    PyObject *cpy_r_r5[2] = {cpy_r_r0, cpy_r_r4};
    cpy_r_r6 = (PyObject **)&cpy_r_r5;
    cpy_r_r7 = PyObject_Vectorcall(cpy_r_r3, cpy_r_r6, 2, 0);
    CPy_DECREF(cpy_r_r3);
    if (unlikely(cpy_r_r7 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 410, CPyStatic_analysis___globals);
        goto CPyL36;
    }
    CPy_DECREF(cpy_r_r0);
    CPy_DECREF(cpy_r_r4);
    cpy_r_r8 = CPyStatics[133]; /* 'explore' */
    cpy_r_r9 = CPyTagged_StealAsObject(cpy_r_max_n);
    PyObject *cpy_r_r10[2] = {cpy_r_r7, cpy_r_r9};
    cpy_r_r11 = (PyObject **)&cpy_r_r10;
    cpy_r_r12 = CPyStatics[229]; /* ('max_n',) */
    cpy_r_r13 = PyObject_VectorcallMethod(cpy_r_r8, cpy_r_r11, 9223372036854775809ULL, cpy_r_r12);
    if (unlikely(cpy_r_r13 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 411, CPyStatic_analysis___globals);
        goto CPyL37;
    }
    CPy_DECREF(cpy_r_r7);
    CPy_DECREF(cpy_r_r9);
    if (likely(PyDict_Check(cpy_r_r13)))
        cpy_r_r14 = cpy_r_r13;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "constant_quick", 411, CPyStatic_analysis___globals, "dict", cpy_r_r13);
        goto CPyL32;
    }
    cpy_r_r15 = CPyStatics[114]; /* 'f_table' */
    cpy_r_r16 = CPyDict_GetItem(cpy_r_r14, cpy_r_r15);
    CPy_DECREF(cpy_r_r14);
    if (unlikely(cpy_r_r16 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 412, CPyStatic_analysis___globals);
        goto CPyL32;
    }
    cpy_r_r17 = PyList_New(0);
    if (unlikely(cpy_r_r17 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL38;
    }
    cpy_r_r18 = CPyStatics[136]; /* 'items' */
    PyObject *cpy_r_r19[1] = {cpy_r_r16};
    cpy_r_r20 = (PyObject **)&cpy_r_r19;
    cpy_r_r21 = PyObject_VectorcallMethod(cpy_r_r18, cpy_r_r20, 9223372036854775809ULL, 0);
    if (unlikely(cpy_r_r21 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL39;
    }
    CPy_DECREF(cpy_r_r16);
    cpy_r_r22 = PyObject_GetIter(cpy_r_r21);
    CPy_DECREF(cpy_r_r21);
    if (unlikely(cpy_r_r22 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL40;
    }
CPyL12: ;
    cpy_r_r23 = PyIter_Next(cpy_r_r22);
    if (cpy_r_r23 == NULL) goto CPyL41;
    cpy_r_r24 = PyObject_GetIter(cpy_r_r23);
    CPy_DECREF(cpy_r_r23);
    if (unlikely(cpy_r_r24 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL42;
    }
    cpy_r_r25 = PyIter_Next(cpy_r_r24);
    if (cpy_r_r25 == NULL) {
        goto CPyL43;
    } else
        goto CPyL17;
CPyL15: ;
    PyErr_SetString(PyExc_ValueError, "not enough values to unpack");
    cpy_r_r26 = 0;
    if (unlikely(!cpy_r_r26)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL32;
    }
    CPy_Unreachable();
CPyL17: ;
    cpy_r_r27 = PyIter_Next(cpy_r_r24);
    if (cpy_r_r27 == NULL) {
        goto CPyL44;
    } else
        goto CPyL20;
CPyL18: ;
    PyErr_SetString(PyExc_ValueError, "not enough values to unpack");
    cpy_r_r28 = 0;
    if (unlikely(!cpy_r_r28)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL32;
    }
    CPy_Unreachable();
CPyL20: ;
    cpy_r_r29 = PyIter_Next(cpy_r_r24);
    CPy_DECREF(cpy_r_r24);
    if (cpy_r_r29 == NULL) {
        goto CPyL23;
    } else
        goto CPyL45;
CPyL21: ;
    PyErr_SetString(PyExc_ValueError, "too many values to unpack");
    cpy_r_r30 = 0;
    if (unlikely(!cpy_r_r30)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL32;
    }
    CPy_Unreachable();
CPyL23: ;
    cpy_r_r31 = CPyStatics[204]; /* 2 */
    cpy_r_r32 = PyNumber_Add(cpy_r_r27, cpy_r_r31);
    CPy_DECREF(cpy_r_r27);
    if (unlikely(cpy_r_r32 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL46;
    }
    cpy_r_r33 = PyNumber_TrueDivide(cpy_r_r32, cpy_r_r25);
    CPy_DECREF(cpy_r_r32);
    CPy_DECREF(cpy_r_r25);
    if (unlikely(cpy_r_r33 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL42;
    }
    cpy_r_r34 = PyList_Append(cpy_r_r17, cpy_r_r33);
    CPy_DECREF(cpy_r_r33);
    cpy_r_r35 = cpy_r_r34 >= 0;
    if (unlikely(!cpy_r_r35)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL42;
    } else
        goto CPyL12;
CPyL26: ;
    cpy_r_r36 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r36)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL40;
    }
    cpy_r_r37 = CPyModule_builtins;
    cpy_r_r38 = CPyStatics[64]; /* 'min' */
    cpy_r_r39 = CPyObject_GetAttr(cpy_r_r37, cpy_r_r38);
    if (unlikely(cpy_r_r39 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL40;
    }
    PyObject *cpy_r_r40[1] = {cpy_r_r17};
    cpy_r_r41 = (PyObject **)&cpy_r_r40;
    cpy_r_r42 = PyObject_Vectorcall(cpy_r_r39, cpy_r_r41, 1, 0);
    CPy_DECREF(cpy_r_r39);
    if (unlikely(cpy_r_r42 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
        goto CPyL40;
    }
    CPy_DECREF_NO_IMM(cpy_r_r17);
    cpy_r_r43 = PyFloat_AsDouble(cpy_r_r42);
    if (cpy_r_r43 == -1.0 && PyErr_Occurred()) {
        CPy_TypeError("float", cpy_r_r42); cpy_r_r43 = -113.0;
    }
    CPy_DECREF(cpy_r_r42);
    cpy_r_r44 = cpy_r_r43 == -113.0;
    if (unlikely(cpy_r_r44)) goto CPyL31;
CPyL30: ;
    return cpy_r_r43;
CPyL31: ;
    cpy_r_r45 = PyErr_Occurred();
    if (unlikely(cpy_r_r45 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "constant_quick", 413, CPyStatic_analysis___globals);
    } else
        goto CPyL30;
CPyL32: ;
    cpy_r_r46 = -113.0;
    return cpy_r_r46;
CPyL33: ;
    CPyTagged_INCREF(cpy_r_max_n);
    goto CPyL2;
CPyL34: ;
    CPyTagged_INCREF(cpy_r_num_threads);
    goto CPyL4;
CPyL35: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPyTagged_DecRef(cpy_r_num_threads);
    CPy_DecRef(cpy_r_r0);
    goto CPyL32;
CPyL36: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r4);
    goto CPyL32;
CPyL37: ;
    CPy_DecRef(cpy_r_r7);
    CPy_DecRef(cpy_r_r9);
    goto CPyL32;
CPyL38: ;
    CPy_DecRef(cpy_r_r16);
    goto CPyL32;
CPyL39: ;
    CPy_DecRef(cpy_r_r16);
    CPy_DecRef(cpy_r_r17);
    goto CPyL32;
CPyL40: ;
    CPy_DecRef(cpy_r_r17);
    goto CPyL32;
CPyL41: ;
    CPy_DECREF(cpy_r_r22);
    goto CPyL26;
CPyL42: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r22);
    goto CPyL32;
CPyL43: ;
    CPy_DECREF_NO_IMM(cpy_r_r17);
    CPy_DECREF(cpy_r_r22);
    CPy_DECREF(cpy_r_r24);
    goto CPyL15;
CPyL44: ;
    CPy_DECREF_NO_IMM(cpy_r_r17);
    CPy_DECREF(cpy_r_r22);
    CPy_DECREF(cpy_r_r24);
    CPy_DECREF(cpy_r_r25);
    goto CPyL18;
CPyL45: ;
    CPy_DECREF_NO_IMM(cpy_r_r17);
    CPy_DECREF(cpy_r_r22);
    CPy_DECREF(cpy_r_r25);
    CPy_DECREF(cpy_r_r27);
    CPy_DECREF(cpy_r_r29);
    goto CPyL21;
CPyL46: ;
    CPy_DecRef(cpy_r_r17);
    CPy_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r25);
    goto CPyL32;
}
                
                PyObject *CPyPy_analysis___Analysis___constant_quick(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    PyObject *obj_self = self;
                    static const char * const kwlist[] = {"max_n", "num_threads", 0};
                    static CPyArg_Parser parser = {"|OO:constant_quick", kwlist, 0};
                    PyObject *obj_max_n = NULL;
                    PyObject *obj_num_threads = NULL;
                    if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_max_n, &obj_num_threads)) {
                        return NULL;
                    }
                    PyObject *arg_self;
                    if (likely(Py_TYPE(obj_self) == CPyType_analysis___Analysis))
                        arg_self = obj_self;
                    else {
                        CPy_TypeError("tandem.analysis.Analysis", obj_self); 
                        goto fail;
                    }
                    CPyTagged arg_max_n;
                    if (obj_max_n == NULL) {
                        arg_max_n = CPY_INT_TAG;
                    } else if (likely(PyLong_Check(obj_max_n)))
                        arg_max_n = CPyTagged_BorrowFromObject(obj_max_n);
                    else {
                        CPy_TypeError("int", obj_max_n); goto fail;
                    }
                    CPyTagged arg_num_threads;
                    if (obj_num_threads == NULL) {
                        arg_num_threads = CPY_INT_TAG;
                    } else if (likely(PyLong_Check(obj_num_threads)))
                        arg_num_threads = CPyTagged_BorrowFromObject(obj_num_threads);
                    else {
                        CPy_TypeError("int", obj_num_threads); goto fail;
                    }
                    double retval = CPyDef_analysis___Analysis___constant_quick(arg_self, arg_max_n, arg_num_threads);
                    if (retval == -113.0 && PyErr_Occurred()) {
                        return NULL;
                    }
                    PyObject *retbox = PyFloat_FromDouble(retval);
                    return retbox;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "constant_quick", 403, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis___full_report(PyObject *cpy_r_self, CPyTagged cpy_r_max_n, PyObject *cpy_r_progress_callback) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    PyObject *cpy_r_r2;
    char cpy_r_r3;
    PyObject *cpy_r_r4;
    int32_t cpy_r_r5;
    char cpy_r_r6;
    char cpy_r_r7;
    PyObject *cpy_r_r8;
    PyObject **cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    int32_t cpy_r_r16;
    char cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    int32_t cpy_r_r21;
    char cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    int32_t cpy_r_r30;
    char cpy_r_r31;
    char cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    PyObject *cpy_r_r36;
    PyObject *cpy_r_r37;
    PyObject *cpy_r_r38;
    PyObject *cpy_r_r39;
    PyObject *cpy_r_r40;
    PyObject **cpy_r_r42;
    PyObject *cpy_r_r43;
    int32_t cpy_r_r44;
    char cpy_r_r45;
    char cpy_r_r46;
    PyObject *cpy_r_r47;
    int32_t cpy_r_r48;
    char cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject *cpy_r_r51;
    PyObject *cpy_r_r52;
    int32_t cpy_r_r53;
    char cpy_r_r54;
    PyObject *cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject *cpy_r_r57;
    int32_t cpy_r_r58;
    char cpy_r_r59;
    PyObject *cpy_r_r60;
    char cpy_r_r61;
    PyObject *cpy_r_r62;
    int32_t cpy_r_r63;
    char cpy_r_r64;
    char cpy_r_r65;
    PyObject *cpy_r_r66;
    PyObject **cpy_r_r68;
    PyObject *cpy_r_r69;
    PyObject *cpy_r_r70;
    CPyTagged cpy_r_r71;
    int64_t cpy_r_r72;
    char cpy_r_r73;
    int64_t cpy_r_r74;
    char cpy_r_r75;
    char cpy_r_r76;
    char cpy_r_r77;
    CPyTagged cpy_r_r78;
    CPyTagged cpy_r_r79;
    CPyTagged cpy_r_n;
    int64_t cpy_r_r80;
    char cpy_r_r81;
    int64_t cpy_r_r82;
    char cpy_r_r83;
    char cpy_r_r84;
    char cpy_r_r85;
    CPyTagged cpy_r_r86;
    tuple_T2II cpy_r_r87;
    PyObject *cpy_r_r88;
    int32_t cpy_r_r89;
    char cpy_r_r90;
    CPyTagged cpy_r_r91;
    PyObject *cpy_r_r92;
    PyObject *cpy_r_r93;
    PyObject *cpy_r_r94;
    PyObject *cpy_r_r95;
    PyObject *cpy_r_r96;
    PyObject **cpy_r_r98;
    PyObject *cpy_r_r99;
    PyObject *cpy_r_r100;
    PyObject *cpy_r_r101;
    PyObject *cpy_r_r102;
    PyObject *cpy_r_r103;
    PyObject *cpy_r_r104;
    PyObject *cpy_r_r105;
    PyObject *cpy_r_r106;
    PyObject *cpy_r_r107;
    PyObject *cpy_r_r108;
    PyObject *cpy_r_r109;
    PyObject *cpy_r_r110;
    PyObject *cpy_r_r111;
    PyObject *cpy_r_r112;
    PyObject *cpy_r_r113;
    PyObject *cpy_r_r114;
    PyObject *cpy_r_r115;
    PyObject *cpy_r_r116;
    PyObject *cpy_r_r117;
    PyObject *cpy_r_r118;
    PyObject *cpy_r_r119;
    PyObject *cpy_r_r120;
    PyObject *cpy_r_r121;
    PyObject **cpy_r_r123;
    PyObject *cpy_r_r124;
    PyObject *cpy_r_r125;
    PyObject *cpy_r_r126;
    PyObject *cpy_r_r127;
    PyObject *cpy_r_r128;
    int32_t cpy_r_r129;
    char cpy_r_r130;
    char cpy_r_r131;
    PyObject *cpy_r_r132;
    int32_t cpy_r_r133;
    char cpy_r_r134;
    PyObject *cpy_r_r135;
    PyObject *cpy_r_r136;
    PyObject *cpy_r_r137;
    PyObject *cpy_r_r138;
    PyObject *cpy_r_r139;
    PyObject *cpy_r_r140;
    PyObject **cpy_r_r142;
    PyObject *cpy_r_r143;
    PyObject *cpy_r_r144;
    int32_t cpy_r_r145;
    char cpy_r_r146;
    PyObject *cpy_r_r147;
    char cpy_r_r148;
    PyObject *cpy_r_r149;
    int32_t cpy_r_r150;
    char cpy_r_r151;
    char cpy_r_r152;
    PyObject *cpy_r_r153;
    PyObject **cpy_r_r155;
    PyObject *cpy_r_r156;
    PyObject *cpy_r_r157;
    PyObject *cpy_r_r158;
    PyObject *cpy_r_r159;
    int32_t cpy_r_r160;
    char cpy_r_r161;
    PyObject *cpy_r_r162;
    char cpy_r_r163;
    PyObject *cpy_r_r164;
    int32_t cpy_r_r165;
    char cpy_r_r166;
    char cpy_r_r167;
    PyObject *cpy_r_r168;
    PyObject **cpy_r_r170;
    PyObject *cpy_r_r171;
    PyObject *cpy_r_r172;
    int64_t cpy_r_r173;
    char cpy_r_r174;
    int64_t cpy_r_r175;
    char cpy_r_r176;
    char cpy_r_r177;
    char cpy_r_r178;
    CPyTagged cpy_r_r179;
    CPyTagged cpy_r_r180;
    CPyTagged cpy_r_k;
    int64_t cpy_r_r181;
    char cpy_r_r182;
    int64_t cpy_r_r183;
    char cpy_r_r184;
    char cpy_r_r185;
    char cpy_r_r186;
    PyObject *cpy_r_r187;
    int32_t cpy_r_r188;
    char cpy_r_r189;
    CPyTagged cpy_r_r190;
    PyObject *cpy_r_r191;
    int32_t cpy_r_r192;
    char cpy_r_r193;
    PyObject *cpy_r_r194;
    PyObject *cpy_r_r195;
    int32_t cpy_r_r196;
    char cpy_r_r197;
    PyObject *cpy_r_r198;
    PyObject *cpy_r_r199;
    PyObject **cpy_r_r201;
    PyObject *cpy_r_r202;
    PyObject *cpy_r_r203;
    PyObject *cpy_r_r204;
    int32_t cpy_r_r205;
    char cpy_r_r206;
    PyObject *cpy_r_r207;
    if (cpy_r_max_n != CPY_INT_TAG) goto CPyL113;
    cpy_r_max_n = 28;
CPyL2: ;
    if (cpy_r_progress_callback != NULL) goto CPyL114;
    cpy_r_r0 = Py_None;
    cpy_r_progress_callback = cpy_r_r0;
CPyL4: ;
    cpy_r_r1 = PyDict_New();
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 433, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r2 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r3 = cpy_r_progress_callback != cpy_r_r2;
    if (!cpy_r_r3) goto CPyL10;
    CPy_INCREF(cpy_r_progress_callback);
    cpy_r_r4 = cpy_r_progress_callback;
    cpy_r_r5 = PyObject_IsTrue(cpy_r_r4);
    CPy_DECREF(cpy_r_r4);
    cpy_r_r6 = cpy_r_r5 >= 0;
    if (unlikely(!cpy_r_r6)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 422, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r7 = cpy_r_r5;
    if (!cpy_r_r7) goto CPyL10;
    cpy_r_r8 = CPyStatics[146]; /* 'Computing f(n) table and subadditivity...' */
    PyObject *cpy_r_r9[1] = {cpy_r_r8};
    cpy_r_r10 = (PyObject **)&cpy_r_r9;
    cpy_r_r11 = PyObject_Vectorcall(cpy_r_progress_callback, cpy_r_r10, 1, 0);
    if (unlikely(cpy_r_r11 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 436, CPyStatic_analysis___globals);
        goto CPyL116;
    } else
        goto CPyL117;
CPyL10: ;
    cpy_r_r12 = CPyDef_analysis___Analysis___subadditivity_check(cpy_r_self, cpy_r_max_n);
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 437, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r13 = CPyStatics[114]; /* 'f_table' */
    cpy_r_r14 = CPyDict_GetItem(cpy_r_r12, cpy_r_r13);
    if (unlikely(cpy_r_r14 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 438, CPyStatic_analysis___globals);
        goto CPyL118;
    }
    cpy_r_r15 = CPyStatics[114]; /* 'f_table' */
    cpy_r_r16 = CPyDict_SetItem(cpy_r_r1, cpy_r_r15, cpy_r_r14);
    CPy_DECREF(cpy_r_r14);
    cpy_r_r17 = cpy_r_r16 >= 0;
    if (unlikely(!cpy_r_r17)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 438, CPyStatic_analysis___globals);
        goto CPyL118;
    }
    cpy_r_r18 = CPyStatics[115]; /* 'g_table' */
    cpy_r_r19 = CPyDict_GetItem(cpy_r_r12, cpy_r_r18);
    if (unlikely(cpy_r_r19 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 439, CPyStatic_analysis___globals);
        goto CPyL118;
    }
    cpy_r_r20 = CPyStatics[115]; /* 'g_table' */
    cpy_r_r21 = CPyDict_SetItem(cpy_r_r1, cpy_r_r20, cpy_r_r19);
    CPy_DECREF(cpy_r_r19);
    cpy_r_r22 = cpy_r_r21 >= 0;
    if (unlikely(!cpy_r_r22)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 439, CPyStatic_analysis___globals);
        goto CPyL118;
    }
    cpy_r_r23 = PyDict_New();
    if (unlikely(cpy_r_r23 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 440, CPyStatic_analysis___globals);
        goto CPyL118;
    }
    cpy_r_r24 = CPyStatics[114]; /* 'f_table' */
    cpy_r_r25 = CPyDict_GetItem(cpy_r_r12, cpy_r_r24);
    if (unlikely(cpy_r_r25 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 441, CPyStatic_analysis___globals);
        goto CPyL119;
    }
    cpy_r_r26 = PyObject_GetIter(cpy_r_r25);
    CPy_DECREF(cpy_r_r25);
    if (unlikely(cpy_r_r26 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 440, CPyStatic_analysis___globals);
        goto CPyL119;
    }
CPyL18: ;
    cpy_r_r27 = PyIter_Next(cpy_r_r26);
    if (cpy_r_r27 == NULL) goto CPyL120;
    cpy_r_r28 = CPyStatics[203]; /* 0 */
    cpy_r_r29 = PyObject_RichCompare(cpy_r_r27, cpy_r_r28, 4);
    if (unlikely(cpy_r_r29 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 441, CPyStatic_analysis___globals);
        goto CPyL121;
    }
    cpy_r_r30 = PyObject_IsTrue(cpy_r_r29);
    CPy_DECREF(cpy_r_r29);
    cpy_r_r31 = cpy_r_r30 >= 0;
    if (unlikely(!cpy_r_r31)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 441, CPyStatic_analysis___globals);
        goto CPyL121;
    }
    cpy_r_r32 = cpy_r_r30;
    if (!cpy_r_r32) goto CPyL122;
    cpy_r_r33 = CPyStatics[114]; /* 'f_table' */
    cpy_r_r34 = CPyDict_GetItem(cpy_r_r12, cpy_r_r33);
    if (unlikely(cpy_r_r34 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 440, CPyStatic_analysis___globals);
        goto CPyL121;
    }
    cpy_r_r35 = PyObject_GetItem(cpy_r_r34, cpy_r_r27);
    CPy_DECREF(cpy_r_r34);
    if (unlikely(cpy_r_r35 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 440, CPyStatic_analysis___globals);
        goto CPyL121;
    }
    cpy_r_r36 = PyNumber_TrueDivide(cpy_r_r35, cpy_r_r27);
    CPy_DECREF(cpy_r_r35);
    if (unlikely(cpy_r_r36 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 440, CPyStatic_analysis___globals);
        goto CPyL121;
    }
    cpy_r_r37 = CPyModule_builtins;
    cpy_r_r38 = CPyStatics[106]; /* 'round' */
    cpy_r_r39 = CPyObject_GetAttr(cpy_r_r37, cpy_r_r38);
    if (unlikely(cpy_r_r39 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 440, CPyStatic_analysis___globals);
        goto CPyL123;
    }
    cpy_r_r40 = CPyStatics[205]; /* 6 */
    PyObject *cpy_r_r41[2] = {cpy_r_r36, cpy_r_r40};
    cpy_r_r42 = (PyObject **)&cpy_r_r41;
    cpy_r_r43 = PyObject_Vectorcall(cpy_r_r39, cpy_r_r42, 2, 0);
    CPy_DECREF(cpy_r_r39);
    if (unlikely(cpy_r_r43 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 440, CPyStatic_analysis___globals);
        goto CPyL123;
    }
    CPy_DECREF(cpy_r_r36);
    cpy_r_r44 = PyDict_SetItem(cpy_r_r23, cpy_r_r27, cpy_r_r43);
    CPy_DECREF(cpy_r_r27);
    CPy_DECREF(cpy_r_r43);
    cpy_r_r45 = cpy_r_r44 >= 0;
    if (unlikely(!cpy_r_r45)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 440, CPyStatic_analysis___globals);
        goto CPyL124;
    } else
        goto CPyL18;
CPyL28: ;
    cpy_r_r46 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r46)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 440, CPyStatic_analysis___globals);
        goto CPyL119;
    }
    cpy_r_r47 = CPyStatics[147]; /* 'ratios' */
    cpy_r_r48 = CPyDict_SetItem(cpy_r_r1, cpy_r_r47, cpy_r_r23);
    CPy_DECREF(cpy_r_r23);
    cpy_r_r49 = cpy_r_r48 >= 0;
    if (unlikely(!cpy_r_r49)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 440, CPyStatic_analysis___globals);
        goto CPyL118;
    }
    cpy_r_r50 = CPyStatics[116]; /* 'subadditive' */
    cpy_r_r51 = CPyDict_GetItem(cpy_r_r12, cpy_r_r50);
    if (unlikely(cpy_r_r51 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 442, CPyStatic_analysis___globals);
        goto CPyL118;
    }
    cpy_r_r52 = CPyStatics[116]; /* 'subadditive' */
    cpy_r_r53 = CPyDict_SetItem(cpy_r_r1, cpy_r_r52, cpy_r_r51);
    CPy_DECREF(cpy_r_r51);
    cpy_r_r54 = cpy_r_r53 >= 0;
    if (unlikely(!cpy_r_r54)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 442, CPyStatic_analysis___globals);
        goto CPyL118;
    }
    cpy_r_r55 = CPyStatics[120]; /* 'estimated_constant' */
    cpy_r_r56 = CPyDict_GetItem(cpy_r_r12, cpy_r_r55);
    CPy_DECREF(cpy_r_r12);
    if (unlikely(cpy_r_r56 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 443, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r57 = CPyStatics[120]; /* 'estimated_constant' */
    cpy_r_r58 = CPyDict_SetItem(cpy_r_r1, cpy_r_r57, cpy_r_r56);
    CPy_DECREF(cpy_r_r56);
    cpy_r_r59 = cpy_r_r58 >= 0;
    if (unlikely(!cpy_r_r59)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 443, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r60 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r61 = cpy_r_progress_callback != cpy_r_r60;
    if (!cpy_r_r61) goto CPyL39;
    CPy_INCREF(cpy_r_progress_callback);
    cpy_r_r62 = cpy_r_progress_callback;
    cpy_r_r63 = PyObject_IsTrue(cpy_r_r62);
    CPy_DECREF(cpy_r_r62);
    cpy_r_r64 = cpy_r_r63 >= 0;
    if (unlikely(!cpy_r_r64)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 422, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r65 = cpy_r_r63;
    if (!cpy_r_r65) goto CPyL39;
    cpy_r_r66 = CPyStatics[148]; /* 'Computing upper bounds...' */
    PyObject *cpy_r_r67[1] = {cpy_r_r66};
    cpy_r_r68 = (PyObject **)&cpy_r_r67;
    cpy_r_r69 = PyObject_Vectorcall(cpy_r_progress_callback, cpy_r_r68, 1, 0);
    if (unlikely(cpy_r_r69 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 446, CPyStatic_analysis___globals);
        goto CPyL116;
    } else
        goto CPyL125;
CPyL39: ;
    cpy_r_r70 = PyList_New(0);
    if (unlikely(cpy_r_r70 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 447, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r71 = CPyTagged_Add(cpy_r_max_n, 2);
    cpy_r_r72 = 36 & 1;
    cpy_r_r73 = cpy_r_r72 != 0;
    if (cpy_r_r73) goto CPyL42;
    cpy_r_r74 = cpy_r_r71 & 1;
    cpy_r_r75 = cpy_r_r74 != 0;
    if (!cpy_r_r75) goto CPyL43;
CPyL42: ;
    cpy_r_r76 = CPyTagged_IsLt_(36, cpy_r_r71);
    if (cpy_r_r76) {
        goto CPyL126;
    } else
        goto CPyL45;
CPyL43: ;
    cpy_r_r77 = (Py_ssize_t)36 < (Py_ssize_t)cpy_r_r71;
    if (cpy_r_r77) {
        goto CPyL126;
    } else
        goto CPyL45;
CPyL44: ;
    cpy_r_r78 = 36;
    goto CPyL46;
CPyL45: ;
    cpy_r_r78 = cpy_r_r71;
CPyL46: ;
    cpy_r_r79 = 8;
    CPyTagged_INCREF(cpy_r_r79);
    cpy_r_n = cpy_r_r79;
    CPyTagged_DECREF(cpy_r_n);
CPyL47: ;
    cpy_r_r80 = cpy_r_r79 & 1;
    cpy_r_r81 = cpy_r_r80 != 0;
    if (cpy_r_r81) goto CPyL49;
    cpy_r_r82 = cpy_r_r78 & 1;
    cpy_r_r83 = cpy_r_r82 != 0;
    if (!cpy_r_r83) goto CPyL50;
CPyL49: ;
    cpy_r_r84 = CPyTagged_IsLt_(cpy_r_r79, cpy_r_r78);
    if (cpy_r_r84) {
        goto CPyL51;
    } else
        goto CPyL127;
CPyL50: ;
    cpy_r_r85 = (Py_ssize_t)cpy_r_r79 < (Py_ssize_t)cpy_r_r78;
    if (!cpy_r_r85) goto CPyL127;
CPyL51: ;
    CPyTagged_INCREF(cpy_r_r79);
    cpy_r_n = cpy_r_r79;
    cpy_r_r86 = CPyTagged_Rshift(cpy_r_n, 2);
    if (unlikely(cpy_r_r86 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 447, CPyStatic_analysis___globals);
        goto CPyL128;
    }
    cpy_r_r87.f0 = cpy_r_n;
    cpy_r_r87.f1 = cpy_r_r86;
    cpy_r_r88 = PyTuple_New(2);
    if (unlikely(cpy_r_r88 == NULL))
        CPyError_OutOfMemory();
    PyObject *__tmp235 = CPyTagged_StealAsObject(cpy_r_r87.f0);
    PyTuple_SET_ITEM(cpy_r_r88, 0, __tmp235);
    PyObject *__tmp236 = CPyTagged_StealAsObject(cpy_r_r87.f1);
    PyTuple_SET_ITEM(cpy_r_r88, 1, __tmp236);
    cpy_r_r89 = PyList_Append(cpy_r_r70, cpy_r_r88);
    CPy_DECREF(cpy_r_r88);
    cpy_r_r90 = cpy_r_r89 >= 0;
    if (unlikely(!cpy_r_r90)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 447, CPyStatic_analysis___globals);
        goto CPyL129;
    }
    cpy_r_r91 = CPyTagged_Add(cpy_r_r79, 4);
    CPyTagged_DECREF(cpy_r_r79);
    cpy_r_r79 = cpy_r_r91;
    goto CPyL47;
CPyL54: ;
    cpy_r_r92 = CPyDef_analysis___Analysis___compute_upper_bound_table(cpy_r_self, cpy_r_r70, cpy_r_progress_callback);
    CPy_DECREF_NO_IMM(cpy_r_r70);
    if (unlikely(cpy_r_r92 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 448, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r93 = PyDict_New();
    if (unlikely(cpy_r_r93 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 449, CPyStatic_analysis___globals);
        goto CPyL130;
    }
    cpy_r_r94 = CPyStatics[101]; /* 'pairs' */
    cpy_r_r95 = CPyDict_GetItem(cpy_r_r92, cpy_r_r94);
    if (unlikely(cpy_r_r95 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 455, CPyStatic_analysis___globals);
        goto CPyL131;
    }
    cpy_r_r96 = CPyStatics[149]; /* 'values' */
    PyObject *cpy_r_r97[1] = {cpy_r_r95};
    cpy_r_r98 = (PyObject **)&cpy_r_r97;
    cpy_r_r99 = PyObject_VectorcallMethod(cpy_r_r96, cpy_r_r98, 9223372036854775809ULL, 0);
    if (unlikely(cpy_r_r99 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 455, CPyStatic_analysis___globals);
        goto CPyL132;
    }
    CPy_DECREF(cpy_r_r95);
    cpy_r_r100 = PyObject_GetIter(cpy_r_r99);
    CPy_DECREF(cpy_r_r99);
    if (unlikely(cpy_r_r100 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 449, CPyStatic_analysis___globals);
        goto CPyL131;
    }
CPyL59: ;
    cpy_r_r101 = PyIter_Next(cpy_r_r100);
    if (cpy_r_r101 == NULL) goto CPyL133;
    cpy_r_r102 = CPyStatics[144]; /* '(' */
    cpy_r_r103 = CPyStatics[30]; /* 'n' */
    cpy_r_r104 = PyObject_GetItem(cpy_r_r101, cpy_r_r103);
    if (unlikely(cpy_r_r104 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 450, CPyStatic_analysis___globals);
        goto CPyL134;
    }
    cpy_r_r105 = PyObject_Str(cpy_r_r104);
    CPy_DECREF(cpy_r_r104);
    if (unlikely(cpy_r_r105 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 450, CPyStatic_analysis___globals);
        goto CPyL134;
    }
    cpy_r_r106 = CPyStatics[37]; /* ',' */
    cpy_r_r107 = CPyStatics[96]; /* 'm' */
    cpy_r_r108 = PyObject_GetItem(cpy_r_r101, cpy_r_r107);
    if (unlikely(cpy_r_r108 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 450, CPyStatic_analysis___globals);
        goto CPyL135;
    }
    cpy_r_r109 = PyObject_Str(cpy_r_r108);
    CPy_DECREF(cpy_r_r108);
    if (unlikely(cpy_r_r109 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 450, CPyStatic_analysis___globals);
        goto CPyL135;
    }
    cpy_r_r110 = CPyStatics[5]; /* ')' */
    cpy_r_r111 = CPyStr_Build(5, cpy_r_r102, cpy_r_r105, cpy_r_r106, cpy_r_r109, cpy_r_r110);
    CPy_DECREF(cpy_r_r105);
    CPy_DECREF(cpy_r_r109);
    if (unlikely(cpy_r_r111 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 450, CPyStatic_analysis___globals);
        goto CPyL134;
    }
    cpy_r_r112 = CPyStatics[97]; /* 'f_n_m' */
    cpy_r_r113 = CPyStatics[97]; /* 'f_n_m' */
    cpy_r_r114 = PyObject_GetItem(cpy_r_r101, cpy_r_r113);
    if (unlikely(cpy_r_r114 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 451, CPyStatic_analysis___globals);
        goto CPyL136;
    }
    cpy_r_r115 = CPyStatics[98]; /* 'bound' */
    cpy_r_r116 = CPyStatics[98]; /* 'bound' */
    cpy_r_r117 = PyObject_GetItem(cpy_r_r101, cpy_r_r116);
    if (unlikely(cpy_r_r117 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 452, CPyStatic_analysis___globals);
        goto CPyL137;
    }
    cpy_r_r118 = CPyModule_builtins;
    cpy_r_r119 = CPyStatics[106]; /* 'round' */
    cpy_r_r120 = CPyObject_GetAttr(cpy_r_r118, cpy_r_r119);
    if (unlikely(cpy_r_r120 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 452, CPyStatic_analysis___globals);
        goto CPyL138;
    }
    cpy_r_r121 = CPyStatics[205]; /* 6 */
    PyObject *cpy_r_r122[2] = {cpy_r_r117, cpy_r_r121};
    cpy_r_r123 = (PyObject **)&cpy_r_r122;
    cpy_r_r124 = PyObject_Vectorcall(cpy_r_r120, cpy_r_r123, 2, 0);
    CPy_DECREF(cpy_r_r120);
    if (unlikely(cpy_r_r124 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 452, CPyStatic_analysis___globals);
        goto CPyL138;
    }
    CPy_DECREF(cpy_r_r117);
    cpy_r_r125 = CPyStatics[150]; /* 'str' */
    cpy_r_r126 = CPyStatics[99]; /* 'bound_str' */
    cpy_r_r127 = PyObject_GetItem(cpy_r_r101, cpy_r_r126);
    CPy_DECREF(cpy_r_r101);
    if (unlikely(cpy_r_r127 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 453, CPyStatic_analysis___globals);
        goto CPyL139;
    }
    cpy_r_r128 = CPyDict_Build(3, cpy_r_r112, cpy_r_r114, cpy_r_r115, cpy_r_r124, cpy_r_r125, cpy_r_r127);
    CPy_DECREF(cpy_r_r114);
    CPy_DECREF(cpy_r_r124);
    CPy_DECREF(cpy_r_r127);
    if (unlikely(cpy_r_r128 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 450, CPyStatic_analysis___globals);
        goto CPyL140;
    }
    cpy_r_r129 = PyDict_SetItem(cpy_r_r93, cpy_r_r111, cpy_r_r128);
    CPy_DECREF(cpy_r_r111);
    CPy_DECREF(cpy_r_r128);
    cpy_r_r130 = cpy_r_r129 >= 0;
    if (unlikely(!cpy_r_r130)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 449, CPyStatic_analysis___globals);
        goto CPyL141;
    } else
        goto CPyL59;
CPyL72: ;
    cpy_r_r131 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r131)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 449, CPyStatic_analysis___globals);
        goto CPyL131;
    }
    cpy_r_r132 = CPyStatics[143]; /* 'upper_bounds' */
    cpy_r_r133 = CPyDict_SetItem(cpy_r_r1, cpy_r_r132, cpy_r_r93);
    CPy_DECREF(cpy_r_r93);
    cpy_r_r134 = cpy_r_r133 >= 0;
    if (unlikely(!cpy_r_r134)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 449, CPyStatic_analysis___globals);
        goto CPyL130;
    }
    cpy_r_r135 = CPyStatics[102]; /* 'best_bound' */
    cpy_r_r136 = CPyDict_GetItem(cpy_r_r92, cpy_r_r135);
    CPy_DECREF(cpy_r_r92);
    if (unlikely(cpy_r_r136 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 457, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r137 = CPyModule_builtins;
    cpy_r_r138 = CPyStatics[106]; /* 'round' */
    cpy_r_r139 = CPyObject_GetAttr(cpy_r_r137, cpy_r_r138);
    if (unlikely(cpy_r_r139 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 457, CPyStatic_analysis___globals);
        goto CPyL142;
    }
    cpy_r_r140 = CPyStatics[205]; /* 6 */
    PyObject *cpy_r_r141[2] = {cpy_r_r136, cpy_r_r140};
    cpy_r_r142 = (PyObject **)&cpy_r_r141;
    cpy_r_r143 = PyObject_Vectorcall(cpy_r_r139, cpy_r_r142, 2, 0);
    CPy_DECREF(cpy_r_r139);
    if (unlikely(cpy_r_r143 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 457, CPyStatic_analysis___globals);
        goto CPyL142;
    }
    CPy_DECREF(cpy_r_r136);
    cpy_r_r144 = CPyStatics[151]; /* 'best_upper_bound' */
    cpy_r_r145 = CPyDict_SetItem(cpy_r_r1, cpy_r_r144, cpy_r_r143);
    CPy_DECREF(cpy_r_r143);
    cpy_r_r146 = cpy_r_r145 >= 0;
    if (unlikely(!cpy_r_r146)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 457, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r147 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r148 = cpy_r_progress_callback != cpy_r_r147;
    if (!cpy_r_r148) goto CPyL83;
    CPy_INCREF(cpy_r_progress_callback);
    cpy_r_r149 = cpy_r_progress_callback;
    cpy_r_r150 = PyObject_IsTrue(cpy_r_r149);
    CPy_DECREF(cpy_r_r149);
    cpy_r_r151 = cpy_r_r150 >= 0;
    if (unlikely(!cpy_r_r151)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 422, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r152 = cpy_r_r150;
    if (!cpy_r_r152) goto CPyL83;
    cpy_r_r153 = CPyStatics[152]; /* 'Computing lower bounds...' */
    PyObject *cpy_r_r154[1] = {cpy_r_r153};
    cpy_r_r155 = (PyObject **)&cpy_r_r154;
    cpy_r_r156 = PyObject_Vectorcall(cpy_r_progress_callback, cpy_r_r155, 1, 0);
    if (unlikely(cpy_r_r156 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 460, CPyStatic_analysis___globals);
        goto CPyL116;
    } else
        goto CPyL143;
CPyL83: ;
    cpy_r_r157 = NULL;
    cpy_r_r158 = CPyDef_analysis___Analysis___lower_bound_table(cpy_r_r157);
    if (unlikely(cpy_r_r158 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 461, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r159 = CPyStatics[145]; /* 'lower_bounds' */
    cpy_r_r160 = CPyDict_SetItem(cpy_r_r1, cpy_r_r159, cpy_r_r158);
    CPy_DECREF_NO_IMM(cpy_r_r158);
    cpy_r_r161 = cpy_r_r160 >= 0;
    if (unlikely(!cpy_r_r161)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 461, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r162 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r163 = cpy_r_progress_callback != cpy_r_r162;
    if (!cpy_r_r163) goto CPyL144;
    CPy_INCREF(cpy_r_progress_callback);
    cpy_r_r164 = cpy_r_progress_callback;
    cpy_r_r165 = PyObject_IsTrue(cpy_r_r164);
    CPy_DECREF(cpy_r_r164);
    cpy_r_r166 = cpy_r_r165 >= 0;
    if (unlikely(!cpy_r_r166)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 422, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r167 = cpy_r_r165;
    if (!cpy_r_r167) goto CPyL144;
    cpy_r_r168 = CPyStatics[153]; /* 'De Bruijn analysis...' */
    PyObject *cpy_r_r169[1] = {cpy_r_r168};
    cpy_r_r170 = (PyObject **)&cpy_r_r169;
    cpy_r_r171 = PyObject_Vectorcall(cpy_r_progress_callback, cpy_r_r170, 1, 0);
    CPy_DECREF(cpy_r_progress_callback);
    if (unlikely(cpy_r_r171 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 464, CPyStatic_analysis___globals);
        goto CPyL145;
    } else
        goto CPyL146;
CPyL90: ;
    cpy_r_r172 = PyList_New(0);
    if (unlikely(cpy_r_r172 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 465, CPyStatic_analysis___globals);
        goto CPyL145;
    }
    cpy_r_r173 = cpy_r_max_n & 1;
    cpy_r_r174 = cpy_r_r173 != 0;
    if (cpy_r_r174) goto CPyL93;
    cpy_r_r175 = 16 & 1;
    cpy_r_r176 = cpy_r_r175 != 0;
    if (!cpy_r_r176) goto CPyL94;
CPyL93: ;
    cpy_r_r177 = CPyTagged_IsLt_(cpy_r_max_n, 16);
    if (cpy_r_r177) {
        goto CPyL95;
    } else
        goto CPyL147;
CPyL94: ;
    cpy_r_r178 = (Py_ssize_t)cpy_r_max_n < (Py_ssize_t)16;
    if (!cpy_r_r178) goto CPyL147;
CPyL95: ;
    cpy_r_r179 = cpy_r_max_n;
    goto CPyL97;
CPyL96: ;
    cpy_r_r179 = 16;
CPyL97: ;
    cpy_r_r180 = 4;
    CPyTagged_INCREF(cpy_r_r180);
    cpy_r_k = cpy_r_r180;
    CPyTagged_DECREF(cpy_r_k);
CPyL98: ;
    cpy_r_r181 = cpy_r_r180 & 1;
    cpy_r_r182 = cpy_r_r181 != 0;
    if (cpy_r_r182) goto CPyL100;
    cpy_r_r183 = cpy_r_r179 & 1;
    cpy_r_r184 = cpy_r_r183 != 0;
    if (!cpy_r_r184) goto CPyL101;
CPyL100: ;
    cpy_r_r185 = CPyTagged_IsLt_(cpy_r_r180, cpy_r_r179);
    if (cpy_r_r185) {
        goto CPyL102;
    } else
        goto CPyL148;
CPyL101: ;
    cpy_r_r186 = (Py_ssize_t)cpy_r_r180 < (Py_ssize_t)cpy_r_r179;
    if (!cpy_r_r186) goto CPyL148;
CPyL102: ;
    CPyTagged_INCREF(cpy_r_r180);
    cpy_r_k = cpy_r_r180;
    cpy_r_r187 = CPyDef_analysis___Analysis___de_bruijn_analysis(cpy_r_k);
    CPyTagged_DECREF(cpy_r_k);
    if (unlikely(cpy_r_r187 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 466, CPyStatic_analysis___globals);
        goto CPyL149;
    }
    cpy_r_r188 = PyList_Append(cpy_r_r172, cpy_r_r187);
    CPy_DECREF(cpy_r_r187);
    cpy_r_r189 = cpy_r_r188 >= 0;
    if (unlikely(!cpy_r_r189)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 465, CPyStatic_analysis___globals);
        goto CPyL149;
    }
    cpy_r_r190 = CPyTagged_Add(cpy_r_r180, 2);
    CPyTagged_DECREF(cpy_r_r180);
    cpy_r_r180 = cpy_r_r190;
    goto CPyL98;
CPyL105: ;
    cpy_r_r191 = CPyStatics[154]; /* 'de_bruijn' */
    cpy_r_r192 = CPyDict_SetItem(cpy_r_r1, cpy_r_r191, cpy_r_r172);
    CPy_DECREF_NO_IMM(cpy_r_r172);
    cpy_r_r193 = cpy_r_r192 >= 0;
    if (unlikely(!cpy_r_r193)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 465, CPyStatic_analysis___globals);
        goto CPyL150;
    }
    cpy_r_r194 = CPyDef_analysis___Analysis___theorem1_bounds();
    if (unlikely(cpy_r_r194 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 470, CPyStatic_analysis___globals);
        goto CPyL150;
    }
    cpy_r_r195 = CPyStatics[155]; /* 'theorem1' */
    cpy_r_r196 = CPyDict_SetItem(cpy_r_r1, cpy_r_r195, cpy_r_r194);
    CPy_DECREF(cpy_r_r194);
    cpy_r_r197 = cpy_r_r196 >= 0;
    if (unlikely(!cpy_r_r197)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 470, CPyStatic_analysis___globals);
        goto CPyL150;
    }
    cpy_r_r198 = ((tandem___analysis___AnalysisObject *)cpy_r_self)->_store;
    CPy_INCREF(cpy_r_r198);
    cpy_r_r199 = CPyStatics[156]; /* 'statistics' */
    PyObject *cpy_r_r200[1] = {cpy_r_r198};
    cpy_r_r201 = (PyObject **)&cpy_r_r200;
    cpy_r_r202 = PyObject_VectorcallMethod(cpy_r_r199, cpy_r_r201, 9223372036854775809ULL, 0);
    if (unlikely(cpy_r_r202 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 471, CPyStatic_analysis___globals);
        goto CPyL151;
    }
    CPy_DECREF(cpy_r_r198);
    if (likely(PyDict_Check(cpy_r_r202)))
        cpy_r_r203 = cpy_r_r202;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "full_report", 471, CPyStatic_analysis___globals, "dict", cpy_r_r202);
        goto CPyL150;
    }
    cpy_r_r204 = CPyStatics[157]; /* 'storage_stats' */
    cpy_r_r205 = CPyDict_SetItem(cpy_r_r1, cpy_r_r204, cpy_r_r203);
    CPy_DECREF(cpy_r_r203);
    cpy_r_r206 = cpy_r_r205 >= 0;
    if (unlikely(!cpy_r_r206)) {
        CPy_AddTraceback("tandem/analysis.py", "full_report", 471, CPyStatic_analysis___globals);
        goto CPyL150;
    }
    return cpy_r_r1;
CPyL112: ;
    cpy_r_r207 = NULL;
    return cpy_r_r207;
CPyL113: ;
    CPyTagged_INCREF(cpy_r_max_n);
    goto CPyL2;
CPyL114: ;
    CPy_INCREF(cpy_r_progress_callback);
    goto CPyL4;
CPyL115: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    goto CPyL112;
CPyL116: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    goto CPyL112;
CPyL117: ;
    CPy_DECREF(cpy_r_r11);
    goto CPyL10;
CPyL118: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    goto CPyL112;
CPyL119: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r23);
    goto CPyL112;
CPyL120: ;
    CPy_DECREF(cpy_r_r26);
    goto CPyL28;
CPyL121: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r23);
    CPy_DecRef(cpy_r_r26);
    CPy_DecRef(cpy_r_r27);
    goto CPyL112;
CPyL122: ;
    CPy_DECREF(cpy_r_r27);
    goto CPyL18;
CPyL123: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r23);
    CPy_DecRef(cpy_r_r26);
    CPy_DecRef(cpy_r_r27);
    CPy_DecRef(cpy_r_r36);
    goto CPyL112;
CPyL124: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r23);
    CPy_DecRef(cpy_r_r26);
    goto CPyL112;
CPyL125: ;
    CPy_DECREF(cpy_r_r69);
    goto CPyL39;
CPyL126: ;
    CPyTagged_DECREF(cpy_r_r71);
    goto CPyL44;
CPyL127: ;
    CPyTagged_DECREF(cpy_r_r78);
    CPyTagged_DECREF(cpy_r_r79);
    goto CPyL54;
CPyL128: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r70);
    CPyTagged_DecRef(cpy_r_r78);
    CPyTagged_DecRef(cpy_r_r79);
    CPyTagged_DecRef(cpy_r_n);
    goto CPyL112;
CPyL129: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r70);
    CPyTagged_DecRef(cpy_r_r78);
    CPyTagged_DecRef(cpy_r_r79);
    goto CPyL112;
CPyL130: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r92);
    goto CPyL112;
CPyL131: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r92);
    CPy_DecRef(cpy_r_r93);
    goto CPyL112;
CPyL132: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r92);
    CPy_DecRef(cpy_r_r93);
    CPy_DecRef(cpy_r_r95);
    goto CPyL112;
CPyL133: ;
    CPy_DECREF(cpy_r_r100);
    goto CPyL72;
CPyL134: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r92);
    CPy_DecRef(cpy_r_r93);
    CPy_DecRef(cpy_r_r100);
    CPy_DecRef(cpy_r_r101);
    goto CPyL112;
CPyL135: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r92);
    CPy_DecRef(cpy_r_r93);
    CPy_DecRef(cpy_r_r100);
    CPy_DecRef(cpy_r_r101);
    CPy_DecRef(cpy_r_r105);
    goto CPyL112;
CPyL136: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r92);
    CPy_DecRef(cpy_r_r93);
    CPy_DecRef(cpy_r_r100);
    CPy_DecRef(cpy_r_r101);
    CPy_DecRef(cpy_r_r111);
    goto CPyL112;
CPyL137: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r92);
    CPy_DecRef(cpy_r_r93);
    CPy_DecRef(cpy_r_r100);
    CPy_DecRef(cpy_r_r101);
    CPy_DecRef(cpy_r_r111);
    CPy_DecRef(cpy_r_r114);
    goto CPyL112;
CPyL138: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r92);
    CPy_DecRef(cpy_r_r93);
    CPy_DecRef(cpy_r_r100);
    CPy_DecRef(cpy_r_r101);
    CPy_DecRef(cpy_r_r111);
    CPy_DecRef(cpy_r_r114);
    CPy_DecRef(cpy_r_r117);
    goto CPyL112;
CPyL139: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r92);
    CPy_DecRef(cpy_r_r93);
    CPy_DecRef(cpy_r_r100);
    CPy_DecRef(cpy_r_r111);
    CPy_DecRef(cpy_r_r114);
    CPy_DecRef(cpy_r_r124);
    goto CPyL112;
CPyL140: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r92);
    CPy_DecRef(cpy_r_r93);
    CPy_DecRef(cpy_r_r100);
    CPy_DecRef(cpy_r_r111);
    goto CPyL112;
CPyL141: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r92);
    CPy_DecRef(cpy_r_r93);
    CPy_DecRef(cpy_r_r100);
    goto CPyL112;
CPyL142: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_progress_callback);
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r136);
    goto CPyL112;
CPyL143: ;
    CPy_DECREF(cpy_r_r156);
    goto CPyL83;
CPyL144: ;
    CPy_DECREF(cpy_r_progress_callback);
    goto CPyL90;
CPyL145: ;
    CPyTagged_DecRef(cpy_r_max_n);
    CPy_DecRef(cpy_r_r1);
    goto CPyL112;
CPyL146: ;
    CPy_DECREF(cpy_r_r171);
    goto CPyL90;
CPyL147: ;
    CPyTagged_DECREF(cpy_r_max_n);
    goto CPyL96;
CPyL148: ;
    CPyTagged_DECREF(cpy_r_r179);
    CPyTagged_DECREF(cpy_r_r180);
    goto CPyL105;
CPyL149: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r172);
    CPyTagged_DecRef(cpy_r_r179);
    CPyTagged_DecRef(cpy_r_r180);
    goto CPyL112;
CPyL150: ;
    CPy_DecRef(cpy_r_r1);
    goto CPyL112;
CPyL151: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r198);
    goto CPyL112;
}
                
                PyObject *CPyPy_analysis___Analysis___full_report(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    PyObject *obj_self = self;
                    static const char * const kwlist[] = {"max_n", "progress_callback", 0};
                    static CPyArg_Parser parser = {"|OO:full_report", kwlist, 0};
                    PyObject *obj_max_n = NULL;
                    PyObject *obj_progress_callback = NULL;
                    if (!CPyArg_ParseStackAndKeywordsSimple(args, nargs, kwnames, &parser, &obj_max_n, &obj_progress_callback)) {
                        return NULL;
                    }
                    PyObject *arg_self;
                    if (likely(Py_TYPE(obj_self) == CPyType_analysis___Analysis))
                        arg_self = obj_self;
                    else {
                        CPy_TypeError("tandem.analysis.Analysis", obj_self); 
                        goto fail;
                    }
                    CPyTagged arg_max_n;
                    if (obj_max_n == NULL) {
                        arg_max_n = CPY_INT_TAG;
                    } else if (likely(PyLong_Check(obj_max_n)))
                        arg_max_n = CPyTagged_BorrowFromObject(obj_max_n);
                    else {
                        CPy_TypeError("int", obj_max_n); goto fail;
                    }
                    PyObject *arg_progress_callback;
                    if (obj_progress_callback == NULL) {
                        arg_progress_callback = NULL;
                        goto __LL237;
                    }
                    arg_progress_callback = obj_progress_callback;
                    if (arg_progress_callback != NULL) goto __LL237;
                    if (obj_progress_callback == Py_None)
                        arg_progress_callback = obj_progress_callback;
                    else {
                        arg_progress_callback = NULL;
                    }
                    if (arg_progress_callback != NULL) goto __LL237;
                    CPy_TypeError("object or None", obj_progress_callback); 
                    goto fail;
__LL237: ;
                    PyObject *retval = CPyDef_analysis___Analysis___full_report(arg_self, arg_max_n, arg_progress_callback);
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "full_report", 419, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis___format_f_table(PyObject *cpy_r_f_table) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    CPyPtr cpy_r_r2;
    CPyPtr cpy_r_r3;
    PyObject *cpy_r_r4;
    int32_t cpy_r_r5;
    char cpy_r_r6;
    PyObject *cpy_r_r7;
    PyObject *cpy_r_r8;
    int64_t cpy_r_r9;
    CPyPtr cpy_r_r10;
    int64_t cpy_r_r11;
    char cpy_r_r12;
    CPyPtr cpy_r_r13;
    CPyPtr cpy_r_r14;
    int64_t cpy_r_r15;
    CPyPtr cpy_r_r16;
    PyObject *cpy_r_r17;
    CPyTagged cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    CPyTagged cpy_r_r21;
    CPyTagged cpy_r_r22;
    PyObject *cpy_r_r23;
    PyObject *cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject **cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    PyObject *cpy_r_r36;
    PyObject *cpy_r_r37;
    PyObject **cpy_r_r39;
    PyObject *cpy_r_r40;
    PyObject *cpy_r_r41;
    PyObject *cpy_r_r42;
    PyObject *cpy_r_r43;
    double cpy_r_r44;
    char cpy_r_r45;
    PyObject *cpy_r_r46;
    PyObject *cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject **cpy_r_r50;
    PyObject *cpy_r_r51;
    PyObject *cpy_r_r52;
    PyObject *cpy_r_r53;
    PyObject *cpy_r_r54;
    PyObject *cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject *cpy_r_r57;
    PyObject *cpy_r_r58;
    PyObject **cpy_r_r60;
    PyObject *cpy_r_r61;
    PyObject *cpy_r_r62;
    PyObject *cpy_r_r63;
    PyObject *cpy_r_r64;
    double cpy_r_r65;
    char cpy_r_r66;
    PyObject *cpy_r_r67;
    PyObject *cpy_r_r68;
    PyObject *cpy_r_r69;
    PyObject **cpy_r_r71;
    PyObject *cpy_r_r72;
    PyObject *cpy_r_r73;
    PyObject *cpy_r_r74;
    PyObject *cpy_r_r75;
    PyObject *cpy_r_r76;
    int32_t cpy_r_r77;
    char cpy_r_r78;
    int64_t cpy_r_r79;
    PyObject *cpy_r_r80;
    PyObject *cpy_r_r81;
    PyObject *cpy_r_r82;
    cpy_r_r0 = CPyStatics[158]; /* '  n   | f(n) | f(n)/n  | g(n)=f(n)+2 | g(n)/n' */
    cpy_r_r1 = PyList_New(1);
    if (unlikely(cpy_r_r1 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 481, CPyStatic_analysis___globals);
        goto CPyL29;
    }
    cpy_r_r2 = (CPyPtr)((CPyPtr)cpy_r_r1 + offsetof(PyListObject, ob_item));
    cpy_r_r3 = *(CPyPtr *)cpy_r_r2;
    CPy_INCREF(cpy_r_r0);
    *(PyObject * *)cpy_r_r3 = cpy_r_r0;
    cpy_r_r4 = CPyStatics[159]; /* '------|------|---------|-------------|-------' */
    cpy_r_r5 = PyList_Append(cpy_r_r1, cpy_r_r4);
    cpy_r_r6 = cpy_r_r5 >= 0;
    if (unlikely(!cpy_r_r6)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 482, CPyStatic_analysis___globals);
        goto CPyL30;
    }
    cpy_r_r7 = CPyDict_KeysView(cpy_r_f_table);
    if (unlikely(cpy_r_r7 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 483, CPyStatic_analysis___globals);
        goto CPyL30;
    }
    cpy_r_r8 = CPySequence_Sort(cpy_r_r7);
    CPy_DECREF(cpy_r_r7);
    if (unlikely(cpy_r_r8 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 483, CPyStatic_analysis___globals);
        goto CPyL30;
    }
    cpy_r_r9 = 0;
CPyL5: ;
    cpy_r_r10 = (CPyPtr)((CPyPtr)cpy_r_r8 + offsetof(PyVarObject, ob_size));
    cpy_r_r11 = *(int64_t *)cpy_r_r10;
    cpy_r_r12 = cpy_r_r9 < cpy_r_r11;
    if (!cpy_r_r12) goto CPyL31;
    cpy_r_r13 = (CPyPtr)((CPyPtr)cpy_r_r8 + offsetof(PyListObject, ob_item));
    cpy_r_r14 = *(CPyPtr *)cpy_r_r13;
    cpy_r_r15 = cpy_r_r9 * 8;
    cpy_r_r16 = cpy_r_r14 + cpy_r_r15;
    cpy_r_r17 = *(PyObject * *)cpy_r_r16;
    CPy_INCREF(cpy_r_r17);
    if (likely(PyLong_Check(cpy_r_r17)))
        cpy_r_r18 = CPyTagged_FromObject(cpy_r_r17);
    else {
        CPy_TypeError("int", cpy_r_r17); cpy_r_r18 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r17);
    if (unlikely(cpy_r_r18 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 483, CPyStatic_analysis___globals);
        goto CPyL32;
    }
    CPyTagged_INCREF(cpy_r_r18);
    cpy_r_r19 = CPyTagged_StealAsObject(cpy_r_r18);
    cpy_r_r20 = CPyDict_GetItem(cpy_r_f_table, cpy_r_r19);
    CPy_DECREF(cpy_r_r19);
    if (unlikely(cpy_r_r20 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 484, CPyStatic_analysis___globals);
        goto CPyL33;
    }
    if (likely(PyLong_Check(cpy_r_r20)))
        cpy_r_r21 = CPyTagged_FromObject(cpy_r_r20);
    else {
        CPy_TypeError("int", cpy_r_r20); cpy_r_r21 = CPY_INT_TAG;
    }
    CPy_DECREF(cpy_r_r20);
    if (unlikely(cpy_r_r21 == CPY_INT_TAG)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 484, CPyStatic_analysis___globals);
        goto CPyL33;
    }
    cpy_r_r22 = CPyTagged_Add(cpy_r_r21, 4);
    cpy_r_r23 = CPyStatics[6]; /* '' */
    cpy_r_r24 = CPyStatics[160]; /* ' ' */
    cpy_r_r25 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r26 = CPyStatics[161]; /* '4d' */
    cpy_r_r27 = CPyStatics[9]; /* 'format' */
    CPyTagged_INCREF(cpy_r_r18);
    cpy_r_r28 = CPyTagged_StealAsObject(cpy_r_r18);
    PyObject *cpy_r_r29[3] = {cpy_r_r25, cpy_r_r28, cpy_r_r26};
    cpy_r_r30 = (PyObject **)&cpy_r_r29;
    cpy_r_r31 = PyObject_VectorcallMethod(cpy_r_r27, cpy_r_r30, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r31 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals);
        goto CPyL34;
    }
    CPy_DECREF(cpy_r_r28);
    if (likely(PyUnicode_Check(cpy_r_r31)))
        cpy_r_r32 = cpy_r_r31;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals, "str", cpy_r_r31);
        goto CPyL35;
    }
    cpy_r_r33 = CPyStatics[162]; /* ' | ' */
    cpy_r_r34 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r35 = CPyStatics[161]; /* '4d' */
    cpy_r_r36 = CPyStatics[9]; /* 'format' */
    CPyTagged_INCREF(cpy_r_r21);
    cpy_r_r37 = CPyTagged_StealAsObject(cpy_r_r21);
    PyObject *cpy_r_r38[3] = {cpy_r_r34, cpy_r_r37, cpy_r_r35};
    cpy_r_r39 = (PyObject **)&cpy_r_r38;
    cpy_r_r40 = PyObject_VectorcallMethod(cpy_r_r36, cpy_r_r39, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r40 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals);
        goto CPyL36;
    }
    CPy_DECREF(cpy_r_r37);
    if (likely(PyUnicode_Check(cpy_r_r40)))
        cpy_r_r41 = cpy_r_r40;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals, "str", cpy_r_r40);
        goto CPyL37;
    }
    cpy_r_r42 = CPyStatics[162]; /* ' | ' */
    cpy_r_r43 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r44 = CPyTagged_TrueDivide(cpy_r_r21, cpy_r_r18);
    CPyTagged_DECREF(cpy_r_r21);
    cpy_r_r45 = cpy_r_r44 == -113.0;
    if (unlikely(cpy_r_r45)) goto CPyL15;
CPyL14: ;
    cpy_r_r46 = CPyStatics[163]; /* '.5f' */
    cpy_r_r47 = CPyStatics[9]; /* 'format' */
    cpy_r_r48 = PyFloat_FromDouble(cpy_r_r44);
    PyObject *cpy_r_r49[3] = {cpy_r_r43, cpy_r_r48, cpy_r_r46};
    cpy_r_r50 = (PyObject **)&cpy_r_r49;
    cpy_r_r51 = PyObject_VectorcallMethod(cpy_r_r47, cpy_r_r50, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r51 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals);
        goto CPyL38;
    } else
        goto CPyL16;
CPyL15: ;
    cpy_r_r52 = PyErr_Occurred();
    if (unlikely(cpy_r_r52 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals);
        goto CPyL39;
    } else
        goto CPyL14;
CPyL16: ;
    CPy_DECREF(cpy_r_r48);
    if (likely(PyUnicode_Check(cpy_r_r51)))
        cpy_r_r53 = cpy_r_r51;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals, "str", cpy_r_r51);
        goto CPyL39;
    }
    cpy_r_r54 = CPyStatics[162]; /* ' | ' */
    cpy_r_r55 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r56 = CPyStatics[164]; /* '11d' */
    cpy_r_r57 = CPyStatics[9]; /* 'format' */
    CPyTagged_INCREF(cpy_r_r22);
    cpy_r_r58 = CPyTagged_StealAsObject(cpy_r_r22);
    PyObject *cpy_r_r59[3] = {cpy_r_r55, cpy_r_r58, cpy_r_r56};
    cpy_r_r60 = (PyObject **)&cpy_r_r59;
    cpy_r_r61 = PyObject_VectorcallMethod(cpy_r_r57, cpy_r_r60, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r61 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals);
        goto CPyL40;
    }
    CPy_DECREF(cpy_r_r58);
    if (likely(PyUnicode_Check(cpy_r_r61)))
        cpy_r_r62 = cpy_r_r61;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals, "str", cpy_r_r61);
        goto CPyL41;
    }
    cpy_r_r63 = CPyStatics[162]; /* ' | ' */
    cpy_r_r64 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r65 = CPyTagged_TrueDivide(cpy_r_r22, cpy_r_r18);
    CPyTagged_DECREF(cpy_r_r22);
    CPyTagged_DECREF(cpy_r_r18);
    cpy_r_r66 = cpy_r_r65 == -113.0;
    if (unlikely(cpy_r_r66)) goto CPyL21;
CPyL20: ;
    cpy_r_r67 = CPyStatics[163]; /* '.5f' */
    cpy_r_r68 = CPyStatics[9]; /* 'format' */
    cpy_r_r69 = PyFloat_FromDouble(cpy_r_r65);
    PyObject *cpy_r_r70[3] = {cpy_r_r64, cpy_r_r69, cpy_r_r67};
    cpy_r_r71 = (PyObject **)&cpy_r_r70;
    cpy_r_r72 = PyObject_VectorcallMethod(cpy_r_r68, cpy_r_r71, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r72 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals);
        goto CPyL42;
    } else
        goto CPyL22;
CPyL21: ;
    cpy_r_r73 = PyErr_Occurred();
    if (unlikely(cpy_r_r73 != NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals);
        goto CPyL43;
    } else
        goto CPyL20;
CPyL22: ;
    CPy_DECREF(cpy_r_r69);
    if (likely(PyUnicode_Check(cpy_r_r72)))
        cpy_r_r74 = cpy_r_r72;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals, "str", cpy_r_r72);
        goto CPyL43;
    }
    CPy_INCREF(cpy_r_r24);
    CPy_INCREF(cpy_r_r33);
    CPy_INCREF(cpy_r_r42);
    CPy_INCREF(cpy_r_r54);
    CPy_INCREF(cpy_r_r63);
    cpy_r_r75 = CPyList_Build(10, cpy_r_r24, cpy_r_r32, cpy_r_r33, cpy_r_r41, cpy_r_r42, cpy_r_r53, cpy_r_r54, cpy_r_r62, cpy_r_r63, cpy_r_r74);
    if (unlikely(cpy_r_r75 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals);
        goto CPyL32;
    }
    cpy_r_r76 = PyUnicode_Join(cpy_r_r23, cpy_r_r75);
    CPy_DECREF_NO_IMM(cpy_r_r75);
    if (unlikely(cpy_r_r76 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 487, CPyStatic_analysis___globals);
        goto CPyL32;
    }
    cpy_r_r77 = PyList_Append(cpy_r_r1, cpy_r_r76);
    CPy_DECREF(cpy_r_r76);
    cpy_r_r78 = cpy_r_r77 >= 0;
    if (unlikely(!cpy_r_r78)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 486, CPyStatic_analysis___globals);
        goto CPyL32;
    }
    cpy_r_r79 = cpy_r_r9 + 1;
    cpy_r_r9 = cpy_r_r79;
    goto CPyL5;
CPyL27: ;
    cpy_r_r80 = CPyStatics[165]; /* '\n' */
    cpy_r_r81 = PyUnicode_Join(cpy_r_r80, cpy_r_r1);
    CPy_DECREF_NO_IMM(cpy_r_r1);
    if (unlikely(cpy_r_r81 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_f_table", 489, CPyStatic_analysis___globals);
        goto CPyL29;
    }
    return cpy_r_r81;
CPyL29: ;
    cpy_r_r82 = NULL;
    return cpy_r_r82;
CPyL30: ;
    CPy_DecRef(cpy_r_r1);
    goto CPyL29;
CPyL31: ;
    CPy_DECREF_NO_IMM(cpy_r_r8);
    goto CPyL27;
CPyL32: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    goto CPyL29;
CPyL33: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r18);
    goto CPyL29;
CPyL34: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r18);
    CPyTagged_DecRef(cpy_r_r21);
    CPyTagged_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r28);
    goto CPyL29;
CPyL35: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r18);
    CPyTagged_DecRef(cpy_r_r21);
    CPyTagged_DecRef(cpy_r_r22);
    goto CPyL29;
CPyL36: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r18);
    CPyTagged_DecRef(cpy_r_r21);
    CPyTagged_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r32);
    CPy_DecRef(cpy_r_r37);
    goto CPyL29;
CPyL37: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r18);
    CPyTagged_DecRef(cpy_r_r21);
    CPyTagged_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r32);
    goto CPyL29;
CPyL38: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r18);
    CPyTagged_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r32);
    CPy_DecRef(cpy_r_r41);
    CPy_DecRef(cpy_r_r48);
    goto CPyL29;
CPyL39: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r18);
    CPyTagged_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r32);
    CPy_DecRef(cpy_r_r41);
    goto CPyL29;
CPyL40: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r18);
    CPyTagged_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r32);
    CPy_DecRef(cpy_r_r41);
    CPy_DecRef(cpy_r_r53);
    CPy_DecRef(cpy_r_r58);
    goto CPyL29;
CPyL41: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    CPyTagged_DecRef(cpy_r_r18);
    CPyTagged_DecRef(cpy_r_r22);
    CPy_DecRef(cpy_r_r32);
    CPy_DecRef(cpy_r_r41);
    CPy_DecRef(cpy_r_r53);
    goto CPyL29;
CPyL42: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    CPy_DecRef(cpy_r_r32);
    CPy_DecRef(cpy_r_r41);
    CPy_DecRef(cpy_r_r53);
    CPy_DecRef(cpy_r_r62);
    CPy_DecRef(cpy_r_r69);
    goto CPyL29;
CPyL43: ;
    CPy_DecRef(cpy_r_r1);
    CPy_DecRef(cpy_r_r8);
    CPy_DecRef(cpy_r_r32);
    CPy_DecRef(cpy_r_r41);
    CPy_DecRef(cpy_r_r53);
    CPy_DecRef(cpy_r_r62);
    goto CPyL29;
}
                
                PyObject *CPyPy_analysis___Analysis___format_f_table(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    static const char * const kwlist[] = {"f_table", 0};
                    static CPyArg_Parser parser = {"O:format_f_table", kwlist, 0};
                    PyObject *obj_f_table;
                    if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_f_table)) {
                        return NULL;
                    }
                    PyObject *arg_f_table;
                    if (likely(PyDict_Check(obj_f_table)))
                        arg_f_table = obj_f_table;
                    else {
                        CPy_TypeError("dict", obj_f_table); 
                        goto fail;
                    }
                    PyObject *retval = CPyDef_analysis___Analysis___format_f_table(arg_f_table);
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "format_f_table", 480, CPyStatic_analysis___globals);
                    return NULL;
                }
                
PyObject *CPyDef_analysis___Analysis___format_report(PyObject *cpy_r_report) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    int32_t cpy_r_r2;
    char cpy_r_r3;
    PyObject *cpy_r_r4;
    int32_t cpy_r_r5;
    char cpy_r_r6;
    PyObject *cpy_r_r7;
    int32_t cpy_r_r8;
    char cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    PyObject *cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject **cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    PyObject *cpy_r_r21;
    PyObject *cpy_r_r22;
    PyObject **cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    int32_t cpy_r_r28;
    char cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject **cpy_r_r34;
    PyObject *cpy_r_r35;
    PyObject *cpy_r_r36;
    PyObject *cpy_r_r37;
    int32_t cpy_r_r38;
    char cpy_r_r39;
    PyObject *cpy_r_r40;
    PyObject *cpy_r_r41;
    PyObject *cpy_r_r42;
    PyObject **cpy_r_r44;
    PyObject *cpy_r_r45;
    PyObject *cpy_r_r46;
    PyObject *cpy_r_r47;
    int32_t cpy_r_r48;
    char cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject *cpy_r_r51;
    PyObject *cpy_r_r52;
    PyObject **cpy_r_r54;
    PyObject *cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject *cpy_r_r57;
    int32_t cpy_r_r58;
    char cpy_r_r59;
    PyObject *cpy_r_r60;
    int32_t cpy_r_r61;
    char cpy_r_r62;
    char cpy_r_r63;
    PyObject *cpy_r_r64;
    int32_t cpy_r_r65;
    char cpy_r_r66;
    PyObject *cpy_r_r67;
    PyObject *cpy_r_r68;
    PyObject *cpy_r_r69;
    PyObject *cpy_r_r70;
    int32_t cpy_r_r71;
    char cpy_r_r72;
    PyObject *cpy_r_r73;
    int32_t cpy_r_r74;
    char cpy_r_r75;
    char cpy_r_r76;
    PyObject *cpy_r_r77;
    PyObject *cpy_r_r78;
    int32_t cpy_r_r79;
    char cpy_r_r80;
    char cpy_r_r81;
    PyObject *cpy_r_r82;
    PyObject *cpy_r_r83;
    PyObject *cpy_r_r84;
    PyObject *cpy_r_s;
    PyObject *cpy_r_r85;
    PyObject *cpy_r_r86;
    int32_t cpy_r_r87;
    char cpy_r_r88;
    PyObject *cpy_r_r89;
    PyObject *cpy_r_r90;
    PyObject *cpy_r_r91;
    PyObject *cpy_r_r92;
    PyObject *cpy_r_r93;
    int32_t cpy_r_r94;
    char cpy_r_r95;
    PyObject *cpy_r_r96;
    int32_t cpy_r_r97;
    char cpy_r_r98;
    char cpy_r_r99;
    PyObject *cpy_r_r100;
    int32_t cpy_r_r101;
    char cpy_r_r102;
    PyObject *cpy_r_r103;
    PyObject *cpy_r_r104;
    PyObject *cpy_r_r105;
    PyObject **cpy_r_r107;
    PyObject *cpy_r_r108;
    PyObject *cpy_r_r109;
    PyObject *cpy_r_r110;
    PyObject *cpy_r_r111;
    PyObject *cpy_r_r112;
    char cpy_r_r113;
    PyObject *cpy_r_r114;
    char cpy_r_r115;
    PyObject *cpy_r_r116;
    char cpy_r_r117;
    PyObject *cpy_r_r118;
    PyObject *cpy_r_r119;
    PyObject *cpy_r_r120;
    PyObject *cpy_r_r121;
    PyObject *cpy_r_r122;
    PyObject **cpy_r_r124;
    PyObject *cpy_r_r125;
    PyObject *cpy_r_r126;
    PyObject *cpy_r_r127;
    PyObject *cpy_r_r128;
    PyObject *cpy_r_r129;
    PyObject *cpy_r_r130;
    PyObject *cpy_r_r131;
    PyObject *cpy_r_r132;
    PyObject **cpy_r_r134;
    PyObject *cpy_r_r135;
    PyObject *cpy_r_r136;
    PyObject *cpy_r_r137;
    PyObject *cpy_r_r138;
    PyObject *cpy_r_r139;
    PyObject *cpy_r_r140;
    PyObject *cpy_r_r141;
    PyObject *cpy_r_r142;
    PyObject **cpy_r_r144;
    PyObject *cpy_r_r145;
    PyObject *cpy_r_r146;
    PyObject *cpy_r_r147;
    PyObject *cpy_r_r148;
    PyObject *cpy_r_r149;
    PyObject *cpy_r_r150;
    PyObject *cpy_r_r151;
    PyObject *cpy_r_r152;
    PyObject **cpy_r_r154;
    PyObject *cpy_r_r155;
    PyObject *cpy_r_r156;
    PyObject *cpy_r_r157;
    CPyPtr cpy_r_r158;
    CPyPtr cpy_r_r159;
    CPyPtr cpy_r_r160;
    CPyPtr cpy_r_r161;
    CPyPtr cpy_r_r162;
    CPyPtr cpy_r_r163;
    CPyPtr cpy_r_r164;
    CPyPtr cpy_r_r165;
    CPyPtr cpy_r_r166;
    PyObject *cpy_r_r167;
    int32_t cpy_r_r168;
    char cpy_r_r169;
    char cpy_r_r170;
    PyObject *cpy_r_r171;
    PyObject *cpy_r_r172;
    PyObject *cpy_r_r173;
    PyObject *cpy_r_r174;
    PyObject *cpy_r_r175;
    int32_t cpy_r_r176;
    char cpy_r_r177;
    PyObject *cpy_r_r178;
    int32_t cpy_r_r179;
    char cpy_r_r180;
    char cpy_r_r181;
    PyObject *cpy_r_r182;
    int32_t cpy_r_r183;
    char cpy_r_r184;
    PyObject *cpy_r_r185;
    PyObject *cpy_r_r186;
    PyObject *cpy_r_r187;
    PyObject *cpy_r_r188;
    PyObject *cpy_r_r189;
    PyObject *cpy_r_r190;
    PyObject *cpy_r_r191;
    PyObject *cpy_r_r192;
    PyObject *cpy_r_r193;
    PyObject *cpy_r_r194;
    PyObject *cpy_r_r195;
    PyObject **cpy_r_r197;
    PyObject *cpy_r_r198;
    PyObject *cpy_r_r199;
    PyObject *cpy_r_r200;
    PyObject *cpy_r_r201;
    PyObject *cpy_r_r202;
    PyObject *cpy_r_r203;
    PyObject *cpy_r_r204;
    PyObject *cpy_r_r205;
    PyObject **cpy_r_r207;
    PyObject *cpy_r_r208;
    PyObject *cpy_r_r209;
    PyObject *cpy_r_r210;
    PyObject *cpy_r_r211;
    PyObject *cpy_r_r212;
    PyObject *cpy_r_r213;
    PyObject *cpy_r_r214;
    PyObject *cpy_r_r215;
    PyObject **cpy_r_r217;
    PyObject *cpy_r_r218;
    PyObject *cpy_r_r219;
    PyObject *cpy_r_r220;
    CPyPtr cpy_r_r221;
    CPyPtr cpy_r_r222;
    CPyPtr cpy_r_r223;
    CPyPtr cpy_r_r224;
    CPyPtr cpy_r_r225;
    CPyPtr cpy_r_r226;
    CPyPtr cpy_r_r227;
    PyObject *cpy_r_r228;
    int32_t cpy_r_r229;
    char cpy_r_r230;
    char cpy_r_r231;
    PyObject *cpy_r_r232;
    PyObject *cpy_r_r233;
    PyObject *cpy_r_r234;
    PyObject *cpy_r_r235;
    PyObject *cpy_r_r236;
    PyObject *cpy_r_r237;
    PyObject *cpy_r_r238;
    PyObject **cpy_r_r240;
    PyObject *cpy_r_r241;
    PyObject *cpy_r_r242;
    PyObject *cpy_r_r243;
    PyObject *cpy_r_r244;
    int32_t cpy_r_r245;
    char cpy_r_r246;
    PyObject *cpy_r_r247;
    PyObject *cpy_r_r248;
    PyObject *cpy_r_r249;
    PyObject *cpy_r_r250;
    PyObject **cpy_r_r252;
    PyObject *cpy_r_r253;
    PyObject *cpy_r_r254;
    PyObject *cpy_r_r255;
    int32_t cpy_r_r256;
    char cpy_r_r257;
    PyObject *cpy_r_r258;
    int32_t cpy_r_r259;
    char cpy_r_r260;
    PyObject *cpy_r_r261;
    PyObject *cpy_r_r262;
    PyObject *cpy_r_r263;
    cpy_r_r0 = PyList_New(0);
    if (unlikely(cpy_r_r0 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 493, CPyStatic_analysis___globals);
        goto CPyL113;
    }
    cpy_r_r1 = CPyStatics[166]; /* '================================================================' */
    cpy_r_r2 = PyList_Append(cpy_r_r0, cpy_r_r1);
    cpy_r_r3 = cpy_r_r2 >= 0;
    if (unlikely(!cpy_r_r3)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 494, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r4 = CPyStatics[167]; /* '  BINARY DUPLICATION CONSTANT  c_2  ANALYSIS REPORT' */
    cpy_r_r5 = PyList_Append(cpy_r_r0, cpy_r_r4);
    cpy_r_r6 = cpy_r_r5 >= 0;
    if (unlikely(!cpy_r_r6)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 495, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r7 = CPyStatics[166]; /* '================================================================' */
    cpy_r_r8 = PyList_Append(cpy_r_r0, cpy_r_r7);
    cpy_r_r9 = cpy_r_r8 >= 0;
    if (unlikely(!cpy_r_r9)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 496, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r10 = CPyStatics[155]; /* 'theorem1' */
    cpy_r_r11 = PyDict_New();
    if (unlikely(cpy_r_r11 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 498, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r12 = CPyDict_Get(cpy_r_report, cpy_r_r10, cpy_r_r11);
    CPy_DECREF(cpy_r_r11);
    if (unlikely(cpy_r_r12 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 498, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r13 = CPyStatics[168]; /* '\nTheorem 1:  ' */
    cpy_r_r14 = CPyStatics[82]; /* 'lower_bound' */
    cpy_r_r15 = CPyStatics[169]; /* 'get' */
    PyObject *cpy_r_r16[2] = {cpy_r_r12, cpy_r_r14};
    cpy_r_r17 = (PyObject **)&cpy_r_r16;
    cpy_r_r18 = PyObject_VectorcallMethod(cpy_r_r15, cpy_r_r17, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r18 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 499, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r19 = PyObject_Str(cpy_r_r18);
    CPy_DECREF(cpy_r_r18);
    if (unlikely(cpy_r_r19 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 499, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r20 = CPyStatics[170]; /* ' <= c_2 <= ' */
    cpy_r_r21 = CPyStatics[83]; /* 'upper_bound' */
    cpy_r_r22 = CPyStatics[169]; /* 'get' */
    PyObject *cpy_r_r23[2] = {cpy_r_r12, cpy_r_r21};
    cpy_r_r24 = (PyObject **)&cpy_r_r23;
    cpy_r_r25 = PyObject_VectorcallMethod(cpy_r_r22, cpy_r_r24, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r25 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 499, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r26 = PyObject_Str(cpy_r_r25);
    CPy_DECREF(cpy_r_r25);
    if (unlikely(cpy_r_r26 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 499, CPyStatic_analysis___globals);
        goto CPyL116;
    }
    cpy_r_r27 = CPyStr_Build(4, cpy_r_r13, cpy_r_r19, cpy_r_r20, cpy_r_r26);
    CPy_DECREF(cpy_r_r19);
    CPy_DECREF(cpy_r_r26);
    if (unlikely(cpy_r_r27 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 499, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r28 = PyList_Append(cpy_r_r0, cpy_r_r27);
    CPy_DECREF(cpy_r_r27);
    cpy_r_r29 = cpy_r_r28 >= 0;
    if (unlikely(!cpy_r_r29)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 499, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r30 = CPyStatics[171]; /* '  Upper: ' */
    cpy_r_r31 = CPyStatics[86]; /* 'upper_source' */
    cpy_r_r32 = CPyStatics[169]; /* 'get' */
    PyObject *cpy_r_r33[2] = {cpy_r_r12, cpy_r_r31};
    cpy_r_r34 = (PyObject **)&cpy_r_r33;
    cpy_r_r35 = PyObject_VectorcallMethod(cpy_r_r32, cpy_r_r34, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r35 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 500, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r36 = PyObject_Str(cpy_r_r35);
    CPy_DECREF(cpy_r_r35);
    if (unlikely(cpy_r_r36 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 500, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r37 = CPyStr_Build(2, cpy_r_r30, cpy_r_r36);
    CPy_DECREF(cpy_r_r36);
    if (unlikely(cpy_r_r37 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 500, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r38 = PyList_Append(cpy_r_r0, cpy_r_r37);
    CPy_DECREF(cpy_r_r37);
    cpy_r_r39 = cpy_r_r38 >= 0;
    if (unlikely(!cpy_r_r39)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 500, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r40 = CPyStatics[172]; /* '  Lower: ' */
    cpy_r_r41 = CPyStatics[88]; /* 'lower_source' */
    cpy_r_r42 = CPyStatics[169]; /* 'get' */
    PyObject *cpy_r_r43[2] = {cpy_r_r12, cpy_r_r41};
    cpy_r_r44 = (PyObject **)&cpy_r_r43;
    cpy_r_r45 = PyObject_VectorcallMethod(cpy_r_r42, cpy_r_r44, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r45 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 501, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r46 = PyObject_Str(cpy_r_r45);
    CPy_DECREF(cpy_r_r45);
    if (unlikely(cpy_r_r46 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 501, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r47 = CPyStr_Build(2, cpy_r_r40, cpy_r_r46);
    CPy_DECREF(cpy_r_r46);
    if (unlikely(cpy_r_r47 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 501, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r48 = PyList_Append(cpy_r_r0, cpy_r_r47);
    CPy_DECREF(cpy_r_r47);
    cpy_r_r49 = cpy_r_r48 >= 0;
    if (unlikely(!cpy_r_r49)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 501, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    cpy_r_r50 = CPyStatics[173]; /* '  Existence: ' */
    cpy_r_r51 = CPyStatics[90]; /* 'existence' */
    cpy_r_r52 = CPyStatics[169]; /* 'get' */
    PyObject *cpy_r_r53[2] = {cpy_r_r12, cpy_r_r51};
    cpy_r_r54 = (PyObject **)&cpy_r_r53;
    cpy_r_r55 = PyObject_VectorcallMethod(cpy_r_r52, cpy_r_r54, 9223372036854775810ULL, 0);
    if (unlikely(cpy_r_r55 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 502, CPyStatic_analysis___globals);
        goto CPyL115;
    }
    CPy_DECREF(cpy_r_r12);
    cpy_r_r56 = PyObject_Str(cpy_r_r55);
    CPy_DECREF(cpy_r_r55);
    if (unlikely(cpy_r_r56 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 502, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r57 = CPyStr_Build(2, cpy_r_r50, cpy_r_r56);
    CPy_DECREF(cpy_r_r56);
    if (unlikely(cpy_r_r57 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 502, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r58 = PyList_Append(cpy_r_r0, cpy_r_r57);
    CPy_DECREF(cpy_r_r57);
    cpy_r_r59 = cpy_r_r58 >= 0;
    if (unlikely(!cpy_r_r59)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 502, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r60 = CPyStatics[114]; /* 'f_table' */
    cpy_r_r61 = PyDict_Contains(cpy_r_report, cpy_r_r60);
    cpy_r_r62 = cpy_r_r61 >= 0;
    if (unlikely(!cpy_r_r62)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 504, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r63 = cpy_r_r61;
    if (!cpy_r_r63) goto CPyL31;
    cpy_r_r64 = CPyStatics[174]; /* '\n--- f(n) table ---' */
    cpy_r_r65 = PyList_Append(cpy_r_r0, cpy_r_r64);
    cpy_r_r66 = cpy_r_r65 >= 0;
    if (unlikely(!cpy_r_r66)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 505, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r67 = CPyStatics[114]; /* 'f_table' */
    cpy_r_r68 = CPyDict_GetItem(cpy_r_report, cpy_r_r67);
    if (unlikely(cpy_r_r68 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 506, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    if (likely(PyDict_Check(cpy_r_r68)))
        cpy_r_r69 = cpy_r_r68;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_report", 506, CPyStatic_analysis___globals, "dict", cpy_r_r68);
        goto CPyL114;
    }
    cpy_r_r70 = CPyDef_analysis___Analysis___format_f_table(cpy_r_r69);
    CPy_DECREF(cpy_r_r69);
    if (unlikely(cpy_r_r70 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 506, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r71 = PyList_Append(cpy_r_r0, cpy_r_r70);
    CPy_DECREF(cpy_r_r70);
    cpy_r_r72 = cpy_r_r71 >= 0;
    if (unlikely(!cpy_r_r72)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 506, CPyStatic_analysis___globals);
        goto CPyL114;
    }
CPyL31: ;
    cpy_r_r73 = CPyStatics[116]; /* 'subadditive' */
    cpy_r_r74 = PyDict_Contains(cpy_r_report, cpy_r_r73);
    cpy_r_r75 = cpy_r_r74 >= 0;
    if (unlikely(!cpy_r_r75)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 508, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r76 = cpy_r_r74;
    if (!cpy_r_r76) goto CPyL44;
    cpy_r_r77 = CPyStatics[116]; /* 'subadditive' */
    cpy_r_r78 = CPyDict_GetItem(cpy_r_report, cpy_r_r77);
    if (unlikely(cpy_r_r78 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 509, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r79 = PyObject_IsTrue(cpy_r_r78);
    CPy_DECREF(cpy_r_r78);
    cpy_r_r80 = cpy_r_r79 >= 0;
    if (unlikely(!cpy_r_r80)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 509, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r81 = cpy_r_r79;
    if (!cpy_r_r81) goto CPyL37;
    cpy_r_r82 = CPyStatics[175]; /* 'VERIFIED' */
    CPy_INCREF(cpy_r_r82);
    cpy_r_r83 = cpy_r_r82;
    goto CPyL38;
CPyL37: ;
    cpy_r_r84 = CPyStatics[176]; /* 'VIOLATED' */
    CPy_INCREF(cpy_r_r84);
    cpy_r_r83 = cpy_r_r84;
CPyL38: ;
    cpy_r_s = cpy_r_r83;
    cpy_r_r85 = CPyStatics[177]; /* '\ng(n) subadditivity: ' */
    cpy_r_r86 = CPyStr_Build(2, cpy_r_r85, cpy_r_s);
    CPy_DECREF(cpy_r_s);
    if (unlikely(cpy_r_r86 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 510, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r87 = PyList_Append(cpy_r_r0, cpy_r_r86);
    CPy_DECREF(cpy_r_r86);
    cpy_r_r88 = cpy_r_r87 >= 0;
    if (unlikely(!cpy_r_r88)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 510, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r89 = CPyStatics[178]; /* 'Estimated c_2 (infimum g(n)/n): ' */
    cpy_r_r90 = CPyStatics[120]; /* 'estimated_constant' */
    cpy_r_r91 = CPyDict_GetWithNone(cpy_r_report, cpy_r_r90);
    if (unlikely(cpy_r_r91 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 511, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r92 = PyObject_Str(cpy_r_r91);
    CPy_DECREF(cpy_r_r91);
    if (unlikely(cpy_r_r92 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 511, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r93 = CPyStr_Build(2, cpy_r_r89, cpy_r_r92);
    CPy_DECREF(cpy_r_r92);
    if (unlikely(cpy_r_r93 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 511, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r94 = PyList_Append(cpy_r_r0, cpy_r_r93);
    CPy_DECREF(cpy_r_r93);
    cpy_r_r95 = cpy_r_r94 >= 0;
    if (unlikely(!cpy_r_r95)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 511, CPyStatic_analysis___globals);
        goto CPyL114;
    }
CPyL44: ;
    cpy_r_r96 = CPyStatics[143]; /* 'upper_bounds' */
    cpy_r_r97 = PyDict_Contains(cpy_r_report, cpy_r_r96);
    cpy_r_r98 = cpy_r_r97 >= 0;
    if (unlikely(!cpy_r_r98)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 513, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r99 = cpy_r_r97;
    if (!cpy_r_r99) goto CPyL80;
    cpy_r_r100 = CPyStatics[179]; /* '\n--- Upper bounds via f(n,m)/(n-m) ---' */
    cpy_r_r101 = PyList_Append(cpy_r_r0, cpy_r_r100);
    cpy_r_r102 = cpy_r_r101 >= 0;
    if (unlikely(!cpy_r_r102)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 514, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r103 = CPyStatics[143]; /* 'upper_bounds' */
    cpy_r_r104 = CPyDict_GetItem(cpy_r_report, cpy_r_r103);
    if (unlikely(cpy_r_r104 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 515, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r105 = CPyStatics[136]; /* 'items' */
    PyObject *cpy_r_r106[1] = {cpy_r_r104};
    cpy_r_r107 = (PyObject **)&cpy_r_r106;
    cpy_r_r108 = PyObject_VectorcallMethod(cpy_r_r105, cpy_r_r107, 9223372036854775809ULL, 0);
    if (unlikely(cpy_r_r108 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 515, CPyStatic_analysis___globals);
        goto CPyL117;
    }
    CPy_DECREF(cpy_r_r104);
    cpy_r_r109 = PyObject_GetIter(cpy_r_r108);
    CPy_DECREF(cpy_r_r108);
    if (unlikely(cpy_r_r109 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 515, CPyStatic_analysis___globals);
        goto CPyL114;
    }
CPyL50: ;
    cpy_r_r110 = PyIter_Next(cpy_r_r109);
    if (cpy_r_r110 == NULL) goto CPyL118;
    cpy_r_r111 = PyObject_GetIter(cpy_r_r110);
    CPy_DECREF(cpy_r_r110);
    if (unlikely(cpy_r_r111 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 515, CPyStatic_analysis___globals);
        goto CPyL119;
    }
    cpy_r_r112 = PyIter_Next(cpy_r_r111);
    if (cpy_r_r112 == NULL) {
        goto CPyL120;
    } else
        goto CPyL55;
CPyL53: ;
    PyErr_SetString(PyExc_ValueError, "not enough values to unpack");
    cpy_r_r113 = 0;
    if (unlikely(!cpy_r_r113)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 515, CPyStatic_analysis___globals);
        goto CPyL113;
    }
    CPy_Unreachable();
CPyL55: ;
    cpy_r_r114 = PyIter_Next(cpy_r_r111);
    if (cpy_r_r114 == NULL) {
        goto CPyL121;
    } else
        goto CPyL58;
CPyL56: ;
    PyErr_SetString(PyExc_ValueError, "not enough values to unpack");
    cpy_r_r115 = 0;
    if (unlikely(!cpy_r_r115)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 515, CPyStatic_analysis___globals);
        goto CPyL113;
    }
    CPy_Unreachable();
CPyL58: ;
    cpy_r_r116 = PyIter_Next(cpy_r_r111);
    CPy_DECREF(cpy_r_r111);
    if (cpy_r_r116 == NULL) {
        goto CPyL61;
    } else
        goto CPyL122;
CPyL59: ;
    PyErr_SetString(PyExc_ValueError, "too many values to unpack");
    cpy_r_r117 = 0;
    if (unlikely(!cpy_r_r117)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 515, CPyStatic_analysis___globals);
        goto CPyL113;
    }
    CPy_Unreachable();
CPyL61: ;
    cpy_r_r118 = CPyStatics[6]; /* '' */
    cpy_r_r119 = CPyStatics[180]; /* '  f' */
    cpy_r_r120 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r121 = CPyStatics[6]; /* '' */
    cpy_r_r122 = CPyStatics[9]; /* 'format' */
    PyObject *cpy_r_r123[3] = {cpy_r_r120, cpy_r_r112, cpy_r_r121};
    cpy_r_r124 = (PyObject **)&cpy_r_r123;
    cpy_r_r125 = PyObject_VectorcallMethod(cpy_r_r122, cpy_r_r124, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r125 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals);
        goto CPyL123;
    }
    CPy_DECREF(cpy_r_r112);
    if (likely(PyUnicode_Check(cpy_r_r125)))
        cpy_r_r126 = cpy_r_r125;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals, "str", cpy_r_r125);
        goto CPyL124;
    }
    cpy_r_r127 = CPyStatics[181]; /* ' = ' */
    cpy_r_r128 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r129 = CPyStatics[97]; /* 'f_n_m' */
    cpy_r_r130 = PyObject_GetItem(cpy_r_r114, cpy_r_r129);
    if (unlikely(cpy_r_r130 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals);
        goto CPyL125;
    }
    cpy_r_r131 = CPyStatics[6]; /* '' */
    cpy_r_r132 = CPyStatics[9]; /* 'format' */
    PyObject *cpy_r_r133[3] = {cpy_r_r128, cpy_r_r130, cpy_r_r131};
    cpy_r_r134 = (PyObject **)&cpy_r_r133;
    cpy_r_r135 = PyObject_VectorcallMethod(cpy_r_r132, cpy_r_r134, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r135 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals);
        goto CPyL126;
    }
    CPy_DECREF(cpy_r_r130);
    if (likely(PyUnicode_Check(cpy_r_r135)))
        cpy_r_r136 = cpy_r_r135;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals, "str", cpy_r_r135);
        goto CPyL125;
    }
    cpy_r_r137 = CPyStatics[182]; /* '  →  c_2 <= ' */
    cpy_r_r138 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r139 = CPyStatics[150]; /* 'str' */
    cpy_r_r140 = PyObject_GetItem(cpy_r_r114, cpy_r_r139);
    if (unlikely(cpy_r_r140 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals);
        goto CPyL127;
    }
    cpy_r_r141 = CPyStatics[6]; /* '' */
    cpy_r_r142 = CPyStatics[9]; /* 'format' */
    PyObject *cpy_r_r143[3] = {cpy_r_r138, cpy_r_r140, cpy_r_r141};
    cpy_r_r144 = (PyObject **)&cpy_r_r143;
    cpy_r_r145 = PyObject_VectorcallMethod(cpy_r_r142, cpy_r_r144, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r145 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals);
        goto CPyL128;
    }
    CPy_DECREF(cpy_r_r140);
    if (likely(PyUnicode_Check(cpy_r_r145)))
        cpy_r_r146 = cpy_r_r145;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals, "str", cpy_r_r145);
        goto CPyL127;
    }
    cpy_r_r147 = CPyStatics[181]; /* ' = ' */
    cpy_r_r148 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r149 = CPyStatics[98]; /* 'bound' */
    cpy_r_r150 = PyObject_GetItem(cpy_r_r114, cpy_r_r149);
    CPy_DECREF(cpy_r_r114);
    if (unlikely(cpy_r_r150 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals);
        goto CPyL129;
    }
    cpy_r_r151 = CPyStatics[183]; /* '.4f' */
    cpy_r_r152 = CPyStatics[9]; /* 'format' */
    PyObject *cpy_r_r153[3] = {cpy_r_r148, cpy_r_r150, cpy_r_r151};
    cpy_r_r154 = (PyObject **)&cpy_r_r153;
    cpy_r_r155 = PyObject_VectorcallMethod(cpy_r_r152, cpy_r_r154, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r155 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals);
        goto CPyL130;
    }
    CPy_DECREF(cpy_r_r150);
    if (likely(PyUnicode_Check(cpy_r_r155)))
        cpy_r_r156 = cpy_r_r155;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals, "str", cpy_r_r155);
        goto CPyL129;
    }
    cpy_r_r157 = PyList_New(8);
    if (unlikely(cpy_r_r157 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals);
        goto CPyL131;
    }
    cpy_r_r158 = (CPyPtr)((CPyPtr)cpy_r_r157 + offsetof(PyListObject, ob_item));
    cpy_r_r159 = *(CPyPtr *)cpy_r_r158;
    CPy_INCREF(cpy_r_r119);
    *(PyObject * *)cpy_r_r159 = cpy_r_r119;
    cpy_r_r160 = cpy_r_r159 + 8;
    *(PyObject * *)cpy_r_r160 = cpy_r_r126;
    CPy_INCREF(cpy_r_r127);
    cpy_r_r161 = cpy_r_r159 + 16;
    *(PyObject * *)cpy_r_r161 = cpy_r_r127;
    cpy_r_r162 = cpy_r_r159 + 24;
    *(PyObject * *)cpy_r_r162 = cpy_r_r136;
    CPy_INCREF(cpy_r_r137);
    cpy_r_r163 = cpy_r_r159 + 32;
    *(PyObject * *)cpy_r_r163 = cpy_r_r137;
    cpy_r_r164 = cpy_r_r159 + 40;
    *(PyObject * *)cpy_r_r164 = cpy_r_r146;
    CPy_INCREF(cpy_r_r147);
    cpy_r_r165 = cpy_r_r159 + 48;
    *(PyObject * *)cpy_r_r165 = cpy_r_r147;
    cpy_r_r166 = cpy_r_r159 + 56;
    *(PyObject * *)cpy_r_r166 = cpy_r_r156;
    cpy_r_r167 = PyUnicode_Join(cpy_r_r118, cpy_r_r157);
    CPy_DECREF_NO_IMM(cpy_r_r157);
    if (unlikely(cpy_r_r167 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals);
        goto CPyL119;
    }
    cpy_r_r168 = PyList_Append(cpy_r_r0, cpy_r_r167);
    CPy_DECREF(cpy_r_r167);
    cpy_r_r169 = cpy_r_r168 >= 0;
    if (unlikely(!cpy_r_r169)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 516, CPyStatic_analysis___globals);
        goto CPyL119;
    } else
        goto CPyL50;
CPyL75: ;
    cpy_r_r170 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r170)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 515, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r171 = CPyStatics[184]; /* '  Best: c_2 <= ' */
    cpy_r_r172 = CPyStatics[151]; /* 'best_upper_bound' */
    cpy_r_r173 = CPyDict_GetWithNone(cpy_r_report, cpy_r_r172);
    if (unlikely(cpy_r_r173 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 517, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r174 = PyObject_Str(cpy_r_r173);
    CPy_DECREF(cpy_r_r173);
    if (unlikely(cpy_r_r174 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 517, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r175 = CPyStr_Build(2, cpy_r_r171, cpy_r_r174);
    CPy_DECREF(cpy_r_r174);
    if (unlikely(cpy_r_r175 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 517, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r176 = PyList_Append(cpy_r_r0, cpy_r_r175);
    CPy_DECREF(cpy_r_r175);
    cpy_r_r177 = cpy_r_r176 >= 0;
    if (unlikely(!cpy_r_r177)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 517, CPyStatic_analysis___globals);
        goto CPyL114;
    }
CPyL80: ;
    cpy_r_r178 = CPyStatics[145]; /* 'lower_bounds' */
    cpy_r_r179 = PyDict_Contains(cpy_r_report, cpy_r_r178);
    cpy_r_r180 = cpy_r_r179 >= 0;
    if (unlikely(!cpy_r_r180)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 519, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r181 = cpy_r_r179;
    if (!cpy_r_r181) goto CPyL99;
    cpy_r_r182 = CPyStatics[185]; /* '\n--- Counting lower bounds (Theorem 6) ---' */
    cpy_r_r183 = PyList_Append(cpy_r_r0, cpy_r_r182);
    cpy_r_r184 = cpy_r_r183 >= 0;
    if (unlikely(!cpy_r_r184)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 520, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r185 = CPyStatics[145]; /* 'lower_bounds' */
    cpy_r_r186 = CPyDict_GetItem(cpy_r_report, cpy_r_r185);
    if (unlikely(cpy_r_r186 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 521, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r187 = PyObject_GetIter(cpy_r_r186);
    CPy_DECREF(cpy_r_r186);
    if (unlikely(cpy_r_r187 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 521, CPyStatic_analysis___globals);
        goto CPyL114;
    }
CPyL85: ;
    cpy_r_r188 = PyIter_Next(cpy_r_r187);
    if (cpy_r_r188 == NULL) goto CPyL132;
    cpy_r_r189 = CPyStatics[6]; /* '' */
    cpy_r_r190 = CPyStatics[186]; /* '  n=' */
    cpy_r_r191 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r192 = CPyStatics[30]; /* 'n' */
    cpy_r_r193 = PyObject_GetItem(cpy_r_r188, cpy_r_r192);
    if (unlikely(cpy_r_r193 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 522, CPyStatic_analysis___globals);
        goto CPyL133;
    }
    cpy_r_r194 = CPyStatics[187]; /* '5d' */
    cpy_r_r195 = CPyStatics[9]; /* 'format' */
    PyObject *cpy_r_r196[3] = {cpy_r_r191, cpy_r_r193, cpy_r_r194};
    cpy_r_r197 = (PyObject **)&cpy_r_r196;
    cpy_r_r198 = PyObject_VectorcallMethod(cpy_r_r195, cpy_r_r197, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r198 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 522, CPyStatic_analysis___globals);
        goto CPyL134;
    }
    CPy_DECREF(cpy_r_r193);
    if (likely(PyUnicode_Check(cpy_r_r198)))
        cpy_r_r199 = cpy_r_r198;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_report", 522, CPyStatic_analysis___globals, "str", cpy_r_r198);
        goto CPyL133;
    }
    cpy_r_r200 = CPyStatics[188]; /* ':  f(n) >= ' */
    cpy_r_r201 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r202 = CPyStatics[104]; /* 'lower_bound_f_n' */
    cpy_r_r203 = PyObject_GetItem(cpy_r_r188, cpy_r_r202);
    if (unlikely(cpy_r_r203 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 522, CPyStatic_analysis___globals);
        goto CPyL135;
    }
    cpy_r_r204 = CPyStatics[161]; /* '4d' */
    cpy_r_r205 = CPyStatics[9]; /* 'format' */
    PyObject *cpy_r_r206[3] = {cpy_r_r201, cpy_r_r203, cpy_r_r204};
    cpy_r_r207 = (PyObject **)&cpy_r_r206;
    cpy_r_r208 = PyObject_VectorcallMethod(cpy_r_r205, cpy_r_r207, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r208 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 522, CPyStatic_analysis___globals);
        goto CPyL136;
    }
    CPy_DECREF(cpy_r_r203);
    if (likely(PyUnicode_Check(cpy_r_r208)))
        cpy_r_r209 = cpy_r_r208;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_report", 522, CPyStatic_analysis___globals, "str", cpy_r_r208);
        goto CPyL135;
    }
    cpy_r_r210 = CPyStatics[189]; /* '  → ratio >= ' */
    cpy_r_r211 = CPyStatics[126]; /* '{:{}}' */
    cpy_r_r212 = CPyStatics[105]; /* 'ratio' */
    cpy_r_r213 = PyObject_GetItem(cpy_r_r188, cpy_r_r212);
    CPy_DECREF(cpy_r_r188);
    if (unlikely(cpy_r_r213 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 523, CPyStatic_analysis___globals);
        goto CPyL137;
    }
    cpy_r_r214 = CPyStatics[183]; /* '.4f' */
    cpy_r_r215 = CPyStatics[9]; /* 'format' */
    PyObject *cpy_r_r216[3] = {cpy_r_r211, cpy_r_r213, cpy_r_r214};
    cpy_r_r217 = (PyObject **)&cpy_r_r216;
    cpy_r_r218 = PyObject_VectorcallMethod(cpy_r_r215, cpy_r_r217, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r218 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 523, CPyStatic_analysis___globals);
        goto CPyL138;
    }
    CPy_DECREF(cpy_r_r213);
    if (likely(PyUnicode_Check(cpy_r_r218)))
        cpy_r_r219 = cpy_r_r218;
    else {
        CPy_TypeErrorTraceback("tandem/analysis.py", "format_report", 523, CPyStatic_analysis___globals, "str", cpy_r_r218);
        goto CPyL137;
    }
    cpy_r_r220 = PyList_New(6);
    if (unlikely(cpy_r_r220 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 522, CPyStatic_analysis___globals);
        goto CPyL139;
    }
    cpy_r_r221 = (CPyPtr)((CPyPtr)cpy_r_r220 + offsetof(PyListObject, ob_item));
    cpy_r_r222 = *(CPyPtr *)cpy_r_r221;
    CPy_INCREF(cpy_r_r190);
    *(PyObject * *)cpy_r_r222 = cpy_r_r190;
    cpy_r_r223 = cpy_r_r222 + 8;
    *(PyObject * *)cpy_r_r223 = cpy_r_r199;
    CPy_INCREF(cpy_r_r200);
    cpy_r_r224 = cpy_r_r222 + 16;
    *(PyObject * *)cpy_r_r224 = cpy_r_r200;
    cpy_r_r225 = cpy_r_r222 + 24;
    *(PyObject * *)cpy_r_r225 = cpy_r_r209;
    CPy_INCREF(cpy_r_r210);
    cpy_r_r226 = cpy_r_r222 + 32;
    *(PyObject * *)cpy_r_r226 = cpy_r_r210;
    cpy_r_r227 = cpy_r_r222 + 40;
    *(PyObject * *)cpy_r_r227 = cpy_r_r219;
    cpy_r_r228 = PyUnicode_Join(cpy_r_r189, cpy_r_r220);
    CPy_DECREF_NO_IMM(cpy_r_r220);
    if (unlikely(cpy_r_r228 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 522, CPyStatic_analysis___globals);
        goto CPyL140;
    }
    cpy_r_r229 = PyList_Append(cpy_r_r0, cpy_r_r228);
    CPy_DECREF(cpy_r_r228);
    cpy_r_r230 = cpy_r_r229 >= 0;
    if (unlikely(!cpy_r_r230)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 522, CPyStatic_analysis___globals);
        goto CPyL140;
    } else
        goto CPyL85;
CPyL98: ;
    cpy_r_r231 = CPy_NoErrOccurred();
    if (unlikely(!cpy_r_r231)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 521, CPyStatic_analysis___globals);
        goto CPyL114;
    }
CPyL99: ;
    cpy_r_r232 = CPyStatics[157]; /* 'storage_stats' */
    cpy_r_r233 = PyDict_New();
    if (unlikely(cpy_r_r233 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 525, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r234 = CPyDict_Get(cpy_r_report, cpy_r_r232, cpy_r_r233);
    CPy_DECREF(cpy_r_r233);
    if (unlikely(cpy_r_r234 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 525, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r235 = CPyStatics[190]; /* '\nStorage: ' */
    cpy_r_r236 = CPyStatics[65]; /* 'total_explored' */
    cpy_r_r237 = CPyStatics[169]; /* 'get' */
    cpy_r_r238 = CPyStatics[203]; /* 0 */
    PyObject *cpy_r_r239[3] = {cpy_r_r234, cpy_r_r236, cpy_r_r238};
    cpy_r_r240 = (PyObject **)&cpy_r_r239;
    cpy_r_r241 = PyObject_VectorcallMethod(cpy_r_r237, cpy_r_r240, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r241 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 526, CPyStatic_analysis___globals);
        goto CPyL141;
    }
    cpy_r_r242 = PyObject_Str(cpy_r_r241);
    CPy_DECREF(cpy_r_r241);
    if (unlikely(cpy_r_r242 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 526, CPyStatic_analysis___globals);
        goto CPyL141;
    }
    cpy_r_r243 = CPyStatics[191]; /* ' words explored' */
    cpy_r_r244 = CPyStr_Build(3, cpy_r_r235, cpy_r_r242, cpy_r_r243);
    CPy_DECREF(cpy_r_r242);
    if (unlikely(cpy_r_r244 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 526, CPyStatic_analysis___globals);
        goto CPyL141;
    }
    cpy_r_r245 = PyList_Append(cpy_r_r0, cpy_r_r244);
    CPy_DECREF(cpy_r_r244);
    cpy_r_r246 = cpy_r_r245 >= 0;
    if (unlikely(!cpy_r_r246)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 526, CPyStatic_analysis___globals);
        goto CPyL141;
    }
    cpy_r_r247 = CPyStatics[192]; /* 'Fully explored lengths: ' */
    cpy_r_r248 = CPyStatics[193]; /* 'fully_explored' */
    cpy_r_r249 = PyList_New(0);
    if (unlikely(cpy_r_r249 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 527, CPyStatic_analysis___globals);
        goto CPyL141;
    }
    cpy_r_r250 = CPyStatics[169]; /* 'get' */
    PyObject *cpy_r_r251[3] = {cpy_r_r234, cpy_r_r248, cpy_r_r249};
    cpy_r_r252 = (PyObject **)&cpy_r_r251;
    cpy_r_r253 = PyObject_VectorcallMethod(cpy_r_r250, cpy_r_r252, 9223372036854775811ULL, 0);
    if (unlikely(cpy_r_r253 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 527, CPyStatic_analysis___globals);
        goto CPyL142;
    }
    CPy_DECREF(cpy_r_r234);
    CPy_DECREF_NO_IMM(cpy_r_r249);
    cpy_r_r254 = PyObject_Str(cpy_r_r253);
    CPy_DECREF(cpy_r_r253);
    if (unlikely(cpy_r_r254 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 527, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r255 = CPyStr_Build(2, cpy_r_r247, cpy_r_r254);
    CPy_DECREF(cpy_r_r254);
    if (unlikely(cpy_r_r255 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 527, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r256 = PyList_Append(cpy_r_r0, cpy_r_r255);
    CPy_DECREF(cpy_r_r255);
    cpy_r_r257 = cpy_r_r256 >= 0;
    if (unlikely(!cpy_r_r257)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 527, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r258 = CPyStatics[166]; /* '================================================================' */
    cpy_r_r259 = PyList_Append(cpy_r_r0, cpy_r_r258);
    cpy_r_r260 = cpy_r_r259 >= 0;
    if (unlikely(!cpy_r_r260)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 528, CPyStatic_analysis___globals);
        goto CPyL114;
    }
    cpy_r_r261 = CPyStatics[165]; /* '\n' */
    cpy_r_r262 = PyUnicode_Join(cpy_r_r261, cpy_r_r0);
    CPy_DECREF_NO_IMM(cpy_r_r0);
    if (unlikely(cpy_r_r262 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "format_report", 529, CPyStatic_analysis___globals);
        goto CPyL113;
    }
    return cpy_r_r262;
CPyL113: ;
    cpy_r_r263 = NULL;
    return cpy_r_r263;
CPyL114: ;
    CPy_DecRef(cpy_r_r0);
    goto CPyL113;
CPyL115: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r12);
    goto CPyL113;
CPyL116: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r12);
    CPy_DecRef(cpy_r_r19);
    goto CPyL113;
CPyL117: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r104);
    goto CPyL113;
CPyL118: ;
    CPy_DECREF(cpy_r_r109);
    goto CPyL75;
CPyL119: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r109);
    goto CPyL113;
CPyL120: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    CPy_DECREF(cpy_r_r109);
    CPy_DECREF(cpy_r_r111);
    goto CPyL53;
CPyL121: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    CPy_DECREF(cpy_r_r109);
    CPy_DECREF(cpy_r_r111);
    CPy_DECREF(cpy_r_r112);
    goto CPyL56;
CPyL122: ;
    CPy_DECREF_NO_IMM(cpy_r_r0);
    CPy_DECREF(cpy_r_r109);
    CPy_DECREF(cpy_r_r112);
    CPy_DECREF(cpy_r_r114);
    CPy_DECREF(cpy_r_r116);
    goto CPyL59;
CPyL123: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r109);
    CPy_DecRef(cpy_r_r112);
    CPy_DecRef(cpy_r_r114);
    goto CPyL113;
CPyL124: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r109);
    CPy_DecRef(cpy_r_r114);
    goto CPyL113;
CPyL125: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r109);
    CPy_DecRef(cpy_r_r114);
    CPy_DecRef(cpy_r_r126);
    goto CPyL113;
CPyL126: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r109);
    CPy_DecRef(cpy_r_r114);
    CPy_DecRef(cpy_r_r126);
    CPy_DecRef(cpy_r_r130);
    goto CPyL113;
CPyL127: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r109);
    CPy_DecRef(cpy_r_r114);
    CPy_DecRef(cpy_r_r126);
    CPy_DecRef(cpy_r_r136);
    goto CPyL113;
CPyL128: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r109);
    CPy_DecRef(cpy_r_r114);
    CPy_DecRef(cpy_r_r126);
    CPy_DecRef(cpy_r_r136);
    CPy_DecRef(cpy_r_r140);
    goto CPyL113;
CPyL129: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r109);
    CPy_DecRef(cpy_r_r126);
    CPy_DecRef(cpy_r_r136);
    CPy_DecRef(cpy_r_r146);
    goto CPyL113;
CPyL130: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r109);
    CPy_DecRef(cpy_r_r126);
    CPy_DecRef(cpy_r_r136);
    CPy_DecRef(cpy_r_r146);
    CPy_DecRef(cpy_r_r150);
    goto CPyL113;
CPyL131: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r109);
    CPy_DecRef(cpy_r_r126);
    CPy_DecRef(cpy_r_r136);
    CPy_DecRef(cpy_r_r146);
    CPy_DecRef(cpy_r_r156);
    goto CPyL113;
CPyL132: ;
    CPy_DECREF(cpy_r_r187);
    goto CPyL98;
CPyL133: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r187);
    CPy_DecRef(cpy_r_r188);
    goto CPyL113;
CPyL134: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r187);
    CPy_DecRef(cpy_r_r188);
    CPy_DecRef(cpy_r_r193);
    goto CPyL113;
CPyL135: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r187);
    CPy_DecRef(cpy_r_r188);
    CPy_DecRef(cpy_r_r199);
    goto CPyL113;
CPyL136: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r187);
    CPy_DecRef(cpy_r_r188);
    CPy_DecRef(cpy_r_r199);
    CPy_DecRef(cpy_r_r203);
    goto CPyL113;
CPyL137: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r187);
    CPy_DecRef(cpy_r_r199);
    CPy_DecRef(cpy_r_r209);
    goto CPyL113;
CPyL138: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r187);
    CPy_DecRef(cpy_r_r199);
    CPy_DecRef(cpy_r_r209);
    CPy_DecRef(cpy_r_r213);
    goto CPyL113;
CPyL139: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r187);
    CPy_DecRef(cpy_r_r199);
    CPy_DecRef(cpy_r_r209);
    CPy_DecRef(cpy_r_r219);
    goto CPyL113;
CPyL140: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r187);
    goto CPyL113;
CPyL141: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r234);
    goto CPyL113;
CPyL142: ;
    CPy_DecRef(cpy_r_r0);
    CPy_DecRef(cpy_r_r234);
    CPy_DecRef(cpy_r_r249);
    goto CPyL113;
}
                
                PyObject *CPyPy_analysis___Analysis___format_report(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames) {
                    static const char * const kwlist[] = {"report", 0};
                    static CPyArg_Parser parser = {"O:format_report", kwlist, 0};
                    PyObject *obj_report;
                    if (!CPyArg_ParseStackAndKeywordsOneArg(args, nargs, kwnames, &parser, &obj_report)) {
                        return NULL;
                    }
                    PyObject *arg_report;
                    if (likely(PyDict_Check(obj_report)))
                        arg_report = obj_report;
                    else {
                        CPy_TypeError("dict", obj_report); 
                        goto fail;
                    }
                    PyObject *retval = CPyDef_analysis___Analysis___format_report(arg_report);
                    return retval;
fail: ;
                    CPy_AddTraceback("tandem/analysis.py", "format_report", 492, CPyStatic_analysis___globals);
                    return NULL;
                }
                
char CPyDef_analysis_____top_level__(void) {
    PyObject *cpy_r_r0;
    PyObject *cpy_r_r1;
    char cpy_r_r2;
    PyObject *cpy_r_r3;
    PyObject *cpy_r_r4;
    PyObject **cpy_r_r5;
    void *cpy_r_r7;
    void *cpy_r_r9;
    PyObject *cpy_r_r10;
    PyObject *cpy_r_r11;
    PyObject *cpy_r_r12;
    PyObject *cpy_r_r13;
    char cpy_r_r14;
    PyObject *cpy_r_r15;
    PyObject *cpy_r_r16;
    PyObject *cpy_r_r17;
    PyObject *cpy_r_r18;
    PyObject *cpy_r_r19;
    PyObject *cpy_r_r20;
    char cpy_r_r21;
    void *cpy_r_r22;
    void *cpy_r_r23;
    PyObject **cpy_r_r24;
    PyObject *cpy_r_r25;
    PyObject *cpy_r_r26;
    PyObject *cpy_r_r27;
    PyObject *cpy_r_r28;
    PyObject *cpy_r_r29;
    PyObject *cpy_r_r30;
    PyObject *cpy_r_r31;
    PyObject *cpy_r_r32;
    PyObject *cpy_r_r33;
    PyObject *cpy_r_r34;
    PyObject *cpy_r_r35;
    PyObject *cpy_r_r36;
    PyObject *cpy_r_r37;
    PyObject *cpy_r_r38;
    char cpy_r_r39;
    void *cpy_r_r40;
    void *cpy_r_r41;
    PyObject **cpy_r_r42;
    PyObject *cpy_r_r43;
    PyObject *cpy_r_r44;
    PyObject *cpy_r_r45;
    PyObject *cpy_r_r46;
    PyObject *cpy_r_r47;
    PyObject *cpy_r_r48;
    PyObject *cpy_r_r49;
    PyObject *cpy_r_r50;
    PyObject *cpy_r_r51;
    PyObject *cpy_r_r52;
    PyObject *cpy_r_r53;
    PyObject *cpy_r_r54;
    PyObject *cpy_r_r55;
    PyObject *cpy_r_r56;
    PyObject *cpy_r_r57;
    PyObject *cpy_r_r58;
    PyObject *cpy_r_r59;
    PyObject *cpy_r_r60;
    PyObject *cpy_r_r61;
    PyObject *cpy_r_r62;
    PyObject *cpy_r_r63;
    PyObject *cpy_r_r64;
    PyObject *cpy_r_r65;
    PyObject *cpy_r_r66;
    char cpy_r_r67;
    char cpy_r_r68;
    PyObject *cpy_r_r69;
    PyObject *cpy_r_r70;
    PyObject *cpy_r_r71;
    PyObject *cpy_r_r72;
    int32_t cpy_r_r73;
    char cpy_r_r74;
    PyObject *cpy_r_r75;
    PyObject *cpy_r_r76;
    int32_t cpy_r_r77;
    char cpy_r_r78;
    char cpy_r_r79;
    char cpy_r_r80;
    cpy_r_r0 = CPyModule_builtins;
    cpy_r_r1 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r2 = cpy_r_r0 != cpy_r_r1;
    if (cpy_r_r2) goto CPyL3;
    cpy_r_r3 = CPyStatics[21]; /* 'builtins' */
    cpy_r_r4 = PyImport_Import(cpy_r_r3);
    if (unlikely(cpy_r_r4 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 1, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    CPyModule_builtins = cpy_r_r4;
    CPy_INCREF(CPyModule_builtins);
    CPy_DECREF(cpy_r_r4);
CPyL3: ;
    cpy_r_r5 = (PyObject **)&CPyModule_math;
    PyObject **cpy_r_r6[1] = {cpy_r_r5};
    cpy_r_r7 = (void *)&cpy_r_r6;
    int64_t cpy_r_r8[1] = {38};
    cpy_r_r9 = (void *)&cpy_r_r8;
    cpy_r_r10 = CPyStatics[231]; /* (('math', 'math', 'math'),) */
    cpy_r_r11 = CPyStatic_analysis___globals;
    cpy_r_r12 = CPyStatics[195]; /* 'tandem/analysis.py' */
    cpy_r_r13 = CPyStatics[42]; /* '<module>' */
    cpy_r_r14 = CPyImport_ImportMany(cpy_r_r10, cpy_r_r7, cpy_r_r11, cpy_r_r12, cpy_r_r13, cpy_r_r9);
    if (!cpy_r_r14) goto CPyL27;
    cpy_r_r15 = CPyStatics[232]; /* ('Callable', 'Dict', 'List', 'Optional', 'Tuple', 'Union') */
    cpy_r_r16 = CPyStatics[26]; /* 'typing' */
    cpy_r_r17 = CPyStatic_analysis___globals;
    cpy_r_r18 = CPyImport_ImportFromMany(cpy_r_r16, cpy_r_r15, cpy_r_r15, cpy_r_r17);
    if (unlikely(cpy_r_r18 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 39, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    CPyModule_typing = cpy_r_r18;
    CPy_INCREF(CPyModule_typing);
    CPy_DECREF(cpy_r_r18);
    cpy_r_r19 = CPyModule_tandem___binary;
    cpy_r_r20 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r21 = cpy_r_r19 != cpy_r_r20;
    if (cpy_r_r21) goto CPyL10;
    cpy_r_r22 = CPyInitOnly_tandem___binary;
    cpy_r_r23 = CPyExec_tandem___binary;
    cpy_r_r24 = (PyObject **)&CPyModule_tandem___binary__internal;
    cpy_r_r25 = PyImport_GetModuleDict();
    cpy_r_r26 = CPyStatics[70]; /* '9f2397d6071bc66567c8__mypyc' */
    cpy_r_r27 = CPyDict_GetItem(cpy_r_r25, cpy_r_r26);
    if (unlikely(cpy_r_r27 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 41, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    cpy_r_r28 = CPyStatics[71]; /* '__file__' */
    cpy_r_r29 = CPyObject_GetAttr(cpy_r_r27, cpy_r_r28);
    CPy_DECREF(cpy_r_r27);
    if (unlikely(cpy_r_r29 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 41, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    cpy_r_r30 = CPyStatics[72]; /* '.cpython-314-x86_64-linux-gnu.so' */
    cpy_r_r31 = CPyStatics[27]; /* 'tandem.binary' */
    cpy_r_r32 = CPyImport_ImportNative(cpy_r_r31, cpy_r_r22, cpy_r_r23, cpy_r_r24, cpy_r_r29, cpy_r_r30, 0);
    CPy_DECREF(cpy_r_r29);
    if (unlikely(cpy_r_r32 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 41, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    CPyModule_tandem___binary = cpy_r_r32;
    CPy_INCREF(CPyModule_tandem___binary);
    CPy_DECREF(cpy_r_r32);
CPyL10: ;
    cpy_r_r33 = CPyStatics[225]; /* ('BinaryWord', 'BINARY_ROOT_SET') */
    cpy_r_r34 = CPyStatics[27]; /* 'tandem.binary' */
    cpy_r_r35 = CPyStatic_analysis___globals;
    cpy_r_r36 = CPyImport_GetNativeAttrs(cpy_r_r34, cpy_r_r33, cpy_r_r33, cpy_r_r35);
    if (unlikely(cpy_r_r36 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 41, CPyStatic_analysis___globals);
        goto CPyL27;
    } else
        goto CPyL28;
CPyL11: ;
    cpy_r_r37 = CPyModule_tandem___graph;
    cpy_r_r38 = (PyObject *)&_Py_NoneStruct;
    cpy_r_r39 = cpy_r_r37 != cpy_r_r38;
    if (cpy_r_r39) goto CPyL16;
    cpy_r_r40 = CPyInitOnly_tandem___graph;
    cpy_r_r41 = CPyExec_tandem___graph;
    cpy_r_r42 = (PyObject **)&CPyModule_tandem___graph__internal;
    cpy_r_r43 = PyImport_GetModuleDict();
    cpy_r_r44 = CPyStatics[70]; /* '9f2397d6071bc66567c8__mypyc' */
    cpy_r_r45 = CPyDict_GetItem(cpy_r_r43, cpy_r_r44);
    if (unlikely(cpy_r_r45 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 42, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    cpy_r_r46 = CPyStatics[71]; /* '__file__' */
    cpy_r_r47 = CPyObject_GetAttr(cpy_r_r45, cpy_r_r46);
    CPy_DECREF(cpy_r_r45);
    if (unlikely(cpy_r_r47 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 42, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    cpy_r_r48 = CPyStatics[72]; /* '.cpython-314-x86_64-linux-gnu.so' */
    cpy_r_r49 = CPyStatics[75]; /* 'tandem.graph' */
    cpy_r_r50 = CPyImport_ImportNative(cpy_r_r49, cpy_r_r40, cpy_r_r41, cpy_r_r42, cpy_r_r47, cpy_r_r48, 0);
    CPy_DECREF(cpy_r_r47);
    if (unlikely(cpy_r_r50 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 42, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    CPyModule_tandem___graph = cpy_r_r50;
    CPy_INCREF(CPyModule_tandem___graph);
    CPy_DECREF(cpy_r_r50);
CPyL16: ;
    cpy_r_r51 = CPyStatics[233]; /* ('DeduplicationGraph',) */
    cpy_r_r52 = CPyStatics[75]; /* 'tandem.graph' */
    cpy_r_r53 = CPyStatic_analysis___globals;
    cpy_r_r54 = CPyImport_GetNativeAttrs(cpy_r_r52, cpy_r_r51, cpy_r_r51, cpy_r_r53);
    if (unlikely(cpy_r_r54 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 42, CPyStatic_analysis___globals);
        goto CPyL27;
    } else
        goto CPyL29;
CPyL17: ;
    cpy_r_r55 = CPyStatics[226]; /* ('DeduplicationStorage',) */
    cpy_r_r56 = CPyStatics[74]; /* 'tandem.storage' */
    cpy_r_r57 = CPyStatic_analysis___globals;
    cpy_r_r58 = CPyImport_ImportFromMany(cpy_r_r56, cpy_r_r55, cpy_r_r55, cpy_r_r57);
    if (unlikely(cpy_r_r58 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 43, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    CPyModule_tandem___storage = cpy_r_r58;
    CPy_INCREF(CPyModule_tandem___storage);
    CPy_DECREF(cpy_r_r58);
    cpy_r_r59 = CPyStatics[234]; /* ('LayeredStrategy', 'Strategy') */
    cpy_r_r60 = CPyStatics[198]; /* 'tandem.strategy' */
    cpy_r_r61 = CPyStatic_analysis___globals;
    cpy_r_r62 = CPyImport_ImportFromMany(cpy_r_r60, cpy_r_r59, cpy_r_r59, cpy_r_r61);
    if (unlikely(cpy_r_r62 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 44, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    CPyModule_tandem___strategy = cpy_r_r62;
    CPy_INCREF(CPyModule_tandem___strategy);
    CPy_DECREF(cpy_r_r62);
    cpy_r_r63 = NULL;
    cpy_r_r64 = CPyStatics[199]; /* 'tandem.analysis' */
    cpy_r_r65 = (PyObject *)CPyType_analysis___Analysis_template;
    cpy_r_r66 = CPyType_FromTemplate(cpy_r_r65, cpy_r_r63, cpy_r_r64);
    if (unlikely(cpy_r_r66 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 47, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    cpy_r_r67 = CPyDef_analysis___Analysis_trait_vtable_setup();
    if (unlikely(cpy_r_r67 == 2)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 47, CPyStatic_analysis___globals);
        goto CPyL30;
    }
    cpy_r_r68 = CPyDef_analysis___Analysis_coroutine_setup(cpy_r_r66);
    if (unlikely(cpy_r_r68 == 2)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 47, CPyStatic_analysis___globals);
        goto CPyL30;
    }
    cpy_r_r69 = CPyStatics[28]; /* '__mypyc_attrs__' */
    cpy_r_r70 = CPyStatics[200]; /* 'graph' */
    cpy_r_r71 = CPyStatics[76]; /* 'store' */
    cpy_r_r72 = PyTuple_Pack(2, cpy_r_r70, cpy_r_r71);
    if (unlikely(cpy_r_r72 == NULL)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 47, CPyStatic_analysis___globals);
        goto CPyL30;
    }
    cpy_r_r73 = PyObject_SetAttr(cpy_r_r66, cpy_r_r69, cpy_r_r72);
    CPy_DECREF(cpy_r_r72);
    cpy_r_r74 = cpy_r_r73 >= 0;
    if (unlikely(!cpy_r_r74)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 47, CPyStatic_analysis___globals);
        goto CPyL30;
    }
    CPyType_analysis___Analysis = (PyTypeObject *)cpy_r_r66;
    CPy_INCREF(CPyType_analysis___Analysis);
    cpy_r_r75 = CPyStatic_analysis___globals;
    cpy_r_r76 = CPyStatics[201]; /* 'Analysis' */
    cpy_r_r77 = PyDict_SetItem(cpy_r_r75, cpy_r_r76, cpy_r_r66);
    cpy_r_r78 = cpy_r_r77 >= 0;
    if (unlikely(!cpy_r_r78)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 47, CPyStatic_analysis___globals);
        goto CPyL30;
    }
    cpy_r_r79 = CPy_InitSubclass(cpy_r_r66);
    CPy_DECREF(cpy_r_r66);
    if (unlikely(!cpy_r_r79)) {
        CPy_AddTraceback("tandem/analysis.py", "<module>", 47, CPyStatic_analysis___globals);
        goto CPyL27;
    }
    return 1;
CPyL27: ;
    cpy_r_r80 = 2;
    return cpy_r_r80;
CPyL28: ;
    CPy_DECREF(cpy_r_r36);
    goto CPyL11;
CPyL29: ;
    CPy_DECREF(cpy_r_r54);
    goto CPyL17;
CPyL30: ;
    CPy_DecRef(cpy_r_r66);
    goto CPyL27;
}
                
                int CPyGlobalsInit(void)
                {
                    static int is_initialized = 0;
                    if (is_initialized) return 0;
                    
                    CPy_Init();
                    CPyModule_tandem___binary = Py_None;
                    CPyModule_builtins = Py_None;
                    CPyModule_typing = Py_None;
                    CPyModule_tandem___words = Py_None;
                    CPyModule_builtins = Py_None;
                    CPyModule_itertools = Py_None;
                    CPyModule_typing = Py_None;
                    CPyModule_tandem___graph = Py_None;
                    CPyModule_builtins = Py_None;
                    CPyModule_collections = Py_None;
                    CPyModule_typing = Py_None;
                    CPyModule_tandem___binary = Py_None;
                    CPyModule_tandem___storage = Py_None;
                    CPyModule_tandem___analysis = Py_None;
                    CPyModule_builtins = Py_None;
                    CPyModule_math = Py_None;
                    CPyModule_typing = Py_None;
                    CPyModule_tandem___binary = Py_None;
                    CPyModule_tandem___graph = Py_None;
                    CPyModule_tandem___storage = Py_None;
                    CPyModule_tandem___strategy = Py_None;
                    if (CPyStatics_Initialize(CPyStatics, CPyLit_Str, CPyLit_Bytes, CPyLit_Int, CPyLit_Float, CPyLit_Complex, CPyLit_Tuple, CPyLit_FrozenSet) < 0) {
                        return -1;
                    }
                    is_initialized = 1;
                    return 0;
                }
                
                PyObject *CPyStatics[235];
                const char * const CPyLit_Str[] = {
    "\t\fBinaryWord(\'\005\', n=\001)\000\0010\001b\006format\017BINARY_ROOT_SET\016k must be >= 2",
    "\t\nValueError\003bin\0011\rGeneratorExit\rStopIteration\fBINARY_ROOTS\001[\001|\001]",
    "\a\bbuiltins\bIterator\004List\bOptional\005Tuple\006typing\rtandem.binary",
    "\v\017__mypyc_attrs__\003val\001n\005_hash\nBinaryWord\003max\005slice\005Word(\004, k=\001,\aproduct",
    "\b\006repeat\titertools\017tandem/words.py\b<module>\004Dict\003Set\ftandem.words\004data",
    "\a\ralphabet_size\004Word\fget_distance\fset_distance\005deque\006append\apopleft",
    "\006\021is_fully_explored\022distance_histogram\003f_n\005count\thistogram\bcontains",
    "\006\023mark_fully_explored\fExploring n=\002 (\n words)...\003min\016total_explored",
    "\004\vby_distance\nmax_length\vcollections\bCallable",
    "\003\0339f2397d6071bc66567c8__mypyc\b__file__ .cpython-314-x86_64-linux-gnu.so",
    "\004\024DeduplicationStorage\016tandem.storage\ftandem.graph\005store",
    "\005\022DeduplicationGraph\bconstant\003c_2\ndefinition\031lim f(n)/n  as  n \342\206\222 \342\210\236",
    "\005\vlower_bound\vupper_bound\024upper_bound_fraction\0032/5\fupper_source",
    "\002&f(32,12) = 8  \342\206\222  8 / (32 - 12) = 2/5\flower_source",
    "\002\035Counting argument (Theorem 6)\texistence",
    "\0019Fekete\'s Lemma: g(n) = f(n) + 2 is subadditive (Claim 10)",
    "\v\fComputing f(\002, \004)...\003inf\001m\005f_n_m\005bound\tbound_str\001/\005pairs\nbest_bound",
    "\b\004comb\017lower_bound_f_n\005ratio\005round\aformula\0022^\022 <= 6 * \316\243_{k=0}^{\004} C(",
    "\006\004, k)\020paper_asymptotic\fc_2 >= 0.045\af_table\ag_table\vsubadditive",
    "\006\nviolations\bg_ratios\020infimum_g_over_n\022estimated_constant\006length\003N_n",
    "\a\nkmer_bound\022ratio_bound_over_L\bf(B) >= \005{:{}}\002/(\006-1) = \003.2f",
    "\006\fword_preview\003...\017LayeredStrategy\aexplore\005max_n\021progress_callback",
    "\a\005items\004keys\adefault\bc2_upper\bc2_lower\tc2_fekete\vc2_interval",
    "\004\fupper_bounds\001(\flower_bounds)Computing f(n) table and subadditivity...",
    "\005\006ratios\031Computing upper bounds...\006values\003str\020best_upper_bound",
    "\004\031Computing lower bounds...\025De Bruijn analysis...\tde_bruijn\btheorem1",
    "\002\nstatistics\rstorage_stats",
    "\001-  n   | f(n) | f(n)/n  | g(n)=f(n)+2 | g(n)/n",
    "\a-------|------|---------|-------------|-------\001 \0024d\003 | \003.5f\00311d\001\n",
    "\001@================================================================",
    "\0033  BINARY DUPLICATION CONSTANT  c_2  ANALYSIS REPORT\r\nTheorem 1:  \003get",
    "\005\v <= c_2 <= \t  Upper: \t  Lower: \r  Existence: \023\n--- f(n) table ---",
    "\003\bVERIFIED\bVIOLATED\025\ng(n) subadditivity: ",
    "\001 Estimated c_2 (infimum g(n)/n): ",
    "\005&\n--- Upper bounds via f(n,m)/(n-m) ---\003  f\003 = \016  \342\206\222  c_2 <= \003.4f",
    "\004\017  Best: c_2 <= *\n--- Counting lower bounds (Theorem 6) ---\004  n=\0025d",
    "\004\v:  f(n) >= \017  \342\206\222 ratio >= \n\nStorage: \017 words explored",
    "\005\030Fully explored lengths: \016fully_explored\004math\022tandem/analysis.py\005Union",
    "\005\bStrategy\017tandem.strategy\017tandem.analysis\005graph\bAnalysis",
    "",
};
                const char * const CPyLit_Bytes[] = {
    "",
};
                const char * const CPyLit_Int[] = {
    "\0201\0000\0002\0006\00010\00020\00050\000100\000200\000500\0001000\0004\0005000\00010000\0008\000999",
    "",
};
                const double CPyLit_Float[] = {0};
                const double CPyLit_Complex[] = {0};
                const int CPyLit_Tuple[] = {
    17, 4, 22, 23, 24, 25, 1, 39, 3, 40, 40, 40, 1, 220, 6, 43, 22, 23,
    24, 44, 25, 1, 51, 6, 69, 43, 23, 24, 44, 25, 2, 32, 10, 1, 73, 2,
    134, 135, 1, 138, 1, 134, 3, 194, 194, 194, 1, 230, 6, 69, 43, 23, 24,
    25, 196, 1, 77, 2, 132, 197
};
                const int CPyLit_FrozenSet[] = {0};
                CPyModule *CPyModule_tandem___binary__internal = NULL;
                CPyModule *CPyModule_tandem___binary;
                PyObject *CPyStatic_binary___globals;
                CPyModule *CPyModule_builtins;
                CPyModule *CPyModule_typing;
                int CPyExec_tandem___binary(PyObject *module);
                PyObject *CPyInit_tandem___binary(void);
                PyObject *CPyInitOnly_tandem___binary(void);
                CPyModule *CPyModule_tandem___words__internal = NULL;
                CPyModule *CPyModule_tandem___words;
                PyObject *CPyStatic_words___globals;
                CPyModule *CPyModule_itertools;
                int CPyExec_tandem___words(PyObject *module);
                PyObject *CPyInit_tandem___words(void);
                PyObject *CPyInitOnly_tandem___words(void);
                CPyModule *CPyModule_tandem___graph__internal = NULL;
                CPyModule *CPyModule_tandem___graph;
                PyObject *CPyStatic_graph___globals;
                CPyModule *CPyModule_collections;
                CPyModule *CPyModule_tandem___storage;
                int CPyExec_tandem___graph(PyObject *module);
                PyObject *CPyInit_tandem___graph(void);
                PyObject *CPyInitOnly_tandem___graph(void);
                CPyModule *CPyModule_tandem___analysis__internal = NULL;
                CPyModule *CPyModule_tandem___analysis;
                PyObject *CPyStatic_analysis___globals;
                CPyModule *CPyModule_math;
                CPyModule *CPyModule_tandem___strategy;
                int CPyExec_tandem___analysis(PyObject *module);
                PyObject *CPyInit_tandem___analysis(void);
                PyObject *CPyInitOnly_tandem___analysis(void);
                PyTypeObject *CPyType_binary___BinaryWord;
                PyObject *CPyDef_binary___BinaryWord(CPyTagged cpy_r_val, CPyTagged cpy_r_n);
                PyTypeObject *CPyType_binary___all_of_length_BinaryWord_env;
                PyObject *CPyDef_binary___all_of_length_BinaryWord_env(void);
                CPyThreadLocal tandem___binary___all_of_length_BinaryWord_envObject *binary___all_of_length_BinaryWord_env_free_instance;
                PyTypeObject *CPyType_binary___all_of_length_BinaryWord_gen;
                PyObject *CPyDef_binary___all_of_length_BinaryWord_gen(void);
                CPyThreadLocal tandem___binary___all_of_length_BinaryWord_genObject *binary___all_of_length_BinaryWord_gen_free_instance;
                PyTypeObject *CPyType_binary___de_bruijn_BinaryWord_env;
                PyObject *CPyDef_binary___de_bruijn_BinaryWord_env(void);
                CPyThreadLocal tandem___binary___de_bruijn_BinaryWord_envObject *binary___de_bruijn_BinaryWord_env_free_instance;
                PyTypeObject *CPyType_binary____gen_de_bruijn_BinaryWord_obj;
                PyObject *CPyDef_binary____gen_de_bruijn_BinaryWord_obj(void);
                CPyThreadLocal tandem___binary____gen_de_bruijn_BinaryWord_objObject *binary____gen_de_bruijn_BinaryWord_obj_free_instance;
                char CPyDef_binary___BinaryWord_____init__(PyObject *cpy_r_self, CPyTagged cpy_r_val, CPyTagged cpy_r_n);
                PyObject *CPyPy_binary___BinaryWord_____init__(PyObject *self, PyObject *args, PyObject *kw);
                PyObject *CPyDef_binary___BinaryWord___from_str(PyObject *cpy_r_s);
                PyObject *CPyPy_binary___BinaryWord___from_str(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___from_seq(PyObject *cpy_r_seq);
                PyObject *CPyPy_binary___BinaryWord___from_seq(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___from_key(tuple_T2II cpy_r_key);
                PyObject *CPyPy_binary___BinaryWord___from_key(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                tuple_T2II CPyDef_binary___BinaryWord___key(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___key(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                CPyTagged CPyDef_binary___BinaryWord_____hash__(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord_____hash__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord_____eq__(PyObject *cpy_r_self, PyObject *cpy_r_other);
                PyObject *CPyPy_binary___BinaryWord_____eq__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord_____lt__(PyObject *cpy_r_self, PyObject *cpy_r_other);
                PyObject *CPyPy_binary___BinaryWord_____lt__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                CPyTagged CPyDef_binary___BinaryWord_____len__(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord_____len__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord_____repr__(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord_____repr__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord_____str__(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord_____str__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                CPyTagged CPyDef_binary___BinaryWord_____getitem__(PyObject *cpy_r_self, CPyTagged cpy_r_i);
                PyObject *CPyPy_binary___BinaryWord_____getitem__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                CPyTagged CPyDef_binary___BinaryWord___slice(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_j);
                PyObject *CPyPy_binary___BinaryWord___slice(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___subword(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_j);
                PyObject *CPyPy_binary___BinaryWord___subword(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___to_list(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___to_list(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                char CPyDef_binary___BinaryWord____check_repeat(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p);
                PyObject *CPyPy_binary___BinaryWord____check_repeat(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                char CPyDef_binary___BinaryWord___is_square_free(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___is_square_free(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                char CPyDef_binary___BinaryWord___is_root(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___is_root(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                char CPyDef_binary___BinaryWord___is_binary_root(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___is_binary_root(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___tandem_repeats(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___tandem_repeats(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___deduplicate(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p);
                PyObject *CPyPy_binary___BinaryWord___deduplicate(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___deduplicate_safe(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p);
                PyObject *CPyPy_binary___BinaryWord___deduplicate_safe(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___all_deduplications(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___all_deduplications(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___all_dedup_with_ops(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___all_dedup_with_ops(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___duplicate(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p);
                PyObject *CPyPy_binary___BinaryWord___duplicate(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___all_duplications(PyObject *cpy_r_self, PyObject *cpy_r_max_len);
                PyObject *CPyPy_binary___BinaryWord___all_duplications(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                CPyTagged CPyDef_binary___BinaryWord___N_k(PyObject *cpy_r_self, CPyTagged cpy_r_k);
                PyObject *CPyPy_binary___BinaryWord___N_k(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                double CPyDef_binary___BinaryWord___kmer_lower_bound(PyObject *cpy_r_self, CPyTagged cpy_r_k);
                PyObject *CPyPy_binary___BinaryWord___kmer_lower_bound(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                tuple_T2FI CPyDef_binary___BinaryWord___best_kmer_lower_bound(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___best_kmer_lower_bound(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                CPyTagged CPyDef_binary___BinaryWord___weight(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___weight(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___complement(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___complement(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___reversal(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___reversal(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___concatenate(PyObject *cpy_r_self, PyObject *cpy_r_other);
                PyObject *CPyPy_binary___BinaryWord___concatenate(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord_____add__(PyObject *cpy_r_self, PyObject *cpy_r_other);
                PyObject *CPyPy_binary___BinaryWord_____add__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                tuple_T2II CPyDef_binary___BinaryWord___symbol_counts(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___symbol_counts(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                char CPyDef_binary___BinaryWord___is_even(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___is_even(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___all_of_length_BinaryWord_gen_____mypyc_generator_helper__(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_type, PyObject *cpy_r_value, PyObject *cpy_r_traceback, PyObject *cpy_r_arg, PyObject **cpy_r_stop_iter_ptr);
                PyObject *CPyDef_binary___all_of_length_BinaryWord_gen_____next__(PyObject *cpy_r___mypyc_self__);
                PyObject *CPyPy_binary___all_of_length_BinaryWord_gen_____next__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___all_of_length_BinaryWord_gen___send(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_arg);
                PyObject *CPyPy_binary___all_of_length_BinaryWord_gen___send(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___all_of_length_BinaryWord_gen_____iter__(PyObject *cpy_r___mypyc_self__);
                PyObject *CPyPy_binary___all_of_length_BinaryWord_gen_____iter__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___all_of_length_BinaryWord_gen___throw(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_type, PyObject *cpy_r_value, PyObject *cpy_r_traceback);
                PyObject *CPyPy_binary___all_of_length_BinaryWord_gen___throw(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___all_of_length_BinaryWord_gen___close(PyObject *cpy_r___mypyc_self__);
                PyObject *CPyPy_binary___all_of_length_BinaryWord_gen___close(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___all_of_length(CPyTagged cpy_r_n);
                PyObject *CPyPy_binary___BinaryWord___all_of_length(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___all_square_free_of_length(CPyTagged cpy_r_n);
                PyObject *CPyPy_binary___BinaryWord___all_square_free_of_length(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___roots(void);
                PyObject *CPyPy_binary___BinaryWord___roots(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary____gen_de_bruijn_BinaryWord_obj_____get__(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_instance, PyObject *cpy_r_owner);
                PyObject *CPyPy_binary____gen_de_bruijn_BinaryWord_obj_____get__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary____gen_de_bruijn_BinaryWord_obj_____call__(PyObject *cpy_r___mypyc_self__, CPyTagged cpy_r_t, CPyTagged cpy_r_p);
                PyObject *CPyPy_binary____gen_de_bruijn_BinaryWord_obj_____call__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___de_bruijn(CPyTagged cpy_r_n);
                PyObject *CPyPy_binary___BinaryWord___de_bruijn(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___thue_morse(CPyTagged cpy_r_n);
                PyObject *CPyPy_binary___BinaryWord___thue_morse(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___fibonacci_word(CPyTagged cpy_r_n);
                PyObject *CPyPy_binary___BinaryWord___fibonacci_word(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord___highlight_repeats(PyObject *cpy_r_self);
                PyObject *CPyPy_binary___BinaryWord___highlight_repeats(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_binary___BinaryWord_____ne__(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_rhs);
                PyObject *CPyPy_binary___BinaryWord_____ne__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                char CPyDef_binary_____top_level__(void);
                PyTypeObject *CPyType_words___Word;
                PyObject *CPyDef_words___Word(PyObject *cpy_r_data, PyObject *cpy_r_alphabet_size);
                PyTypeObject *CPyType_words___all_words_Word_env;
                PyObject *CPyDef_words___all_words_Word_env(void);
                CPyThreadLocal tandem___words___all_words_Word_envObject *words___all_words_Word_env_free_instance;
                PyTypeObject *CPyType_words___all_words_Word_gen;
                PyObject *CPyDef_words___all_words_Word_gen(void);
                CPyThreadLocal tandem___words___all_words_Word_genObject *words___all_words_Word_gen_free_instance;
                char CPyDef_words___Word_____init__(PyObject *cpy_r_self, PyObject *cpy_r_data, PyObject *cpy_r_alphabet_size);
                PyObject *CPyPy_words___Word_____init__(PyObject *self, PyObject *args, PyObject *kw);
                PyObject *CPyDef_words___Word___key(PyObject *cpy_r_self);
                PyObject *CPyPy_words___Word___key(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                CPyTagged CPyDef_words___Word_____hash__(PyObject *cpy_r_self);
                PyObject *CPyPy_words___Word_____hash__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word_____eq__(PyObject *cpy_r_self, PyObject *cpy_r_other);
                PyObject *CPyPy_words___Word_____eq__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word_____lt__(PyObject *cpy_r_self, PyObject *cpy_r_other);
                PyObject *CPyPy_words___Word_____lt__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                CPyTagged CPyDef_words___Word_____len__(PyObject *cpy_r_self);
                PyObject *CPyPy_words___Word_____len__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word_____getitem__(PyObject *cpy_r_self, PyObject *cpy_r_key);
                PyObject *CPyPy_words___Word_____getitem__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word_____repr__(PyObject *cpy_r_self);
                PyObject *CPyPy_words___Word_____repr__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word_____str__(PyObject *cpy_r_self);
                PyObject *CPyPy_words___Word_____str__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                char CPyDef_words___Word___is_square_free(PyObject *cpy_r_self);
                PyObject *CPyPy_words___Word___is_square_free(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                char CPyDef_words___Word___is_root(PyObject *cpy_r_self);
                PyObject *CPyPy_words___Word___is_root(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word___tandem_repeats(PyObject *cpy_r_self);
                PyObject *CPyPy_words___Word___tandem_repeats(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word___deduplicate(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p);
                PyObject *CPyPy_words___Word___deduplicate(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word___all_deduplications(PyObject *cpy_r_self);
                PyObject *CPyPy_words___Word___all_deduplications(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word___duplicate(PyObject *cpy_r_self, CPyTagged cpy_r_i, CPyTagged cpy_r_p);
                PyObject *CPyPy_words___Word___duplicate(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word___all_duplications(PyObject *cpy_r_self, PyObject *cpy_r_max_len);
                PyObject *CPyPy_words___Word___all_duplications(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                CPyTagged CPyDef_words___Word___N_k(PyObject *cpy_r_self, CPyTagged cpy_r_k);
                PyObject *CPyPy_words___Word___N_k(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                tuple_T2FI CPyDef_words___Word___best_kmer_lower_bound(PyObject *cpy_r_self);
                PyObject *CPyPy_words___Word___best_kmer_lower_bound(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word___pattern(PyObject *cpy_r_self);
                PyObject *CPyPy_words___Word___pattern(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___all_words_Word_gen_____mypyc_generator_helper__(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_type, PyObject *cpy_r_value, PyObject *cpy_r_traceback, PyObject *cpy_r_arg, PyObject **cpy_r_stop_iter_ptr);
                PyObject *CPyDef_words___all_words_Word_gen_____next__(PyObject *cpy_r___mypyc_self__);
                PyObject *CPyPy_words___all_words_Word_gen_____next__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___all_words_Word_gen___send(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_arg);
                PyObject *CPyPy_words___all_words_Word_gen___send(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___all_words_Word_gen_____iter__(PyObject *cpy_r___mypyc_self__);
                PyObject *CPyPy_words___all_words_Word_gen_____iter__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___all_words_Word_gen___throw(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_type, PyObject *cpy_r_value, PyObject *cpy_r_traceback);
                PyObject *CPyPy_words___all_words_Word_gen___throw(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___all_words_Word_gen___close(PyObject *cpy_r___mypyc_self__);
                PyObject *CPyPy_words___all_words_Word_gen___close(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word___all_words(CPyTagged cpy_r_n, CPyTagged cpy_r_k);
                PyObject *CPyPy_words___Word___all_words(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word___all_square_free(CPyTagged cpy_r_n, CPyTagged cpy_r_k);
                PyObject *CPyPy_words___Word___all_square_free(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_words___Word_____ne__(PyObject *cpy_r___mypyc_self__, PyObject *cpy_r_rhs);
                PyObject *CPyPy_words___Word_____ne__(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                char CPyDef_words_____top_level__(void);
                PyTypeObject *CPyType_graph___DeduplicationGraph;
                PyObject *CPyDef_graph___DeduplicationGraph(PyObject *cpy_r_store);
                char CPyDef_graph___DeduplicationGraph_____init__(PyObject *cpy_r_self, PyObject *cpy_r_store);
                PyObject *CPyPy_graph___DeduplicationGraph_____init__(PyObject *self, PyObject *args, PyObject *kw);
                tuple_T2IO CPyDef_graph___DeduplicationGraph___bfs_to_root(PyObject *cpy_r_self, PyObject *cpy_r_word);
                PyObject *CPyPy_graph___DeduplicationGraph___bfs_to_root(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_graph___DeduplicationGraph____reconstruct_path(PyObject *cpy_r_self, PyObject *cpy_r_word);
                PyObject *CPyPy_graph___DeduplicationGraph____reconstruct_path(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_graph___DeduplicationGraph___explore_length(PyObject *cpy_r_self, CPyTagged cpy_r_n, PyObject *cpy_r_progress_callback);
                PyObject *CPyPy_graph___DeduplicationGraph___explore_length(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_graph___DeduplicationGraph___explore_up_to(PyObject *cpy_r_self, CPyTagged cpy_r_max_n, PyObject *cpy_r_progress_callback);
                PyObject *CPyPy_graph___DeduplicationGraph___explore_up_to(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                CPyTagged CPyDef_graph___DeduplicationGraph___compute_f_n_m(PyObject *cpy_r_self, CPyTagged cpy_r_n, CPyTagged cpy_r_m);
                PyObject *CPyPy_graph___DeduplicationGraph___compute_f_n_m(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                CPyTagged CPyDef_graph___DeduplicationGraph____bfs_to_length(PyObject *cpy_r_self, PyObject *cpy_r_word, CPyTagged cpy_r_target_len);
                PyObject *CPyPy_graph___DeduplicationGraph____bfs_to_length(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                tuple_T2IO CPyDef_graph___DeduplicationGraph___normal_deduplication(PyObject *cpy_r_self, PyObject *cpy_r_word);
                PyObject *CPyPy_graph___DeduplicationGraph___normal_deduplication(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_graph___DeduplicationGraph___explore_from_roots(PyObject *cpy_r_self, CPyTagged cpy_r_max_length, PyObject *cpy_r_max_steps);
                PyObject *CPyPy_graph___DeduplicationGraph___explore_from_roots(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                char CPyDef_graph_____top_level__(void);
                PyTypeObject *CPyType_analysis___Analysis;
                PyObject *CPyDef_analysis___Analysis(PyObject *cpy_r_graph);
                char CPyDef_analysis___Analysis_____init__(PyObject *cpy_r_self, PyObject *cpy_r_graph);
                PyObject *CPyPy_analysis___Analysis_____init__(PyObject *self, PyObject *args, PyObject *kw);
                PyObject *CPyDef_analysis___Analysis___theorem1_bounds(void);
                PyObject *CPyPy_analysis___Analysis___theorem1_bounds(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_analysis___Analysis___upper_bound_via_f_n_m(PyObject *cpy_r_self, CPyTagged cpy_r_n, CPyTagged cpy_r_m, PyObject *cpy_r_progress_callback);
                PyObject *CPyPy_analysis___Analysis___upper_bound_via_f_n_m(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_analysis___Analysis___compute_upper_bound_table(PyObject *cpy_r_self, PyObject *cpy_r_pairs, PyObject *cpy_r_progress_callback);
                PyObject *CPyPy_analysis___Analysis___compute_upper_bound_table(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_analysis___Analysis___lower_bound_counting(CPyTagged cpy_r_n);
                PyObject *CPyPy_analysis___Analysis___lower_bound_counting(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_analysis___Analysis___lower_bound_table(PyObject *cpy_r_lengths);
                PyObject *CPyPy_analysis___Analysis___lower_bound_table(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_analysis___Analysis___subadditivity_check(PyObject *cpy_r_self, CPyTagged cpy_r_max_n);
                PyObject *CPyPy_analysis___Analysis___subadditivity_check(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_analysis___Analysis___de_bruijn_analysis(CPyTagged cpy_r_n);
                PyObject *CPyPy_analysis___Analysis___de_bruijn_analysis(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_analysis___Analysis___estimate_constant(PyObject *cpy_r_self, CPyTagged cpy_r_max_n, CPyTagged cpy_r_num_threads, PyObject *cpy_r_progress_callback);
                PyObject *CPyPy_analysis___Analysis___estimate_constant(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_analysis___Analysis____compute_f_n_m_from_store(PyObject *cpy_r_self, CPyTagged cpy_r_n, CPyTagged cpy_r_m);
                PyObject *CPyPy_analysis___Analysis____compute_f_n_m_from_store(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                double CPyDef_analysis___Analysis___constant_quick(PyObject *cpy_r_self, CPyTagged cpy_r_max_n, CPyTagged cpy_r_num_threads);
                PyObject *CPyPy_analysis___Analysis___constant_quick(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_analysis___Analysis___full_report(PyObject *cpy_r_self, CPyTagged cpy_r_max_n, PyObject *cpy_r_progress_callback);
                PyObject *CPyPy_analysis___Analysis___full_report(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_analysis___Analysis___format_f_table(PyObject *cpy_r_f_table);
                PyObject *CPyPy_analysis___Analysis___format_f_table(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                PyObject *CPyDef_analysis___Analysis___format_report(PyObject *cpy_r_report);
                PyObject *CPyPy_analysis___Analysis___format_report(PyObject *self, PyObject *const *args, size_t nargs, PyObject *kwnames);
                char CPyDef_analysis_____top_level__(void);
                
                static int exec_9f2397d6071bc66567c8__mypyc(PyObject *module)
                {
                    int res;
                    PyObject *capsule;
                    PyObject *tmp;
                    
                    extern PyObject *CPyInit_tandem___binary(void);
                    capsule = PyCapsule_New((void *)CPyInit_tandem___binary, "9f2397d6071bc66567c8__mypyc.init_tandem___binary", NULL);
                    if (!capsule) {
                        goto fail;
                    }
                    res = PyObject_SetAttrString(module, "init_tandem___binary", capsule);
                    Py_DECREF(capsule);
                    if (res < 0) {
                        goto fail;
                    }
                    
                    extern PyObject *CPyInit_tandem___words(void);
                    capsule = PyCapsule_New((void *)CPyInit_tandem___words, "9f2397d6071bc66567c8__mypyc.init_tandem___words", NULL);
                    if (!capsule) {
                        goto fail;
                    }
                    res = PyObject_SetAttrString(module, "init_tandem___words", capsule);
                    Py_DECREF(capsule);
                    if (res < 0) {
                        goto fail;
                    }
                    
                    extern PyObject *CPyInit_tandem___graph(void);
                    capsule = PyCapsule_New((void *)CPyInit_tandem___graph, "9f2397d6071bc66567c8__mypyc.init_tandem___graph", NULL);
                    if (!capsule) {
                        goto fail;
                    }
                    res = PyObject_SetAttrString(module, "init_tandem___graph", capsule);
                    Py_DECREF(capsule);
                    if (res < 0) {
                        goto fail;
                    }
                    
                    extern PyObject *CPyInit_tandem___analysis(void);
                    capsule = PyCapsule_New((void *)CPyInit_tandem___analysis, "9f2397d6071bc66567c8__mypyc.init_tandem___analysis", NULL);
                    if (!capsule) {
                        goto fail;
                    }
                    res = PyObject_SetAttrString(module, "init_tandem___analysis", capsule);
                    Py_DECREF(capsule);
                    if (res < 0) {
                        goto fail;
                    }
                    
                    return 0;
                    fail:
                    return -1;
                }
                static PyModuleDef module_def_9f2397d6071bc66567c8__mypyc = {
                    PyModuleDef_HEAD_INIT,
                    .m_name = "9f2397d6071bc66567c8__mypyc",
                    .m_doc = NULL,
                    .m_size = -1,
                    .m_methods = NULL,
                };
                PyMODINIT_FUNC PyInit_9f2397d6071bc66567c8__mypyc(void) {
                    static PyObject *module = NULL;
                    if (module) {
                        Py_INCREF(module);
                        return module;
                    }
                    module = PyModule_Create(&module_def_9f2397d6071bc66567c8__mypyc);
                    if (!module) {
                        return NULL;
                    }
                    if (exec_9f2397d6071bc66567c8__mypyc(module) < 0) {
                        Py_DECREF(module);
                        return NULL;
                    }
                    return module;
                }
