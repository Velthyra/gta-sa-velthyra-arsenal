// Interface to the game. The implementation ships precompiled in lib/engine.lib.
#pragma once

struct Ped;

namespace engine {
constexpr int kWeaponTypes = 47;     // 0..46
constexpr int kWeaponSlots = 13;
constexpr int kLastMeleeType = 15;   // no ammo needed up to the cane
constexpr int kSatchel = 39;
constexpr int kMaxAmmo = 99999;

struct WeaponState { int type; int ammo; };
enum class Removal { Final, Mission, Cutscene };   // missions and cutscenes hand the weapons back

// What the mod is told by the game. Every handler is called for the player only.
struct Events {
    unsigned (*beforeGive)(Ped*, int type, unsigned ammo);   // returns the ammo to hand over
    bool (*pickup)(Ped*, int type, unsigned ammo);           // true: the mod took it
    bool (*collectsWithoutKey)(int type, int slot);
    void (*removeAll)(Ped*, Removal);
    void (*remove)(int type);
    bool (*addAmmo)(Ped*, int type, unsigned ammo);          // true: the mod handled it
    bool (*setAmmo)(Ped*, int type, unsigned ammo);
    bool (*frame)(Ped*, int direction);                      // wheel -1, 0, 1; true: weapon already changed
    int (*extraAmmo)(Ped*, int type);                        // -1 when the weapon is not stored
    void (*select)(Ped*, int type);
    void (*restart)();
    void (*saved)(const char* path);
    void (*loaded)(const char* path);
};
bool install(const Events& events);   // false and no change at all when the game version is not supported

WeaponState weapon(Ped* ped, int slot);
void emptyAmmo(Ped* ped, int slot);
int activeSlot(Ped* ped);
int weaponSlot(int type);
bool loadModels(int type);
void equip(Ped* ped, int type, int ammo);   // replaces whatever is in the weapon's slot
bool attached(Ped* ped);
bool canSwitch(Ped* ped);
int rampageWeapon();                        // weapon lent by a running rampage, 0 if none
}
