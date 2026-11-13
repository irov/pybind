pybind — Lightweight binding between C++ and Python

|         | Linux  | Mac OS | Windows |
| ------- | ------ | ------ | ------- |
| master  | ![Travis-CI](https://travis-ci.org/irov/pybind.svg?branch=master) | ![Travis-CI](https://travis-ci.org/irov/pybind.svg?branch=master) | ![AppVeyor](https://ci.appveyor.com/api/projects/status/7cy5cr1hn82y9va2/branch/master?svg=true) |

### TinyPy build constants

The embedding host sets typed compile-time constants after initializing the
TinyPy backend and before compiling or loading the scripts that need them:

```cpp
pybind::kernel_config_t config;
config.optimize_level = 1;
pybind::kernel_interface * kernel = pybind::initialize( allocator, config );
// Check kernel before using it. The value is borrowed and copied by the setter.
bool configured = kernel->set_compile_constant( "_DEVELOPMENT", kernel->get_false() );
// Check configured before compiling scripts.
```

`set_compile_constant(name, value)` adds or replaces a name with a copy of an
exact builtin `None`, bool, integer/long, float or byte/Unicode string from the
same kernel. The caller retains ownership of the value. Containers (including
empty or nested tuples), scalar subclasses, functions and instances are rejected;
no conversion, truth test or other user code runs during registration. Invalid
names, null arguments and allocation failures return `false`, leaving the old
profile intact. Strings retain their lengths, including embedded NUL bytes.

Values apply independently of optimize levels 0, 1 and 2; only Python's builtin
`__debug__` depends on the optimize level. No definitions are supplied
automatically, and unregistered names remain runtime reads. Registration creates
no runtime variables. Existing compiled code retains its own compile environment,
including its nested dynamic compilation; replacing a constant affects future
source compilation and environment attachment when marshal code is loaded.

The console compilers keep `-DNAME=literal` and `-D NAME=literal`. Both use TinyPy's
shared scalar-literal parser; the object setter does not parse strings as source.
All registered values are supported by the bytecode marshal writer.

Substitution applies inside and outside conditions. Constant conditions keep
their reachable `elif`/`else` alternatives, and observable condition evaluation
is preserved. Names match lexically before scope analysis; supplied names cannot
be rebound or used as parameters at any optimize level. Attributes and string
contents do not match.

`kernel_config_t::enable_preprocessor` defaults to `true`. Preprocessing and
constant folding of compound `__debug__` conditions therefore work without any
registered constants. Set `config.enable_preprocessor = false` before
`initialize` to disable preprocessing, including substitution of registered
constants. `set_compile_constant` never changes this setting. Registration may
still store a profile while preprocessing is disabled; matching names remain
runtime reads. This setting is independent of `enable_meta` and is inherited by
dynamic compilation and marshal-loaded code.

The settings cover source compilation, `exec_file`, `exec_source`,
`eval_string`, and `module_reload_source`, as well as subsequent Python
`compile`, `exec`, and `eval`. Marshal-loaded code receives the same compile
environment for dynamic compilation, including nested functions. Existing
serialized bytecode is unchanged: compile it with the same definitions for
static substitution.

TinyPy metatemplates (`@meta.template`, `@meta.emit`, and `@meta.expand(...)`)
are enabled by default for source and dynamic compilation, including dynamic
compilation from marshal-loaded code. Set `config.enable_meta = false` before
`initialize` to disable them, independently of preprocessing and compile
constants. Generation operations use the explicit `@meta` prefix and require no import. They are
expanded before runtime decorators are applied; the ordinary name `meta`
remains available to user code.

The CPython backend returns `false` from `set_compile_constant` and ignores
`enable_preprocessor` and `enable_meta`; its existing `optimize_level` behavior
is unchanged.
