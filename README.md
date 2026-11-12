pybind — Lightweight binding between C++ and Python

|         | Linux  | Mac OS | Windows |
| ------- | ------ | ------ | ------- |
| master  | ![Travis-CI](https://travis-ci.org/irov/pybind.svg?branch=master) | ![Travis-CI](https://travis-ci.org/irov/pybind.svg?branch=master) | ![AppVeyor](https://ci.appveyor.com/api/projects/status/7cy5cr1hn82y9va2/branch/master?svg=true) |

### TinyPy debug flags

The embedding host can register runtime boolean names for debug-only `if`
statements when initializing the TinyPy backend:

```cpp
const char * const debugFlags[] = {"_DEVELOPMENT"};
pybind::kernel_config_t config;
config.optimize_level = 1; // 0 for Debug; 1 or 2 for optimized compilation.
config.enable_meta = true;
config.debug_flag_names = debugFlags;
config.debug_flag_count = sizeof( debugFlags ) / sizeof( debugFlags[0] );
pybind::kernel_interface * kernel = pybind::initialize( allocator, config );
```

Names and their list are copied during initialization. Invalid or duplicate
names fail initialization. Registration does not create the runtime variables;
the host still supplies their boolean values, for example in builtins.

At optimize level 0 the flags remain ordinary runtime reads. At levels 1 and 2
the compiler removes every entire `if` whose test reads a registered flag,
including its `elif`/`else` branches and calls in the condition. Reads outside
`if` tests remain runtime reads at every level. Attributes and strings do not
match, while local names with the same spelling do. The profile also enables
constant folding of compound `__debug__` conditions.

The settings cover source compilation, `exec_file`, `exec_source`,
`eval_string`, and `module_reload_source`, as well as subsequent Python
`compile`, `exec`, and `eval`. Marshal-loaded code receives the same compile
environment for dynamic compilation, including nested functions. Existing
serialized bytecode is unchanged: rebuild it with the registered flags to
remove its static debug blocks.

Set `enable_meta` to enable TinyPy metatemplates (`@meta.template`,
`@meta.emit`, and `@meta.expand(...)`) for source and dynamic compilation,
including dynamic compilation from marshal-loaded code. This setting defaults
to `false` and works independently of debug flag registration. Generation
operations use the explicit `@meta` prefix and require no import. They are
expanded before runtime decorators are applied; the ordinary name `meta`
remains available to user code.

The CPython backend ignores `debug_flag_names`, `debug_flag_count`, and `enable_meta`; its
existing `optimize_level` behavior is unchanged.
