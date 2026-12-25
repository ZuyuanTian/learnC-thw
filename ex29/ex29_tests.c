#include <stdio.h>
#include <stdlib.h>
#include "dbg.h"
#include <dlfcn.h>

typedef int (*lib_function)(const char *data, const int len);


int main()
{
    char *lib_file = "./build/libex29.so";
    char *func_to_run[4] = {"print_a_message","uppercase","lowercase","fail_on_purpose"};
    char *data[4] = {"hello there", "hello there", "HELLO thERE", "I fail"};
    int len[4] = {10,11,12,13};

    void *lib = dlopen(lib_file, RTLD_NOW);
    check(lib != NULL, "Failed to open the library %s: %s", lib_file, dlerror());
    
    int rc = 1;

    for(int i = 0;i < 4; i++)
    {
        lib_function func = dlsym(lib, func_to_run[i]);
        check(func != NULL, "Did not find %s function in the library %s: %s", func_to_run[i], lib_file, dlerror());
        
        rc = func(data[i],len[i]);
        check(rc == 0, "Function %s return %d for data: %s and %d", func_to_run[i], rc, data[i], len[i]);
    }
    
    rc = dlclose(lib);
    check(rc == 0, "Failed to close %s", lib_file);
    return 0;
error:
    return 1;
}