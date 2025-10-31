#include "hotreload.h"
#include <stdio.h>
#include <dlfcn.h>

plug_update_t plug_update = NULL;
plug_init_t plug_init = NULL;

bool reload_libplug(void)
{
    static void *libplug = NULL;
    static const char *lib_name = "./libplug.so";

    if (libplug != NULL) {
        dlclose(libplug);
        libplug = NULL;
    }

    libplug = dlopen(lib_name, RTLD_NOW);
    if (libplug == NULL) {
        fprintf(stderr, "Could not load %s: %s\n", lib_name, dlerror());
        plug_init = NULL;
        plug_update = NULL;
        return false;
    }

    plug_init = (plug_init_t)dlsym(libplug, "plug_init_imp");
    if (plug_init == NULL) {
        fprintf(stderr, "Could not find plug_init_imp: %s\n", dlerror());
        dlclose(libplug);
        libplug = NULL;
        plug_update = NULL;
        return false;
    }

    plug_update = (plug_update_t)dlsym(libplug, "plug_update_imp");
    if (plug_update == NULL) {
        fprintf(stderr, "Could not find plug_update_imp: %s\n", dlerror());
        dlclose(libplug);
        libplug = NULL;
        plug_init = NULL;
        return false;
    }

    printf("Plugin reloaded successfully!\n");
    return true;
}
