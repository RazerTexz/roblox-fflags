#include <dlfcn.h>
#include <pthread.h>
#include <string.h>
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

    struct Entry** start_addr = dlsym(handle, "__start_ls_rbx_fflags");
    struct Entry** stop_addr = dlsym(handle, "__stop_ls_rbx_fflags");
    for (struct Entry** cur_addr = start_addr; cur_addr < stop_addr; ++cur_addr) {
        struct Entry* entry = *cur_addr;
        if (entry == nullptr) continue;

        if (strcmp(entry->name, "ReduceCPUWhenBG") == 0 || strcmp(entry->name, "DebugGraphicsDisableVulkan") == 0 || strcmp(entry->name, "DebugForceAnisoOff") == 0 || strcmp(entry->name, "DebugRenderDisableWangMobile") == 0 || strcmp(entry->name, "FRMDisableCloudsAtLowQL") == 0 || strcmp(entry->name, "RenderConstantFogAtLowQL") == 0 || strcmp(entry->name, "RenderParticlesCapNonVisibleEmission") == 0) {
            *(bool*) entry->value = true;
        } else if (strcmp(entry->name, "FRMMinGrassDistance") == 0 || strcmp(entry->name, "FRMMaxGrassDistance") == 0 || strcmp(entry->name, "RobloxGuiBlurIntensity") == 0) {
            *(int*) entry->value = 0;
        } else if (strcmp(entry->name, "DebugForceMSAASamples") == 0 || strcmp(entry->name, "DebugFRMOptionalMSAALevelOverride") == 0 || strcmp(entry->name, "DebugFRMQualityLevelOverride") == 0) {
            *(int*) entry->value = 1;
        } else if (strcmp(entry->name, "DebugTextureManagerSkipMips") == 0) {
            *(int*) entry->value = 2;
        } else if (strcmp(entry->name, "DebugAdditionalNumberOfMipsToSkipForNonAlbedoTextures") == 0) {
            *(int*) entry->value = 4;
        } else if (strcmp(entry->name, "ViewportFrameMaxSize") == 0) {
            *(int*) entry->value = 256;
        } else if (strcmp(entry->name, "DebugDynamicRenderKiloPixels") == 0) {
            *(int*) entry->value = 415; // 432x960
        }
    }

    dlclose(handle);
    return nullptr;
}

[[gnu::constructor]] static void constructor() {
    pthread_t thread_id;
    if (pthread_create(&thread_id, nullptr, thread_func, nullptr) == 0) {
        pthread_detach(thread_id);
    }
}
