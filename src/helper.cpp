#include "pybind/helper.hpp"
#include "pybind/tuple.hpp"
#include "pybind/exception.hpp"

namespace pybind
{
    //////////////////////////////////////////////////////////////////////////
    detail::extract_operator_t list_getitem_t( kernel_interface * _kernel, PyObject * _list, size_t _it )
    {
        PyObject * py_item = _kernel->list_getitem( _list, _it );

        return detail::extract_operator_t( _kernel, py_item );
    }
    //////////////////////////////////////////////////////////////////////////
    bool list_setitem_i( kernel_interface * _kernel, PyObject * _list, size_t _it, detail::import_operator_t && _item )
    {
        bool result = _kernel->list_setitem( _list, _it, _item );

        return result;
    }
    //////////////////////////////////////////////////////////////////////////
    bool list_appenditem_i( kernel_interface * _kernel, PyObject * _obj, detail::import_operator_t && _item )
    {
        bool result = _kernel->list_appenditem( _obj, _item );

        return result;
    }
    //////////////////////////////////////////////////////////////////////////
    bool dict_setstring_i( kernel_interface * _kernel, PyObject * _dict, const char * _key, detail::import_operator_t && _value )
    {
        bool result = _kernel->dict_setstring( _dict, _key, _value );

        return result;
    }
    //////////////////////////////////////////////////////////////////////////
    bool dict_setobject_i( kernel_interface * _kernel, PyObject * _dict, PyObject * _key, detail::import_operator_t && _value )
    {
        bool result = _kernel->dict_set( _dict, _key, _value );

        return result;
    }
    //////////////////////////////////////////////////////////////////////////
    bool set_set_i( kernel_interface * _kernel, PyObject * _set, detail::import_operator_t && _value )
    {
        bool result = _kernel->set_set( _set, _value );

        return result;
    }
    //////////////////////////////////////////////////////////////////////////
    bool set_remove_i( kernel_interface * _kernel, PyObject * _set, detail::import_operator_t && _value )
    {
        bool result = _kernel->set_remove( _set, _value );

        return result;
    }
    //////////////////////////////////////////////////////////////////////////
    bool set_exist_i( kernel_interface * _kernel, PyObject * _set, detail::import_operator_t && _value )
    {
        bool result = _kernel->set_exist( _set, _value );

        return result;
    }
    //////////////////////////////////////////////////////////////////////////
    args make_args_t( kernel_interface * _kernel, PyObject * _tuple, size_t _size )
    {
        PyObject * py_args = _kernel->tuple_slice_tail( _tuple, _size );

        return args( _kernel, py_args, pybind::borrowed );
    }
    //////////////////////////////////////////////////////////////////////////
    detail::extract_operator_t tuple_getitem_t( kernel_interface * _kernel, PyObject * _tuple, size_t _it )
    {
        PyObject * py_item = _kernel->tuple_getitem( _tuple, _it );

        if( py_item == nullptr )
        {
            pybind::throw_exception( "tuple_getitem_t: unable to get item %zu", _it );
        }

        return detail::extract_operator_t( _kernel, py_item );
    }
    //////////////////////////////////////////////////////////////////////////
    bool tuple_setitem_i( kernel_interface * _kernel, PyObject * _tuple, size_t _it, const detail::import_operator_t & _item )
    {
        bool result = _kernel->tuple_setitem( _tuple, _it, _item );

        return result;
    }
    //////////////////////////////////////////////////////////////////////////
    bool tuple_setitem_i( kernel_interface * _kernel, PyObject * _tuple, size_t _it, detail::import_operator_t && _item )
    {
        bool result = _kernel->tuple_setitem( _tuple, _it, _item );

        return result;
    }
    //////////////////////////////////////////////////////////////////////////
    bool dict_set_i( kernel_interface * _kernel, PyObject * _dict, detail::import_operator_t && _name, detail::import_operator_t && _value )
    {
        bool result = _kernel->dict_set( _dict, _name, _value );

        return result;
    }
    //////////////////////////////////////////////////////////////////////////
    detail::extract_operator_t dict_get_i( kernel_interface * _kernel, PyObject * _dict, detail::import_operator_t && _key )
    {
        PyObject * py_key = _key;

        // A null key stands for the error that produced it, so it reads no
        // value rather than the None of a missing key.
        if( py_key == nullptr )
        {
            return detail::extract_operator_t( _kernel, nullptr, pybind::borrowed );
        }

        PyObject * py_item = _kernel->dict_get( _dict, py_key );

        if( py_item == nullptr )
        {
            PyObject * py_none = _kernel->ret_none();

            return detail::extract_operator_t( _kernel, py_none, pybind::borrowed );
        }

        return detail::extract_operator_t( _kernel, py_item );
    }
    //////////////////////////////////////////////////////////////////////////
    bool dict_remove_i( kernel_interface * _kernel, PyObject * _dict, detail::import_operator_t && _key )
    {
        bool successful = _kernel->dict_remove( _dict, _key );

        return successful;
    }
    //////////////////////////////////////////////////////////////////////////
    detail::extract_operator_t ask_tuple_t( kernel_interface * _kernel, PyObject * _obj, pybind::tuple && _tuple )
    {
        // A null callable, as the attribute call_method did not find, or the
        // invalid arguments of a null item stand for an error already raised:
        // as CPython propagates a null, nothing is called.
        if( _obj == nullptr || _tuple.is_invalid() == true )
        {
            return detail::extract_operator_t( _kernel, nullptr, pybind::borrowed );
        }

        PyObject * py_result = _kernel->ask_native( _obj, _tuple.ptr() );

        return detail::extract_operator_t( _kernel, py_result, pybind::borrowed );
    }
    //////////////////////////////////////////////////////////////////////////
    detail::extract_operator_t call_t( kernel_interface * _kernel, PyObject * _obj )
    {
        pybind::tuple t = pybind::make_tuple_t( _kernel );

        return pybind::ask_tuple_t( _kernel, _obj, std::forward<pybind::tuple>( t ) );
    }
    //////////////////////////////////////////////////////////////////////////	
    detail::extract_operator_t call_i( kernel_interface * _kernel, PyObject * _obj, std::initializer_list<detail::import_operator_t> && _t )
    {
        pybind::tuple t = pybind::make_tuple_i( _kernel, std::forward<std::initializer_list<detail::import_operator_t>>( _t ) );

        return pybind::ask_tuple_t( _kernel, _obj, std::forward<pybind::tuple>( t ) );
    }
    //////////////////////////////////////////////////////////////////////////
    detail::extract_operator_t call_args_i( kernel_interface * _kernel, PyObject * _obj, std::initializer_list<detail::import_operator_t> && _t, const args & _args )
    {
        return pybind::ask_tuple_t( _kernel, _obj, pybind::make_tuple_args_i( _kernel, std::forward<std::initializer_list<detail::import_operator_t>>( _t ), _args ) );
    }
    //////////////////////////////////////////////////////////////////////////
    detail::extract_operator_t call_args_i( kernel_interface * _kernel, PyObject * _obj, std::initializer_list<detail::import_operator_t> && _t, args && _args )
    {
        return pybind::ask_tuple_t( _kernel, _obj, pybind::make_tuple_args_i( _kernel, std::forward<std::initializer_list<detail::import_operator_t>>( _t ), std::forward<args>( _args ) ) );
    }
    //////////////////////////////////////////////////////////////////////////
    detail::extract_operator_t extract_t( kernel_interface * _kernel, PyObject * _obj )
    {
        return detail::extract_operator_t( _kernel, _obj );
    }
    //////////////////////////////////////////////////////////////////////////
}
