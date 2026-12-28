#include "platform/path.h"
#include "platform/platform.h"

#include <sys/stat.h>
#if defined(PLATFORM_WII) || defined(PLATFORM_3DS) || defined(PLATFORM_XBOX) || defined(PLATFORM_WEB)
#include <unistd.h>
#endif
#if defined(PLATFORM_GC)
#include "platform/gc/gc.h"
#endif
#if defined(PLATFORM_3DS)
#include <3ds.h>
#endif

#include <cstdio>
#include <cstring>

#if defined(PLATFORM_XBOX)
#define XBOX_SAVES "E:/UDATA/4d434f47/"
#endif
#if defined(PLATFORM_3DS)
#define CTR_SD "sdmc:/3ds/mcoldgen/"
static char g_base[256] = CTR_SD;

static bool s_installed = false;
#elif defined(PLATFORM_WII)
static char g_base[256] = "sd:/mcwii/";
#else
static char g_base[256] = "ms0:/PSP/GAME/MCPSP/";
#endif

void pathInit(const char* argv0) {
#if defined(PLATFORM_PC)

    (void)argv0;
    strcpy(g_base, "./");
    return;
#endif
#if defined(PLATFORM_XBOX)
    (void)argv0;
    strcpy(g_base, "D:/");
    mkdir("E:/UDATA", 0777);
    mkdir(XBOX_SAVES, 0777);
    return;
#endif
#if defined(PLATFORM_GC)
    (void)argv0;
    strcpy(g_base, gcAssetBase());
    mkdir(gcSaveBase(), 0777);
    if (chdir(g_base) != 0) printf("path: no folder %s\n", g_base);
    return;
#endif
#if defined(PLATFORM_3DS)
    if (!envIsHomebrew() && R_SUCCEEDED(romfsInit())) {
        s_installed = true;
        strcpy(g_base, "romfs:/");
        mkdir("sdmc:/3ds", 0777);
        mkdir("sdmc:/3ds/mcoldgen", 0777);
        if (chdir(g_base) != 0) printf("path: no folder %s\n", g_base);
        return;
    }
#endif
#if defined(PLATFORM_WII) || defined(PLATFORM_3DS)

    if (argv0 && strchr(argv0, ':') && strrchr(argv0, '/')) {
        strncpy(g_base, argv0, sizeof(g_base) - 1);
        g_base[sizeof(g_base) - 1] = '\0';
        strrchr(g_base, '/')[1] = '\0';
    }
    if (chdir(g_base) == 0) return;
#if defined(PLATFORM_3DS)
    strcpy(g_base, CTR_SD);
#else
    strcpy(g_base, "sd:/apps/mcwii/");
#endif
    if (chdir(g_base) != 0) printf("path: no folder %s\n", g_base);
    return;
#endif
    if (!argv0 || !argv0[0])
        return;
    strncpy(g_base, argv0, sizeof(g_base) - 1);
    g_base[sizeof(g_base) - 1] = '\0';

    char* slash = strrchr(g_base, '/');
    if (slash)
        slash[1] = '\0';
#if defined(PLATFORM_PS2)

    else if ((slash = strrchr(g_base, ':')))
        slash[1] = '\0';
#endif
}

#if defined(PLATFORM_ANDROID)
char g_userBase[256] = "./";
#endif

const char* assetPath(const char* rel) {
    static char buf[320];
#if defined(PLATFORM_WEB)
    // User-provided Minecraft files live in persistent storage. Prefer them
    // over the small set of source-controlled placeholder assets.
    if (rel && strncmp(rel, "data/", 5) == 0) {
        snprintf(buf, sizeof(buf), "/persistent/%s", rel);
        if (access(buf, F_OK) == 0) return buf;
    }
#endif
#if defined(PLATFORM_XBOX)
    if (!strncmp(rel, "data/texturepacks", 17) || !strncmp(rel, "data/skinpacks", 14)) {
        snprintf(buf, sizeof(buf), XBOX_SAVES "%s", rel + 5);
        if (access(buf, F_OK) == 0) return buf;
    }
#endif
#if defined(PLATFORM_ANDROID)
    if (!strncmp(rel, "data/texturepacks", 17) || !strncmp(rel, "data/skinpacks", 14)) {
        snprintf(buf, sizeof(buf), "%s%s", g_userBase, rel + 5);
        return buf;
    }
#endif
#if defined(PLATFORM_3DS)
    if (s_installed && (!strncmp(rel, "data/texturepacks", 17) || !strncmp(rel, "data/skinpacks", 14))) {
        snprintf(buf, sizeof(buf), CTR_SD "%s", rel);
        return buf;
    }
#endif
    snprintf(buf, sizeof(buf), "%s%s", g_base, rel);
#if defined(PLATFORM_3DS)

    if (s_installed && access(buf, F_OK) != 0) snprintf(buf, sizeof(buf), CTR_SD "%s", rel);
#endif
    return buf;
}

const char* savePath(const char* rel) {
#if defined(PLATFORM_WEB)
    static char web[320];
    snprintf(web, sizeof(web), "/persistent/%s", rel ? rel : "");
    return web;
#endif
#if defined(PLATFORM_XBOX)
    static char xb[320];
    snprintf(xb, sizeof(xb), XBOX_SAVES "%s", rel);
    return xb;
#endif
#if defined(PLATFORM_GC)
    static char buf[320];
    snprintf(buf, sizeof(buf), "%s%s", gcSaveBase(), rel);
    return buf;
#endif
#if defined(PLATFORM_ANDROID)
    static char buf[320];
    snprintf(buf, sizeof(buf), "%s%s", g_userBase, rel);
    return buf;
#endif
#if defined(PLATFORM_3DS)
    if (s_installed) {
        static char buf[320];
        snprintf(buf, sizeof(buf), CTR_SD "%s", rel);
        return buf;
    }
#endif
    return assetPath(rel);
}

const char* pathDevice(void) {
#if defined(PLATFORM_WEB)
    return "/persistent";
#endif
#if defined(PLATFORM_3DS)
    return "sdmc:";
#endif
    static char dev[16];
    const char* colon = strchr(g_base, ':');
    if (!colon || (size_t)(colon - g_base) >= sizeof(dev) - 1) return "ms0:";
    const size_t n = (size_t)(colon - g_base) + 1;
    memcpy(dev, g_base, n);
    dev[n] = '\0';
    return dev;
}

void savePathInit(void) {
    mkdir(savePath("saves"), 0777);
}
