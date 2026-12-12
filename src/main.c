#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

enum Type : unsigned int {
    BOOL = 0,
    INT = 2
};

struct Entry {
    const char* name;
    unsigned long long length;
    void* value;
    char kind[4];
    enum Type type;
};

static void* thread_func(void* arg) {
    void* handle = nullptr;
    while ((handle = dlopen("libroblox.so", RTLD_NOLOAD)) == nullptr) {
        usleep(1000);
    }

    FILE* file = fopen("/storage/emulated/0/Android/data/com.roblox.client/files/roblox_fflags.txt", "w");
    if (file == nullptr) return nullptr;

    struct Entry** start_addr = dlsym(handle, "__start_ls_rbx_fflags");
    struct Entry** stop_addr = dlsym(handle, "__stop_ls_rbx_fflags");
    for (struct Entry** cur_addr = start_addr; cur_addr < stop_addr; ++cur_addr) {
        struct Entry* entry = *cur_addr;
        if (entry == nullptr) continue;

        if (entry->type == BOOL) {
            fprintf(file, "%s %s\n", entry->name, *(bool*) entry->value ? "true" : "false");
        } else if (entry->type == INT) {
            fprintf(file, "%s %d\n", entry->name, *(int*) entry->value);
        } else {
            fprintf(file, "%s\n", entry->name);
        }
    }

    fclose(file);
    dlclose(handle);
    return nullptr;
}

[[gnu::constructor]] static void constructor() {
    pthread_t thread_id;
    if (pthread_create(&thread_id, nullptr, thread_func, nullptr) == 0) {
        pthread_detach(thread_id);
    }
}
