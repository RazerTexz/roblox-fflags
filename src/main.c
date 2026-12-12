#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

static void* thread_func(void* arg) {
    void* handle = nullptr;
    while ((handle = dlopen("libroblox.so", RTLD_NOLOAD)) == nullptr) {
        usleep(1000);
    }

    FILE* file = fopen("/storage/emulated/0/Android/data/com.roblox.client/files/roblox_fflags.txt", "w");
    if (file == nullptr) return nullptr;

    void** start_addr = dlsym(handle, "__start_ls_rbx_fflags");
    void** stop_addr = dlsym(handle, "__stop_ls_rbx_fflags");
    for (void** cur_addr = start_addr; cur_addr < stop_addr; ++cur_addr) {
        void* cur = *cur_addr;
        if (cur == nullptr) continue;

        const char* name = *(const char**) cur;
        if (name == nullptr) continue;

        unsigned long long val = *(unsigned long long*)((unsigned char*) cur + 0x08);
        if (val == nullptr) continue;

        fprintf(file, "[%s] 0x08 = 0x%llx (%llu)\n", name, val, val);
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
