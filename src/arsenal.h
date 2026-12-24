// Weapons the player owns that do not fit in the game's one-weapon-per-slot table.
#pragma once
#include "engine.h"

class Arsenal {
public:
    Arsenal() { clear(); }
    void clear() { for (int& a : ammo_) a = kNone; }
    bool has(int type) const { return valid(type) && ammo_[type] != kNone; }
    int ammo(int type) const { return has(type) ? ammo_[type] : 0; }
    bool empty() const { for (int a : ammo_) if (a != kNone) return false; return true; }
    void set(int type, int ammo) { if (valid(type)) ammo_[type] = clampAmmo(ammo); }
    void add(int type, int ammo) { set(type, clampAmmo(ammo) + this->ammo(type)); }
    int take(int type) { const int a = ammo(type); if (valid(type)) ammo_[type] = kNone; return a; }

    static bool valid(int type) { return type > 0 && type < engine::kWeaponTypes; }
    static bool isMelee(int type) { return type <= engine::kLastMeleeType; }
    static bool usable(int type, int ammo) { return type != 0 && (isMelee(type) || ammo > 0); }

private:
    static constexpr int kNone = -1;
    static int clampAmmo(int a) { return a < 0 ? 0 : a > engine::kMaxAmmo ? engine::kMaxAmmo : a; }
    int ammo_[engine::kWeaponTypes];
};
