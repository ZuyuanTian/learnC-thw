# Different flags of dlopen
symbol load/reference option:(here, symbold can be function, variable) 

- RTLD_NOW: resolve the symbol when loading the lib;
- RTLD_LAZY: reolve the symbol when the symbol is "used/called" for the first time.

- RTLD_GLOBAL: Make the exported symbols available for resolving references in subsequently loaded shared libraries.
- RTLD_LOCAL: Do not add the exported symbols to the global symbol lookup scope. **This is the default behavior on Linux.**

The two groups of flags can be used with "|" bitwise OR operation, i.e., RTLD_NOW|RTLD_LOCAL.