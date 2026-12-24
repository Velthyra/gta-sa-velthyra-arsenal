#define _CRT_SECURE_NO_WARNINGS
#include "savefile.h"
#include <windows.h>
#include <stdio.h>

namespace {
constexpr int kVersion = 1;

struct File {
    FILE* f;
    File(const char* path, const char* mode) : f(fopen(path, mode)) {}
    ~File() { if (f) fclose(f); }
};

bool sidecarPath(const char* gameSavePath, char (&out)[MAX_PATH + 16]) {
    return _snprintf_s(out, _TRUNCATE, "%s.velthyra", gameSavePath) > 0;
}

bool hashFile(const char* path, unsigned& hash) {
    File file(path, "rb");
    if (!file.f) return false;
    hash = 2166136261u;   // FNV-1a
    unsigned char buffer[4096];
    for (size_t n; (n = fread(buffer, 1, sizeof buffer, file.f)) > 0;)
        for (size_t i = 0; i < n; ++i) hash = (hash ^ buffer[i]) * 16777619u;
    return !ferror(file.f);
}
}

bool savefile::write(const char* gameSavePath, const Arsenal& arsenal) {
    char path[MAX_PATH + 16];
    unsigned hash;
    if (!sidecarPath(gameSavePath, path) || !hashFile(gameSavePath, hash)) return false;
    FILE* f = fopen(path, "w");
    if (!f) return false;
    bool ok = fprintf(f, "VelthyraArsenal %d %08x\n", kVersion, hash) > 0;
    for (int type = 1; type < engine::kWeaponTypes; ++type)
        if (arsenal.has(type)) ok = fprintf(f, "%d %d\n", type, arsenal.ammo(type)) > 0 && ok;
    return fclose(f) == 0 && ok;
}

bool savefile::read(const char* gameSavePath, Arsenal& arsenal) {
    arsenal.clear();
    char path[MAX_PATH + 16];
    unsigned expected, actual;
    int version;
    if (!sidecarPath(gameSavePath, path)) return false;
    File file(path, "r");
    if (!file.f) return false;
    if (fscanf(file.f, "VelthyraArsenal %d %x", &version, &expected) != 2 || version != kVersion) return false;
    if (!hashFile(gameSavePath, actual) || actual != expected) return false;
    for (int type, ammo; fscanf(file.f, "%d %d", &type, &ammo) == 2;)
        if (Arsenal::usable(type, ammo)) arsenal.set(type, ammo);
    return true;
}
