// Velthyra Arsenal: lets CJ carry every weapon at once instead of one per slot (GTA SA 1.0 US).
// The game's table keeps one weapon per slot; the others wait in an Arsenal and are swapped in.
#define _CRT_SECURE_NO_WARNINGS
#include "arsenal.h"
#include "engine.h"
#include "savefile.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

namespace {
using engine::WeaponState;

constexpr int kFirstSlot = 1, kLastSlot = 9;   // melee .. camera/spray; gifts, parachute, detonator stay vanilla

Arsenal g_arsenal;
bool g_autoPickup = true;
char g_dir[MAX_PATH];

// Missions may take all weapons and hand them back one by one from their own list of slots.
struct Parked {
    bool active;
    Arsenal arsenal;
    WeaponState first[engine::kWeaponSlots];    // loadout at the first removal
    WeaponState latest[engine::kWeaponSlots];   // and at the most recent one
} g_parked;

void log(const char* message, const char* detail = "") {
    char path[MAX_PATH + 16];
    _snprintf_s(path, _TRUNCATE, "%sVelthyraArsenal.log", g_dir);
    FILE* f = fopen(path, "a");
    if (!f) return;
    fprintf(f, "%s%s\n", message, detail);
    fclose(f);
}

int managedSlot(int type) {   // -1 when the slot is left to the game
    if (!Arsenal::valid(type)) return -1;
    const int slot = engine::weaponSlot(type);
    return slot >= kFirstSlot && slot <= kLastSlot ? slot : -1;
}
// During a rampage the game lends a gun and later wipes that slot, so the slot must be left alone.
bool lentByRampage(int slot) {
    const int type = engine::rampageWeapon();
    return type && slot == managedSlot(type);
}
bool usable(const WeaponState& w) { return Arsenal::usable(w.type, w.ammo); }
bool storedOnly(Ped* ped, int type) {
    const int slot = g_arsenal.has(type) ? managedSlot(type) : -1;
    return slot >= 0 && engine::weapon(ped, slot).type != type;
}

// Puts a stored weapon into its slot and stores the one that was there.
bool bringOut(Ped* ped, int type) {
    const int slot = managedSlot(type);
    if (slot < 0 || lentByRampage(slot) || !g_arsenal.has(type) || !engine::loadModels(type)) return false;
    const WeaponState old = engine::weapon(ped, slot);
    engine::equip(ped, type, g_arsenal.take(type));
    if (usable(old)) g_arsenal.set(old.type, old.ammo);
    return true;
}

// Nearest stored weapon of the slot after (direction 1) or before (-1) the given type; 0 if none.
int neighbour(int slot, int type, int direction) {
    for (int t = type + direction; Arsenal::valid(t); t += direction)
        if (g_arsenal.has(t) && managedSlot(t) == slot) return t;
    return 0;
}

// A slot that ran dry gets the next stored weapon of its kind.
void refillEmptySlots(Ped* ped) {
    if (engine::attached(ped)) return;
    for (int slot = kFirstSlot; slot <= kLastSlot; ++slot) {
        const WeaponState w = engine::weapon(ped, slot);
        if (usable(w)) continue;
        const bool inHand = slot == engine::activeSlot(ped);
        if (inHand && (w.type == engine::kSatchel || !engine::canSwitch(ped))) continue;
        if (const int type = neighbour(slot, 0, 1)) bringOut(ped, type);
    }
}

// Returns true when the change happened inside the current slot.
bool cycle(Ped* ped, int direction) {
    const int current = engine::activeSlot(ped);
    if (current >= kFirstSlot && current <= kLastSlot)
        if (const int type = neighbour(current, engine::weapon(ped, current).type, direction))
            return bringOut(ped, type);

    // The game is about to move to another slot: enter it from the matching end.
    int slot = current;
    for (int i = 0; i < engine::kWeaponSlots; ++i) {
        slot = (slot + direction + engine::kWeaponSlots) % engine::kWeaponSlots;
        if (slot == 0) return false;
        if (usable(engine::weapon(ped, slot))) break;
    }
    const int end = direction > 0 ? 0 : engine::kWeaponTypes;
    const int type = neighbour(slot, end, direction);
    const int inSlot = engine::weapon(ped, slot).type;
    if (type && (direction > 0 ? type < inSlot : type > inSlot)) bringOut(ped, type);
    return false;
}

bool contains(const WeaponState (&slots)[engine::kWeaponSlots], int type, unsigned ammo) {
    for (const WeaponState& w : slots)
        if (w.type == type && static_cast<unsigned>(w.ammo) == ammo) return true;
    return false;
}
void unparkIfReturned(int type, unsigned ammo) {
    if (!g_parked.active || !(contains(g_parked.first, type, ammo) || contains(g_parked.latest, type, ammo))) return;
    for (int t = 1; t < engine::kWeaponTypes; ++t)
        if (g_parked.arsenal.has(t)) g_arsenal.add(t, g_parked.arsenal.ammo(t));
    g_parked.active = false;
}
// A mission can take everything more than once before giving it back, so nothing parked is overwritten.
void park(Ped* ped) {
    for (int slot = 0; slot < engine::kWeaponSlots; ++slot) g_parked.latest[slot] = engine::weapon(ped, slot);
    if (!g_parked.active) {
        g_parked.active = true;
        g_parked.arsenal = g_arsenal;
        memcpy(g_parked.first, g_parked.latest, sizeof g_parked.first);
        return;
    }
    for (int t = 1; t < engine::kWeaponTypes; ++t)
        if (g_arsenal.has(t) && g_arsenal.ammo(t) >= g_parked.arsenal.ammo(t)) g_parked.arsenal.set(t, g_arsenal.ammo(t));
}

// ---- game events ----
unsigned onBeforeGive(Ped* ped, int type, unsigned ammo) {
    const int slot = managedSlot(type);
    if (slot < 0 || lentByRampage(slot)) return ammo;
    unparkIfReturned(type, ammo);
    const WeaponState w = engine::weapon(ped, slot);
    if (w.type != type && usable(w)) {
        g_arsenal.set(w.type, w.ammo);
        engine::emptyAmmo(ped, slot);   // otherwise the game pours these bullets into the new gun
    }
    return ammo + g_arsenal.take(type);
}
// Weapons picked up off the ground go to the arsenal when their slot is busy, so CJ keeps his gun in hand.
bool onPickup(Ped* ped, int type, unsigned ammo) {
    const int slot = g_autoPickup ? managedSlot(type) : -1;
    if (slot < 0 || !Arsenal::usable(type, ammo)) return false;
    const WeaponState w = engine::weapon(ped, slot);
    if (w.type == type || !usable(w)) return false;
    g_arsenal.add(type, ammo);
    return true;
}
bool onCollectsWithoutKey(int type, int slot) {
    return slot >= kFirstSlot && slot <= kLastSlot && (g_autoPickup || g_arsenal.has(type));
}
void onRemoveAll(Ped* ped, engine::Removal reason) {
    if (reason == engine::Removal::Cutscene) return;
    if (reason == engine::Removal::Final) g_parked.active = false;
    else if (!g_arsenal.empty()) park(ped);
    g_arsenal.clear();
}
void onRemove(int type) { g_arsenal.take(type); }
bool onAddAmmo(Ped* ped, int type, unsigned ammo) {
    if (!storedOnly(ped, type)) return false;
    g_arsenal.add(type, ammo);
    return true;
}
bool onSetAmmo(Ped* ped, int type, unsigned ammo) {
    if (!storedOnly(ped, type)) return false;
    if (Arsenal::usable(type, ammo)) g_arsenal.set(type, ammo);
    else g_arsenal.take(type);
    return true;
}
bool onFrame(Ped* ped, int direction) {
    if (g_arsenal.empty()) return false;
    refillEmptySlots(ped);
    return direction && engine::canSwitch(ped) && cycle(ped, direction);
}
int onExtraAmmo(Ped* ped, int type) { return storedOnly(ped, type) ? g_arsenal.ammo(type) : -1; }
void onSelect(Ped* ped, int type) {
    if (storedOnly(ped, type) && !engine::attached(ped)) bringOut(ped, type);
}
void onRestart() {
    g_arsenal.clear();
    g_parked.active = false;
}
void onSaved(const char* path) {
    if (!savefile::write(path, g_arsenal)) log("HATA: ek silahlar kaydedilemedi: ", path);
}
void onLoaded(const char* path) { savefile::read(path, g_arsenal); }

constexpr engine::Events kEvents = {
    onBeforeGive, onPickup, onCollectsWithoutKey, onRemoveAll, onRemove, onAddAmmo, onSetAmmo,
    onFrame, onExtraAmmo, onSelect, onRestart, onSaved, onLoaded,
};
}

BOOL WINAPI DllMain(HMODULE module, DWORD reason, void*) {
    if (reason != DLL_PROCESS_ATTACH) return TRUE;
    DisableThreadLibraryCalls(module);
    GetModuleFileNameA(module, g_dir, sizeof g_dir);
    if (char* slash = strrchr(g_dir, '\\')) slash[1] = 0;
    char path[MAX_PATH + 16];
    _snprintf_s(path, _TRUNCATE, "%sVelthyraArsenal.log", g_dir);
    DeleteFileA(path);
    _snprintf_s(path, _TRUNCATE, "%sVelthyraArsenal.ini", g_dir);
    g_autoPickup = GetPrivateProfileIntA("Ayarlar", "OtomatikAl", 1, path) != 0;
    if (engine::install(kEvents)) log("Velthyra Arsenal etkin, OtomatikAl=", g_autoPickup ? "1" : "0");
    else log("HATA: oyun surumu desteklenmiyor ya da baska bir mod ayni yeri degistirmis, eklenti kapali");
    return TRUE;
}
