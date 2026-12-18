#include <dlfcn.h>
#include <jni.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

struct Entry {
    const char* name;
    size_t length;
    void* value;
    uint32_t kind;
    uint32_t type;
};

static void* tfn(void*) {
    void* handle = nullptr;
    while ((handle = dlopen("libroblox.so", RTLD_LAZY | RTLD_NOLOAD)) == nullptr) {
        nanosleep(&(struct timespec){0, 1000000}, nullptr);
    }

    struct Entry** start_addr = dlsym(handle, "__start_ls_rbx_fflags");
    struct Entry** stop_addr = dlsym(handle, "__stop_ls_rbx_fflags");
    if (start_addr == nullptr || stop_addr == nullptr) return nullptr;

    FILE* file = fopen("/storage/emulated/0/Android/data/com.roblox.client/files/librobloxfflags.txt", "w");
    if (file == nullptr) return nullptr;

    for (struct Entry** cur_addr = start_addr; cur_addr < stop_addr; ++cur_addr) {
        struct Entry* entry = *cur_addr;
        if (entry == nullptr) continue;

        if (entry->type == 0) { // bool
            fprintf(file, "%s %s\n", entry->name, *(bool*) entry->value ? "true" : "false");
        } else if (entry->type == 2) { // int
            fprintf(file, "%s %d\n", entry->name, *(int*) entry->value);
        }
    }

    fclose(file);
    dlclose(handle);
    return nullptr;
}

jint JNICALL JNI_OnLoad(JavaVM* vm, void* reserved) {
    pthread_t tid;
    if (pthread_create(&tid, nullptr, tfn, nullptr) == 0) {
        pthread_detach(tid);
    }

    return JNI_VERSION_1_6;
}
