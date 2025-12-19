#include "GlobalVars.hpp"

IDirect3DDevice9* g_pD3Device = nullptr;
bool g_bUnloading = false;

// Меню
bool g_bMenuOpen = false;
bool g_bESPEnabled = true;
bool g_bESPBoxes = true;
bool g_bESPNames = false;
bool g_bESPHealth = true;
bool g_bBhopEnabled = false;
