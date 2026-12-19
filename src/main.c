#include <dlfcn.h>
#include <jni.h>
#include <pthread.h>
#include <stdint.h>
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

    for (struct Entry** cur_addr = start_addr; cur_addr < stop_addr; ++cur_addr) {
        struct Entry* entry = *cur_addr;
        if (entry == nullptr) continue;

        if (strcmp(entry->name, "DebugForceAnisoOff") == 0 || strcmp(entry->name, "FRMDisableCloudsAtLowQL") == 0 || strcmp(entry->name, "RenderConstantFogAtLowQL") == 0 || strcmp(entry->name, "RenderParticlesCapNonVisibleEmission") == 0) {
            *(bool*) entry->value = true;
        } else if (strcmp(entry->name, "FRMMinGrassDistance") == 0 || strcmp(entry->name, "FRMMaxGrassDistance") == 0 || strcmp(entry->name, "RobloxGuiBlurIntensity") == 0) {
            *(int32_t*) entry->value = 0;
        } else if (strcmp(entry->name, "DebugForceMSAASamples") == 0 || strcmp(entry->name, "DebugFRMOptionalMSAALevelOverride") == 0 || strcmp(entry->name, "DebugFRMQualityLevelOverride") == 0) {
            *(int32_t*) entry->value = 1;
        } else if (strcmp(entry->name, "DebugTextureManagerSkipMips") == 0 || strcmp(entry->name, "RenderTextureProcessingBudgetMilliseconds") == 0 || strcmp(entry->name, "SceneUpdaterProcessPendingPartsBudgetMs") == 0 || strcmp(entry->name, "FastClusterUpdateWaitingBudgetMs") == 0 || strcmp(entry->name, "GfxPartInvalidationBudgetMs") == 0) {
            *(int32_t*) entry->value = 2;
        } else if (strcmp(entry->name, "DebugAdditionalNumberOfMipsToSkipForNonAlbedoTextures") == 0) {
            *(int32_t*) entry->value = 4;
        } else if (strcmp(entry->name, "RenderMeshOrphanBudgetMB") == 0) {
            *(int32_t*) entry->value = 16;
        } else if (strcmp(entry->name, "DefaultMeshCacheSizeMB") == 0) {
            *(int32_t*) entry->value = 128;
        } else if (strcmp(entry->name, "ViewportFrameMaxSize") == 0) {
            *(int32_t*) entry->value = 256;
        } else if (strcmp(entry->name, "DebugDynamicRenderKiloPixels") == 0) {
            *(int32_t*) entry->value = 288; // 360x800
        }
    }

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
