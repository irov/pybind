#pragma once

#include "pybind/kernel_interface.hpp"

#include "tinypy/tinypy.hpp"

#if defined(PYBIND_DEBUG)
#   include <thread>
#endif

namespace pybind
{
    //////////////////////////////////////////////////////////////////////////
    class tinypy_kernel final
        : public kernel_interface
    {
    public:
        tinypy_kernel();

    public:
        bool initialize( allocator_interface * _allocator, const kernel_config_t & _config );
        tinypy_vm_t * vm() const;

    public:
        allocator_interface * get_allocator() const override;

        void collect() override;
        void update_main_thread() override;
        bool is_cycle_diagnostics_enabled() const override;
        size_t cycle_diagnostics( pybind_cycle_diagnostic_handler_f _handler, void * _userData ) override;
        void destroy() override;

    public:
        bool debugger_set_trace( pybind_debugger_handler_f _handler, void * _userData ) override;
        PyObject * debugger_frame_back( PyObject * _frame ) override;
        PyObject * debugger_frame_code( PyObject * _frame ) override;
        PyObject * debugger_frame_locals( PyObject * _frame ) override;
        PyObject * debugger_frame_globals( PyObject * _frame ) override;
        uint32_t debugger_frame_line( PyObject * _frame ) override;
        PyObject * debugger_frame_get( PyObject * _frame, debugger_scope_e _scope, const char * _name ) override;
        bool debugger_frame_set( PyObject * _frame, debugger_scope_e _scope, const char * _name, PyObject * _value ) override;
        bool debugger_frame_delete( PyObject * _frame, debugger_scope_e _scope, const char * _name ) override;
        void debugger_frame_sync_locals( PyObject * _frame ) override;

    public:
        void remove_from_module( const char * _name, PyObject * _module ) override;

    public:
        void def_function_adapter( const function_adapter_interface_ptr & _adapter, bool _native, PyObject * _module ) override;
        void def_functor_adapter( const functor_adapter_interface_ptr & _adapter, bool _native, PyObject * _module ) override;

        PyObject * create_function_adapter( const function_adapter_interface_ptr & _adapter, bool _native ) override;
        PyObject * create_functor_adapter( const functor_adapter_interface_ptr & _adapter, bool _native ) override;

        PyObject * create_member_adapter( const member_adapter_interface_ptr & _iadapter, PyTypeObject * _type ) override;
        PyObject * create_method_adapter( const method_adapter_interface_ptr & _ifunc, PyTypeObject * _type ) override;
        method_adapter_interface * get_method_adapter( PyObject * _obj ) override;

    public:
        PyTypeObject * get_pod_type( size_t _pod, bool _hash ) override;
        bool is_object_bindable( PyObject * _obj ) override;

    public:
        void set_current_module( PyObject * _module ) override;
        PyObject * get_current_module() const override;

        observer_bind_call * set_observer_bind_call( observer_bind_call * _observer ) override;
        observer_bind_call * get_observer_bind_call() override;

    public:
        void * unwrap( PyObject * _obj ) override;
        bool is_wrap( PyObject * _obj ) override;

        bool is_class( PyObject * _obj ) override;
        bool is_type_class( PyTypeObject * _type ) override;

        typeid_t get_class_type_id( const std::type_info & _info ) override;
        const char * get_class_type_info( typeid_t _id ) override;

        const char * object_type_name( PyObject * _type ) override;
        const char * type_name( PyTypeObject * _type ) override;

        typeid_t find_class_info_desc_name( const char * _name ) override;

        void register_type_info_extract( typeid_t _info, const type_cast_ptr & _cast ) override;
        void unregister_type_info_extract( typeid_t _info ) override;
        type_cast * find_type_info_extract( typeid_t _info ) override;

        class_type_scope_interface_ptr create_new_type_scope( typeid_t _info, const char * _name, void * _user, const new_adapter_interface_ptr & _pynew, const destroy_adapter_interface_ptr & _pydestructor, size_t _pod, bool _hash ) override;
        void remove_type_scope( typeid_t _info ) override;

        bool has_class_type_scope( typeid_t _info ) override;
        const class_type_scope_interface_ptr & get_class_type_scope( typeid_t _info ) override;

        void visit_types_scope( visitor_class_type_scope * _getter ) override;

        PyTypeObject * get_object_type( PyObject * _type ) override;
        typeid_t get_object_type_id( PyObject * _type ) override;

        const class_type_scope_interface_ptr & get_class_scope( PyTypeObject * _type ) override;
        void cache_class_scope_type( const class_type_scope_interface_ptr & _scope ) override;
        void remove_class_scope_type( const class_type_scope_interface_ptr & _scope ) override;

        PyObject * scope_create_holder( const class_type_scope_interface_ptr & _scope, void * _ptr ) override;
        PyObject * scope_create_weak( const class_type_scope_interface_ptr & _scope, void * _ptr ) override;

        void * meta_cast_scope( void * _self, typeid_t _scope_name, typeid_t _class_name, const class_type_scope_interface_ptr & _scope ) override;

        void * check_registred_class( PyObject * _obj, typeid_t _info ) override;

        void error_invalid_extract( PyObject * _obj, typeid_t _tinfo ) override;
        bool instance_of_type( PyObject * _obj, typeid_t _tinfo ) override;

        void * get_class_impl( PyObject * _obj ) override;
        bool is_class_weak( PyObject * _obj ) override;

        bool type_initialize( PyObject * _obj ) override;

    public:
        uint32_t get_python_version() override;
        PyObject * get_builtins() override;

        void set_syspath( PyObject * _path ) override;

        bool set_compile_constant( const char * _name, PyObject * _value ) override;
        PyObject * code_compile_file( const void * _buf, const char * _module ) override;
        bool code_check( PyObject * _code ) override;
        long marshal_magic_number() override;
        PyObject * marshal_get_object( const void * _buf, size_t _len ) override;

        void set_module_finder( PyObject * _finder ) override;
        void remove_module_finder() override;

        PyObject * get_sys_excepthook() override;
        void set_sys_excepthook( PyObject * _excepthook ) override;
        void set_sys_excepthook_f( pybind_excepthook_handler_f _excepthook, void * _ud ) override;

        void call_native( PyObject * _obj, PyObject * _args ) override;
        void call_method( PyObject * _obj, const char * _method, const char * _format, ... ) override;
        void call_method_native( PyObject * _obj, const char * _method, PyObject * _args ) override;

        PyObject * ask_native( PyObject * _obj, PyObject * _args ) override;
        PyObject * ask_native_kw( PyObject * _obj, PyObject * _args, PyObject * _kwargs ) override;
        PyObject * ask_method( PyObject * _obj, const char * _method, const char * _format, ... ) override;
        PyObject * ask_method_native( PyObject * _obj, const char * _method, PyObject * _args ) override;
        PyObject * ask_adapter( void * _self, const class_type_scope_interface_ptr & _scope, const char * _name, PyObject * _args ) override;

        PyObject * compile_string( const char * _string, const char * _file ) override;
        PyObject * eval_string( const char * _string, PyObject * _globals, PyObject * _locals ) override;
        PyObject * exec_file( const char * _code, PyObject * _globals, PyObject * _locals ) override;
        PyObject * exec_source( const char * _code, const char * _filename, PyObject * _globals, PyObject * _locals ) override;

        void setStdOutHandle( PyObject * _obj ) override;
        void setStdErrorHandle( PyObject * _obj ) override;
        PyObject * getStdOutHandle() override;
        PyObject * getStdErrorHandle() override;

    public:
        bool get_traceback_top( char * const _filename, size_t _maxlenfilename, char * const _function, size_t _maxlenfunction, uint32_t * _lineno ) override;
        bool get_traceback( char * _buffer, size_t _maxlen, bool _append ) override;
        void error_traceback( const char * _format, ... ) override;
        void error_traceback_va( const char * _format, va_list _va ) override;
        void error_message( const char * _format, ... ) override;
        void error_message_va( const char * _format, va_list _va ) override;
        void set_error( error_type_e _type, const char * _message ) override;
        void throw_message( const char * _format, ... ) override;
        void throw_message_va( const char * _format, va_list _va ) override;
        void warning_traceback( const char * _format, ... ) override;
        void warning_traceback_va( const char * _format, va_list _va ) override;
        PyObject * build_value( const char * _format, ... ) override;
        PyObject * build_value_va( const char * _format, va_list _va ) override;

        bool traceback_check( PyObject * _traceback ) override;
        string_view traceback_filename( PyObject * _traceback ) override;
        uint32_t traceback_lineno( PyObject * _traceback ) override;
        string_view traceback_function( PyObject * _traceback ) override;
        PyObject * traceback_next( PyObject * _traceback ) override;

    public:
        PyObject * module_import( const char * _name, bool & _exsist ) override;
        PyObject * module_init( const char * _name ) override;
        void module_fini( PyObject * _module ) override;
        bool module_check( PyObject * _module ) const override;
        PyObject * module_dict( PyObject * _module ) override;
        void module_addobject( PyObject * _module, const char * _name, PyObject * _obj ) override;
        PyObject * module_execcode( const char * _name, PyObject * _code ) override;
        PyObject * module_reload( PyObject * _module ) override;
        PyObject * module_reload_source( PyObject * _module, const char * _source, const char * _filename ) override;

    public:
        void incref( PyObject * _obj ) override;
        void decref( PyObject * _obj ) override;
        void xincref( PyObject * _obj ) override;
        void xdecref( PyObject * _obj ) override;
        uint32_t refcount( PyObject * _obj ) override;

        bool is_none( PyObject * _obj ) const override;
        PyObject * get_none() override;
        PyObject * ret_none() override;

        PyObject * ret_not_implemented() override;

        bool is_callable( PyObject * _obj ) const override;
        bool is_instanceof( PyObject * _obj, PyTypeObject * _type ) const override;
        bool type_check( PyObject * _obj ) const override;
        bool test_equal( PyObject * _lhs, PyObject * _rhs ) override;

        bool has_attr( PyObject * _obj, PyObject * _attr ) override;
        PyObject * get_attr( PyObject * _obj, PyObject * _attr ) override;
        bool set_attr( PyObject * _obj, PyObject * _attr, PyObject * _value ) override;
        bool set_attrstring( PyObject * _obj, const char * _attr, PyObject * _value ) override;
        bool has_attrstring( PyObject * _obj, const char * _attr ) override;
        PyObject * get_attrstring( PyObject * _obj, const char * _attr ) override;

        PyObject * object_dir( PyObject * _obj ) override;
        string_view object_str( PyObject * _obj ) override;
        string_view object_repr( PyObject * _obj ) override;
        string_view object_repr_type( PyObject * _obj ) override;

    public:
        bool extract_bool( PyObject * _obj, bool & _value ) override;
        bool extract_int8( PyObject * _obj, int8_t & _value ) override;
        bool extract_int16( PyObject * _obj, int16_t & _value ) override;
        bool extract_int32( PyObject * _obj, int32_t & _value ) override;
        bool extract_int64( PyObject * _obj, int64_t & _value ) override;
        bool extract_uint8( PyObject * _obj, uint8_t & _value ) override;
        bool extract_uint16( PyObject * _obj, uint16_t & _value ) override;
        bool extract_uint32( PyObject * _obj, uint32_t & _value ) override;
        bool extract_uint64( PyObject * _obj, uint64_t & _value ) override;
        bool extract_float( PyObject * _obj, float & _value ) override;
        bool extract_double( PyObject * _obj, double & _value ) override;
        bool extract_wchar( PyObject * _obj, wchar_t & _value ) override;

        PyObject * ptr_bool( bool _value ) override;
        PyObject * ptr_int8( int8_t _value ) override;
        PyObject * ptr_int16( int16_t _value ) override;
        PyObject * ptr_int32( int32_t _value ) override;
        PyObject * ptr_int64( int64_t _value ) override;
        PyObject * ptr_uint8( uint8_t _value ) override;
        PyObject * ptr_uint16( uint16_t _value ) override;
        PyObject * ptr_uint32( uint32_t _value ) override;
        PyObject * ptr_uint64( uint64_t _value ) override;
        PyObject * ptr_float( float _value ) override;
        PyObject * ptr_double( double _value ) override;
        PyObject * ptr_integer( int64_t _value ) override;
        PyObject * ptr_long( long _value ) override;
        PyObject * ptr_ulong( unsigned long _value ) override;
        PyObject * ptr_string( const char * _str ) override;
        PyObject * ptr_unicode( const wchar_t * _value ) override;

        bool bool_check( PyObject * _obj ) const override;
        bool is_true( PyObject * _obj ) const override;
        bool is_false( PyObject * _obj ) const override;
        PyObject * ret_bool( bool _value ) override;
        PyObject * ret_true() override;
        PyObject * ret_false() override;
        PyObject * get_true() override;
        PyObject * get_false() override;

        bool int_check( PyObject * _obj ) const override;
        bool long_check( PyObject * _obj ) const override;
        bool float_check( PyObject * _obj ) const override;

        bool string_check( PyObject * _string ) const override;
        size_t string_size( PyObject * _string ) const override;
        int64_t string_hash( PyObject * _string ) const override;
        const char * string_to_char( PyObject * _string ) override;
        const char * string_to_char_and_size( PyObject * _string, size_t * _size ) override;
        PyObject * string_from_char( const char * _str ) override;
        PyObject * string_from_char_size( const char * _str, size_t _size ) override;

        bool bytearray_check( PyObject * _bytearray ) const override;
        size_t bytearray_size( PyObject * _bytearray ) const override;
        const uint8_t * bytearray_to_data( PyObject * _bytearray ) const override;
        PyObject * bytearray_from_data( const uint8_t * _data, size_t _size ) override;

        bool unicode_check( PyObject * _unicode ) const override;
        const wchar_t * unicode_to_wchar( PyObject * _unicode ) override;
        const wchar_t * unicode_to_wchar_and_size( PyObject * _unicode, size_t * _size ) override;
        PyObject * unicode_from_wchar( const wchar_t * _value ) override;
        PyObject * unicode_from_wchar_size( const wchar_t * _value, size_t _size ) override;
        PyObject * unicode_encode_utf8( PyObject * _unicode ) override;
        PyObject * unicode_from_utf8( const char * _utf8 ) override;
        PyObject * unicode_from_utf8_size( const char * _utf8, size_t _size ) override;

        PyObject * list_new( size_t _size ) override;
        bool list_check( PyObject * _list ) const override;
        size_t list_size( PyObject * _list ) const override;
        PyObject * list_getitem( PyObject * _list, size_t _it ) override;
        bool list_insert( PyObject * _list, size_t _it, PyObject * _item ) override;
        bool list_remove( PyObject * _list, size_t _it ) override;
        bool list_setitem( PyObject * _list, size_t _it, PyObject * _item ) override;
        bool list_appenditem( PyObject * _list, PyObject * _item ) override;

        PyObject * dict_new() override;
        PyObject * dict_new_presized( size_t _count ) override;
        PyObject * dict_from( PyObject * _obj ) override;
        bool dict_check( PyObject * _dict ) const override;
        size_t dict_size( PyObject * _obj ) const override;
        bool dict_set( PyObject * _dict, PyObject * _name, PyObject * _value ) override;
        bool dict_setstring( PyObject * _dict, const char * _name, PyObject * _value ) override;
        bool dict_remove( PyObject * _dict, PyObject * _name ) override;
        bool dict_removestring( PyObject * _dict, const char * _name ) override;
        PyObject * dict_getstring( PyObject * _dict, const char * _key ) override;
        PyObject * dict_get( PyObject * _dict, PyObject * _name ) override;
        bool dict_exist( PyObject * _dict, PyObject * _name ) override;
        bool dict_existstring( PyObject * _dict, const char * _name ) override;
        bool dict_next( PyObject * _dict, size_t * const _pos, PyObject ** _key, PyObject ** _value ) override;

        PyObject * set_new() override;
        bool set_check( PyObject * _dict ) const override;
        size_t set_size( PyObject * _obj ) const override;
        bool set_set( PyObject * _dict, PyObject * _value ) override;
        bool set_remove( PyObject * _dict, PyObject * _value ) override;
        bool set_exist( PyObject * _dict, PyObject * _value ) override;

        bool iterator_get( PyObject * _collections, PyObject ** _iterator ) override;
        bool iterator_next( PyObject * _iterator, PyObject ** _value ) override;
        void iterator_end( PyObject * _iterator ) override;

        PyObject * tuple_new( size_t _it ) override;
        bool tuple_check( PyObject * _tuple ) const override;
        size_t tuple_size( PyObject * _tuple ) const override;
        PyObject * tuple_getitem( PyObject * _tuple, size_t _it ) override;
        PyObject * tuple_slice( PyObject * _tuple, size_t _low, size_t _high ) override;
        PyObject * tuple_slice_tail( PyObject * _tuple, size_t _size ) override;
        bool tuple_setitem( PyObject * _tuple, size_t _it, PyObject * _value ) override;

        PyObject * exception_new( const char * _msg ) override;

    private:
        bool set_class_info_desc_( typeid_t _id, const char * _name );
        typeid_t next_type_id_();
        const class_type_scope_interface_ptr & get_class_scope_exact_( const tinypy_type_t * _type ) const;
        void report_traceback_( const char * _format, va_list _args );
        void report_error_( tinypy_error_t * _error );
        bool report_pending_error_();
        void make_compile_options_( tinypy_compile_mode_e _mode, tinypy_compile_options_t * const _options ) const;
        void display_error_( tinypy_value_t * _type, tinypy_value_t * _value, tinypy_value_t * _traceback );
        void write_stderr_( const char * _text );
        tinypy_value_t * get_sys_value_( const char * _name ) const;
        static tinypy_value_t * call_default_excepthook_( tinypy_value_t * _function, tinypy_value_t * _self, tinypy_value_t * const * _items, size_t _count, tinypy_value_t * _kwargs, tinypy_error_t ** _outError );
#if defined(PYBIND_DEBUG)
        void check_main_thread_() const;
#endif
        void set_sys_value_( const char * _name, PyObject * _value );
        static void cycle_diagnostic_( void * _userData, const tinypy_diagnostic_t * _diagnostic );

    private:
        allocator_interface * m_allocator;

        int32_t m_optimize_level;
        uint32_t m_compile_feature_flags;
        bool m_cycleDiagnostics;
        tinypy_vm_t * m_vm;
        tinypy_build_profile_t * m_build_profile;

        PyObject * m_current_module;
        PyObject * m_sys;

#if defined(PYBIND_DEBUG)
        std::thread::id m_main_thread_id;
#endif

        observer_bind_call * m_observer;
        typeid_t m_enumerator;

        char * m_class_names[PYBIND_TYPE_COUNT];
        type_cast_ptr m_type_casts[PYBIND_TYPE_COUNT];
        class_type_scope_interface_ptr m_scopes[PYBIND_TYPE_COUNT];
        class_type_scope_interface_ptr m_retired_scopes[PYBIND_TYPE_COUNT];
        size_t m_retired_scope_count;

        class_type_scope_interface_ptr m_dummy_scope;
        class_type_scope_interface_ptr m_class_type_hashes[PYBIND_TYPE_COUNT_HASH];
#if defined(TINYPY_DEBUGGER)
        pybind_debugger_handler_f m_debuggerHandler;
        void * m_debuggerUserData;
        bool m_debuggerTracing;
#endif

    private:
#if defined(TINYPY_DEBUGGER)
        static void debugger_trace_( void * _userData, const tinypy_debugger_event_t * _event );
#endif
    };
    //////////////////////////////////////////////////////////////////////////
}
