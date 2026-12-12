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

        unsigned long long val_1 = *(unsigned long long*)((unsigned char*) cur + 0x10);
        unsigned long long val_2 = *(unsigned long long*)((unsigned char*) cur + 0x18);
        unsigned long long val_3 = *(unsigned long long*)((unsigned char*) cur + 0x20);
        unsigned long long val_4 = *(unsigned long long*)((unsigned char*) cur + 0x28);
        fprintf(file, "[%s] +10=%016llx +18=%016llx +20=%016llx +28=%016llx\n", name, val_1, val_2, val_3, val_4);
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
