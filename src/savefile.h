// Stores the extra weapons next to the GTA save, tied to that exact save by a hash.
#pragma once
#include "arsenal.h"

namespace savefile {
bool write(const char* gameSavePath, const Arsenal& arsenal);
bool read(const char* gameSavePath, Arsenal& arsenal);   // leaves arsenal empty on any mismatch
}
