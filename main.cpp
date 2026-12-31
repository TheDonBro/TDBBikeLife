// TDB Bike Life, by The Don Bro. The Bike Life part of TDB Hook as a mod of its own, with a vehicle spawner and My Garage.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <Windows.h>
#include <intrin.h>
#include <mmsystem.h>
#include <Xinput.h>
#include <objbase.h>
#include <xaudio2.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <iterator>
#include <map>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <utility>
#include <vector>

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "xaudio2.lib")

#include "natives.h"
#include "spawnlist.h"   // Generated vehicle catalogue (from the ViceHook repo, MIT)

// The game's weather types (from the ViceHook repo, MIT)
struct WeatherType { const char* name; const char* becomes; };   // becomes: the one the game sets for it
inline const WeatherType kWeatherTypes[] = {
    { "HIGHPRESSURE", "AM_HighPressure" },
    { "SUNNY", "AM_Sunny" },
    { "MISTY", "AM_misty" },
    { "FOG", "AM_Fog" },
    { "CLOUDS", "AM_clouds" },
    { "OVERCAST", "AM_OVERCAST" },
    { "OVERCASTDARK", "AM_MIXED_HEAVY" },
    { "DRIZZLE", "AM_Drizzle" },
    { "RAIN", "AM_Rain" },
    { "THUNDER", "AM_Thunder_Storm" },
    { "THUNDERSTORM", "AM_Thunder_Storm" },
    { "HURRICANE", "AM_Hurricane" },
    { "SHOWER", "AM_Shower" },
    { "SandStorm", "SandStorm" },
    { "CALIBRATION", "CALIBRATION" },
    { "AM_OVERCAST_LIGHT", "AM_OVERCAST_LIGHT" },
    { "AM_HighPressure", "AM_HighPressure" },
    { "AM_HighPressure_cool", "AM_HighPressure_cool" },
    { "AM_Clear", "AM_Clear" },
    { "AM_Clear_cool", "AM_Clear_cool" },
    { "AM_Sunny", "AM_Sunny" },
    { "AM_Misty", "AM_Misty" },
    { "AM_PatchyMist", "AM_PatchyMist" },
    { "AM_Fog", "AM_Fog" },
    { "AM_VeryFoggy", "AM_VeryFoggy" },
    { "AM_Scattered_Clouds", "AM_Scattered_Clouds" },
    { "AM_Clouds", "AM_Clouds" },
    { "AM_Mixed", "AM_Mixed" },
    { "AM_Mixed_Heavy", "AM_Mixed_Heavy" },
    { "AM_Overcast_Bright", "AM_Overcast_Bright" },
    { "AM_Overcast", "AM_Overcast" },
    { "AM_Haze", "AM_Haze" },
    { "AM_Haze_Cool", "AM_Haze_Cool" },
    { "AM_VeryHaze", "AM_VeryHaze" },
    { "AM_HeavyRain", "AM_HeavyRain" },
    { "AM_Rain", "AM_Rain" },
    { "AM_Shower", "AM_Shower" },
    { "AM_HeavyShowerA", "AM_HeavyShowerA" },
    { "AM_HeavyShowerB", "AM_HeavyShowerB" },
    { "AM_Drizzle", "AM_Drizzle" },
    { "AM_Thunder", "AM_Thunder" },
    { "AM_Thunder_Lightning", "AM_Thunder_Lightning" },
    { "AM_Thunder_Storm", "AM_Thunder_Storm" },
    { "AM_Tropical_Storm", "AM_Tropical_Storm" },
    { "AM_Hurricane", "AM_Hurricane" },
    { "AM_Convection", "AM_Convection" },
    { "AM_Seafog", "AM_Seafog" },
    { "AM_HighPressure_W", "AM_HighPressure_W" },
    { "AM_HighPressure_coolN_W", "AM_HighPressure_coolN_W" },
    { "AM_Clear_W", "AM_Clear_W" },
    { "AM_Clear_coolN_W", "AM_Clear_coolN_W" },
    { "AM_Sunny_W", "AM_Sunny_W" },
    { "AM_Mixed_W", "AM_Mixed_W" },
    { "AM_Misty_W", "AM_Misty_W" },
    { "AM_PatchyMist_W", "AM_PatchyMist_W" },
    { "AM_Fog_W", "AM_Fog_W" },
    { "AM_VeryFoggy_W", "AM_VeryFoggy_W" },
    { "AM_Overcast_Bright_W", "AM_Overcast_Bright_W" },
    { "AM_Scattered_Clouds_W", "AM_Scattered_Clouds_W" },
    { "AM_Drizzle_W", "AM_Drizzle_W" },
    { "AM_Shower_W", "AM_Shower_W" },
    { "AM_Convection_W", "AM_Convection_W" },
    { "AM_Seafog_W", "AM_Seafog_W" },
    { "AM_HighPressure_Sp", "AM_HighPressure_Sp" },
    { "AM_HighPressure_CoolN_Sp", "AM_HighPressure_CoolN_Sp" },
    { "AM_Clear_Sp", "AM_Clear_Sp" },
    { "AM_Sunny_Sp", "AM_Sunny_Sp" },
    { "AM_Scattered_Clouds_Sp", "AM_Scattered_Clouds_Sp" },
    { "AM_Mixed_Sp", "AM_Mixed_Sp" },
    { "AM_Overcast_Bright_Sp", "AM_Overcast_Bright_Sp" },
    { "AM_Clouds_Sp", "AM_Clouds_Sp" },
    { "AM_Drizzle_Sp", "AM_Drizzle_Sp" },
    { "AM_Rain_Sp", "AM_Rain_Sp" },
    { "AM_HeavyRain_Sp", "AM_HeavyRain_Sp" },
    { "AM_Shower_Sp", "AM_Shower_Sp" },
    { "AM_Shower_Clear_Sp", "AM_Shower_Clear_Sp" },
    { "AM_Shower_Mixed_Sp", "AM_Shower_Mixed_Sp" },
    { "AM_Shower_MixedH_Sp", "AM_Shower_MixedH_Sp" },
    { "AM_Shower_Thin_Sp", "AM_Shower_Thin_Sp" },
    { "AM_Shower_Thick_Sp", "AM_Shower_Thick_Sp" },
    { "AM_Convection_Sp", "AM_Convection_Sp" },
    { "AM_Misty_Sp", "AM_Misty_Sp" },
    { "AM_PatchyMist_Sp", "AM_PatchyMist_Sp" },
    { "AM_Fog_Sp", "AM_Fog_Sp" },
    { "AM_VeryFoggy_Sp", "AM_VeryFoggy_Sp" },
    { "AM_Seafog_Sp", "AM_Seafog_Sp" },
    { "AM_HighPressure_Su", "AM_HighPressure_Su" },
    { "AM_Clear_Su", "AM_Clear_Su" },
    { "AM_Sunny_Su", "AM_Sunny_Su" },
    { "AM_Clear_Cool_Su", "AM_Clear_Cool_Su" },
    { "AM_Scattered_Clouds_Su", "AM_Scattered_Clouds_Su" },
    { "AM_Scattered_Cool_Clouds_Su", "AM_Scattered_Cool_Clouds_Su" },
    { "AM_Clouds_Su", "AM_Clouds_Su" },
    { "AM_Haze_Su", "AM_Haze_Su" },
    { "AM_Haze_Cool_Su", "AM_Haze_Cool_Su" },
    { "AM_VeryHaze_Su", "AM_VeryHaze_Su" },
    { "AM_Mixed_Su", "AM_Mixed_Su" },
    { "AM_Mixed_Cool_Su", "AM_Mixed_Cool_Su" },
    { "AM_Mixed_Heavy_Su", "AM_Mixed_Heavy_Su" },
    { "AM_Overcast_Bright_Su", "AM_Overcast_Bright_Su" },
    { "AM_Overcast_Bright_Cool_Su", "AM_Overcast_Bright_Cool_Su" },
    { "AM_Overcast_Su", "AM_Overcast_Su" },
    { "AM_Rain_Su", "AM_Rain_Su" },
    { "AM_HeavyRain_Su", "AM_HeavyRain_Su" },
    { "AM_Shower_Su", "AM_Shower_Su" },
    { "AM_Shower_Clear_Su", "AM_Shower_Clear_Su" },
    { "AM_Shower_Mixed_Su", "AM_Shower_Mixed_Su" },
    { "AM_Shower_MixedH_Su", "AM_Shower_MixedH_Su" },
    { "AM_Shower_Thin_Su", "AM_Shower_Thin_Su" },
    { "AM_Shower_Thick_Su", "AM_Shower_Thick_Su" },
    { "AM_HeavyShowerA_Su", "AM_HeavyShowerA_Su" },
    { "AM_HeavyShowerB_Su", "AM_HeavyShowerB_Su" },
    { "AM_Drizzle_Su", "AM_Drizzle_Su" },
    { "AM_Thunder_Su", "AM_Thunder_Su" },
    { "AM_Thunder_Thick_Su", "AM_Thunder_Thick_Su" },
    { "AM_Thunder_Lightning_Su", "AM_Thunder_Lightning_Su" },
    { "AM_Thunder_Storm_Su", "AM_Thunder_Storm_Su" },
    { "AM_Tropical_Storm_Su", "AM_Tropical_Storm_Su" },
    { "AM_Convection_Su", "AM_Convection_Su" },
    { "AM_HighPressure_Au", "AM_HighPressure_Au" },
    { "AM_Clear_Au", "AM_Clear_Au" },
    { "AM_Clear_Cool_Au", "AM_Clear_Cool_Au" },
    { "AM_Sunny_Au", "AM_Sunny_Au" },
    { "AM_Scattered_Clouds_Au", "AM_Scattered_Clouds_Au" },
    { "AM_Scattered_Clouds_Cool_Au", "AM_Scattered_Clouds_Cool_Au" },
    { "AM_Clouds_Au", "AM_Clouds_Au" },
    { "AM_Mixed_Au", "AM_Mixed_Au" },
    { "AM_Mixed_Heavy_Au", "AM_Mixed_Heavy_Au" },
    { "AM_Haze_Au", "AM_Haze_Au" },
    { "AM_Overcast_Bright_Au", "AM_Overcast_Bright_Au" },
    { "AM_Overcast_Au", "AM_Overcast_Au" },
    { "AM_Rain_Au", "AM_Rain_Au" },
    { "AM_HeavyRain_Au", "AM_HeavyRain_Au" },
    { "AM_Shower_Au", "AM_Shower_Au" },
    { "AM_Shower_Clear_Au", "AM_Shower_Clear_Au" },
    { "AM_Shower_Mixed_Au", "AM_Shower_Mixed_Au" },
    { "AM_Shower_MixedH_Au", "AM_Shower_MixedH_Au" },
    { "AM_Shower_Thin_Au", "AM_Shower_Thin_Au" },
    { "AM_Shower_Thick_Au", "AM_Shower_Thick_Au" },
    { "AM_HeavyShowerA_Au", "AM_HeavyShowerA_Au" },
    { "AM_HeavyShowerB_Au", "AM_HeavyShowerB_Au" },
    { "AM_Drizzle_Au", "AM_Drizzle_Au" },
    { "AM_Thunder_Au", "AM_Thunder_Au" },
    { "AM_Thunder_Thick_Au", "AM_Thunder_Thick_Au" },
    { "AM_Thunder_Lightning_Au", "AM_Thunder_Lightning_Au" },
    { "AM_Thunder_Storm_Au", "AM_Thunder_Storm_Au" },
    { "AM_Tropical_Storm_Au", "AM_Tropical_Storm_Au" },
    { "AM_Hurricane_Au", "AM_Hurricane_Au" },
    { "AM_Misty_Au", "AM_Misty_Au" },
    { "AM_PatchyMist_Au", "AM_PatchyMist_Au" },
    { "AM_Fog_Au", "AM_Fog_Au" },
    { "AM_VeryFoggy_Au", "AM_VeryFoggy_Au" },
    { "AM_Convection_Au", "AM_Convection_Au" },
    { "AM_Seafog_Au", "AM_Seafog_Au" },
    { "AM_MISSION_StealSafe", "AM_MISSION_StealSafe" },
    { "AM_MISSION_Confront", "AM_MISSION_Confront" },
    { "AM_MISSION_Escort", "AM_MISSION_Escort" },
    { "AM_MISSION_EscortMB", "AM_MISSION_EscortMB" },
    { "AM_MISSION_Wheelchair", "AM_MISSION_Wheelchair" },
    { "AM_MISSION_LaunchParty", "AM_MISSION_LaunchParty" },
    { "AM_MISSION_Penthouse", "AM_MISSION_Penthouse" },
    { "AM_MISSION_Confront02", "AM_MISSION_Confront02" },
    { "AM_MISSION_Confront03", "AM_MISSION_Confront03" },
    { "AM_MISSION_Kidnap", "AM_MISSION_Kidnap" },
    { "AM_MISSION_KeysCookout", "AM_MISSION_KeysCookout" },
    { "AM_MISSION_AirportFinale", "AM_MISSION_AirportFinale" },
    { "AM_MISSION_TakenDeal", "AM_MISSION_TakenDeal" },
};

// The bigger and the smaller of two, handed back as they are. std::max and std::min give back an address instead, and Visual Studio's
// optimizer (v145) mixed one up with a number in SeatReach: the mod stopped on the first wheelie
template <class T> constexpr T ValMax(T a, T b) { return a < b ? b : a; }
template <class T> constexpr T ValMin(T a, T b) { return b < a ? b : a; }

namespace {

    // =========================================================================
    // Vice City 80s Hot-Pink & Black Layout & Palette (Normalized 0.0 .. 1.0)
    // =========================================================================
    constexpr float kMenuX = 0.016f;
    constexpr float kMenuY = 0.032f;
    constexpr float kMenuWidth = 0.225f;
    constexpr float kBorderX = 0.0016f;
    constexpr float kBorderY = 0.0028f;

    constexpr float kHeaderHeight = 0.068f;
    constexpr float kBannerExtra = 0.030f;   // Extra header height when a banner image is shown
    constexpr float kHeaderSubScale = 0.013f;
    constexpr int kBodyFont = 0;

    constexpr float kRowHeight = 0.033f;
    constexpr float kRowTextScale = 0.017f;
    constexpr float kRowTextPadX = 0.012f;
    constexpr float kRowTextPadY = 0.0075f;

    constexpr int kMaxVisibleRows = 12;   // Rows shown at once; longer pages scroll

    constexpr float kFooterHeight = 0.027f;
    constexpr float kFooterTextScale = 0.014f;

    constexpr float kDescGapY = 0.007f;
    constexpr float kDescHeight = 0.048f;
    constexpr float kDescBarWidth = 0.0028f;
    constexpr float kDescTextScale = 0.0145f;

    // Palette (0xRRGGBBAA)
    uint32_t kVicePink = 0xFF1E8AFF;     // Theme colour (changed in Settings)        // Signature 80s neon hot-pink
    uint32_t kVicePinkDim = 0xD91675CC;     // Subtle hot-pink border
    constexpr uint32_t kPureWhite = 0xFFFFFFFF;       // Crisp pure white
    constexpr uint32_t kMenuBg = 0x08080CEB;          // Deep obsidian black
    constexpr uint32_t kSelectedRowBg = 0xFFFFFFFF;   // Crisp white active bar
    constexpr uint32_t kSelectedText = 0x08080CFF;    // Deep black text on white bar
    constexpr uint32_t kNormalText = 0xFFFFFFFF;      // Pure white submenu text
    constexpr uint32_t kShadowText = 0x050508FF;      // Deep black 3D shadow
    constexpr uint32_t kStateOnColor = 0x2ECC71FF;    // Green [ON] badge
    constexpr uint32_t kStateOffColor = 0x9A8F9EFF;   // Muted gray-plum [OFF] badge

    // =========================================================================
    // Toast Notification Layout & Palette (Bottom-Left, Above Minimap)
    // =========================================================================
    constexpr float kToastX = 0.016f;
    constexpr float kToastY = 0.768f;
    constexpr float kToastWidth = 0.184f;
    constexpr float kToastHeight = 0.038f;
    constexpr float kToastBarOffsetX = 0.005f;
    constexpr float kToastBarOffsetY = 0.006f;
    constexpr float kToastBarWidth = 0.0028f;
    constexpr float kToastTextOffsetX = 0.014f;
    constexpr float kToastTextOffsetY = 0.010f;
    constexpr float kToastTextScale = 0.016f;

    constexpr ULONGLONG kToastDurationMs = 2500;
    constexpr ULONGLONG kToastFadeMs = 400;

    constexpr uint32_t kToastBgColor = 0x08080CEB;
    uint32_t kToastBorderColor = 0xD91675CC;
    constexpr uint32_t kToastTextColor = 0xFFFFFFFF;
    constexpr uint32_t kAccentOn = 0x2ECC71FF;
    constexpr uint32_t kAccentOff = 0xE74C3CFF;
    uint32_t kAccentAction = 0xFF1E8AFF;
    // =========================================================================
    // Menu & Custom Title Glyph Data Structures
    // =========================================================================
    enum class PageId {
        Main = 0,
        BikeLife,          // How the rider sits, moves and does tricks on a bike
        VehicleSpawner,    // My Garage, vehicle classes + spawner options
        SpawnGroups,       // Categories inside the chosen class
        SpawnModels,       // Vehicles inside the chosen category
        EngineSounds,      // Real recordings for the custom bikes
        CustomBikes,       // Bikes that are not the game's own
        Weather,           // Weather and the time of day
        WeatherTypes,      // Every weather type
        Garage,            // My Garage: your saved vehicles
        GarageCarPage,     // One saved vehicle
        Settings,
        Count
    };

    enum class ItemKind {
        Submenu,
        Toggle,
        Action,
        Cycle,     // < value > selector: left/right change it, A steps forward
        Header     // Section title row: not selectable
    };

    struct MenuItem {
        const char* label;
        const char* descLine1;
        const char* descLine2;
        ItemKind kind;
        PageId targetPage;   // Used when kind == Submenu
        bool* toggleState;   // Used when kind == Toggle
        void (*onActivate)();
        void (*onActivateIndexed)(int) = nullptr;  // Optional: activation with a parameter
        int param = 0;                             // Passed to onActivateIndexed
        // Cycle items: *cycleValue runs cycleMin..cycleMax (wrapping); onActivate is the change callback
        int* cycleValue = nullptr;
        int cycleMin = 0;
        int cycleMax = 0;
        int cycleStep = 1;
        const char* const* cycleNames = nullptr;   // Optional text per value (index = value - cycleMin)
    };

    struct ToastState {
        bool active = false;
        ULONGLONG expireTick = 0;
        uint32_t accentRgba = kAccentAction;
        char text[128] = {};
    };

    struct TitleSpan {
        float x;
        float y;
        float w;
        float h;
    };

    struct ViceTitleCache {
        bool built = false;
        float pixelW = 1.0f / 1920.0f;
        float pixelH = 1.0f / 1080.0f;
        std::vector<TitleSpan> spans;
    };

    // =========================================================================
    // Global State
    // =========================================================================
    std::atomic<bool> g_running{ true };
    ToastState g_toast{};
    ViceTitleCache g_viceTitle{};

    bool g_menuOpen = false;
    PageId g_currentPage = PageId::Main;
    int g_pageSelection[static_cast<int>(PageId::Count)] = {};

    // Player feature states
    bool g_godMode = false;
    ULONGLONG g_dirtyUntil = 0;   // Dirty / Muddy keeps re-applying until this time

    // Vehicle spawner state
    bool g_spawnInVehicle = true;       // Warp the player into the spawned vehicle
    bool g_spawnDeletePrev = true;      // Remove the previously spawned vehicle first
    Entity g_lastSpawnedVehicle{};
    int g_spawnClass = 0;               // Selected class (index into GetSpawnClasses())
    int g_spawnGroup = 0;               // Selected category (index into kVehicles.groups)
    int g_pageScroll[static_cast<int>(PageId::Count)] = {};

    WORD g_prevPadButtons = 0;
    ULONGLONG g_nextNavTick = 0;

    // ---- Settings (saved to a .cfg file beside the plugin)
    bool g_menuSounds = true;
    bool g_notifications = true;
    bool g_menuLive = true;   // Settings: features that read your controls keep working while the menu is open
    bool g_twoStrokeAlways = false;   // Engine Audio: every bike or quad that can have the 2-stroke gets it when you get on (saved)
    bool g_seatWheelie = true;        // Sit Down In Wheelies, for the add-on bikes (saved)
    int g_wheelieSit = 2;             // Wheelie Sit: how she sits in a wheelie, 0 as on the flat (saved)
    const char* const kWheelieSits[5] = { "Normal", "Relaxed", "Arse Back", "Attack", "Off The Side" };
    // back: how far back her hips go. up: off the seat. side: across it. lean: her back, forward is more. tilt: over to the right.
    // twist: the throttle shoulder forward. elbow: turned out. knee: apart. turn: how much of her goes into a turn. sway: how loose she is
    struct WheelieSit { float back, up, side, lean, tilt, twist, elbow, knee, turn, sway; };
    constexpr WheelieSit kWheelieSit[5] = {
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.080f, 0.006f, 0.0f, -0.17f, 0.0f, 0.12f, -0.10f, 0.22f, 0.70f, 1.6f },
        { 0.145f, 0.012f, 0.0f, -0.06f, 0.0f, 0.24f, 0.05f, 0.12f, 1.00f, 1.0f },
        { 0.110f, 0.030f, 0.0f, 0.12f, 0.0f, 0.20f, 0.55f, 0.15f, 1.35f, 0.6f },
        { 0.110f, 0.004f, -0.075f, -0.06f, -0.13f, 0.34f, 0.10f, 0.30f, 1.00f, 1.0f },
    };
    int g_fidget = 2;                 // Fidgeting: how much she moves about on the bike in a wheelie (saved)
    const char* const kFidgets[4] = { "Off", "A Bit", "Normal", "Loads" };
    int g_trickSpeed = 1;             // Trick Speed: how quickly she moves into a trick and out of it (saved)
    const char* const kTrickSpeeds[4] = { "Quick", "Realistic", "Slow", "Extra Slow" };
    constexpr float kTrickPace[4] = { 1.0f, 1.8f, 2.5f, 3.3f };       // how many times as long as Quick
    int g_jumpTrick = 1;              // Jump Tricks: the same, for in the air (saved)
    int g_seatTrick = 1;              // Wheelie Tricks: 0 off, 1 on B (and the d-pad), then that one in every wheelie, and last a different one each time (saved)
    int g_theme = 0;
    int g_titleStyle = 2;          // 0 Script (GDI font), 1 Plain (overlay font), 2 Banner image
    int g_bannerTex[5] = { -2, -2, -2, -2, -2 };   // Per theme: -2 not tried yet, -1 missing, else texture id
    int g_bannerTexDefault = -2;                   // banner.png, used when a theme has no banner of its own
    constexpr int kMenuKeyCount = 5;
    const int kMenuKeyChoices[kMenuKeyCount] = { VK_F1, VK_F2, VK_F3, VK_F4, VK_F6 };
    const char* const kMenuKeyNames[kMenuKeyCount] = { "F1", "F2", "F3", "F4", "F6" };
    int g_menuKeyIdx = 0;
    HMODULE g_hModule = nullptr;

    // ---- World
    bool g_freezeTime = false;
    int g_frozenHour = 12;
    int g_frozenMinute = 0;
    bool g_freezeWeather = false;
    Hash g_frozenWeatherHash = 0;   // the weather Freeze Weather holds, saved so it comes back at startup

    // =========================================================================
    // Vice City Script Title Rasterizer (Built Once, Cached as Scanline Spans)
    // =========================================================================
    int CALLBACK CheckFontInstalledProc(
        const LOGFONTA* /*lpelfe*/,
        const TEXTMETRICA* /*lpntme*/,
        DWORD /*fontType*/,
        LPARAM lParam
    ) {
        *reinterpret_cast<bool*>(lParam) = true;
        return 0; // Stop enumeration on first match
    }

    bool IsWindowsFontAvailable(HDC hdc, const char* faceName) {
        bool found = false;
        LOGFONTA lf{};
        lf.lfCharSet = DEFAULT_CHARSET;
        strcpy_s(lf.lfFaceName, sizeof(lf.lfFaceName), faceName);
        EnumFontFamiliesExA(hdc, &lf, CheckFontInstalledProc, reinterpret_cast<LPARAM>(&found), 0);
        return found;
    }

    void EnsureViceCityTitleBuilt() {
        if (g_viceTitle.built) {
            return;
        }
        g_viceTitle.built = true;

        int screenW = GetSystemMetrics(SM_CXSCREEN);
        int screenH = GetSystemMetrics(SM_CYSCREEN);
        if (screenW <= 0) screenW = 1920;
        if (screenH <= 0) screenH = 1080;

        g_viceTitle.pixelW = 1.0f / static_cast<float>(screenW);
        g_viceTitle.pixelH = 1.0f / static_cast<float>(screenH);

        const int bmpW = ValMax(120, static_cast<int>(kMenuWidth * static_cast<float>(screenW)));
        const int bmpH = ValMax(32, static_cast<int>(0.044f * static_cast<float>(screenH)));

        HDC hdc = CreateCompatibleDC(nullptr);
        if (!hdc) {
            return;
        }

        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = bmpW;
        bmi.bmiHeader.biHeight = -bmpH; // Top-down DIB
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        uint32_t* pixels = nullptr;
        HBITMAP hBmp = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, reinterpret_cast<void**>(&pixels), nullptr, 0);
        if (!hBmp || !pixels) {
            DeleteDC(hdc);
            return;
        }

        HGDIOBJ oldBmp = SelectObject(hdc, hBmp);
        std::memset(pixels, 0, static_cast<size_t>(bmpW) * static_cast<size_t>(bmpH) * sizeof(uint32_t));

        // Pick best installed Vice City 80s neon script font
        const char* kViceFonts[] = {
            "Rage Italic",
            "Brush Script MT",
            "Script MT Bold",
            "Mistral",
            "Segoe Script",
            "Impact"
        };

        const char* chosenFont = "Impact";
        for (const char* candidate : kViceFonts) {
            if (IsWindowsFontAvailable(hdc, candidate)) {
                chosenFont = candidate;
                break;
            }
        }

        const bool isFallbackImpact = (std::strcmp(chosenFont, "Impact") == 0);
        const int fontHeight = static_cast<int>(static_cast<float>(bmpH) * (isFallbackImpact ? 0.78f : 0.92f));

        HFONT hFont = CreateFontA(
            -fontHeight,
            0,
            0,
            0,
            isFallbackImpact ? FW_HEAVY : FW_BOLD,
            TRUE, // Slanted / italic Vice City style
            FALSE,
            FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY,
            DEFAULT_PITCH | FF_SCRIPT,
            chosenFont
        );

        HGDIOBJ oldFont = SelectObject(hdc, hFont);
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(255, 255, 255));

        RECT rc{ 0, 0, bmpW, bmpH };
        DrawTextA(hdc, "TDB Bike Life", -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        GdiFlush();

        // Run-length encode lit horizontal scanlines with full vertical overlap
        // so the dark drop-shadow cannot bleed through thin script strokes
        const float originX = kMenuX;
        const float originY = kMenuY + 0.004f;
        const float spanH = g_viceTitle.pixelH * 1.45f;

        for (int y = 0; y < bmpH; ++y) {
            const uint32_t* row = pixels + (y * bmpW);
            int x = 0;
            while (x < bmpW) {
                const uint8_t luma = static_cast<uint8_t>(row[x] & 0xFFu);
                if (luma >= 84) {
                    const int startX = x;
                    while (x < bmpW && static_cast<uint8_t>(row[x] & 0xFFu) >= 84) {
                        ++x;
                    }
                    const int runLen = x - startX;
                    TitleSpan span{};
                    span.x = originX + (static_cast<float>(startX) * g_viceTitle.pixelW);
                    span.y = originY + (static_cast<float>(y) * g_viceTitle.pixelH);
                    span.w = (static_cast<float>(runLen) + 0.35f) * g_viceTitle.pixelW;
                    span.h = spanH;
                    g_viceTitle.spans.push_back(span);
                }
                else {
                    ++x;
                }
            }
        }

        SelectObject(hdc, oldFont);
        DeleteObject(hFont);
        SelectObject(hdc, oldBmp);
        DeleteObject(hBmp);
        DeleteDC(hdc);
    }

    bool GetDataFile(char* out, size_t size, const char* name, bool createDir);   // defined with the settings code below

    // TDBBikeLife\Banners\banner_<theme number>.png (0 Hot Pink .. 4 Racing Red) if present, else Banners\banner.png.
    // Each is looked up once.
    int ResolveBannerTexture() {
        const int t = (g_theme >= 0 && g_theme < 5) ? g_theme : 0;
        char path[MAX_PATH + 40] = {};
        if (g_bannerTex[t] == -2) {
            g_bannerTex[t] = -1;
            char name[24] = {};
            sprintf_s(name, sizeof(name), "Banners\\banner_%d.png", t);
            if (GetDataFile(path, sizeof(path), name, false)) {
                g_bannerTex[t] = createTexture(path);
            }
        }
        int tex = g_bannerTex[t];
        if (tex < 0) {
            if (g_bannerTexDefault == -2) {
                g_bannerTexDefault = -1;
                if (GetDataFile(path, sizeof(path), "Banners\\banner.png", false)) {
                    g_bannerTexDefault = createTexture(path);
                }
            }
            tex = g_bannerTexDefault;
        }
        return tex;
    }

    bool BannerActive() {
        return g_titleStyle == 2 && ResolveBannerTexture() >= 0;
    }

    // The header is taller while a banner image is shown, so the picture is not squashed thin
    float HeaderHeight() {
        return kHeaderHeight + (BannerActive() ? kBannerExtra : 0.0f);
    }

    bool DrawBannerImage() {
        const int tex = ResolveBannerTexture();
        if (tex < 0) {
            return false;
        }
        // Fills the whole strip above the breadcrumb row, over the pink outline
        drawImage(tex, kMenuX - kBorderX, kMenuY - kBorderY,
            kMenuWidth + (kBorderX * 2.0f), 0.047f + kBannerExtra + kBorderY, 1.0f);
        return true;
    }

    void RenderViceCityHeaderTitle() {
        if (g_titleStyle == 2 && DrawBannerImage()) {
            return;
        }
        if (g_titleStyle == 1) {
            // Plain: the overlay's own font, with a hard drop shadow
            const float x = kMenuX + kMenuWidth * 0.5f;
            const float y = kMenuY + 0.008f;
            drawText("TDB BIKE LIFE", x + 0.0012f, y + 0.0020f, 0.030f, kShadowText, 1);
            drawText("TDB BIKE LIFE", x, y, 0.030f, kPureWhite, 1);
            return;
        }
        EnsureViceCityTitleBuilt();

        if (g_viceTitle.spans.empty()) {
            drawText("TDB Bike Life", kMenuX + 0.045f, kMenuY + 0.011f, 0.024f, kPureWhite, kBodyFont);
            return;
        }

        const float px = g_viceTitle.pixelW;
        const float py = g_viceTitle.pixelH;

        // Pass 1: Deep Black 80s 3D Drop-Shadow (+2.5px, +3.0px)
        for (const TitleSpan& s : g_viceTitle.spans) {
            drawRect(s.x + (px * 2.5f), s.y + (py * 3.0f), s.w, s.h, kShadowText);
        }

        // Pass 2: Deep Black Crisp Outline (+1px, +1px)
        for (const TitleSpan& s : g_viceTitle.spans) {
            drawRect(s.x + px, s.y + py, s.w, s.h, kShadowText);
        }

        // Pass 3: Solid Pure White Script Foreground matching submenu whites
        for (const TitleSpan& s : g_viceTitle.spans) {
            drawRect(s.x, s.y, s.w, s.h, kPureWhite);
        }
    }

    // =========================================================================
    // Drawing & Toast Notification Helpers
    // =========================================================================
    uint32_t ApplyAlphaScale(uint32_t rgba, float alphaScale) {
        const uint32_t baseAlpha = rgba & 0xFFu;
        const uint32_t scaledAlpha = static_cast<uint32_t>(static_cast<float>(baseAlpha) * alphaScale);
        return (rgba & 0xFFFFFF00u) | (scaledAlpha & 0xFFu);
    }

    void DrawOutlinedBox(float x, float y, float w, float h, uint32_t fillColor, uint32_t borderColor) {
        drawRect(x - kBorderX, y - kBorderY, w + (kBorderX * 2.0f), h + (kBorderY * 2.0f), borderColor);
        drawRect(x, y, w, h, fillColor);
    }

    void ShowNotification(const char* text, uint32_t accentRgba) {
        if (!g_notifications && accentRgba != kAccentOff) {
            return;   // errors are always shown
        }
        strcpy_s(g_toast.text, sizeof(g_toast.text), text);
        g_toast.accentRgba = accentRgba;
        g_toast.expireTick = GetTickCount64() + kToastDurationMs;
        g_toast.active = true;
    }

    void RenderNotification() {
        if (!g_toast.active) {
            return;
        }

        const ULONGLONG now = GetTickCount64();
        if (now >= g_toast.expireTick) {
            g_toast.active = false;
            return;
        }

        float alphaScale = 1.0f;
        const ULONGLONG remaining = g_toast.expireTick - now;
        if (remaining < kToastFadeMs) {
            alphaScale = static_cast<float>(remaining) / static_cast<float>(kToastFadeMs);
        }

        const uint32_t borderColor = ApplyAlphaScale(kToastBorderColor, alphaScale);
        const uint32_t bgColor = ApplyAlphaScale(kToastBgColor, alphaScale);
        const uint32_t barColor = ApplyAlphaScale(g_toast.accentRgba, alphaScale);
        const uint32_t textColor = ApplyAlphaScale(kToastTextColor, alphaScale);

        // as wide as what it says
        const float width = ValMax(kToastWidth, kToastTextOffsetX + 0.010f + 0.0044f * static_cast<float>(std::strlen(g_toast.text)));
        DrawOutlinedBox(kToastX, kToastY, width, kToastHeight, bgColor, borderColor);

        drawRect(
            kToastX + kToastBarOffsetX,
            kToastY + kToastBarOffsetY,
            kToastBarWidth,
            kToastHeight - (kToastBarOffsetY * 2.0f),
            barColor
        );

        drawText(
            g_toast.text,
            kToastX + kToastTextOffsetX,
            kToastY + kToastTextOffsetY,
            kToastTextScale,
            textColor,
            kBodyFont
        );
    }

    // =========================================================================
    // Entity & Vehicle Helpers
    // =========================================================================
    Entity GetPlayerVehicleSafe(bool notifyIfMissing) {
        const Entity playerPed = PLAYER::PLAYER_PED_ID();
        if (!ENTITY::DOES_ENTITY_EXIST(playerPed)) {
            return Entity{};
        }

        if (!PED::IS_PED_IN_ANY_VEHICLE(playerPed, FALSE, FALSE, FALSE)) {
            if (notifyIfMissing) {
                ShowNotification("Not in a Vehicle", kAccentOff);
            }
            return Entity{};
        }

        const Entity vehicle = PED::GET_VEHICLE_PED_IS_USING(playerPed, FALSE);
        if (!ENTITY::DOES_ENTITY_EXIST(vehicle)) {
            if (notifyIfMissing) {
                ShowNotification("Vehicle Not Found", kAccentOff);
            }
            return Entity{};
        }

        return vehicle;
    }

    // =========================================================================
    // Player Feature Actions
    // =========================================================================
    void ApplyGodMode(Entity playerPed, bool enabled) {
        const BOOL invincible = enabled ? TRUE : FALSE;
        const BOOL canBeDamaged = enabled ? FALSE : TRUE;
        ENTITY::SET_ENTITY_INVINCIBLE(playerPed, invincible);
        ENTITY::SET_ENTITY_CAN_BE_DAMAGED(playerPed, canBeDamaged);
    }

    void ToggleGodMode() {
        g_godMode = !g_godMode;
        const Entity playerPed = PLAYER::PLAYER_PED_ID();
        if (ENTITY::DOES_ENTITY_EXIST(playerPed)) {
            ApplyGodMode(playerPed, g_godMode);
        }
        ShowNotification(
            g_godMode ? "God Mode: ON" : "God Mode: OFF",
            g_godMode ? kAccentOn : kAccentOff
        );
    }

    // Part of Never Wanted: the other way to stop people attacking you. Every ped belongs to a relationship group (cops,
    // gangs, guards...) and the groups have feelings about each other. This sets how each of those groups feels about
    // yours to "like", in both directions, so they have no reason to be hostile. The ignore-player calls do not
    // reach everyone in this game, which is why peds still react.
    uint32_t Joaat(const char* text);

    // =========================================================================
    // Vehicle Feature Actions & Toggles
    // =========================================================================
    void RepairCurrentVehicle() {
        const Entity vehicle = GetPlayerVehicleSafe(true);
        if (!ENTITY::DOES_ENTITY_EXIST(vehicle)) {
            return;
        }

        VEHICLE::SET_VEHICLE_FIXED(vehicle);
        VEHICLE::SET_VEHICLE_BODY_HEALTH(vehicle, 1000.0f);
        VEHICLE::SET_VEHICLE_ENGINE_HEALTH(vehicle, 1000.0f);
        VEHICLE::SET_VEHICLE_PETROL_TANK_HEALTH(vehicle, 1000.0f);
        VEHICLE::SET_VEHICLE_DIRT_LEVEL(vehicle, 0.0f);
        VEHICLE::_SET_VEHICLE_MUD_LEVEL(vehicle, 0.0f);
        g_dirtyUntil = 0;
        GRAPHICS::WASH_DECALS_FROM_VEHICLE(vehicle, 1.0f);
        ShowNotification("Vehicle Fixed & Washed", kAccentAction);
    }

    // =========================================================================
    // Vehicle Spawner: Catalogue (driven by spawnlist.h -> kVehicles)
    // The 45 generated groups are folded into 6 classes so the menu stays short:
    // Vehicle Spawner > Class > Category > Vehicle
    // =========================================================================
    struct SpawnClass {
        const char* name;
        const char* crumb;       // Short uppercase name for the breadcrumb
        const char* descLine1;
        const char* descLine2;
    };

    constexpr int kSpawnClassCount = 6;

    const SpawnClass* GetSpawnClasses() {
        static const SpawnClass kClasses[kSpawnClassCount] = {
            { "Cars",                  "CARS",       "Sports, super, muscle, sedans, SUVs,",   "pickups and every other road car." },
            { "Bikes & Quads",         "BIKES",      "Dirt bikes, superbikes, choppers, mopeds", "and quads." },
            { "Boats",                 "BOATS",      "Speedboats, yachts, fishing and",        "utility boats." },
            { "Aircraft",              "AIRCRAFT",   "Helicopters, planes and other",          "flying vehicles." },
            { "Emergency & Military",  "EMERGENCY",  "Police, fire, ambulance, security,",     "coastguard and military vehicles." },
            { "Commercial",            "COMMERCIAL", "Buses, vans, trucks, trailers, trains,", "farm, construction and utility." }
        };
        return kClasses;
    }

    bool StartsWith(const char* text, const char* prefix) {
        return std::strncmp(text, prefix, std::strlen(prefix)) == 0;
    }

    int ClassifyGroup(const char* title) {
        if (StartsWith(title, "Cars ")) {
            return 0;
        }
        if (StartsWith(title, "Boats ")) {
            return 2;
        }
        if (!std::strcmp(title, "Motorbikes") || !std::strcmp(title, "Quads")) {
            return 1;
        }
        if (!std::strcmp(title, "Flyers")) {
            return 3;
        }
        if (!std::strcmp(title, "Ambulance") || !std::strcmp(title, "Coastguard") ||
            !std::strcmp(title, "Fire") || !std::strcmp(title, "Military") ||
            !std::strcmp(title, "Police") || !std::strcmp(title, "Security")) {
            return 4;
        }
        return 5;   // Bus, Construction, Farm, Industrial, Trailers, Trains, Trucks, Utility, Vans
    }

    // A category's vehicles. The Aphid and the Nimbe are filed under bicycles in the catalogue, and belong with the motorbikes
    SpawnGroup VehicleGroup(int g) {
        const SpawnGroup& is = kVehicles.groups[g];
        if (std::strcmp(is.title, "Motorbikes") != 0) { return is; }
        static const std::vector<SpawnModel> s_bikes = [&is]() {
            std::vector<SpawnModel> all(is.models, is.models + is.count);
            for (int k = 0; k < kVehicles.count; ++k) {
                for (int i = 0; i < kVehicles.groups[k].count; ++i) {
                    const SpawnModel& m = kVehicles.groups[k].models[i];
                    if (&kVehicles.groups[k] != &is && (!std::strcmp(m.name, "aphid") || !std::strcmp(m.name, "nimbe"))) { all.push_back(m); }
                }
            }
            std::sort(all.begin(), all.end(), [](const SpawnModel& a, const SpawnModel& b) { return std::strcmp(a.name, b.name) < 0; });
            return all;
            }();
        return SpawnGroup{ is.title, s_bikes.data(), static_cast<int>(s_bikes.size()) };
    }

    // "Cars muscle" -> "Muscle", "Boats util-transport" -> "Util-transport"
    std::string MakeGroupLabel(const char* title) {
        const char* text = title;
        if (StartsWith(text, "Cars ")) {
            text += 5;
        }
        else if (StartsWith(text, "Boats ")) {
            text += 6;
        }
        std::string label(text);
        if (!label.empty() && label[0] >= 'a' && label[0] <= 'z') {
            label[0] = static_cast<char>(label[0] - 32);
        }
        return label;
    }

    std::string ToUpper(std::string text) {
        for (char& c : text) {
            if (c >= 'a' && c <= 'z') {
                c = static_cast<char>(c - 32);
            }
        }
        return text;
    }

    // =========================================================================
    // Vehicle Spawner: Native Adapters
    // Model keys in spawnlist.h are 64-bit, but this project's `Hash` typedef is
    // narrower, so the STREAMING:: wrappers would truncate them. These call the
    // same natives (ids copied from natives.h) with the full 64-bit key instead.
    // =========================================================================
    BOOL ModelValid(uint64_t key) { return vh::invoke<BOOL>(0xF848F103C6D37271ull, key); }   // IS_MODEL_VALID
    void ModelRequest(uint64_t key) { vh::invoke<void>(0x9DB903CF05D701C5ull, key, FALSE); }   // REQUEST_MODEL
    BOOL ModelLoaded(uint64_t key) { return vh::invoke<BOOL>(0x622A2E49ED7C4747ull, key); }   // HAS_MODEL_LOADED
    void ModelRelease(uint64_t key) { vh::invoke<void>(0xD742B065B5269106ull, key); }          // SET_MODEL_AS_NO_LONGER_NEEDED

    bool BikeReady(uint64_t model);      // of the custom bikes, further down
    bool LoadVehicleModel(uint64_t model) {
        if (!ModelValid(model) || !BikeReady(model)) {
            return false;
        }

        ModelRequest(model);
        const ULONGLONG deadline = GetTickCount64() + 3000;
        while (!ModelLoaded(model)) {
            if (GetTickCount64() >= deadline) {
                return false;
            }
            WAIT(0);
        }
        return true;
    }

    // Spawning goes through ViceHook's spawnVehicle (docs/SPAWNING.md). GTA VI creates
    // entities with async natives, so spawnVehicle builds the create task for this script's
    // program, pins it until it finishes and hands back the entity. It waits for the game,
    // so it only works from a script thread (ScriptMain is one).
    bool CreateVehicleAt(uint64_t model, const Vector3& pos, float heading, Entity& outVehicle) {
        Vehicle created{};
        outVehicle = Entity{};
        if (!spawnVehicle(model, pos, heading, &created)) {
            return false;
        }
        outVehicle = created;
        return true;
    }

    // DELETE_VEHICLE takes a pointer to the entity (the same convention ViceHook uses for
    // REMOVE_BLIP). Inferred, not confirmed in game: callers check DOES_ENTITY_EXIST afterwards.
    void DeleteVehicleEntity(Entity vehicle) {
        nativeInit(0x73B58F071DF56F62ull);   // DELETE_VEHICLE
        nativePush64(reinterpret_cast<uint64_t>(&vehicle));
        nativeCall();
    }

    // =========================================================================
    // Vehicle Spawner: Actions
    // =========================================================================
    // The game removes a deleted entity a frame or two later, so wait before judging.
    bool WaitUntilGone(Entity entity, int frames) {
        for (int i = 0; i < frames; ++i) {
            if (!ENTITY::DOES_ENTITY_EXIST(entity)) {
                return true;
            }
            WAIT(0);
        }
        return !ENTITY::DOES_ENTITY_EXIST(entity);
    }

    void DeleteLastSpawnedVehicle() {
        if (g_lastSpawnedVehicle.valid() && ENTITY::DOES_ENTITY_EXIST(g_lastSpawnedVehicle)) {
            DeleteVehicleEntity(g_lastSpawnedVehicle);
        }
        g_lastSpawnedVehicle = Entity{};
    }

    // One vehicle in front of the player. shown: what the message calls it
    void MarkYours(Entity v);       // with the claiming, further down
    void SpawnModelKey(uint64_t model, const char* shown) {
        const Entity playerPed = PLAYER::PLAYER_PED_ID();
        if (!ENTITY::DOES_ENTITY_EXIST(playerPed)) {
            return;
        }

        if (!LoadVehicleModel(model)) {
            ShowNotification("Model Unavailable", kAccentOff);
            return;
        }

        if (g_spawnDeletePrev) {
            DeleteLastSpawnedVehicle();
        }

        // Spawn a few metres in front of the player, facing the same way
        Vector3 offset{};
        offset.x = 0.0f;
        offset.y = 6.0f;
        offset.z = 0.0f;
        Vector3 pos = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(playerPed, offset);

        // The player's origin is well above the ground, so drop the spawn point by the
        // player's height above ground, leaving a small clearance for the suspension.
        float heightAboveGround = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(playerPed, FALSE);
        if (!(heightAboveGround > 0.0f && heightAboveGround < 3.0f)) {
            heightAboveGround = 1.0f;   // sane standing default if the reading is odd
        }
        pos.z = pos.z - heightAboveGround + 0.4f;
        const float heading = ENTITY::GET_ENTITY_HEADING(playerPed);

        Entity vehicle{};
        const bool created = CreateVehicleAt(model, pos, heading, vehicle);
        ModelRelease(model);

        if (!created || !ENTITY::DOES_ENTITY_EXIST(vehicle)) {
            ShowNotification("Spawn Failed", kAccentOff);
            return;
        }

        // If the spawn point was off (slopes, a kerb), snap it to the ground
        if (ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(vehicle, FALSE) > 0.8f) {
            ENTITY::PLACE_ENTITY_ON_GROUND_PROPERLY(vehicle, TRUE);
        }

        MarkYours(vehicle);             // before you are on it: getting on is what counts as a theft
        if (g_spawnInVehicle) {
            PED::SET_PED_INTO_VEHICLE(playerPed, vehicle, -1);
        }
        g_lastSpawnedVehicle = vehicle;

        char msg[128] = {};
        sprintf_s(msg, sizeof(msg), "Spawned: %s", shown);
        ShowNotification(msg, kAccentOn);
    }
    // modelIndex = index inside the currently selected category
    void SpawnSelectedModel(int modelIndex) {
        if (g_spawnGroup < 0 || g_spawnGroup >= kVehicles.count) { return; }
        const SpawnGroup group = VehicleGroup(g_spawnGroup);
        if (modelIndex < 0 || modelIndex >= group.count) { return; }
        SpawnModelKey(group.models[modelIndex].key, group.models[modelIndex].name);
    }

    void ToggleSpawnInVehicle() {
        g_spawnInVehicle = !g_spawnInVehicle;
        ShowNotification(
            g_spawnInVehicle ? "Spawn Inside: ON" : "Spawn Inside: OFF",
            g_spawnInVehicle ? kAccentOn : kAccentOff
        );
    }

    void ToggleSpawnDeletePrev() {
        g_spawnDeletePrev = !g_spawnDeletePrev;
        ShowNotification(
            g_spawnDeletePrev ? "Auto-Delete Previous: ON" : "Auto-Delete Previous: OFF",
            g_spawnDeletePrev ? kAccentOn : kAccentOff
        );
    }

    void DeleteCurrentVehicle() {
        const Entity vehicle = GetPlayerVehicleSafe(true);
        if (!ENTITY::DOES_ENTITY_EXIST(vehicle)) {
            return;
        }

        if (vehicle.a == g_lastSpawnedVehicle.a && vehicle.b == g_lastSpawnedVehicle.b) {
            g_lastSpawnedVehicle = Entity{};
        }
        DeleteVehicleEntity(vehicle);
        if (!WaitUntilGone(vehicle, 30)) {
            ShowNotification("Delete Failed", kAccentOff);
            return;
        }
        ShowNotification("Vehicle Deleted", kAccentAction);
    }

    // Navigation callbacks (rows that open the next spawner level)
    void OpenSpawnClass(int classIndex) {
        g_spawnClass = classIndex;
        g_pageSelection[static_cast<int>(PageId::SpawnGroups)] = 0;
        g_pageScroll[static_cast<int>(PageId::SpawnGroups)] = 0;
        g_currentPage = PageId::SpawnGroups;
    }

    void OpenSpawnGroup(int groupIndex) {
        g_spawnGroup = groupIndex;
        g_pageSelection[static_cast<int>(PageId::SpawnModels)] = 0;
        g_pageScroll[static_cast<int>(PageId::SpawnModels)] = 0;
        g_currentPage = PageId::SpawnModels;
    }

    // Item builders
    MenuItem MakeHeader(const char* title) {
        return MenuItem{ title, "", "", ItemKind::Header, PageId::Main, nullptr, nullptr, nullptr, 0 };
    }
    MenuItem MakeSub(const char* l, const char* d1, const char* d2, PageId target) {
        return MenuItem{ l, d1, d2, ItemKind::Submenu, target, nullptr, nullptr };
    }
    MenuItem MakeSubIdx(const char* l, const char* d1, const char* d2, void (*fn)(int), int p) {
        return MenuItem{ l, d1, d2, ItemKind::Submenu, PageId::Main, nullptr, nullptr, fn, p };
    }
    MenuItem MakeAction(const char* l, const char* d1, const char* d2, void (*fn)()) {
        return MenuItem{ l, d1, d2, ItemKind::Action, PageId::Main, nullptr, fn };
    }
    MenuItem MakeActionIdx(const char* l, const char* d1, const char* d2, void (*fn)(int), int p) {
        return MenuItem{ l, d1, d2, ItemKind::Action, PageId::Main, nullptr, nullptr, fn, p };
    }
    MenuItem MakeCycle(const char* l, const char* d1, const char* d2, int* value, int mn, int mx, int step,
        const char* const* names, void (*onChange)()) {
        return MenuItem{ l, d1, d2, ItemKind::Cycle, PageId::Main, nullptr, onChange, nullptr, 0, value, mn, mx, step, names };
    }
    MenuItem MakeToggle(const char* l, const char* d1, const char* d2, bool* state, void (*fn)()) {
        return MenuItem{ l, d1, d2, ItemKind::Toggle, PageId::Main, state, fn };
    }

    Vector3 MakeVec(float x, float y, float z) {
        Vector3 v{};
        v.x = x;
        v.y = y;
        v.z = z;
        return v;
    }

    // Case-insensitive Jenkins one-at-a-time hash, the game's name hash for plain names
    uint32_t Joaat(const char* text) {
        uint32_t h = 0;
        for (const char* c = text; *c; ++c) {
            const char lower = (*c >= 'A' && *c <= 'Z') ? static_cast<char>(*c + 32) : *c;
            h += static_cast<uint8_t>(lower);
            h += (h << 10);
            h ^= (h >> 6);
        }
        h += (h << 3);
        h ^= (h >> 11);
        h += (h << 15);
        return h;
    }

    // =========================================================================
    // Settings: theme, menu key and the .cfg file
    // =========================================================================
    const char* const kTitleStyleNames[3] = { "Script", "Plain", "Banner" };
    const char* const kThemeNames[5] = { "Hot Pink", "Miami Cyan", "Sunset Orange", "Neon Purple", "Racing Red" };
    const uint8_t kThemeRgb[5][3] = { { 255, 30, 138 },{ 0, 200, 255 },{ 255, 120, 20 },{ 160, 70, 255 },{ 240, 50, 60 } };

    int MenuKey() { return kMenuKeyChoices[g_menuKeyIdx]; }

    void ApplyTheme(int theme) {
        if (theme < 0 || theme >= 5) {
            theme = 0;
        }
        g_theme = theme;
        const uint32_t r = kThemeRgb[theme][0];
        const uint32_t g = kThemeRgb[theme][1];
        const uint32_t b = kThemeRgb[theme][2];
        kVicePink = (r << 24) | (g << 16) | (b << 8) | 0xFFu;
        kVicePinkDim = ((r * 85 / 100) << 24) | ((g * 85 / 100) << 16) | ((b * 85 / 100) << 8) | 0xCCu;
        kToastBorderColor = kVicePinkDim;
        kAccentAction = kVicePink;
    }

    // All of the menu's own files live in a "TDBBikeLife" folder beside the .asi (settings.cfg,
    // positions.txt, banner.png), so the mod folder only holds the .asi itself.
    bool GetDataFile(char* out, size_t size, const char* name, bool createDir) {
        if (!g_hModule || GetModuleFileNameA(g_hModule, out, static_cast<DWORD>(size)) == 0) {
            return false;
        }
        char* slash = std::strrchr(out, '\\');
        if (!slash) {
            return false;
        }
        *(slash + 1) = '\0';
        if (strcat_s(out, size, "TDBBikeLife") != 0) {
            return false;
        }
        if (createDir) {
            CreateDirectoryA(out, nullptr);   // fine if it already exists
            if (const char* sub = std::strchr(name, '\\')) { CreateDirectoryA((std::string(out) + "\\" + std::string(name, sub)).c_str(), nullptr); }
        }
        return strcat_s(out, size, "\\") == 0 && strcat_s(out, size, name) == 0;
    }
    bool g_autoClaim = true;       // My Garage: Auto-Claim (saved)
    bool g_realSounds = true;      // Engine Sounds: recordings on the custom bikes (saved)
    bool g_carEngPops = true;      // Pops & Crackles (saved)
    bool g_carEngLimiter = true;   // Rev Limiter (saved)
    int g_engVolIdx = 3;           // their volume (saved)
    void SaveConfig() {
        char path[MAX_PATH + 40] = {};
        if (!GetDataFile(path, sizeof(path), "settings.cfg", true)) {
            return;
        }
        FILE* f = nullptr;
        if (fopen_s(&f, path, "w") != 0 || !f) {
            return;
        }
        std::fprintf(f, "sounds=%d\nnotify=%d\ntheme=%d\nmenukey=%d\ntitle=%d\nlive=%d\n",
            g_menuSounds ? 1 : 0, g_notifications ? 1 : 0, g_theme, g_menuKeyIdx, g_titleStyle, g_menuLive ? 1 : 0);
        std::fprintf(f, "seatwheelie=%d\nwheeliesit=%d\nfidget=%d\n", g_seatWheelie ? 1 : 0, g_wheelieSit, g_fidget);
        std::fprintf(f, "wheelietrick=%d\njumptrick=%d\ntrickspeed=%d\n", g_seatTrick, g_jumpTrick, g_trickSpeed);
        std::fprintf(f, "twostroke=%d\nautoclaim=%d\n", g_twoStrokeAlways ? 1 : 0, g_autoClaim ? 1 : 0);
        std::fprintf(f, "realsounds=%d\nsoundpops=%d\nsoundlimiter=%d\nsoundvolume=%d\n", g_realSounds ? 1 : 0, g_carEngPops ? 1 : 0, g_carEngLimiter ? 1 : 0, g_engVolIdx);
        std::fprintf(f, "freezetime=%d\nfrozenhour=%d\nfrozenminute=%d\n", g_freezeTime ? 1 : 0, g_frozenHour, g_frozenMinute);
        std::fprintf(f, "freezeweather=%d\nfreezeweatherhash=%u\n", g_freezeWeather ? 1 : 0, static_cast<unsigned>(g_frozenWeatherHash));
        std::fclose(f);
    }

    void LoadConfig() {
        char path[MAX_PATH + 40] = {};
        FILE* f = nullptr;
        if (!GetDataFile(path, sizeof(path), "settings.cfg", false)) {
            return;
        }
        if (fopen_s(&f, path, "r") != 0 || !f) {
            SaveConfig();   // first run: writes the file, so there is something to edit
            return;
        }
        char line[160] = {};
        while (std::fgets(line, sizeof(line), f)) {
            int v = 0;
            unsigned h = 0;
            if (sscanf_s(line, "sounds=%d", &v) == 1) { g_menuSounds = (v != 0); }
            else if (sscanf_s(line, "realsounds=%d", &v) == 1) { g_realSounds = (v != 0); }
            else if (sscanf_s(line, "soundpops=%d", &v) == 1) { g_carEngPops = (v != 0); }
            else if (sscanf_s(line, "soundlimiter=%d", &v) == 1) { g_carEngLimiter = (v != 0); }
            else if (sscanf_s(line, "soundvolume=%d", &v) == 1) { g_engVolIdx = (v >= 0 && v <= 3) ? v : 3; }
            else if (sscanf_s(line, "freezetime=%d", &v) == 1) { g_freezeTime = (v != 0); }
            else if (sscanf_s(line, "frozenhour=%d", &v) == 1) { g_frozenHour = (v >= 0 && v <= 23) ? v : 12; }
            else if (sscanf_s(line, "frozenminute=%d", &v) == 1) { g_frozenMinute = (v >= 0 && v <= 59) ? v : 0; }
            else if (sscanf_s(line, "freezeweather=%d", &v) == 1) { g_freezeWeather = (v != 0); }
            else if (sscanf_s(line, "freezeweatherhash=%u", &h) == 1) { g_frozenWeatherHash = static_cast<Hash>(h); }
            else if (sscanf_s(line, "notify=%d", &v) == 1) { g_notifications = (v != 0); }
            else if (sscanf_s(line, "live=%d", &v) == 1) { g_menuLive = (v != 0); }
            else if (sscanf_s(line, "theme=%d", &v) == 1) { ApplyTheme(v); }
            else if (sscanf_s(line, "title=%d", &v) == 1) { g_titleStyle = (v >= 0 && v <= 2) ? v : 2; }
            else if (sscanf_s(line, "menukey=%d", &v) == 1 && v >= 0 && v < kMenuKeyCount) { g_menuKeyIdx = v; }
            else if (sscanf_s(line, "seatwheelie=%d", &v) == 1) { g_seatWheelie = (v != 0); }
            else if (sscanf_s(line, "wheeliesit=%d", &v) == 1 && v >= 0 && v <= 4) { g_wheelieSit = v; }
            else if (sscanf_s(line, "fidget=%d", &v) == 1 && v >= 0 && v <= 3) { g_fidget = v; }
            else if (sscanf_s(line, "wheelietrick=%d", &v) == 1 && v >= 0 && v <= 19) { g_seatTrick = v; }
            else if (sscanf_s(line, "jumptrick=%d", &v) == 1 && v >= 0 && v <= 13) { g_jumpTrick = v; }
            else if (sscanf_s(line, "trickspeed=%d", &v) == 1 && v >= 0 && v <= 3) { g_trickSpeed = v; }
            else if (sscanf_s(line, "twostroke=%d", &v) == 1) { g_twoStrokeAlways = (v != 0); }
            else if (sscanf_s(line, "autoclaim=%d", &v) == 1) { g_autoClaim = (v != 0); }
        }
        std::fclose(f);
    }


    void ToggleMenuSounds() {
        g_menuSounds = !g_menuSounds;
        SaveConfig();
        ShowNotification(g_menuSounds ? "Menu Sounds: ON" : "Menu Sounds: OFF",
            g_menuSounds ? kAccentOn : kAccentOff);
    }

    void ToggleNotifications() {
        g_notifications = !g_notifications;
        SaveConfig();
        ShowNotification(g_notifications ? "Notifications: ON" : "Notifications: OFF",
            g_notifications ? kAccentOn : kAccentOff);
    }
    void ToggleMenuLive() {
        g_menuLive = !g_menuLive;
        SaveConfig();
        ShowNotification(g_menuLive ? "Features Work With Menu Open: ON" : "Features Work With Menu Open: OFF", g_menuLive ? kAccentOn : kAccentOff);
    }

    void OnThemeChanged() {
        ApplyTheme(g_theme);
        SaveConfig();
    }

    void OnMenuKeyChanged() {
        SaveConfig();
    }

    void ResetSettings() {
        g_menuSounds = true;
        g_notifications = true;
        g_menuLive = true;
        g_menuKeyIdx = 0;
        g_titleStyle = 2;
        ApplyTheme(0);
        SaveConfig();
        ShowNotification("Settings Reset", kAccentAction);
    }

    // =========================================================================
    // World
    // =========================================================================
    void ToggleFreezeTime() {
        g_freezeTime = !g_freezeTime;
        if (g_freezeTime) {
            g_frozenHour = CLOCK::GET_CLOCK_HOURS();
            g_frozenMinute = CLOCK::GET_CLOCK_MINUTES();
        }
        ShowNotification(g_freezeTime ? "Freeze Time: ON" : "Freeze Time: OFF",
            g_freezeTime ? kAccentOn : kAccentOff);
        SaveConfig();
    }

    void SetTimeOfDay(int hour, const char* label = nullptr) {
        CLOCK::SET_CLOCK_TIME(hour, 0, 0, FALSE);
        if (g_freezeTime) {
            g_frozenHour = hour;
            g_frozenMinute = 0;
            SaveConfig();
        }
        char msg[64] = {};
        if (label) { sprintf_s(msg, sizeof(msg), "Time: %s (%02d:00)", label, hour); }
        else { sprintf_s(msg, sizeof(msg), "Time Set: %02d:00", hour); }
        ShowNotification(msg, kAccentAction);
    }

    // Time of day as a < option >: every 3 hours, applied as you change it. It follows the game's clock
    // so it always shows the current part of the day.
    constexpr int kTimeCount = 8;
    const char* const kTimeNames[kTimeCount] = { "00:00", "03:00", "06:00", "09:00", "12:00", "15:00", "18:00", "21:00" };
    const char* const kTimeWords[kTimeCount] = { "Midnight", "Night", "Morning", "Late Morning", "Noon", "Afternoon", "Evening", "Night" };
    int g_timeIdx = 0;
    void OnTimeChanged() { SetTimeOfDay(g_timeIdx * 3, kTimeWords[g_timeIdx]); }
    // And one step per hour
    const char* const kHourNames[24] = { "00:00", "01:00", "02:00", "03:00", "04:00", "05:00", "06:00", "07:00", "08:00", "09:00",
        "10:00", "11:00", "12:00", "13:00", "14:00", "15:00", "16:00", "17:00", "18:00", "19:00", "20:00", "21:00", "22:00", "23:00" };
    int g_hourIdx = 0;
    void OnHourChanged() { SetTimeOfDay(g_hourIdx); }

    void ToggleFreezeWeather() {
        g_freezeWeather = !g_freezeWeather;
        if (g_freezeWeather) {
            // Hold the weather that is showing now (the one the game is heading to), and remember it for next time
            const Hash cur = MISC::GET_NEXT_WEATHER_TYPE_HASH_NAME();
            if (cur != 0) { g_frozenWeatherHash = cur; }
        }
        MISC::_SET_WEATHER_TYPE_FROZEN(g_freezeWeather ? TRUE : FALSE);
        ShowNotification(g_freezeWeather ? "Freeze Weather: ON" : "Freeze Weather: OFF",
            g_freezeWeather ? kAccentOn : kAccentOff);
        SaveConfig();
    }

    // This game's own weather names (ViceMenu's research): the first set is the friendly cycle
    constexpr int kWeatherCount = 11;
    const char* const kWeatherNames[kWeatherCount] = { "sunny", "am_clear", "highpressure", "am_mixed", "fog", "am_fog",
        "am_heavyrain", "am_thunder_storm", "am_thunder_lightning_au", "am_tropical_storm", "hurricane" };
    const char* const kWeatherLabels[kWeatherCount] = { "Sunny", "Clear", "High pressure", "Mixed", "Fog", "Heavy fog",
        "Heavy rain", "Thunderstorm", "Lightning", "Tropical storm", "Hurricane" };
    int g_weatherIdx = 0;
    bool g_holdWeather = false;

    void SetWeatherByName(const char* name) {
        // Both flags set: with only the first, most types did not take in ViceMenu's tests
        const Hash h = Joaat(name);
        MISC::SET_WEATHER_TYPE(h, TRUE, TRUE, TRUE, 0.0f, TRUE, FALSE);
        if (h != g_frozenWeatherHash) {   // a weather picked in the menu is the one Freeze Weather keeps
            g_frozenWeatherHash = h;
            if (g_freezeWeather) { SaveConfig(); }
        }
    }

    void ApplyWeather() {
        SetWeatherByName(kWeatherNames[g_weatherIdx]);
        char msg[64] = {};
        sprintf_s(msg, sizeof(msg), "Weather: %s", kWeatherLabels[g_weatherIdx]);
        ShowNotification(msg, kAccentAction);
    }

    void SetAnyWeatherType(int idx) {
        constexpr int kCount = static_cast<int>(sizeof(kWeatherTypes) / sizeof(kWeatherTypes[0]));
        if (idx < 0 || idx >= kCount) {
            return;
        }
        SetWeatherByName(kWeatherTypes[idx].name);
        char msg[96] = {};
        sprintf_s(msg, sizeof(msg), "Weather: %s", kWeatherTypes[idx].name);
        ShowNotification(msg, kAccentAction);
    }
    // The clock on the page follows the game, and what is frozen is kept that way
    void TickWeather() {
        const int hour = CLOCK::GET_CLOCK_HOURS();
        if (hour >= 0 && hour < 24) { g_timeIdx = (hour / 3) % kTimeCount; g_hourIdx = hour; }
        if (g_freezeTime) { CLOCK::SET_CLOCK_TIME(g_frozenHour, g_frozenMinute, 0, FALSE); }
        if (!g_freezeWeather) { return; }
        // Loading a save can drop the game's own freeze, so it is said again every couple of seconds
        static ULONGLONG s_next = 0;
        const ULONGLONG now = GetTickCount64();
        if (now < s_next) { return; }
        s_next = now + 2000;
        if (g_frozenWeatherHash != 0) { MISC::SET_WEATHER_TYPE(g_frozenWeatherHash, TRUE, TRUE, TRUE, 0.0f, TRUE, FALSE); }
        MISC::_SET_WEATHER_TYPE_FROZEN(TRUE);
    }


    void ResetWeather() {
        g_freezeWeather = false;
        g_holdWeather = false;
        MISC::_SET_WEATHER_TYPE_FROZEN(FALSE);
        MISC::CLEAR_OVERRIDE_WEATHER();
        SaveConfig();
        ShowNotification("Weather Reset", kAccentAction);
    }
    const std::vector<MenuItem>& GetMainMenuItems() {
        static const std::vector<MenuItem> kMainItems = {
            MakeSub("TDB Bike Life", "Wheelie sits, wheelie and jump tricks, the", "2-stroke engine and wheel width.", PageId::BikeLife),
            MakeSub("Vehicle Spawner", "Every bike and quad, custom ones too, their", "engine sounds, and your own in My Garage.", PageId::VehicleSpawner),
            MakeSub("Weather & Time", "Every weather type and any time of day.", "Freeze either one to keep it as it is.", PageId::Weather),
            MakeSub("Settings", "Menu key, theme colours, title style,", "sounds and notifications.", PageId::Settings)
        };
        return kMainItems;
    }


    bool IsKeyDown(int vkCode);   // defined with the input helpers below (reads ViceHook's key hook, so it works while the menu holds the keys)

    bool WSame(const Entity& a, const Entity& b) { return a.a == b.a && a.b == b.b; }
    uint64_t WModelKey(Entity e) { return vh::invoke<uint64_t>(0x6DEF2C9A2589560Cull, e); }

    // The game's own list of every ped or vehicle in the world (ViceHook 0.14 and newer). It is looked up at run time, so the
    // mod still loads on an older ViceHook and the old lookups take over (WorldNearby then returns -1).
    typedef int (*WorldGetAllFn)(int kind, Entity* out, int cap);
    WorldGetAllFn g_worldGetAll = nullptr;
    bool WorldListReady() {
        static bool s_tried = false;
        if (!s_tried) {
            s_tried = true;
            const HMODULE vh = GetModuleHandleW(L"ViceHook.dll");
            if (vh) {
                g_worldGetAll = reinterpret_cast<WorldGetAllFn>(GetProcAddress(vh, "worldGetAll"));
                typedef int (*HookFeatureFn)(const char*);
                const HookFeatureFn feat = reinterpret_cast<HookFeatureFn>(GetProcAddress(vh, "getHookFeature"));
                if (g_worldGetAll && feat && feat("worldGetAll") == 0) { g_worldGetAll = nullptr; }   // ViceHook says it can't work on this game build
            }
            logLine(g_worldGetAll ? "TDBBike world list: in use" : "TDBBike world list: not available, using the old lookups");
        }
        return g_worldGetAll != nullptr;
    }
    uint64_t ModelKeyFromName(const std::string& name);

    // =========================================================================
    // Sit Down In Wheelies. The game swings the rider upright as the bike tips back, which lifts
    // her off the seat. This learns how each bone sits, and where on the bike, while riding flat, and in a wheelie puts every
    // bone back to that, on top of the animation (ViceHook's bone poses). The head stays level so she looks where she goes.
    // =========================================================================
    struct SeatM { float m[3][3]; };       // columns are the bone's own X, Y and Z
    SeatM SeatMul(const SeatM& a, const SeatM& b) {
        SeatM r{};
        for (int i = 0; i < 3; ++i) { for (int j = 0; j < 3; ++j) { for (int k = 0; k < 3; ++k) { r.m[i][j] += a.m[i][k] * b.m[k][j]; } } }
        return r;
    }
    SeatM SeatT(const SeatM& a) {
        SeatM r{};
        for (int i = 0; i < 3; ++i) { for (int j = 0; j < 3; ++j) { r.m[i][j] = a.m[j][i]; } }
        return r;
    }
    SeatM SeatAxis(float x, float y, float z, float a) {
        const float c = std::cos(a), s = std::sin(a), t = 1.0f - c;
        return SeatM{ { { t * x * x + c, t * x * y - s * z, t * x * z + s * y },{ t * x * y + s * z, t * y * y + c, t * y * z - s * x },{ t * x * z - s * y, t * y * z + s * x, t * z * z + c } } };
    }
    // Part of a turn: 0 = none of it, 1 = all of it
    SeatM SeatPart(const SeatM& r, float w) {
        const float c = ValMax(-1.0f, ValMin(1.0f, (r.m[0][0] + r.m[1][1] + r.m[2][2] - 1.0f) * 0.5f)), a = std::acos(c);
        const float x = r.m[2][1] - r.m[1][2], y = r.m[0][2] - r.m[2][0], z = r.m[1][0] - r.m[0][1], n = std::sqrt(x * x + y * y + z * z);
        if (a < 1e-4f) { return SeatAxis(1.0f, 0.0f, 0.0f, 0.0f); }
        if (n < 0.02f && c < 0.0f) {                                // half a turn, all but exactly: the differences say nothing about the axis then, the sums do
            const int k = r.m[0][0] > r.m[1][1] && r.m[0][0] > r.m[2][2] ? 0 : r.m[1][1] > r.m[2][2] ? 1 : 2;
            float v[3] = {};
            for (int i = 0; i < 3; ++i) { v[i] = (r.m[i][k] + r.m[k][i]) * 0.5f + (i == k ? 1.0f : 0.0f); }
            const float side = v[0] * x + v[1] * y + v[2] * z < 0.0f ? -1.0f : 1.0f, len = side * std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
            return SeatAxis(v[0] / len, v[1] / len, v[2] / len, a * w);
        }
        if (n < 1e-6f) { return SeatAxis(1.0f, 0.0f, 0.0f, 0.0f); }
        return SeatAxis(x / n, y / n, z / n, a * w);
    }
    Vector3 SeatTurn(const SeatM& r, const Vector3& v) {
        return MakeVec(r.m[0][0] * v.x + r.m[0][1] * v.y + r.m[0][2] * v.z, r.m[1][0] * v.x + r.m[1][1] * v.y + r.m[1][2] * v.z, r.m[2][0] * v.x + r.m[2][1] * v.y + r.m[2][2] * v.z);
    }
    struct SeatBone { const char* name; int up; };   // up: the bone it hangs from, by its place here
    constexpr SeatBone kSeatBones[] = {
        { "SKEL_ROOT", -1 },{ "SKEL_PELVIS", 0 },{ "SKEL_SPINE_ROOT", 0 },{ "SKEL_SPINE0", 2 },{ "SKEL_SPINE1", 3 },{ "SKEL_SPINE2", 4 },{ "SKEL_SPINE3", 5 },
        { "SKEL_NECK_1", 6 },{ "SKEL_HEAD", 7 },
        { "SKEL_L_CLAVICLE", 6 },{ "SKEL_L_UPPERARM", 9 },{ "SKEL_L_FOREARM", 10 },{ "SKEL_L_HAND", 11 },
        { "SKEL_R_CLAVICLE", 6 },{ "SKEL_R_UPPERARM", 13 },{ "SKEL_R_FOREARM", 14 },{ "SKEL_R_HAND", 15 },
        { "SKEL_L_THIGH", 1 },{ "SKEL_L_CALF", 17 },{ "SKEL_L_FOOT", 18 },{ "SKEL_R_THIGH", 1 },{ "SKEL_R_CALF", 20 },{ "SKEL_R_FOOT", 21 }
    };
    constexpr int kSeatN = sizeof(kSeatBones) / sizeof(kSeatBones[0]);
    struct SeatBike { const char* name; float low, high; bool race = false; int body = 0; bool moved = false; };                 // low, high: how high the hips can be on the bike when sat down, so standing is never learnt
    // body: 0 the Sanchez, 1 a superbike, 2 a moped, 3 a quad, 4 any other bike: the Sanchez's tricks, moved to where its own seat, pegs and
    // bars are. moved: not the bike the tricks of that body were made on, so they go up or down with its seat.
    // race: a superbike. The game's own riding is kept, and the rider is only taken over for the tricks
    constexpr float kSeatRaceLow = 0.36f, kSeatRaceHigh = 0.56f;
    const SeatBike kSeatBikes[] = {
        // the ones it was all made and tested on
        { "sanchez", 0.50f, 0.645f },{ "yz450sm", 0.50f, 0.645f },{ "alvinov1", kSeatRaceLow, kSeatRaceHigh, true, 1 },
        { "nimbe", 0.57f, 0.72f, false, 2 },{ "blazer4", 0.48f, 0.67f, false, 3 },
        // superbikes
        { "carbonrs", 0.33f, 0.62f, true, 1, true },{ "sfb1000", 0.33f, 0.62f, true, 1, true },{ "double", 0.33f, 0.62f, true, 1, true },
        // the other moped and the other quads
        { "ragno", 0.48f, 0.74f, false, 2, true },{ "blast", 0.42f, 0.74f, false, 3, true },{ "verus", 0.42f, 0.74f, false, 3, true },
        // dirt bikes, where the rider can stand: not too high
        { "manchez", 0.46f, 0.70f, false, 4, true },{ "enduro", 0.42f, 0.70f, false, 4, true },{ "cliffhanger", 0.40f, 0.68f, false, 4, true },{ "aphid", 0.30f, 0.66f, false, 4, true },
        // road bikes, cruisers and choppers. Nobody stands on those, so nearly any height will do
        { "esskey", 0.22f, 0.74f, false, 4, true },{ "fcr", 0.22f, 0.74f, false, 4, true },{ "lectro", 0.22f, 0.74f, false, 4, true },{ "pulsebike", 0.22f, 0.74f, false, 4, true },
        { "avarus", 0.18f, 0.74f, false, 4, true },{ "nightblade2", 0.18f, 0.74f, false, 4, true },{ "sovereign107", 0.18f, 0.74f, false, 4, true },{ "zombieb", 0.18f, 0.74f, false, 4, true },
    };
    uint64_t ModelKeyFromName(const std::string& name);
    std::string AddOnCarName(uint64_t key, std::string* donor = nullptr);    // donor: gets the game vehicle it was built on
    template <class F> F VhProc(const char* name);
    void* GameFnAny(const char* name);                    // gameFn, and where it gives nothing (VISE's does), found here
    void* (*PatternAny())(const char*, int*);             // patternFind, or our own under VISE
    // An entity's thing in the game, and that one's skeleton. It can be gone the next moment, or be none that has one: then nothing
    void* ThingOf(void* (__fastcall* ref)(const Entity*), const Entity* e) { __try { return ref ? ref(e) : nullptr; } __except (EXCEPTION_EXECUTE_HANDLER) { return nullptr; } }
    void* BonesOf(void* (__fastcall* skeleton)(void*), void* thing) { __try { return skeleton && thing ? skeleton(thing) : nullptr; } __except (EXCEPTION_EXECUTE_HANDLER) { return nullptr; } }
    typedef BOOL(*FnSeatTurn)(Entity, int, float, float, float);
    typedef void (*FnSeatClear)(Entity, int);
    int g_seatTag[kSeatN] = {};
    bool g_seatHas[kSeatN] = {};           // the bones this body has
    int g_seatIdx[kSeatN] = {};            // their numbers
    int g_seatUp[kSeatN] = {};             // the nearest one above that it has
    bool g_seatActive = false;

    int SeatTag(const char* s) {
        uint32_t h = 0;
        for (; *s; ++s) {
            h = (h << 4) + static_cast<unsigned char>(*s);
            const uint32_t g = h & 0xF0000000u;
            if (g) { h ^= g >> 24; }
            h &= ~g;
        }
        return static_cast<int>(h % 0xFE8Fu + 0x170u);
    }
    double SeatMs() {
        static LARGE_INTEGER s_f{};
        if (s_f.QuadPart == 0) { QueryPerformanceFrequency(&s_f); }
        LARGE_INTEGER t{};
        QueryPerformanceCounter(&t);
        return t.QuadPart * 1000.0 / s_f.QuadPart;
    }
    SeatM SeatOne() { return SeatAxis(1.0f, 0.0f, 0.0f, 0.0f); }
    // Where a bone is and how it is turned: the game is asked for the bone and a point along two of its axes
    bool SeatAsk(Entity ped, int i, SeatM& r, Vector3& at, float& size) {
        const int tag = i == 0 ? 0 : g_seatTag[i];                 // the root has no name in this game: it goes by 0
        at = PED::GET_PED_BONE_COORDS(ped, tag, MakeVec(0.0f, 0.0f, 0.0f));
        const Vector3 p = PED::GET_PED_BONE_COORDS(ped, tag, MakeVec(1.0f, 0.0f, 0.0f)), q = PED::GET_PED_BONE_COORDS(ped, tag, MakeVec(0.0f, 1.0f, 0.0f));
        float x[3] = { p.x - at.x, p.y - at.y, p.z - at.z }, y[3] = { q.x - at.x, q.y - at.y, q.z - at.z };
        size = std::sqrt(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);
        if (!(size > 0.2f && size < 5.0f)) { return false; }
        for (float& v : x) { v /= size; }
        const float d = x[0] * y[0] + x[1] * y[1] + x[2] * y[2];
        for (int k = 0; k < 3; ++k) { y[k] -= d * x[k]; }
        const float n = std::sqrt(y[0] * y[0] + y[1] * y[1] + y[2] * y[2]);
        if (!(n > 0.2f && n < 5.0f) || std::fabs(d) > 0.2f) { return false; }
        for (int k = 0; k < 3; ++k) {
            y[k] /= n;
            r.m[k][0] = x[k];
            r.m[k][1] = y[k];
        }
        r.m[0][2] = x[1] * y[2] - x[2] * y[1];
        r.m[1][2] = x[2] * y[0] - x[0] * y[2];
        r.m[2][2] = x[0] * y[1] - x[1] * y[0];
        return true;
    }
    // One look: a bone against the one above it. The hips and the start of the spine are looked at against the bike instead,
    // with their place on it, because the body's root goes wherever the hips go.
    struct SeatLook { SeatM rel, root; Vector3 at[2], from[2]; float size; };       // at: the place from the bike's frame bone, and from the bike as a whole; from: the root's
    bool SeatRootBack(Entity ped, const SeatM& up, float size, Vector3& at);
    bool SeatLookAt(Entity ped, Entity veh, int i, SeatLook& l) {
        SeatM up{}, me{};
        Vector3 a{}, b{};
        float s = 1.0f;
        if (!SeatAsk(ped, i < 3 ? 0 : g_seatUp[i], up, a, l.size) || !SeatAsk(ped, i, me, b, s)) { return false; }
        if (i >= 3) { l.rel = SeatMul(SeatT(up), me); return true; }
        SeatRootBack(ped, up, l.size, a);                          // where the root would be, had it not been moved for the hips
        const Vector3 o = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(veh, MakeVec(0.0f, 0.0f, 0.0f));
        SeatM E{};
        for (int k = 0; k < 3; ++k) {
            const Vector3 q = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(veh, MakeVec(k == 0 ? 1.0f : 0.0f, k == 1 ? 1.0f : 0.0f, k == 2 ? 1.0f : 0.0f));
            E.m[0][k] = q.x - o.x;
            E.m[1][k] = q.y - o.y;
            E.m[2][k] = q.z - o.z;
        }
        const SeatM Et = SeatT(E);
        l.rel = SeatMul(Et, me);
        l.root = SeatMul(Et, up);
        const Vector3 f = ENTITY::GET_WORLD_POSITION_OF_ENTITY_BONE(veh, 0);
        l.at[0] = SeatTurn(Et, MakeVec(b.x - f.x, b.y - f.y, b.z - f.z));
        l.at[1] = SeatTurn(Et, MakeVec(b.x - o.x, b.y - o.y, b.z - o.z));
        l.from[0] = SeatTurn(Et, MakeVec(a.x - f.x, a.y - f.y, a.z - f.z));
        l.from[1] = SeatTurn(Et, MakeVec(a.x - o.x, a.y - o.y, a.z - o.z));
        return true;
    }
    float SeatFar(const Vector3& a, const Vector3& b) { return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z)); }
    Vector3 SeatMix(const Vector3& a, const Vector3& b, float w) { return MakeVec(a.x + (b.x - a.x) * w, a.y + (b.y - a.y) * w, a.z + (b.z - a.z) * w); }
    struct SeatWatch { bool on; int index; uint16_t id; uint64_t record; SeatM rel; Vector3 at; };
    constexpr int kSeatWatches = 4;
    SeatWatch g_seatWatch[kSeatWatches] = {};              // its face may have a bone of its own
    int g_seatWatchN = 0;
    SeatM g_seatWatchTurn = { { { 1.0f, 0.0f, 0.0f },{ 0.0f, 1.0f, 0.0f },{ 0.0f, 0.0f, 1.0f } } };      // what is put right on it, against the root
    Vector3 g_seatWatchMove{};
    int g_seatWatchStuck = 0;
    void SeatFixWatch(Entity ped);
    void SeatListWatch(Entity ped);
    void SeatFindWatch(Entity ped);
    // ---- Holding her bones. ViceHook's own calls for turning a bone look up every bone's memory twice a frame, which takes 50 ms
    // here. So a small piece of code of our own sits on the same call (the pose pass's fetch of one bone's pose). It writes down
    // the game's pose of the listed bones, and puts ours in its place. It lives in memory of its own, for good: a reload of the
    // menu empties the list and finds the same piece again.
    constexpr int kSeatSlots = 256;
    struct SeatPut { uint64_t record; uint32_t slot, id; float q[4]; float p[4]; };      // a bone's record, where its pose is written down, its number (and 0x10000 for the body, 0x20000 for the root), its turn and place (and 1)
    struct SeatList { uint64_t lo, hi; uint32_t n; float w; uint32_t pad[2]; SeatPut e[kSeatSlots]; };   // w: 0 = the game's pose, 1 = ours
    struct SeatOther { volatile uint64_t record; volatile uint32_t hits; uint32_t pad; float raw[8]; };       // another skeleton's bone with the number that is watched for
    // active: the list in use, or -1. ids: a bit for every bone number worth looking at.
    struct SeatTable {
        volatile LONG active; uint32_t watch; uint64_t next; SeatList list[3]; float seen[kSeatSlots][8]; volatile uint32_t hits[kSeatSlots]; uint8_t ids[8192]; SeatOther other[256];
        uint64_t next2; volatile uint64_t sheet; uint32_t head; float one, alike; volatile uint32_t calls, heads, hers, put, none; volatile uint64_t skeleton[8];      // for the game's second way of posing
        volatile uint32_t feeding, fed, missed, putBack;          // for its look-ups in the animation, before there is a pose. putBack: 0 leaves ours in there. Otherwise a bit for each of the six that is answered with ours, and then the game's own goes back in at once
        volatile uint32_t sure[8];                // how sure it is that each of those skeletons is hers: hair, for one, has its own. From 10 on it is held whatever pose the game has it in, and with kSeatNot it never is
        float raw[kSeatSlots][8]; volatile uint64_t last[kSeatSlots]; volatile uint32_t rawHits[kSeatSlots];
        // Everybody of the same sex has the same bones here, the very same records. So whose body it is counts too: ours, somebody else's, or not known. The first of two is for the skeleton itself, the second for whatever stands for it in the pose pass
        volatile uint64_t mine[2], strange[2]; volatile uint32_t hit[2], deny[2], unknown[2], which; volatile int32_t where; volatile int64_t inside; volatile uint32_t learn, samples, sampleLen[16]; uint64_t sample[16][192], others[2][2][1024]; volatile uint64_t rawAt[kSeatSlots]; int32_t kind; volatile int32_t spare; uint64_t undo[12];
    };      // spare: which thread is having a look-up answered      // undo: only the first half of the first is used: which bone is the watch's (its number among the body's, times 65536), or all ones. With feeding at 2 she fades out: then a place in the animation gets its share of ours once and not again      // the game's pose from before an early look-up was changed (the last number: is there a place too), what was put there, and how often
    constexpr uint32_t kSeatNot = 0x10000;
    constexpr uint64_t kSeatMark = 0x4153544148424454ull;
    constexpr size_t kSeatCodeAt = 0x10, kSeatSecondAt = 0x10 + 0x340, kSeatFeedAt = 0x10 + 0x960, kSeatStolenAt = 0x17D0, kSeatFrontAt = 0x1800, kSeatFrontSize = 0x100, kSeatTableAt = 0x2000, kSeatPage = 0x26000, kSeatWrapAt = 0x24000, kSeatWrapSize = 0x400, kSeatWrapOld = 0x320;
    constexpr size_t kSeatTablePlaces[3] = { 15, 846, 2402 }, kSeatFrontFlag = 3, kSeatFrontMove = 87, kSeatFrontCall = 92;
    // The last piece of it (from 0x10A1 on): in the second way of posing her root goes only into what has at least one more of her bones. Every
    // skeleton's first bone has the number 0, a watch's face too, and it was moved off the wrist by as much as her root was.
    // void(out, output, places, record): calls the next one, then writes down and blends the listed bone with that record
    const unsigned char kSeatCode[] = {
        0x55, 0x48, 0x89, 0xD5, 0x57, 0x4C, 0x89, 0xCF, 0x56, 0x48, 0x89, 0xCE, 0x53, 0x48, 0xBB, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 0x48,
        0x81, 0xEC, 0x98, 0x00, 0x00, 0x00, 0x0F, 0x29, 0x74, 0x24, 0x20, 0x0F, 0x29, 0x7C, 0x24, 0x30, 0x44, 0x0F, 0x29, 0x44, 0x24, 0x40, 0x44, 0x0F,
        0x29, 0x4C, 0x24, 0x50, 0x44, 0x0F, 0x29, 0x54, 0x24, 0x60, 0x44, 0x0F, 0x29, 0x5C, 0x24, 0x70, 0xE9, 0xA5, 0x0E, 0x00, 0x00, 0x90, 0x90, 0x90,
        0x90, 0xFF, 0x53, 0x08, 0x44, 0x8B, 0x0B, 0x41, 0x83, 0xF9, 0x02, 0x0F, 0x87, 0xAD, 0x02, 0x00, 0x00, 0x44, 0x0F, 0xB7, 0x47, 0x4A, 0x44, 0x89,
        0xC2, 0x44, 0x89, 0xC0, 0xC1, 0xEA, 0x03, 0x83, 0xE0, 0x07, 0x0F, 0xB6, 0x94, 0x13, 0x70, 0xB4, 0x00, 0x00, 0x0F, 0xA3, 0xC2, 0x0F, 0x83, 0x8B,
        0x02, 0x00, 0x00, 0x49, 0x69, 0xC9, 0x20, 0x30, 0x00, 0x00, 0x48, 0x8D, 0x04, 0x0B, 0x48, 0x3B, 0x78, 0x10, 0x0F, 0x82, 0x0B, 0x02, 0x00, 0x00,
        0x48, 0x39, 0x78, 0x18, 0x0F, 0x82, 0x01, 0x02, 0x00, 0x00, 0x44, 0x8B, 0x50, 0x20, 0x48, 0x89, 0xC2, 0x31, 0xC0, 0x41, 0x39, 0xC2, 0x0F, 0x84,
        0xEF, 0x01, 0x00, 0x00, 0x48, 0x83, 0xC2, 0x30, 0x48, 0x39, 0x3A, 0x74, 0x04, 0xFF, 0xC0, 0xEB, 0xEA, 0xE9, 0x42, 0x0E, 0x00, 0x00, 0x90, 0x90,
        0x90, 0x90, 0x90, 0x90, 0x4C, 0x01, 0xC2, 0x44, 0x8B, 0x54, 0x13, 0x38, 0x41, 0x81, 0xFA, 0xFF, 0x00, 0x00, 0x00, 0x0F, 0x87, 0x2D, 0x02, 0x00,
        0x00, 0x44, 0x89, 0xD2, 0x49, 0x89, 0xD0, 0x49, 0xC1, 0xE0, 0x05, 0xE9, 0x22, 0x0F, 0x00, 0x00, 0x90, 0x90, 0x90, 0x45, 0x31, 0xC0, 0xF3, 0x42,
        0x0F, 0x10, 0x04, 0x06, 0xF3, 0x43, 0x0F, 0x11, 0x04, 0x03, 0x49, 0x83, 0xC0, 0x04, 0x49, 0x83, 0xF8, 0x20, 0x75, 0xEA, 0x48, 0x81, 0xC2, 0x1C,
        0x2C, 0x00, 0x00, 0x44, 0x8B, 0x04, 0x93, 0x41, 0xFF, 0xC0, 0x44, 0x89, 0x04, 0x93, 0x44, 0x39, 0x93, 0x80, 0x04, 0x01, 0x00, 0x75, 0x07, 0x48,
        0x89, 0xAB, 0x78, 0x04, 0x01, 0x00, 0x4D, 0x69, 0xC9, 0x20, 0x30, 0x00, 0x00, 0xE9, 0xE5, 0x0E, 0x00, 0x00, 0x90, 0x90, 0x90, 0x90, 0x90, 0xF3,
        0x0F, 0x59, 0xF2, 0x0F, 0x2F, 0xD6, 0x0F, 0x86, 0xC2, 0x01, 0x00, 0x00, 0x48, 0x8D, 0x50, 0x01, 0xF3, 0x0F, 0x10, 0x2E, 0xF3, 0x0F, 0x10, 0x66,
        0x04, 0x48, 0x6B, 0xD2, 0x30, 0xF3, 0x0F, 0x10, 0x5E, 0x08, 0xF3, 0x0F, 0x10, 0x4E, 0x0C, 0x0F, 0x28, 0xC5, 0x44, 0x0F, 0x28, 0xC4, 0xF3, 0x0F,
        0x10, 0xBB, 0x84, 0x04, 0x01, 0x00, 0x48, 0x8D, 0x54, 0x11, 0x10, 0x48, 0x01, 0xDA, 0xF3, 0x44, 0x0F, 0x10, 0x22, 0xF3, 0x44, 0x0F, 0x10, 0x5A,
        0x04, 0xF3, 0x44, 0x0F, 0x10, 0x52, 0x08, 0xF3, 0x44, 0x0F, 0x10, 0x4A, 0x0C, 0xF3, 0x45, 0x0F, 0x59, 0xC3, 0xF3, 0x41, 0x0F, 0x59, 0xC4, 0xF3,
        0x41, 0x0F, 0x58, 0xC0, 0x44, 0x0F, 0x28, 0xC3, 0xF3, 0x45, 0x0F, 0x59, 0xC2, 0xF3, 0x41, 0x0F, 0x58, 0xC0, 0x44, 0x0F, 0x28, 0xC1, 0xF3, 0x45,
        0x0F, 0x59, 0xC1, 0xF3, 0x41, 0x0F, 0x58, 0xC0, 0x44, 0x0F, 0x28, 0xC2, 0x0F, 0x2F, 0xF0, 0x76, 0x09, 0x44, 0x0F, 0x28, 0xC6, 0xF3, 0x44, 0x0F,
        0x5C, 0xC2, 0xF3, 0x0F, 0x5C, 0xFA, 0xF3, 0x45, 0x0F, 0x59, 0xE0, 0x41, 0x0F, 0x28, 0xC1, 0xF3, 0x45, 0x0F, 0x59, 0xD8, 0xF3, 0x41, 0x0F, 0x59,
        0xC0, 0xF3, 0x0F, 0x59, 0xEF, 0xF3, 0x0F, 0x59, 0xE7, 0xF3, 0x0F, 0x59, 0xCF, 0xF3, 0x0F, 0x59, 0xDF, 0xF3, 0x45, 0x0F, 0x59, 0xD0, 0xF3, 0x41,
        0x0F, 0x58, 0xEC, 0xF3, 0x41, 0x0F, 0x58, 0xE3, 0xF3, 0x0F, 0x58, 0xC8, 0x0F, 0x28, 0xC5, 0xF3, 0x0F, 0x59, 0xC5, 0x0F, 0x28, 0xFC, 0xF3, 0x41,
        0x0F, 0x58, 0xDA, 0xF3, 0x0F, 0x59, 0xFC, 0xF3, 0x0F, 0x58, 0xC7, 0x0F, 0x28, 0xFB, 0xF3, 0x0F, 0x59, 0xFB, 0xF3, 0x0F, 0x58, 0xC7, 0x0F, 0x28,
        0xF9, 0xF3, 0x0F, 0x59, 0xF9, 0xF3, 0x0F, 0x58, 0xC7, 0xF3, 0x0F, 0x51, 0xC0, 0x0F, 0x2F, 0xC6, 0x76, 0x23, 0xF3, 0x0F, 0x5E, 0xE8, 0xF3, 0x0F,
        0x5E, 0xE0, 0xF3, 0x0F, 0x11, 0x2E, 0xF3, 0x0F, 0x5E, 0xD8, 0xF3, 0x0F, 0x11, 0x66, 0x04, 0xF3, 0x0F, 0x5E, 0xC8, 0xF3, 0x0F, 0x11, 0x5E, 0x08,
        0xF3, 0x0F, 0x11, 0x4E, 0x0C, 0x48, 0x6B, 0xC0, 0x30, 0x31, 0xD2, 0x48, 0x01, 0xC8, 0x48, 0x01, 0xD8, 0xF3, 0x0F, 0x10, 0x4C, 0x10, 0x50, 0xF3,
        0x0F, 0x10, 0x83, 0x84, 0x04, 0x01, 0x00, 0xF3, 0x0F, 0x59, 0xCA, 0xF3, 0x0F, 0x5C, 0xC2, 0xF3, 0x0F, 0x59, 0x44, 0x16, 0x10, 0xF3, 0x0F, 0x58,
        0xC1, 0xF3, 0x0F, 0x11, 0x44, 0x16, 0x10, 0x48, 0x83, 0xC2, 0x04, 0x48, 0x83, 0xFA, 0x0C, 0x75, 0xD0, 0xEB, 0x6B, 0x44, 0x39, 0x43, 0x04, 0x75,
        0x65, 0x31, 0xC9, 0x89, 0xC8, 0x48, 0x6B, 0xD0, 0x30, 0x48, 0x01, 0xDA, 0x4C, 0x8B, 0x82, 0x70, 0xD4, 0x00, 0x00, 0x4C, 0x39, 0xC7, 0x74, 0x18,
        0x4D, 0x85, 0xC0, 0x74, 0x0C, 0xFF, 0xC1, 0x81, 0xF9, 0x00, 0x01, 0x00, 0x00, 0x75, 0xDC, 0xEB, 0x3D, 0x48, 0x89, 0xBA, 0x70, 0xD4, 0x00, 0x00,
        0x48, 0x6B, 0xC8, 0x30, 0x31, 0xD2, 0x48, 0x01, 0xD9, 0xF3, 0x0F, 0x10, 0x04, 0x16, 0xF3, 0x0F, 0x11, 0x84, 0x11, 0x80, 0xD4, 0x00, 0x00, 0x48,
        0x83, 0xC2, 0x04, 0x48, 0x83, 0xFA, 0x20, 0x75, 0xE8, 0x48, 0x6B, 0xC0, 0x30, 0x48, 0x01, 0xC3, 0x8B, 0x83, 0x78, 0xD4, 0x00, 0x00, 0xFF, 0xC0,
        0x89, 0x83, 0x78, 0xD4, 0x00, 0x00, 0x0F, 0x28, 0x74, 0x24, 0x20, 0x0F, 0x28, 0x7C, 0x24, 0x30, 0x44, 0x0F, 0x28, 0x44, 0x24, 0x40, 0x44, 0x0F,
        0x28, 0x4C, 0x24, 0x50, 0x44, 0x0F, 0x28, 0x54, 0x24, 0x60, 0x44, 0x0F, 0x28, 0x5C, 0x24, 0x70, 0x44, 0x0F, 0x28, 0xA4, 0x24, 0x80, 0x00, 0x00,
        0x00, 0x48, 0x81, 0xC4, 0x98, 0x00, 0x00, 0x00, 0x5B, 0x5E, 0x5F, 0x5D, 0xC3, 0x0F, 0x1F, 0x00, 0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54,
        0x55, 0x57, 0x56, 0x53, 0x48, 0xB8, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 0x48, 0x81, 0xEC, 0xD8, 0x06, 0x00, 0x00, 0x48, 0x8B, 0xB8,
        0x70, 0x04, 0x01, 0x00, 0x8B, 0x30, 0x0F, 0x29, 0xB4, 0x24, 0x60, 0x06, 0x00, 0x00, 0x48, 0x89, 0x7C, 0x24, 0x28, 0x0F, 0x29, 0xBC, 0x24, 0x70,
        0x06, 0x00, 0x00, 0x44, 0x0F, 0x29, 0x84, 0x24, 0x80, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x29, 0x8C, 0x24, 0x90, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x29,
        0x94, 0x24, 0xA0, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x29, 0x9C, 0x24, 0xB0, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x29, 0xA4, 0x24, 0xC0, 0x06, 0x00, 0x00,
        0x83, 0xFE, 0x02, 0x76, 0x08, 0x48, 0x89, 0xF8, 0xE9, 0x68, 0x01, 0x00, 0x00, 0x8B, 0x90, 0x8C, 0x04, 0x01, 0x00, 0x4C, 0x8B, 0x61, 0x28, 0x4C,
        0x8B, 0x69, 0x30, 0x48, 0x8B, 0x79, 0x38, 0xFF, 0xC2, 0x4D, 0x85, 0xE4, 0x89, 0x90, 0x8C, 0x04, 0x01, 0x00, 0x0F, 0x94, 0xC2, 0x4D, 0x85, 0xED,
        0x41, 0x0F, 0x94, 0xC0, 0x48, 0x89, 0x7C, 0x24, 0x40, 0x44, 0x08, 0xC2, 0x0F, 0x85, 0x2E, 0x01, 0x00, 0x00, 0x48, 0x85, 0xFF, 0x0F, 0x84, 0x25,
        0x01, 0x00, 0x00, 0x41, 0x8B, 0x5D, 0x14, 0x89, 0x5C, 0x24, 0x4C, 0x83, 0xFB, 0x10, 0x0F, 0x87, 0x14, 0x01, 0x00, 0x00, 0x48, 0x8B, 0x90, 0x78,
        0x04, 0x01, 0x00, 0x31, 0xDB, 0x41, 0x89, 0xF6, 0x49, 0x39, 0xD4, 0x0F, 0x94, 0xC3, 0x4D, 0x69, 0xF6, 0x20, 0x30, 0x00, 0x00, 0x45, 0x31, 0xFF,
        0x89, 0x5C, 0x24, 0x48, 0x31, 0xDB, 0x4A, 0x8D, 0x3C, 0x30, 0x48, 0x89, 0x7C, 0x24, 0x50, 0xE9, 0x8F, 0x01, 0x00, 0x00, 0x48, 0xFF, 0xC7, 0x8B,
        0x54, 0x24, 0x4C, 0x89, 0x7C, 0x24, 0x5C, 0x39, 0xD7, 0x0F, 0x83, 0x4C, 0x04, 0x00, 0x00, 0x49, 0x8B, 0x54, 0xFD, 0x18, 0x48, 0x85, 0xD2, 0x0F,
        0x84, 0x3E, 0x04, 0x00, 0x00, 0x44, 0x0F, 0xB7, 0x5A, 0x6C, 0x48, 0x8B, 0x52, 0x28, 0x48, 0x89, 0x54, 0x24, 0x38, 0x31, 0xD2, 0x44, 0x89, 0x5C,
        0x24, 0x58, 0x89, 0x54, 0x24, 0x34, 0x44, 0x8B, 0x5C, 0x24, 0x58, 0x44, 0x39, 0x5C, 0x24, 0x34, 0x73, 0xBA, 0x48, 0x8B, 0x54, 0x24, 0x38, 0x0F,
        0xB7, 0x52, 0x4A, 0x41, 0x89, 0xD0, 0x45, 0x85, 0xFF, 0x0F, 0x85, 0x40, 0x01, 0x00, 0x00, 0x39, 0x50, 0x04, 0x0F, 0x85, 0xE8, 0x03, 0x00, 0x00,
        0x8B, 0x90, 0x90, 0x04, 0x01, 0x00, 0x44, 0x8B, 0x80, 0x80, 0x04, 0x01, 0x00, 0xFF, 0xC2, 0x49, 0xC1, 0xE0, 0x05, 0x89, 0x90, 0x90, 0x04, 0x01,
        0x00, 0x66, 0x8B, 0x55, 0x02, 0x4E, 0x8D, 0x84, 0x00, 0x70, 0x90, 0x00, 0x00, 0x48, 0x8D, 0x14, 0x95, 0x00, 0x00, 0x00, 0x00, 0x81, 0xE2, 0xFC,
        0xFF, 0x01, 0x00, 0x4C, 0x01, 0xE2, 0xF3, 0x0F, 0x10, 0x02, 0xF3, 0x0F, 0x10, 0x4A, 0x04, 0xF3, 0x41, 0x0F, 0x59, 0x00, 0xF3, 0x41, 0x0F, 0x59,
        0x48, 0x04, 0xF3, 0x0F, 0x58, 0xC1, 0xF3, 0x0F, 0x10, 0x4A, 0x08, 0xF3, 0x41, 0x0F, 0x59, 0x48, 0x08, 0xF3, 0x0F, 0x58, 0xC1, 0xF3, 0x0F, 0x10,
        0x4A, 0x0C, 0xF3, 0x41, 0x0F, 0x59, 0x48, 0x0C, 0xF3, 0x0F, 0x58, 0xC1, 0xF3, 0x0F, 0x59, 0xC0, 0xE9, 0x53, 0x07, 0x00, 0x00, 0x90, 0x90, 0x90,
        0x90, 0x83, 0x7C, 0x24, 0x48, 0x00, 0x75, 0x57, 0x48, 0x8B, 0x44, 0x24, 0x28, 0x0F, 0x28, 0xB4, 0x24, 0x60, 0x06, 0x00, 0x00, 0x0F, 0x28, 0xBC,
        0x24, 0x70, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x28, 0x84, 0x24, 0x80, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x28, 0x8C, 0x24, 0x90, 0x06, 0x00, 0x00, 0x44,
        0x0F, 0x28, 0x94, 0x24, 0xA0, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x28, 0x9C, 0x24, 0xB0, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x28, 0xA4, 0x24, 0xC0, 0x06,
        0x00, 0x00, 0x48, 0x81, 0xC4, 0xD8, 0x06, 0x00, 0x00, 0x5B, 0x5E, 0x5F, 0x5D, 0x41, 0x5C, 0x41, 0x5D, 0x41, 0x5E, 0x41, 0x5F, 0xFF, 0xE0, 0x89,
        0xF2, 0x0F, 0x57, 0xC0, 0x48, 0x69, 0xD2, 0x20, 0x30, 0x00, 0x00, 0xF3, 0x0F, 0x10, 0x4C, 0x10, 0x24, 0xF3, 0x0F, 0x59, 0xC1, 0x0F, 0x2F, 0xC8,
        0x0F, 0x86, 0x69, 0x03, 0x00, 0x00, 0x8B, 0x90, 0x94, 0x04, 0x01, 0x00, 0xFF, 0xC2, 0x89, 0x90, 0x94, 0x04, 0x01, 0x00, 0x31, 0xD2, 0x4C, 0x63,
        0xC2, 0x4E, 0x8D, 0x04, 0xC0, 0x4D, 0x8B, 0x88, 0xA0, 0x04, 0x01, 0x00, 0x4D, 0x39, 0xE9, 0x0F, 0x85, 0xE8, 0x02, 0x00, 0x00, 0xC7, 0x44, 0x24,
        0x48, 0x01, 0x00, 0x00, 0x00, 0x41, 0xBF, 0x01, 0x00, 0x00, 0x00, 0x48, 0x8B, 0x6C, 0x24, 0x40, 0x31, 0xFF, 0xE9, 0x68, 0xFE, 0xFF, 0xFF, 0x41,
        0x89, 0xD1, 0x41, 0x83, 0xE0, 0x07, 0x41, 0xC1, 0xE9, 0x03, 0x46, 0x0F, 0xB6, 0x8C, 0x08, 0x70, 0xB4, 0x00, 0x00, 0x45, 0x0F, 0xA3, 0xC1, 0x0F,
        0x83, 0x93, 0x02, 0x00, 0x00, 0x41, 0x89, 0xD1, 0x44, 0x8B, 0x5C, 0x24, 0x34, 0x41, 0x81, 0xC9, 0x00, 0x00, 0x02, 0x00, 0x44, 0x0B, 0x5C, 0x24,
        0x5C, 0x74, 0x09, 0x81, 0xCA, 0x00, 0x00, 0x01, 0x00, 0x41, 0x89, 0xD1, 0xE9, 0x90, 0x0A, 0x00, 0x00, 0x45, 0x31, 0xC0, 0x44, 0x8B, 0x52, 0x20,
        0x45, 0x39, 0xC2, 0x0F, 0x84, 0x5F, 0x02, 0x00, 0x00, 0x48, 0x83, 0xC2, 0x30, 0x44, 0x39, 0x4A, 0x0C, 0x74, 0x05, 0x41, 0xFF, 0xC0, 0xEB, 0xE8,
        0x66, 0x8B, 0x55, 0x02, 0x4C, 0x8D, 0x0C, 0x95, 0x00, 0x00, 0x00, 0x00, 0x66, 0x8B, 0x55, 0x00, 0x41, 0x81, 0xE1, 0xFC, 0xFF, 0x01, 0x00, 0x4D,
        0x01, 0xE1, 0x4C, 0x8D, 0x14, 0x95, 0x00, 0x00, 0x00, 0x00, 0x41, 0x8B, 0x11, 0x41, 0x81, 0xE2, 0xFC, 0xFF, 0x01, 0x00, 0x4D, 0x01, 0xE2, 0x83,
        0xFA, 0xFF, 0x75, 0x13, 0x8B, 0x90, 0x9C, 0x04, 0x01, 0x00, 0xFF, 0xC2, 0x89, 0x90, 0x9C, 0x04, 0x01, 0x00, 0xE9, 0x7B, 0x01, 0x00, 0x00, 0x83,
        0xFB, 0x3F, 0x0F, 0x87, 0x72, 0x01, 0x00, 0x00, 0x41, 0x89, 0xDB, 0x66, 0x0F, 0x6E, 0xE2, 0xF3, 0x41, 0x0F, 0x10, 0x59, 0x04, 0x0F, 0x57, 0xED,
        0x4E, 0x89, 0x4C, 0xDC, 0x60, 0x49, 0xC1, 0xE3, 0x04, 0xF3, 0x41, 0x0F, 0x10, 0x51, 0x08, 0xFF, 0xC3, 0x42, 0x89, 0x94, 0x1C, 0x60, 0x02, 0x00,
        0x00, 0x89, 0xF2, 0xF3, 0x41, 0x0F, 0x10, 0x49, 0x0C, 0xF3, 0x44, 0x0F, 0x10, 0xA0, 0x84, 0x04, 0x01, 0x00, 0x48, 0x69, 0xD2, 0x20, 0x30, 0x00,
        0x00, 0xF3, 0x42, 0x0F, 0x11, 0x9C, 0x1C, 0x64, 0x02, 0x00, 0x00, 0xF3, 0x42, 0x0F, 0x11, 0x94, 0x1C, 0x68, 0x02, 0x00, 0x00, 0xF3, 0x42, 0x0F,
        0x11, 0x8C, 0x1C, 0x6C, 0x02, 0x00, 0x00, 0xF3, 0x44, 0x0F, 0x10, 0x5C, 0x10, 0x24, 0x41, 0x8D, 0x50, 0x01, 0x48, 0x6B, 0xD2, 0x30, 0xF3, 0x41,
        0x0F, 0x59, 0xEB, 0x49, 0x8D, 0x54, 0x16, 0x10, 0x48, 0x01, 0xC2, 0xF3, 0x44, 0x0F, 0x10, 0x12, 0xF3, 0x44, 0x0F, 0x10, 0x4A, 0x04, 0xF3, 0x44,
        0x0F, 0x10, 0x42, 0x08, 0xF3, 0x0F, 0x10, 0x7A, 0x0C, 0x41, 0x0F, 0x28, 0xC2, 0x41, 0x0F, 0x28, 0xF1, 0xF3, 0x0F, 0x59, 0xF3, 0xF3, 0x0F, 0x59,
        0xC4, 0xF3, 0x0F, 0x58, 0xC6, 0x41, 0x0F, 0x28, 0xF0, 0xF3, 0x0F, 0x59, 0xF2, 0xF3, 0x0F, 0x58, 0xC6, 0x0F, 0x28, 0xF1, 0xF3, 0x0F, 0x59, 0xF7,
        0xF3, 0x0F, 0x58, 0xC6, 0x41, 0x0F, 0x28, 0xF3, 0x0F, 0x2F, 0xE8, 0x76, 0x08, 0x0F, 0x28, 0xF5, 0xF3, 0x41, 0x0F, 0x5C, 0xF3, 0xF3, 0x44, 0x0F,
        0x59, 0xD6, 0x41, 0x0F, 0x28, 0xC4, 0xF3, 0x41, 0x0F, 0x5C, 0xC3, 0xF3, 0x44, 0x0F, 0x59, 0xCE, 0xF3, 0x44, 0x0F, 0x59, 0xC6, 0xF3, 0x0F, 0x59,
        0xFE, 0xF3, 0x0F, 0x59, 0xE0, 0xF3, 0x0F, 0x59, 0xD8, 0xF3, 0x0F, 0x59, 0xD0, 0xF3, 0x0F, 0x59, 0xC8, 0xF3, 0x41, 0x0F, 0x58, 0xE2, 0xF3, 0x41,
        0x0F, 0x58, 0xD9, 0xF3, 0x41, 0x0F, 0x58, 0xD0, 0x0F, 0x28, 0xC4, 0xF3, 0x0F, 0x58, 0xCF, 0xF3, 0x0F, 0x59, 0xC4, 0x0F, 0x28, 0xF3, 0xF3, 0x0F,
        0x59, 0xF3, 0xF3, 0x0F, 0x58, 0xC6, 0x0F, 0x28, 0xF2, 0xF3, 0x0F, 0x59, 0xF2, 0xF3, 0x0F, 0x58, 0xC6, 0x0F, 0x28, 0xF1, 0xF3, 0x0F, 0x59, 0xF1,
        0xF3, 0x0F, 0x58, 0xC6, 0xF3, 0x0F, 0x51, 0xC0, 0x0F, 0x2F, 0xC5, 0x76, 0x27, 0xF3, 0x0F, 0x5E, 0xE0, 0xF3, 0x0F, 0x5E, 0xD8, 0xF3, 0x41, 0x0F,
        0x11, 0x21, 0xF3, 0x0F, 0x5E, 0xD0, 0xF3, 0x41, 0x0F, 0x11, 0x59, 0x04, 0xF3, 0x0F, 0x5E, 0xC8, 0xF3, 0x41, 0x0F, 0x11, 0x51, 0x08, 0xF3, 0x41,
        0x0F, 0x11, 0x49, 0x0C, 0x8B, 0x90, 0x98, 0x04, 0x01, 0x00, 0xFF, 0xC2, 0x89, 0x90, 0x98, 0x04, 0x01, 0x00, 0x45, 0x8B, 0x0A, 0x83, 0xFB, 0x3F,
        0x0F, 0x87, 0x82, 0x00, 0x00, 0x00, 0x41, 0x83, 0xF9, 0xFF, 0x74, 0x7C, 0x89, 0xDA, 0xF3, 0x41, 0x0F, 0x10, 0x42, 0x04, 0x4D, 0x6B, 0xC0, 0x30,
        0xFF, 0xC3, 0x4C, 0x89, 0x54, 0xD4, 0x60, 0x48, 0xC1, 0xE2, 0x04, 0x44, 0x89, 0x8C, 0x14, 0x60, 0x02, 0x00, 0x00, 0x4D, 0x8B, 0x4A, 0x08, 0xF3,
        0x0F, 0x11, 0x84, 0x14, 0x64, 0x02, 0x00, 0x00, 0x4D, 0x01, 0xF0, 0x4C, 0x89, 0x8C, 0x14, 0x68, 0x02, 0x00, 0x00, 0x41, 0x89, 0xF1, 0x49, 0x01,
        0xC0, 0x31, 0xD2, 0x4D, 0x69, 0xC9, 0x20, 0x30, 0x00, 0x00, 0x49, 0x01, 0xC1, 0xF3, 0x41, 0x0F, 0x10, 0x49, 0x24, 0xF3, 0x0F, 0x10, 0x80, 0x84,
        0x04, 0x01, 0x00, 0xF3, 0x0F, 0x5C, 0xC1, 0xF3, 0x41, 0x0F, 0x59, 0x4C, 0x10, 0x50, 0xF3, 0x41, 0x0F, 0x59, 0x04, 0x12, 0xF3, 0x0F, 0x58, 0xC1,
        0xF3, 0x41, 0x0F, 0x11, 0x04, 0x12, 0x48, 0x83, 0xC2, 0x04, 0x48, 0x83, 0xFA, 0x0C, 0x75, 0xCD, 0xFF, 0x44, 0x24, 0x34, 0x48, 0x83, 0xC5, 0x0C,
        0x48, 0x83, 0x44, 0x24, 0x38, 0x50, 0xE9, 0xDB, 0xFB, 0xFF, 0xFF, 0x45, 0x85, 0xFF, 0x75, 0x2D, 0xE9, 0x74, 0xFC, 0xFF, 0xFF, 0x4D, 0x8B, 0x88,
        0xA0, 0x04, 0x01, 0x00, 0x4D, 0x85, 0xC9, 0x75, 0x0C, 0x4D, 0x89, 0xA8, 0xA0, 0x04, 0x01, 0x00, 0xE9, 0x00, 0xFD, 0xFF, 0xFF, 0xFF, 0xC2, 0x83,
        0xFA, 0x08, 0x0F, 0x85, 0xDE, 0xFC, 0xFF, 0xFF, 0xE9, 0xF0, 0xFC, 0xFF, 0xFF, 0x48, 0x8B, 0x44, 0x24, 0x28, 0xFF, 0xD0, 0x83, 0xEB, 0x01, 0x72,
        0x39, 0x89, 0xDA, 0x48, 0x8D, 0xB4, 0x24, 0x60, 0x02, 0x00, 0x00, 0x48, 0x8B, 0x4C, 0xD4, 0x60, 0x48, 0xC1, 0xE2, 0x04, 0x48, 0x01, 0xF2, 0x4C,
        0x8B, 0x02, 0x4C, 0x89, 0x01, 0x48, 0x8B, 0x52, 0x08, 0x48, 0x89, 0x51, 0x08, 0xEB, 0xD5, 0x8B, 0x90, 0x94, 0x04, 0x01, 0x00, 0xFF, 0xC2, 0x89,
        0x90, 0x94, 0x04, 0x01, 0x00, 0xE9, 0x0E, 0xFC, 0xFF, 0xFF, 0x0F, 0x28, 0xB4, 0x24, 0x60, 0x06, 0x00, 0x00, 0x0F, 0x28, 0xBC, 0x24, 0x70, 0x06,
        0x00, 0x00, 0x44, 0x0F, 0x28, 0x84, 0x24, 0x80, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x28, 0x8C, 0x24, 0x90, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x28, 0x94,
        0x24, 0xA0, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x28, 0x9C, 0x24, 0xB0, 0x06, 0x00, 0x00, 0x44, 0x0F, 0x28, 0xA4, 0x24, 0xC0, 0x06, 0x00, 0x00, 0x48,
        0x81, 0xC4, 0xD8, 0x06, 0x00, 0x00, 0x5B, 0x5E, 0x5F, 0x5D, 0x41, 0x5C, 0x41, 0x5D, 0x41, 0x5E, 0x41, 0x5F, 0xC3, 0x0F, 0x1F, 0x44, 0x00, 0x00,
        0x48, 0xB8, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 0x44, 0x8B, 0x00, 0x41, 0x83, 0xF8, 0x02, 0x0F, 0x87, 0xDE, 0x02, 0x00, 0x00, 0x56,
        0x4D, 0x69, 0xC8, 0x20, 0x30, 0x00, 0x00, 0x49, 0x89, 0xCA, 0x0F, 0x57, 0xE4, 0x53, 0x4A, 0x8D, 0x0C, 0x08, 0x48, 0x83, 0xEC, 0x78, 0x44, 0x0F,
        0x29, 0x64, 0x24, 0x60, 0xF3, 0x44, 0x0F, 0x10, 0x61, 0x24, 0x0F, 0x29, 0x34, 0x24, 0xF3, 0x41, 0x0F, 0x59, 0xE4, 0x0F, 0x29, 0x7C, 0x24, 0x10,
        0x44, 0x0F, 0x29, 0x44, 0x24, 0x20, 0x44, 0x0F, 0x29, 0x4C, 0x24, 0x30, 0x44, 0x0F, 0x29, 0x54, 0x24, 0x40, 0x44, 0x0F, 0x29, 0x5C, 0x24, 0x50,
        0x44, 0x0F, 0x2F, 0xE4, 0x0F, 0x86, 0x5D, 0x02, 0x00, 0x00, 0x49, 0x8B, 0x5A, 0x08, 0x4D, 0x8B, 0x5A, 0x18, 0x48, 0x85, 0xDB, 0x0F, 0x84, 0x4C,
        0x02, 0x00, 0x00, 0xE9, 0x84, 0x06, 0x00, 0x00, 0x90, 0x90, 0x90, 0x90, 0x89, 0xD2, 0x4D, 0x8B, 0x12, 0x48, 0x6B, 0xD2, 0x0C, 0x49, 0x8D, 0x74,
        0x12, 0x20, 0x66, 0x8B, 0x56, 0x08, 0x83, 0xE2, 0x3F, 0x4C, 0x8B, 0x54, 0xD3, 0x18, 0x4D, 0x85, 0xD2, 0x0F, 0x84, 0x20, 0x02, 0x00, 0x00, 0x66,
        0x8B, 0x56, 0x0A, 0x81, 0xE2, 0xFF, 0x07, 0x00, 0x00, 0x48, 0x6B, 0xD2, 0x50, 0x49, 0x03, 0x52, 0x28, 0x48, 0x3B, 0x51, 0x10, 0x0F, 0x82, 0x04,
        0x02, 0x00, 0x00, 0x48, 0x39, 0x51, 0x18, 0x0F, 0x82, 0xFA, 0x01, 0x00, 0x00, 0x8B, 0x59, 0x20, 0x45, 0x31, 0xD2, 0x44, 0x39, 0xD3, 0x0F, 0x84,
        0xEB, 0x01, 0x00, 0x00, 0x48, 0x83, 0xC1, 0x30, 0x48, 0x39, 0x11, 0x74, 0x05, 0x41, 0xFF, 0xC2, 0xEB, 0xE9, 0xE9, 0x28, 0x06, 0x00, 0x00, 0x90,
        0x90, 0x90, 0x90, 0x90, 0x48, 0x6B, 0xD3, 0x30, 0x48, 0x01, 0xCA, 0x83, 0x7C, 0x10, 0x3C, 0x00, 0x0F, 0x84, 0xC1, 0x01, 0x00, 0x00, 0x66, 0x8B,
        0x56, 0x02, 0x66, 0x8B, 0x0E, 0x48, 0x8D, 0x14, 0x95, 0x00, 0x00, 0x00, 0x00, 0x48, 0x8D, 0x0C, 0x8D, 0x00, 0x00, 0x00, 0x00, 0x81, 0xE2, 0xFC,
        0xFF, 0x01, 0x00, 0x81, 0xE1, 0xFC, 0xFF, 0x01, 0x00, 0x4C, 0x01, 0xDA, 0x4C, 0x01, 0xD9, 0x44, 0x8B, 0x1A, 0x41, 0x83, 0xFB, 0xFF, 0x75, 0x13,
        0x8B, 0x90, 0xE8, 0x04, 0x01, 0x00, 0xFF, 0xC2, 0x89, 0x90, 0xE8, 0x04, 0x01, 0x00, 0xE9, 0x2D, 0x01, 0x00, 0x00, 0xE9, 0xE0, 0x02, 0x00, 0x00,
        0x90, 0x90, 0x90, 0x66, 0x41, 0x0F, 0x6E, 0xC3, 0xF3, 0x0F, 0x10, 0x5A, 0x08, 0x4D, 0x6B, 0xD2, 0x30, 0xF3, 0x0F, 0x10, 0x52, 0x0C, 0x66, 0x41,
        0x0F, 0x6E, 0xCB, 0xF3, 0x44, 0x0F, 0x10, 0x90, 0x84, 0x04, 0x01, 0x00, 0x44, 0x0F, 0x28, 0xCE, 0x4F, 0x8D, 0x54, 0x11, 0x10, 0x49, 0x01, 0xC2,
        0xF3, 0x45, 0x0F, 0x10, 0x02, 0xF3, 0x45, 0x0F, 0x10, 0x5A, 0x04, 0xF3, 0x41, 0x0F, 0x10, 0x6A, 0x08, 0xF3, 0x41, 0x0F, 0x10, 0x7A, 0x0C, 0xF3,
        0x45, 0x0F, 0x59, 0xCB, 0xF3, 0x41, 0x0F, 0x59, 0xC0, 0xF3, 0x41, 0x0F, 0x58, 0xC1, 0x44, 0x0F, 0x28, 0xCB, 0xF3, 0x44, 0x0F, 0x59, 0xCD, 0xF3,
        0x41, 0x0F, 0x58, 0xC1, 0x44, 0x0F, 0x28, 0xCA, 0xF3, 0x44, 0x0F, 0x59, 0xCF, 0xF3, 0x41, 0x0F, 0x58, 0xC1, 0x45, 0x0F, 0x28, 0xCC, 0x0F, 0x2F,
        0xE0, 0x76, 0x09, 0x44, 0x0F, 0x28, 0xCC, 0xF3, 0x45, 0x0F, 0x5C, 0xCC, 0xF3, 0x45, 0x0F, 0x5C, 0xD4, 0xF3, 0x45, 0x0F, 0x59, 0xC1, 0x41, 0x0F,
        0x28, 0xC3, 0xF3, 0x41, 0x0F, 0x59, 0xC1, 0xF3, 0x41, 0x0F, 0x59, 0xE9, 0xF3, 0x41, 0x0F, 0x59, 0xCA, 0xF3, 0x41, 0x0F, 0x59, 0xF2, 0xF3, 0x41,
        0x0F, 0x59, 0xDA, 0xF3, 0x41, 0x0F, 0x59, 0xD2, 0xF3, 0x41, 0x0F, 0x59, 0xF9, 0xF3, 0x41, 0x0F, 0x58, 0xC8, 0xF3, 0x0F, 0x58, 0xF0, 0xF3, 0x0F,
        0x58, 0xDD, 0x0F, 0x28, 0xC1, 0xF3, 0x0F, 0x59, 0xC1, 0x0F, 0x28, 0xEE, 0xF3, 0x0F, 0x58, 0xD7, 0xF3, 0x0F, 0x59, 0xEE, 0xF3, 0x0F, 0x58, 0xC5,
        0x0F, 0x28, 0xEB, 0xF3, 0x0F, 0x59, 0xEB, 0xF3, 0x0F, 0x58, 0xC5, 0x0F, 0x28, 0xEA, 0xF3, 0x0F, 0x59, 0xEA, 0xF3, 0x0F, 0x58, 0xC5, 0xF3, 0x0F,
        0x51, 0xC0, 0x0F, 0x2F, 0xC4, 0x76, 0x23, 0xF3, 0x0F, 0x5E, 0xC8, 0xF3, 0x0F, 0x5E, 0xF0, 0xF3, 0x0F, 0x11, 0x0A, 0xF3, 0x0F, 0x5E, 0xD8, 0xF3,
        0x0F, 0x11, 0x72, 0x04, 0xF3, 0x0F, 0x5E, 0xD0, 0xF3, 0x0F, 0x11, 0x5A, 0x08, 0xF3, 0x0F, 0x11, 0x52, 0x0C, 0xE9, 0x5F, 0x02, 0x00, 0x00, 0x90,
        0xFF, 0xC2, 0x89, 0x90, 0xE4, 0x04, 0x01, 0x00, 0x83, 0x39, 0xFF, 0x74, 0x4A, 0x48, 0x6B, 0xD3, 0x30, 0x4D, 0x69, 0xC0, 0x20, 0x30, 0x00, 0x00,
        0x4C, 0x01, 0xCA, 0x45, 0x31, 0xC9, 0x48, 0x01, 0xC2, 0x49, 0x01, 0xC0, 0xF3, 0x41, 0x0F, 0x10, 0x48, 0x24, 0xF3, 0x0F, 0x10, 0x80, 0x84, 0x04,
        0x01, 0x00, 0xF3, 0x0F, 0x5C, 0xC1, 0xF3, 0x42, 0x0F, 0x59, 0x4C, 0x0A, 0x50, 0xF3, 0x42, 0x0F, 0x59, 0x04, 0x09, 0xF3, 0x0F, 0x58, 0xC1, 0xF3,
        0x42, 0x0F, 0x11, 0x04, 0x09, 0x49, 0x83, 0xC1, 0x04, 0x49, 0x83, 0xF9, 0x0C, 0x75, 0xCD, 0x0F, 0x28, 0x34, 0x24, 0x0F, 0x28, 0x7C, 0x24, 0x10,
        0x44, 0x0F, 0x28, 0x44, 0x24, 0x20, 0x44, 0x0F, 0x28, 0x4C, 0x24, 0x30, 0x44, 0x0F, 0x28, 0x54, 0x24, 0x40, 0x44, 0x0F, 0x28, 0x5C, 0x24, 0x50,
        0x44, 0x0F, 0x28, 0x64, 0x24, 0x60, 0x48, 0x83, 0xC4, 0x78, 0x5B, 0x5E, 0xC3, 0xC3, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC,
        0x4D, 0x89, 0xEA, 0x49, 0xC1, 0xEA, 0x04, 0x4D, 0x89, 0xEB, 0x49, 0xC1, 0xEB, 0x0E, 0x4D, 0x31, 0xDA, 0x41, 0x81, 0xE2, 0xFF, 0x03, 0x00, 0x00,
        0x44, 0x8B, 0x98, 0x48, 0x31, 0x01, 0x00, 0x41, 0x83, 0xE3, 0x01, 0x41, 0xC1, 0xE3, 0x0E, 0x49, 0x01, 0xC3, 0x4F, 0x8B, 0x8C, 0xD3, 0xA0, 0x91,
        0x01, 0x00, 0x4D, 0x85, 0xC9, 0x74, 0x15, 0x4D, 0x39, 0xE9, 0x0F, 0x84, 0x78, 0xF8, 0xFF, 0xFF, 0x41, 0xFF, 0xC2, 0x41, 0x81, 0xE2, 0xFF, 0x03,
        0x00, 0x00, 0xEB, 0xDE, 0x0F, 0x2F, 0x80, 0x88, 0x04, 0x01, 0x00, 0x41, 0x0F, 0x97, 0xC0, 0x45, 0x0F, 0xB6, 0xC0, 0x89, 0xF2, 0x48, 0x69, 0xD2,
        0x20, 0x30, 0x00, 0x00, 0x44, 0x8B, 0x5C, 0x10, 0x24, 0x49, 0xC7, 0xC2, 0xFF, 0xFF, 0xFF, 0xFF, 0x31, 0xD2, 0x4C, 0x8B, 0x8C, 0xD0, 0xA0, 0x04,
        0x01, 0x00, 0x4D, 0x39, 0xE9, 0x74, 0x55, 0x4D, 0x85, 0xC9, 0x74, 0x0A, 0x83, 0xBC, 0x90, 0xF0, 0x04, 0x01, 0x00, 0x00, 0x75, 0x08, 0x4D, 0x85,
        0xD2, 0x79, 0x03, 0x49, 0x89, 0xD2, 0xFF, 0xC2, 0x83, 0xFA, 0x08, 0x75, 0xD5, 0x45, 0x85, 0xDB, 0x75, 0x20, 0x45, 0x85, 0xC0, 0x74, 0x73, 0x4D,
        0x85, 0xD2, 0x78, 0x6E, 0x42, 0xC7, 0x84, 0x90, 0xF0, 0x04, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x4E, 0x89, 0xAC, 0xD0, 0xA0, 0x04, 0x01, 0x00,
        0xEB, 0x58, 0x4D, 0x8B, 0x4D, 0x18, 0x66, 0x41, 0x81, 0x79, 0x6C, 0xC8, 0x00, 0x76, 0x4B, 0x45, 0x31, 0xC0, 0xEB, 0x46, 0x44, 0x8B, 0x8C, 0x90,
        0xF0, 0x04, 0x01, 0x00, 0x41, 0x81, 0xF9, 0x00, 0x00, 0x01, 0x00, 0x72, 0x05, 0x45, 0x31, 0xC0, 0xEB, 0x30, 0x45, 0x85, 0xDB, 0x75, 0x23, 0x45,
        0x85, 0xC0, 0x74, 0x0B, 0x41, 0x83, 0xF9, 0x3C, 0x73, 0x20, 0x41, 0xFF, 0xC1, 0xEB, 0x09, 0x41, 0x83, 0xE9, 0x02, 0x79, 0x03, 0x45, 0x31, 0xC9,
        0x44, 0x89, 0x8C, 0x90, 0xF0, 0x04, 0x01, 0x00, 0xEB, 0x08, 0x41, 0x83, 0xF9, 0x0A, 0x73, 0x13, 0xEB, 0xA8, 0x45, 0x85, 0xC0, 0x75, 0x0C, 0x83,
        0x7C, 0x24, 0x48, 0x00, 0x75, 0x05, 0xE9, 0x8D, 0xF7, 0xFF, 0xFF, 0xE9, 0xDF, 0xF7, 0xFF, 0xFF, 0x48, 0x6B, 0xF3, 0x30, 0x4C, 0x01, 0xCE, 0x8B,
        0x74, 0x30, 0x38, 0x81, 0xE6, 0xFF, 0x00, 0x00, 0x00, 0x41, 0x53, 0x4C, 0x8B, 0x1A, 0x4C, 0x3B, 0x9C, 0xF0, 0x10, 0x25, 0x01, 0x00, 0x41, 0x5B,
        0x75, 0x0F, 0x83, 0xB8, 0xE0, 0x04, 0x01, 0x00, 0x02, 0x0F, 0x84, 0x68, 0xFE, 0xFF, 0xFF, 0xEB, 0x53, 0xFF, 0x84, 0xB0, 0x10, 0x2D, 0x01, 0x00,
        0x48, 0x89, 0x94, 0xF0, 0xA0, 0x11, 0x02, 0x00, 0xC1, 0xE6, 0x05, 0x0F, 0x10, 0x32, 0x0F, 0x11, 0xB4, 0x30, 0x10, 0x05, 0x01, 0x00, 0xC7, 0x84,
        0x30, 0x2C, 0x05, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x83, 0x39, 0xFF, 0x74, 0x26, 0xF2, 0x0F, 0x10, 0x31, 0xF2, 0x0F, 0x11, 0xB4, 0x30, 0x20,
        0x05, 0x01, 0x00, 0xF3, 0x0F, 0x10, 0x71, 0x08, 0xF3, 0x0F, 0x11, 0xB4, 0x30, 0x28, 0x05, 0x01, 0x00, 0xC7, 0x84, 0x30, 0x2C, 0x05, 0x01, 0x00,
        0x01, 0x00, 0x00, 0x00, 0x83, 0xB8, 0xE0, 0x04, 0x01, 0x00, 0x03, 0x0F, 0x84, 0x06, 0xFE, 0xFF, 0xFF, 0x41, 0xFF, 0xC2, 0xF3, 0x0F, 0x10, 0x72,
        0x04, 0xE9, 0x85, 0xFC, 0xFF, 0xFF, 0x4C, 0x6B, 0xD3, 0x30, 0x4D, 0x01, 0xCA, 0x46, 0x8B, 0x54, 0x10, 0x38, 0x41, 0x81, 0xE2, 0xFF, 0x00, 0x00,
        0x00, 0x4C, 0x8B, 0x1A, 0x4E, 0x89, 0x9C, 0xD0, 0x10, 0x25, 0x01, 0x00, 0x8B, 0x90, 0xE4, 0x04, 0x01, 0x00, 0xE9, 0x79, 0xFD, 0xFF, 0xFF, 0x41,
        0x50, 0x41, 0x51, 0x41, 0x52, 0x49, 0x3B, 0x94, 0xCB, 0x10, 0x31, 0x01, 0x00, 0x74, 0x6F, 0x45, 0x8B, 0x83, 0x48, 0x31, 0x01, 0x00, 0x41, 0x83,
        0xE0, 0x01, 0x4E, 0x8D, 0x04, 0x41, 0x49, 0xC1, 0xE0, 0x0D, 0x4D, 0x01, 0xD8, 0x49, 0x89, 0xD1, 0x49, 0xC1, 0xE9, 0x04, 0x49, 0x89, 0xD2, 0x49,
        0xC1, 0xEA, 0x0E, 0x4D, 0x31, 0xD1, 0x41, 0x81, 0xE1, 0xFF, 0x03, 0x00, 0x00, 0x4F, 0x8B, 0x94, 0xC8, 0xA0, 0x91, 0x01, 0x00, 0x4D, 0x85, 0xD2,
        0x74, 0x1D, 0x49, 0x39, 0xD2, 0x74, 0x0C, 0x41, 0xFF, 0xC1, 0x41, 0x81, 0xE1, 0xFF, 0x03, 0x00, 0x00, 0xEB, 0xE2, 0x41, 0xFF, 0x84, 0x8B, 0x38,
        0x31, 0x01, 0x00, 0x31, 0xC9, 0xEB, 0x24, 0x41, 0xFF, 0x84, 0x8B, 0x40, 0x31, 0x01, 0x00, 0x49, 0x89, 0x94, 0xCB, 0x20, 0x31, 0x01, 0x00, 0xB9,
        0x01, 0x00, 0x00, 0x00, 0xEB, 0x0D, 0x41, 0xFF, 0x84, 0x8B, 0x30, 0x31, 0x01, 0x00, 0xB9, 0x01, 0x00, 0x00, 0x00, 0x41, 0x5A, 0x41, 0x59, 0x41,
        0x58, 0xC3, 0x44, 0x0F, 0x29, 0xA4, 0x24, 0x80, 0x00, 0x00, 0x00, 0x4C, 0x89, 0x84, 0x24, 0x90, 0x00, 0x00, 0x00, 0xE9, 0x49, 0xF1, 0xFF, 0xFF,
        0x4C, 0x89, 0x24, 0x24, 0x4C, 0x89, 0x6C, 0x24, 0x08, 0x4C, 0x89, 0x74, 0x24, 0x10, 0x4C, 0x89, 0x7C, 0x24, 0x18, 0x83, 0xBB, 0x58, 0x31, 0x01,
        0x00, 0x00, 0x0F, 0x84, 0x93, 0x00, 0x00, 0x00, 0x49, 0x69, 0xD1, 0x20, 0x30, 0x00, 0x00, 0x4C, 0x6B, 0xC0, 0x30, 0x4C, 0x01, 0xC2, 0x44, 0x8B,
        0x44, 0x13, 0x38, 0x44, 0x3B, 0x83, 0x80, 0x04, 0x01, 0x00, 0x75, 0x77, 0x41, 0xB8, 0x01, 0x00, 0x00, 0x00, 0xF0, 0x44, 0x0F, 0xC1, 0x83, 0x5C,
        0x31, 0x01, 0x00, 0x41, 0x83, 0xF8, 0x10, 0x73, 0x62, 0x41, 0xBA, 0x28, 0x00, 0x00, 0x00, 0x65, 0x48, 0x8B, 0x14, 0x25, 0x08, 0x00, 0x00, 0x00,
        0x49, 0x89, 0xD3, 0x49, 0x29, 0xE3, 0x76, 0x1C, 0x65, 0x48, 0x3B, 0x24, 0x25, 0x10, 0x00, 0x00, 0x00, 0x72, 0x11, 0x49, 0xC1, 0xEB, 0x03, 0x41,
        0xBA, 0xC0, 0x00, 0x00, 0x00, 0x4D, 0x39, 0xD3, 0x4D, 0x0F, 0x42, 0xD3, 0x4C, 0x89, 0xC1, 0x48, 0x69, 0xC9, 0x00, 0x06, 0x00, 0x00, 0x48, 0x8D,
        0x8C, 0x0B, 0xA0, 0x31, 0x01, 0x00, 0x45, 0x31, 0xDB, 0x4D, 0x39, 0xD3, 0x73, 0x0D, 0x4A, 0x8B, 0x14, 0xDC, 0x4A, 0x89, 0x14, 0xD9, 0x41, 0xFF,
        0xC3, 0xEB, 0xEE, 0x46, 0x89, 0x94, 0x83, 0x60, 0x31, 0x01, 0x00, 0x8B, 0x93, 0x4C, 0x31, 0x01, 0x00, 0x81, 0xFA, 0x00, 0x06, 0x00, 0x00, 0x73,
        0x32, 0x48, 0x8B, 0x14, 0x14, 0x4C, 0x8B, 0x83, 0x50, 0x31, 0x01, 0x00, 0x4D, 0x85, 0xC0, 0x78, 0x0D, 0x48, 0x81, 0xFA, 0x00, 0x00, 0x01, 0x00,
        0x72, 0x19, 0x4A, 0x8B, 0x14, 0x02, 0x49, 0x89, 0xDB, 0xB9, 0x01, 0x00, 0x00, 0x00, 0xE8, 0x6C, 0xFE, 0xFF, 0xFF, 0x85, 0xC9, 0x0F, 0x84, 0x13,
        0xF3, 0xFF, 0xFF, 0x49, 0x69, 0xC9, 0x20, 0x30, 0x00, 0x00, 0x48, 0x6B, 0xD0, 0x30, 0x4D, 0x69, 0xC1, 0x20, 0x30, 0x00, 0x00, 0xE9, 0xBA, 0xF0,
        0xFF, 0xFF, 0x4E, 0x8D, 0x9C, 0x03, 0x70, 0x90, 0x00, 0x00, 0xE9, 0xD4, 0xF0, 0xFF, 0xFF, 0x0F, 0x57, 0xF6, 0xF3, 0x42, 0x0F, 0x10, 0x54, 0x0B,
        0x24, 0x83, 0xBB, 0xE0, 0x04, 0x01, 0x00, 0x02, 0x0F, 0x85, 0x09, 0xF1, 0xFF, 0xFF, 0xF2, 0x0F, 0x10, 0x06, 0xF2, 0x42, 0x0F, 0x10, 0x8C, 0xD3,
        0x10, 0x25, 0x01, 0x00, 0x0F, 0x5C, 0xC1, 0x0F, 0x59, 0xC0, 0x0F, 0x28, 0xC8, 0x0F, 0xC6, 0xC9, 0x55, 0xF3, 0x0F, 0x58, 0xC1, 0xBA, 0x77, 0xCC,
        0x2B, 0x32, 0x66, 0x0F, 0x6E, 0xCA, 0x0F, 0x2F, 0xC1, 0x0F, 0x83, 0xD8, 0xF0, 0xFF, 0xFF, 0xE9, 0xA2, 0xF2, 0xFF, 0xFF, 0x4D, 0x85, 0xDB, 0x0F,
        0x84, 0xBA, 0xFB, 0xFF, 0xFF, 0x48, 0x89, 0x5C, 0x24, 0x70, 0xE9, 0x6D, 0xF9, 0xFF, 0xFF, 0x48, 0x8B, 0x54, 0x24, 0x70, 0x41, 0x53, 0x49, 0x89,
        0xC3, 0x31, 0xC9, 0xE8, 0xCF, 0xFD, 0xFF, 0xFF, 0x41, 0x5B, 0x85, 0xC9, 0x0F, 0x84, 0x95, 0xFB, 0xFF, 0xFF, 0x44, 0x89, 0xD3, 0x49, 0x69, 0xC8,
        0x20, 0x30, 0x00, 0x00, 0xE9, 0xB3, 0xF9, 0xFF, 0xFF, 0x41, 0xF7, 0xC1, 0x00, 0x00, 0x02, 0x00, 0x74, 0x49, 0x45, 0x31, 0xC0, 0x44, 0x3B, 0x44,
        0x24, 0x4C, 0x73, 0x3A, 0x4B, 0x8B, 0x54, 0xC5, 0x18, 0x48, 0x85, 0xD2, 0x74, 0x2B, 0x44, 0x0F, 0xB7, 0x52, 0x6C, 0x48, 0x8B, 0x52, 0x28, 0x45,
        0x85, 0xD2, 0x74, 0x1D, 0x44, 0x0F, 0xB7, 0x5A, 0x4A, 0x45, 0x85, 0xDB, 0x74, 0x0A, 0x44, 0x0F, 0xA3, 0x98, 0x70, 0xB4, 0x00, 0x00, 0x72, 0x13,
        0x48, 0x83, 0xC2, 0x50, 0x41, 0xFF, 0xCA, 0x75, 0xE3, 0x41, 0xFF, 0xC0, 0xEB, 0xBF, 0xE9, 0x8D, 0xF7, 0xFF, 0xFF, 0x48, 0x8B, 0x54, 0x24, 0x50,
        0xE9, 0x14, 0xF5, 0xFF, 0xFF
    };
    // goes in front of the game's own look-ups in the animation: keeps every register as it was, and calls the third part of the code above
    const unsigned char kSeatFront[] = {
        0x50, 0x48, 0xB8, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x83, 0x38, 0x00, 0x58, 0x0F, 0x84, 0x90, 0x00, 0x00, 0x00, 0x50, 0x51, 0x52,
        0x41, 0x50, 0x41, 0x51, 0x41, 0x52, 0x41, 0x53, 0x48, 0x81, 0xEC, 0xE0, 0x00, 0x00, 0x00, 0xC5, 0xFC, 0x11, 0x44, 0x24, 0x20, 0xC5, 0xFC, 0x11,
        0x4C, 0x24, 0x40, 0xC5, 0xFC, 0x11, 0x54, 0x24, 0x60, 0xC5, 0xFC, 0x11, 0x9C, 0x24, 0x80, 0x00, 0x00, 0x00, 0xC5, 0xFC, 0x11, 0xA4, 0x24, 0xA0,
        0x00, 0x00, 0x00, 0xC5, 0xFC, 0x11, 0xAC, 0x24, 0xC0, 0x00, 0x00, 0x00, 0xC5, 0xF8, 0x77, 0x44, 0x89, 0xC2, 0x48, 0xB8, 0x22, 0x22, 0x22, 0x22,
        0x22, 0x22, 0x22, 0x22, 0xFF, 0xD0, 0xC5, 0xFC, 0x10, 0x44, 0x24, 0x20, 0xC5, 0xFC, 0x10, 0x4C, 0x24, 0x40, 0xC5, 0xFC, 0x10, 0x54, 0x24, 0x60,
        0xC5, 0xFC, 0x10, 0x9C, 0x24, 0x80, 0x00, 0x00, 0x00, 0xC5, 0xFC, 0x10, 0xA4, 0x24, 0xA0, 0x00, 0x00, 0x00, 0xC5, 0xFC, 0x10, 0xAC, 0x24, 0xC0,
        0x00, 0x00, 0x00, 0x48, 0x81, 0xC4, 0xE0, 0x00, 0x00, 0x00, 0x41, 0x5B, 0x41, 0x5A, 0x41, 0x59, 0x41, 0x58, 0x5A, 0x59, 0x58
    };
    // Goes round one of those look-ups. The game changes what is in the animation itself and writes that back, so what is left in there of ours
    // builds up in its own pose. With putBack on, ours is only in there while the look-up is answered
    const unsigned char kSeatWrap[] = {
        0x50, 0x48, 0xB8, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x83, 0x38, 0x00, 0x0F, 0x84, 0x96, 0x02, 0x00, 0x00, 0x83, 0x78, 0x0C, 0x00,
        0x0F, 0x84, 0xBA, 0x02, 0x00, 0x00, 0xF7, 0x40, 0x0C, 0x44, 0x44, 0x44, 0x44, 0x0F, 0x84, 0x7F, 0x02, 0x00, 0x00, 0x58, 0x48, 0x81, 0xEC, 0x88,
        0x01, 0x00, 0x00, 0x48, 0x89, 0x4C, 0x24, 0x30, 0x48, 0x89, 0x54, 0x24, 0x38, 0x4C, 0x89, 0x44, 0x24, 0x40, 0x4C, 0x89, 0x4C, 0x24, 0x48, 0x4C,
        0x89, 0x54, 0x24, 0x50, 0x4C, 0x89, 0x5C, 0x24, 0x58, 0x48, 0x89, 0x44, 0x24, 0x60, 0xC5, 0xFC, 0x11, 0x84, 0x24, 0xC0, 0x00, 0x00, 0x00, 0xC5,
        0xFC, 0x11, 0x8C, 0x24, 0xE0, 0x00, 0x00, 0x00, 0xC5, 0xFC, 0x11, 0x94, 0x24, 0x00, 0x01, 0x00, 0x00, 0xC5, 0xFC, 0x11, 0x9C, 0x24, 0x20, 0x01,
        0x00, 0x00, 0xC5, 0xFC, 0x11, 0xA4, 0x24, 0x40, 0x01, 0x00, 0x00, 0xC5, 0xFC, 0x11, 0xAC, 0x24, 0x60, 0x01, 0x00, 0x00, 0xC5, 0xF8, 0x77, 0x4C,
        0x8B, 0x1D, 0x22, 0x02, 0x00, 0x00, 0x49, 0x81, 0xC3, 0xC4, 0x14, 0x01, 0x00, 0x65, 0x44, 0x8B, 0x14, 0x25, 0x48, 0x00, 0x00, 0x00, 0xC7, 0x84,
        0x24, 0x80, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x45, 0x39, 0x13, 0x74, 0x23, 0x41, 0xB9, 0xA0, 0x86, 0x01, 0x00, 0x31, 0xC0, 0xF0, 0x45,
        0x0F, 0xB1, 0x13, 0x74, 0x09, 0xF3, 0x90, 0x41, 0xFF, 0xC9, 0x75, 0xF0, 0xEB, 0x0B, 0xC7, 0x84, 0x24, 0x80, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00,
        0x00, 0x4C, 0x8B, 0x19, 0x4C, 0x8B, 0x49, 0x18, 0x41, 0x89, 0xD2, 0x4F, 0x8D, 0x14, 0x52, 0x43, 0x0F, 0xB7, 0x44, 0x93, 0x22, 0x25, 0xFF, 0x7F,
        0x00, 0x00, 0x49, 0x8D, 0x04, 0x81, 0x48, 0x89, 0x84, 0x24, 0xB0, 0x00, 0x00, 0x00, 0x0F, 0x10, 0x00, 0x0F, 0x11, 0x44, 0x24, 0x70, 0x43, 0x0F,
        0xB7, 0x44, 0x93, 0x20, 0x25, 0xFF, 0x7F, 0x00, 0x00, 0x49, 0x8D, 0x04, 0x81, 0x48, 0x89, 0x84, 0x24, 0xB8, 0x00, 0x00, 0x00, 0x0F, 0x10, 0x00,
        0x0F, 0x11, 0x84, 0x24, 0x80, 0x00, 0x00, 0x00, 0x90, 0x90, 0x90, 0xFF, 0x15, 0x8F, 0x01, 0x00, 0x00, 0x48, 0x8B, 0x84, 0x24, 0xB0, 0x00, 0x00,
        0x00, 0x0F, 0x10, 0x00, 0x0F, 0x11, 0x84, 0x24, 0x90, 0x00, 0x00, 0x00, 0x48, 0x8B, 0x84, 0x24, 0xB8, 0x00, 0x00, 0x00, 0x0F, 0x10, 0x00, 0x0F,
        0x11, 0x84, 0x24, 0xA0, 0x00, 0x00, 0x00, 0x48, 0x8B, 0x4C, 0x24, 0x30, 0x48, 0x8B, 0x54, 0x24, 0x38, 0x4C, 0x8B, 0x44, 0x24, 0x40, 0x4C, 0x8B,
        0x4C, 0x24, 0x48, 0x4C, 0x8B, 0x54, 0x24, 0x50, 0x4C, 0x8B, 0x5C, 0x24, 0x58, 0x48, 0x8B, 0x44, 0x24, 0x60, 0xC5, 0xFC, 0x10, 0x84, 0x24, 0xC0,
        0x00, 0x00, 0x00, 0xC5, 0xFC, 0x10, 0x8C, 0x24, 0xE0, 0x00, 0x00, 0x00, 0xC5, 0xFC, 0x10, 0x94, 0x24, 0x00, 0x01, 0x00, 0x00, 0xC5, 0xFC, 0x10,
        0x9C, 0x24, 0x20, 0x01, 0x00, 0x00, 0xC5, 0xFC, 0x10, 0xA4, 0x24, 0x40, 0x01, 0x00, 0x00, 0xC5, 0xFC, 0x10, 0xAC, 0x24, 0x60, 0x01, 0x00, 0x00,
        0xFF, 0x15, 0x12, 0x01, 0x00, 0x00, 0x48, 0x89, 0x44, 0x24, 0x60, 0x4C, 0x89, 0x54, 0x24, 0x50, 0xC5, 0xFC, 0x11, 0x84, 0x24, 0xC0, 0x00, 0x00,
        0x00, 0xC5, 0xFC, 0x11, 0x8C, 0x24, 0xE0, 0x00, 0x00, 0x00, 0xC5, 0xF8, 0x77, 0x48, 0x8B, 0x84, 0x24, 0xB0, 0x00, 0x00, 0x00, 0x0F, 0x10, 0x44,
        0x24, 0x70, 0x0F, 0x10, 0x8C, 0x24, 0x90, 0x00, 0x00, 0x00, 0x66, 0x0F, 0x76, 0xC1, 0x44, 0x0F, 0x50, 0xD0, 0x41, 0x83, 0xFA, 0x0F, 0x74, 0x19,
        0x0F, 0x10, 0x00, 0x66, 0x0F, 0x76, 0xC1, 0x44, 0x0F, 0x50, 0xD0, 0x41, 0x83, 0xFA, 0x0F, 0x75, 0x08, 0x0F, 0x10, 0x44, 0x24, 0x70, 0x0F, 0x11,
        0x00, 0x48, 0x8B, 0x84, 0x24, 0xB8, 0x00, 0x00, 0x00, 0x0F, 0x10, 0x84, 0x24, 0x80, 0x00, 0x00, 0x00, 0x0F, 0x10, 0x8C, 0x24, 0xA0, 0x00, 0x00,
        0x00, 0x66, 0x0F, 0x76, 0xC1, 0x44, 0x0F, 0x50, 0xD0, 0x41, 0x83, 0xE2, 0x07, 0x41, 0x83, 0xFA, 0x07, 0x74, 0x30, 0x0F, 0x10, 0x00, 0x66, 0x0F,
        0x76, 0xC1, 0x44, 0x0F, 0x50, 0xD0, 0x41, 0x83, 0xE2, 0x07, 0x41, 0x83, 0xFA, 0x07, 0x75, 0x1B, 0xF2, 0x0F, 0x10, 0x84, 0x24, 0x80, 0x00, 0x00,
        0x00, 0xF2, 0x0F, 0x11, 0x00, 0xF3, 0x0F, 0x10, 0x84, 0x24, 0x88, 0x00, 0x00, 0x00, 0xF3, 0x0F, 0x11, 0x40, 0x08, 0x83, 0xBC, 0x24, 0x80, 0x01,
        0x00, 0x00, 0x00, 0x74, 0x11, 0x48, 0x8B, 0x05, 0x3C, 0x00, 0x00, 0x00, 0xC7, 0x80, 0xC4, 0x14, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC5, 0xFC,
        0x10, 0x84, 0x24, 0xC0, 0x00, 0x00, 0x00, 0xC5, 0xFC, 0x10, 0x8C, 0x24, 0xE0, 0x00, 0x00, 0x00, 0x4C, 0x8B, 0x54, 0x24, 0x50, 0x48, 0x8B, 0x44,
        0x24, 0x60, 0x48, 0x81, 0xC4, 0x88, 0x01, 0x00, 0x00, 0xC3, 0x58, 0xFF, 0x25, 0x17, 0x00, 0x00, 0x00, 0x58, 0xFF, 0x25, 0x18, 0x00, 0x00, 0x00,
        0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33, 0x33,
        0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x41, 0x53, 0x41, 0x52, 0x48, 0x83, 0x79, 0x18, 0x00, 0x74, 0x2C, 0x41, 0x89, 0xD2, 0x4C, 0x8B,
        0x19, 0x4F, 0x8D, 0x14, 0x52, 0x4F, 0x8D, 0x1C, 0x93, 0x45, 0x8B, 0x53, 0x28, 0x41, 0x81, 0xE2, 0x3F, 0x00, 0xFF, 0x07, 0x44, 0x3B, 0x90, 0xC8,
        0x14, 0x01, 0x00, 0x75, 0x0A, 0x41, 0x5A, 0x41, 0x5B, 0x58, 0xE9, 0x1D, 0xFD, 0xFF, 0xFF, 0x41, 0x5A, 0x41, 0x5B, 0x58, 0xFF, 0x25, 0xB6, 0xFF,
        0xFF, 0xFF
    };
    constexpr size_t kSeatWrapFlag = 3, kSeatWrapFlag2 = 696, kSeatWrapBit = 33, kSeatWrapFeed = 704, kSeatWrapStolen = 712, kSeatWrapFront = 720, kSeatWrapBone = 224, kSeatWrapMove = 296, kSeatWrapWatch = 739;      // from 728 on: is it the watch's bone that is asked for? Then its place gets the game's own back at once, whatever putBack says
    SeatTable* g_seatTable = nullptr;
    constexpr bool kSeatDebug = false;     // true: the long log used while making this, for setting up another bike
    void SeatSay(const char* line) { if (kSeatDebug) { logLine(line); } }
    void SeatHush();
    typedef void* (*FnGameFn)(const char*);
    typedef void* (*FnGameBase)();
    typedef BOOL(*FnSeatMem)(const void*, void*, size_t);
    // Hair, chains and loose clothes go by the second way and the early look-ups: without those they stay behind
    void SeatHalf() {
        logLine("TDBBike sit down: only part of the pose code is ours, so hair, chains and clothes can stay behind. Close the game fully and start it again");
        ShowNotification("Restart The Game For This Build", kAccentOff);
    }
    bool SeatHook(Entity ped) {
        if (g_seatTable) { return true; }
        const FnGameBase baseOf = VhProc<FnGameBase>("getGameBase");
        const FnSeatMem mem = VhProc<FnSeatMem>("memRead");
        const FnSeatTurn turn = VhProc<FnSeatTurn>("pedBoneRotationSet");
        const FnSeatClear clear = VhProc<FnSeatClear>("pedBoneRotationClear");
        uint8_t* base = baseOf ? static_cast<uint8_t*>(baseOf()) : nullptr;
        if (!base || !mem || !turn || !clear) { logLine("TDBBike sit down: this ViceHook lacks a call it needs"); return false; }
        // ViceHook puts its own piece in first, so Body Shape goes on working
        turn(ped, g_seatTag[8], 0.0f, 0.0f, 0.0f);
        clear(ped, g_seatTag[8]);
        uint8_t* const local = base + 0x4DA5A80;                    // game build 1.0.2.1, and only when the code there is what it should be
        uint8_t* const call = base + 0x4DA5740 + 0x251;
        const uint8_t want[9] = { 0x41, 0x0F, 0xB7, 0x40, 0x02, 0xC5, 0xE1, 0x76, 0xDB };
        uint8_t is[9] = {}, c[5] = {}, t[16] = {};
        if (!mem(local, is, sizeof(is)) || std::memcmp(is, want, sizeof(is)) != 0 || !mem(call, c, sizeof(c)) || c[0] != 0xE8) { logLine("TDBBike sit down: the game's pose code is not the one this was made for"); return false; }
        int32_t rel = 0;
        std::memcpy(&rel, c + 1, 4);
        uint8_t* const to = call + 5 + rel;
        if (!mem(to, t, sizeof(t))) { return false; }
        uint64_t mark = 0;
        if ((reinterpret_cast<uintptr_t>(to) & 0xFFF) == kSeatCodeAt && mem(to - kSeatCodeAt, &mark, 8) && mark == kSeatMark) {
            g_seatTable = reinterpret_cast<SeatTable*>(to - kSeatCodeAt + kSeatTableAt);      // ours, from before a reload
            SeatHush();
            uint8_t has[5] = {};
            int32_t away = 0;
            const bool read = mem(base + 0x48AB040, has, sizeof(has));
            std::memcpy(&away, has + 1, 4);
            if (!read || has[0] != 0xE9 || base + 0x48AB040 + 5 + away != to - kSeatCodeAt + kSeatSecondAt) { SeatHalf(); }
            SeatSay("TDBBike sit down: quick way found again");
            return true;
        }
        const bool older = (mark & 0x00FFFFFFFFFFFFFFull) == (0x3153544148424454ull & 0x00FFFFFFFFFFFFFFull);      // an older menu's: it stays, with nothing to do
        if (older) { InterlockedExchange(reinterpret_cast<volatile LONG*>(to - kSeatCodeAt + ((mark >> 56) >= '6' ? 0x2000 : (mark >> 56) == '5' ? 0x1000 : 0x800)), -1); }
        if (to != local && !older && !(t[0] == 0x48 && t[1] == 0xB8 && t[10] == 0xFF && t[11] == 0xE0)) { logLine("TDBBike sit down: something else is on the pose code"); return false; }
        // memory within reach of the call
        uint8_t* page = nullptr;
        for (uintptr_t a = (reinterpret_cast<uintptr_t>(call) & ~static_cast<uintptr_t>(0xFFFF)) - 0x10000, n = 0; n < 0x7000 && !page; a -= 0x10000, ++n) {
            page = static_cast<uint8_t*>(VirtualAlloc(reinterpret_cast<void*>(a), kSeatPage, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE));
        }
        const int64_t far64 = page ? (page + kSeatCodeAt) - (call + 5) : 0;
        if (!page || far64 != static_cast<int32_t>(far64)) { logLine("TDBBike sit down: no memory near the pose code"); if (page) { VirtualFree(page, 0, MEM_RELEASE); } return false; }
        SeatTable* const table = reinterpret_cast<SeatTable*>(page + kSeatTableAt);
        const uint64_t tableAt = reinterpret_cast<uint64_t>(table);
        std::memcpy(page, &kSeatMark, 8);
        std::memcpy(page + kSeatCodeAt, kSeatCode, sizeof(kSeatCode));
        for (const size_t at : kSeatTablePlaces) { std::memcpy(page + kSeatCodeAt + at, &tableAt, 8); }
        table->active = -1;
        table->where = -1;
        table->inside = -1;
        table->learn = 1;
        table->undo[0] = 0xFFFFFFFFull;
        table->next = reinterpret_cast<uint64_t>(to);
        FlushInstructionCache(GetCurrentProcess(), page, kSeatPage);
        // the call's four bytes change in one go, so a thread on its way through sees the old place or the new one
        const uintptr_t word = reinterpret_cast<uintptr_t>(call + 1) & ~static_cast<uintptr_t>(7);
        const size_t in = reinterpret_cast<uintptr_t>(call + 1) - word;
        DWORD old = 0;
        if (in > 4 || !VirtualProtect(call, 5, PAGE_EXECUTE_READWRITE, &old)) { logLine("TDBBike sit down: the pose code could not be changed"); VirtualFree(page, 0, MEM_RELEASE); return false; }
        volatile LONG64* const at = reinterpret_cast<volatile LONG64*>(word);
        const LONG64 was = *at;
        LONG64 now = was;
        const int32_t rel32 = static_cast<int32_t>(far64);
        std::memcpy(reinterpret_cast<uint8_t*>(&now) + in, &rel32, 4);
        const bool done = InterlockedCompareExchange64(at, now, was) == was;
        VirtualProtect(call, 5, old, &old);
        FlushInstructionCache(GetCurrentProcess(), call, 5);
        if (!done) { VirtualFree(page, 0, MEM_RELEASE); return false; }
        g_seatTable = table;
        SeatSay("TDBBike sit down: quick way ready");
        // The game's second way of posing reads the animation by itself. Its first instructions move to our page, a jump goes in their place.
        table->one = 1.0f;
        table->alike = 0.9992f;
        // Puts a jump at the start of one of the game's functions. Its first instructions (steal bytes of them) move to stolen, with a jump back.
        int taken = 0;
        const auto front = [&](uint32_t where, const uint8_t* begins, size_t steal, uint8_t* to2, uint8_t* stolen) {
            uint8_t* const f = base + where;
            uint8_t has[12] = {};
            const int64_t away = to2 - (f + 5);
            if (!mem(f, has, sizeof(has))) { return false; }
            // an older menu's jump, from before a reload: the rest of the function is as it was, so ours goes in its place
            if (has[0] == 0xE9 && std::memcmp(has + steal, begins + steal, sizeof(has) - steal) == 0) {
                int32_t went = 0;
                std::memcpy(&went, has + 1, 4);
                uint64_t whose = 0;
                const uintptr_t its = reinterpret_cast<uintptr_t>(f + 5 + went) & ~static_cast<uintptr_t>(0xFFFF);
                if (mem(reinterpret_cast<const void*>(its), &whose, 8) && (whose & 0x00FFFFFFFFFFFFFFull) == (kSeatMark & 0x00FFFFFFFFFFFFFFull)) { std::memcpy(has, begins, steal); ++taken; }
            }
            if (std::memcmp(has, begins, sizeof(has)) != 0 || away != static_cast<int32_t>(away) || (reinterpret_cast<uintptr_t>(f) & 7) != 0) { return false; }
            const uint8_t jump[6] = { 0xFF, 0x25, 0, 0, 0, 0 };
            const uint64_t rest = reinterpret_cast<uint64_t>(f) + steal;
            std::memcpy(stolen, begins, steal);
            std::memcpy(stolen + steal, jump, 6);
            std::memcpy(stolen + steal + 6, &rest, 8);
            FlushInstructionCache(GetCurrentProcess(), page, kSeatPage);
            DWORD kept = 0;
            if (!VirtualProtect(f, 8, PAGE_EXECUTE_READWRITE, &kept)) { return false; }
            volatile LONG64* const start = reinterpret_cast<volatile LONG64*>(f);
            const LONG64 before = *start;
            LONG64 after = before;
            const int32_t away32 = static_cast<int32_t>(away);
            uint8_t patch[8] = { 0xE9, 0, 0, 0, 0, 0x90, 0x90, 0x90 };
            std::memcpy(patch + 1, &away32, 4);
            std::memcpy(&after, patch, steal);
            const bool took = InterlockedCompareExchange64(start, after, before) == before;
            VirtualProtect(f, 8, kept, &kept);
            FlushInstructionCache(GetCurrentProcess(), f, 8);
            return took;
            };
        const uint8_t secondBegins[12] = { 0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53 };
        table->next2 = reinterpret_cast<uint64_t>(page + kSeatStolenAt);
        const bool second = front(0x48AB040, secondBegins, 6, page + kSeatSecondAt, page + kSeatStolenAt);
        // Before there is a pose, the game asks the animation where a bone is, to hang other things on it. Six small functions answer.
        struct Asks { uint32_t where; uint8_t begins[12]; size_t steal; bool third; };       // third: the bone comes as the third argument
        const Asks asks[] = {
            { 0x4DE9660,{ 0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x60, 0xC5 }, 5, false },
            { 0x4F64B10,{ 0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x60, 0xC5 }, 5, false },
            { 0x4E2AF10,{ 0x4C, 0x8B, 0x09, 0x89, 0xD0, 0x48, 0x8B, 0x51, 0x18, 0x48, 0x8B, 0x49 }, 5, false },
            { 0x4E3CAC0,{ 0x4C, 0x8B, 0x09, 0x89, 0xD0, 0x48, 0x8B, 0x51, 0x18, 0x48, 0x8B, 0x49 }, 5, false },
            { 0x4E3CB70,{ 0x4C, 0x8B, 0x09, 0x44, 0x89, 0xC0, 0x4C, 0x8B, 0x41, 0x18, 0x48, 0x8B }, 6, true },
            { 0x4EAADA0,{ 0x4C, 0x8B, 0x09, 0x44, 0x89, 0xC0, 0x4C, 0x8B, 0x41, 0x18, 0x48, 0x8B }, 6, true },
        };
        int took6 = 0, number = 0;
        for (const Asks& a : asks) {
            uint8_t* const jump = page + kSeatFrontAt + kSeatFrontSize * number, * const wrap = page + kSeatWrapAt + kSeatWrapSize * number, * const f = wrap + kSeatWrapOld;
            const uint32_t bit = 1u << number++;
            const uint64_t flag = reinterpret_cast<uint64_t>(&table->feeding), feed = reinterpret_cast<uint64_t>(page + kSeatFeedAt);
            std::memcpy(f, kSeatFront, sizeof(kSeatFront));
            std::memcpy(f + kSeatFrontFlag, &flag, 8);
            std::memcpy(f + kSeatFrontCall, &feed, 8);
            if (!a.third) { std::memset(f + kSeatFrontMove, 0x90, 3); }
            const uint64_t stolenAt = reinterpret_cast<uint64_t>(f + sizeof(kSeatFront)), oldAt = reinterpret_cast<uint64_t>(f);
            std::memcpy(wrap, kSeatWrap, sizeof(kSeatWrap));
            std::memcpy(wrap + kSeatWrapFlag, &flag, 8);
            std::memcpy(wrap + kSeatWrapFlag2, &flag, 8);
            std::memcpy(wrap + kSeatWrapBit, &bit, 4);
            std::memcpy(wrap + kSeatWrapFeed, &feed, 8);
            std::memcpy(wrap + kSeatWrapStolen, &stolenAt, 8);
            std::memcpy(wrap + kSeatWrapFront, &oldAt, 8);
            if (a.third) {
                const uint8_t bone[3] = { 0x45, 0x89, 0xC2 }, move[3] = { 0x44, 0x89, 0xC2 };
                std::memcpy(wrap + kSeatWrapBone, bone, 3);
                std::memcpy(wrap + kSeatWrapWatch, bone, 3);
                std::memcpy(wrap + kSeatWrapMove, move, 3);
            }
            const int32_t over = static_cast<int32_t>(wrap - (jump + 5));          // the game's jump has to go to the first part of our page: that is how a later build finds it
            jump[0] = 0xE9;
            std::memcpy(jump + 1, &over, 4);
            if (front(a.where, a.begins, a.steal, jump, f + sizeof(kSeatFront))) { ++took6; }
        }
        char said[600] = {};
        sprintf_s(said, sizeof(said), "TDBBike sit down: second way %s, %d of 6 early look-ups ready, %d taken over from an older build", second ? "ready" : "NOT ready", took6, taken);
        logLine(said);
        uint8_t begins2[2] = {};
        const bool others = !second && took6 == 6 && mem(base + 0x48AB040, begins2, 2) && (begins2[0] == 0xE9 || (begins2[0] == 0xFF && begins2[1] == 0x25));
        if (others) { logLine("TDBBike sit down: another mod (an emote mod, for one) is on the pose code too, so hair, chains and clothes can stay behind"); }
        else if (!second || took6 < 6) { SeatHalf(); }
        return true;
    }
    // The bones to hold: hers from the list above, and any that sit between them
    // bone: its place in the list above, or -1. name: only for what hangs from her head, where at is its place on the head when she sat, and far how far from there it is in a wheelie.
    // face: the start of a separate piece of her (eyes, lashes, brows) that belongs on the head; rel is its turn against the head.
    struct SeatSlot { int index, bone, up; bool gone; int n; uint32_t hits; float q[4], p[3]; SeatM turn; bool held; char name[32]; Vector3 at; float off; uint64_t record; bool face; int tag; SeatM rel, sent; float sentAt[3], sentW; uint16_t id; bool proxy; SeatM proxyTurn; Vector3 proxyAt; };
    SeatSlot g_seatSlot[kSeatSlots] = {};
    // Brows, lashes, a hair clip and such can come with a small skeleton of their own, a copy of hers that the game poses apart.
    // It shows by its head having the same pose as hers, frame after frame. Then it is held like hers.
    struct SeatTwin { uint64_t record; int slot; };
    struct SeatGuess { uint32_t hits; int n, same; float nearest; bool done; };
    SeatTwin g_seatTwin[120] = {};
    SeatGuess g_seatGuess[256] = {};
    int g_seatTwinN = 0, g_seatTwins = 0;
    int g_seatSlotN = 0, g_seatBodyN = 0;  // all of them; the first ones are the body, the rest hangs from the head
    uint64_t g_seatRecords = 0;
    typedef BOOL(*FnSeatMemory)(const void*, void*, size_t);
    void SeatFindFace(Entity ped, const uint8_t* skel, const FnSeatMemory mem, int before);
    bool SeatPeek(uint64_t at, void* out, size_t n);
    SeatM SeatOfQuat(const float* q);
    // Her finished pose as the game keeps it, after everything has bent it: for every bone its turn and place in her own space.
    // The skeleton starts with a pointer to it: poses against the parent, then these, then which place each bone has in them.
    struct SeatDone { std::vector<uint8_t> all; int room = 0, bones = 0; };
    SeatDone g_seatDone;
    bool SeatReadDone(Entity ped) {
        typedef void* (*FnGame)(const char*);
        typedef void* (__fastcall* FnRef)(const Entity*);
        typedef void* (__fastcall* FnSkel)(void*);
        static const FnGame fn = reinterpret_cast<FnGame>(&GameFnAny);
        static const FnRef ref = fn ? reinterpret_cast<FnRef>(fn("entity.ref")) : nullptr;
        static const FnSkel skeleton = fn ? reinterpret_cast<FnSkel>(fn("ped.skeleton")) : nullptr;
        void* const e = ref && skeleton ? ref(&ped) : nullptr;
        const uint64_t skel = e ? reinterpret_cast<uint64_t>(skeleton(e)) : 0;
        uint64_t at = 0;
        int32_t n[2] = {};
        g_seatDone.bones = 0;
        if (!skel || !SeatPeek(skel, &at, 8) || !SeatPeek(skel + 0x1D4, n, 8) || n[0] < 1 || n[1] < n[0] || n[1] > 4000) { return false; }
        g_seatDone.all.resize(static_cast<size_t>(n[1]) * 96 + 0x30 + static_cast<size_t>(n[0]) * 2);
        if (!SeatPeek(at, g_seatDone.all.data(), g_seatDone.all.size())) { return false; }
        g_seatDone.bones = n[0];
        g_seatDone.room = n[1];
        return true;
    }
    bool SeatDoneBone(int index, SeatM& r, float* p) {
        if (index < 0 || index >= g_seatDone.bones) { return false; }
        int16_t place = -1;
        std::memcpy(&place, g_seatDone.all.data() + static_cast<size_t>(g_seatDone.room) * 96 + 0x30 + static_cast<size_t>(index) * 2, 2);
        if (place < 0 || place >= g_seatDone.room) { return false; }
        float v[8] = {};
        std::memcpy(v, g_seatDone.all.data() + static_cast<size_t>(g_seatDone.room) * 48 + 0x30 + static_cast<size_t>(place) * 48, sizeof(v));
        const float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3];
        if (!(len > 0.98f && len < 1.02f)) { return false; }
        r = SeatOfQuat(v);
        for (int a = 0; a < 3; ++a) { p[a] = v[4 + a]; }
        return true;
    }
    // The bike's handlebars, out of the bike's own skeleton: their turn and place on the bike. More than one bone may be the one that
    // steers, so the likely ones are all followed.
    struct SeatBars { uint64_t skeleton; int index[3]; float most[3]; SeatM start[3]; bool started; };
    SeatBars g_seatBars = {};
    const char* const kSeatBarNames[3] = { "handlebars", "handlebars_mesh", "forks_u" };
    bool SeatFindBars(Entity veh) {
        typedef void* (*FnGame)(const char*);
        typedef void* (*FnBase)();
        typedef void* (__fastcall* FnRef)(const Entity*);
        typedef void* (__fastcall* FnSkel)(void*);
        static const FnGame fn = reinterpret_cast<FnGame>(&GameFnAny);
        static const FnBase baseOf = VhProc<FnBase>("getGameBase");
        static const FnRef ref = fn ? reinterpret_cast<FnRef>(fn("entity.ref")) : nullptr;
        g_seatBars = SeatBars{};
        for (int& i : g_seatBars.index) { i = -1; }
        // entity.ref only gives people: it looks anything up by its handle and then lets go of what is not one. So the look-up inside it
        // is called instead (its first call, after push rsi and sub rsp, 0x20).
        const auto fail = [](const char* why) { char m[600] = {}; sprintf_s(m, sizeof(m), "TDBBike sit down: no handlebars: %s", why); logLine(m); return false; };
        FnRef any = nullptr;
        uint8_t begins[10] = {};
        const uint8_t want[6] = { 0x56, 0x48, 0x83, 0xEC, 0x20, 0xE8 };
        if (ref && SeatPeek(reinterpret_cast<uint64_t>(ref), begins, sizeof(begins)) && std::memcmp(begins, want, sizeof(want)) == 0) {
            int32_t rel = 0;
            std::memcpy(&rel, begins + 6, 4);
            any = reinterpret_cast<FnRef>(reinterpret_cast<uint64_t>(ref) + 10 + static_cast<int64_t>(rel));
        }
        if (!any || !baseOf) { return fail("the look-up for things was not found"); }
        void* const e = any(&veh);
        const uint64_t base = baseOf ? reinterpret_cast<uint64_t>(baseOf()) : 0;
        uint64_t table = 0, get = 0;
        if (!e) { return fail("the bike was not found by its handle"); }
        if (!SeatPeek(reinterpret_cast<uint64_t>(e), &table, 8) || !SeatPeek(table + 0xA8, &get, 8) || !(get > base && get < base + 0xC000000)) { return fail("the bike does not say where its skeleton is"); }
        const uint64_t skel = reinterpret_cast<uint64_t>(reinterpret_cast<FnSkel>(get)(e));
        uint8_t head[0x60] = {};
        if (!skel || !SeatPeek(skel, head, sizeof(head))) { return fail("the bike has no skeleton"); }
        uint32_t parts = 0;
        std::memcpy(&parts, head + 0x14, 4);
        int first = 0, found = 0;
        std::string seen;
        for (uint32_t p = 0; p < parts && p < 8; ++p) {
            uint64_t part = 0, records = 0;
            uint8_t info[0x70] = {};
            uint16_t count = 0;
            std::memcpy(&part, head + 0x18 + 8 * p, 8);
            if (!part || !SeatPeek(part, info, sizeof(info))) { break; }
            std::memcpy(&count, info + 0x6C, 2);
            std::memcpy(&records, info + 0x28, 8);
            std::vector<uint8_t> all(static_cast<size_t>(count) * 0x50);
            if (count == 0 || count > 2000 || !SeatPeek(records, all.data(), all.size())) { break; }
            for (int b = 0; b < count; ++b) {
                uint64_t at = 0;
                char name[24] = {};
                std::memcpy(&at, all.data() + 0x50 * static_cast<size_t>(b) + 0x30, 8);
                if (!SeatPeek(at, name, sizeof(name) - 1)) { continue; }
                if (seen.size() < 300) { seen += name; seen += ' '; }
                for (int k = 0; k < 3; ++k) { if (g_seatBars.index[k] < 0 && std::strcmp(name, kSeatBarNames[k]) == 0) { g_seatBars.index[k] = first + b; ++found; } }
            }
            first += count;
        }
        if (found == 0) {
            char m[600] = {};
            sprintf_s(m, sizeof(m), "TDBBike sit down: no handlebars among %d bones in %u parts: %s", first, parts, seen.c_str());
            logLine(m);
            return false;
        }
        g_seatBars.skeleton = skel;
        return true;
    }
    bool SeatReadBars(SeatM* turns, Vector3* places, bool* have) {
        static SeatDone s_bike;
        uint64_t at = 0;
        int32_t n[2] = {};
        if (!g_seatBars.skeleton || !SeatPeek(g_seatBars.skeleton, &at, 8) || !SeatPeek(g_seatBars.skeleton + 0x1D4, n, 8) || n[0] < 1 || n[1] < n[0] || n[1] > 4000) { return false; }
        s_bike.all.resize(static_cast<size_t>(n[1]) * 96 + 0x30 + static_cast<size_t>(n[0]) * 2);
        if (!SeatPeek(at, s_bike.all.data(), s_bike.all.size())) { return false; }
        s_bike.bones = n[0];
        s_bike.room = n[1];
        std::swap(s_bike, g_seatDone);
        bool any = false;
        for (int k = 0; k < 3; ++k) {
            float p[3] = {};
            have[k] = SeatDoneBone(g_seatBars.index[k], turns[k], p);
            places[k] = MakeVec(p[0], p[1], p[2]);
            any = any || have[k];
        }
        std::swap(s_bike, g_seatDone);
        return any;
    }
    // A bone against the one it hangs from
    bool SeatDoneLocal(int index, int up, SeatM& r, float* p) {
        SeatM mr{}, ur = SeatAxis(1.0f, 0.0f, 0.0f, 0.0f);
        float mp[3] = {}, uq[3] = {};
        if (!SeatDoneBone(index, mr, mp) || (up >= 0 && !SeatDoneBone(up, ur, uq))) { return false; }
        const SeatM t = SeatT(ur);
        const Vector3 d = SeatTurn(t, MakeVec(mp[0] - uq[0], mp[1] - uq[1], mp[2] - uq[2]));
        r = SeatMul(t, mr);
        p[0] = d.x;
        p[1] = d.y;
        p[2] = d.z;
        return true;
    }
    bool SeatFindSlots(Entity ped) {
        typedef void* (__fastcall* FnRef)(const Entity*);
        typedef void* (__fastcall* FnSkel)(void*);
        const FnGameFn fn = reinterpret_cast<FnGameFn>(&GameFnAny);
        const FnSeatMem mem = VhProc<FnSeatMem>("memRead");
        const FnRef ref = fn ? reinterpret_cast<FnRef>(fn("entity.ref")) : nullptr;
        const FnSkel skeleton = fn ? reinterpret_cast<FnSkel>(fn("ped.skeleton")) : nullptr;
        g_seatSlotN = 0;
        g_seatRecords = 0;
        void* const e = ref && skeleton && mem ? ref(&ped) : nullptr;
        uint8_t* const skel = e ? static_cast<uint8_t*>(skeleton(e)) : nullptr;
        uint64_t part = 0, records = 0;
        uint16_t count = 0;
        if (!skel || !mem(skel + 0x18, &part, 8) || !mem(reinterpret_cast<const void*>(part + 0x6C), &count, 2) || !mem(reinterpret_cast<const void*>(part + 0x28), &records, 8)) { return false; }
        int most = 0;
        for (int i = 0; i < kSeatN; ++i) { if (g_seatHas[i]) { most = ValMax(most, g_seatIdx[i]); } }
        if (most >= count) { return false; }
        most = count - 1;
        std::vector<uint8_t> all(static_cast<size_t>(count) * 0x50);
        if (!mem(reinterpret_cast<const void*>(records), all.data(), all.size())) { return false; }
        const auto place = [](int index) { for (int k = 0; k < g_seatSlotN; ++k) { if (g_seatSlot[k].index == index) { return k; } } return -1; };
        for (int i = 0; i < kSeatN; ++i) {
            if (!g_seatHas[i]) { continue; }
            int b = g_seatIdx[i];
            const int known = place(b);
            if (known >= 0) { g_seatSlot[known].bone = i; continue; }
            for (int bone = i, steps = 0; b >= 0 && b <= most && steps < 64 && place(b) < 0; ++steps) {
                if (g_seatSlotN >= kSeatN * 2) { return false; }
                int16_t up = -1;
                std::memcpy(&up, all.data() + 0x50 * static_cast<size_t>(b) + 0x46, 2);
                g_seatSlot[g_seatSlotN] = SeatSlot{ b, bone, up, false, 0, g_seatTable->hits[g_seatSlotN],{},{}, SeatOne(), true,{},{}, 0.0f, records + 0x50ull * b, false, 0, SeatOne(), SeatOne(),{}, 0.0f, 0, false, SeatOne(),{} };
                ++g_seatSlotN;
                bone = -1;
                b = up;
            }
        }
        g_seatBodyN = g_seatSlotN;
        // What hangs from her head: earrings, hair, face. The game places some of it by itself, so that can stay behind.
        const auto upOf = [&](int b) { int16_t up = -1; std::memcpy(&up, all.data() + 0x50 * static_cast<size_t>(b) + 0x46, 2); return static_cast<int>(up); };
        const auto nameAt = [&](int b) { uint64_t at = 0; std::memcpy(&at, all.data() + 0x50 * static_cast<size_t>(b) + 0x30, 8); return at; };
        uint64_t lo = ~0ull, hi = 0;
        for (int b = 0; b <= most && g_seatHas[8]; ++b) {
            int u = upOf(b);
            for (int steps = 0; u >= 0 && u <= most && u != g_seatIdx[8] && steps < 64; ++steps) { u = upOf(u); }
            if (u != g_seatIdx[8] || g_seatSlotN >= kSeatSlots - 8 || place(b) >= 0) { continue; }
            g_seatSlot[g_seatSlotN] = SeatSlot{ b, -1, upOf(b), false, 0, g_seatTable->hits[g_seatSlotN],{},{}, SeatOne(), false,{},{}, 0.0f, records + 0x50ull * b, false, 0, SeatOne(), SeatOne(),{}, 0.0f, 0, false, SeatOne(),{} };
            ++g_seatSlotN;
            lo = ValMin<uint64_t>(lo, nameAt(b));
            hi = ValMax<uint64_t>(hi, nameAt(b));
        }
        std::vector<char> names;
        if (hi >= lo && hi - lo < 0x40000) {                       // one read for all the names: a read costs the same whatever its size
            names.resize(static_cast<size_t>(hi - lo) + 40);
            if (!mem(reinterpret_cast<const void*>(lo), names.data(), names.size())) { names.clear(); }
        }
        names.resize(names.size() + 32);
        for (int k = g_seatBodyN; k < g_seatSlotN && names.size() > 33; ++k) {
            SeatSlot& s = g_seatSlot[k];
            const char* const from = names.data() + (nameAt(s.index) - lo);
            for (int c = 0; c < 31 && from + c < names.data() + names.size() && from[c]; ++c) { s.name[c] = from[c] >= 32 && from[c] < 127 ? from[c] : '?'; }
        }
        g_seatRecords = records;
        SeatFindFace(ped, skel, mem, count);
        // which bone numbers the piece of code looks at, and the one it watches for in other skeletons: the head's
        const LONG was = InterlockedExchange(&g_seatTable->active, -1);
        (void)was;
        std::memset(g_seatTable->ids, 0, sizeof(g_seatTable->ids));
        std::memset(g_seatTable->other, 0, sizeof(g_seatTable->other));
        g_seatTable->watch = 0x10000;
        g_seatTable->head = 0;
        g_seatTable->sheet = 0;
        g_seatTable->calls = g_seatTable->heads = g_seatTable->hers = g_seatTable->put = g_seatTable->none = g_seatTable->fed = g_seatTable->missed = 0;
        for (int k = 0; k < 8; ++k) { g_seatTable->sure[k] = 0; g_seatTable->skeleton[k] = 0; }
        for (int k = 0; k < g_seatSlotN; ++k) {
            SeatSlot& s = g_seatSlot[k];
            if (!s.face) { std::memcpy(&s.id, all.data() + 0x50 * static_cast<size_t>(s.index) + 0x4A, 2); }
            else if (!mem(reinterpret_cast<const void*>(s.record + 0x4A), &s.id, 2)) { continue; }
            g_seatTable->ids[s.id >> 3] |= static_cast<uint8_t>(1u << (s.id & 7));
            if (s.bone == 8) { g_seatTable->watch = s.id; g_seatTable->head = k; }
        }
        g_seatTwinN = g_seatTwins = 0;
        for (SeatGuess& g : g_seatGuess) { g = SeatGuess{}; }
        SeatListWatch(ped);
        return true;
    }
    // Her eyes, lashes and brows are a piece of their own, which the game puts where its own pose has the head
    int g_seatFace = 0;
    struct SeatBit { int index, part; char name[28]; Vector3 at; float off; };
    std::vector<SeatBit> g_seatBits;
    SeatM SeatOfQuat(const float* q);
    void SeatFindFace(Entity ped, const uint8_t* skel, const FnSeatMemory mem, int before) {
        g_seatFace = 0;
        g_seatBits.clear();
        uint8_t head[0x60] = {};
        if (!mem(skel, head, sizeof(head))) { return; }
        uint32_t parts = 0;
        std::memcpy(&parts, head + 0x14, 4);
        for (uint32_t p = 1; p < parts && p < 9; ++p) {
            uint64_t part = 0, records = 0;
            uint8_t info[0x70] = {};
            std::memcpy(&part, head + 0x18 + 8 * p, 8);
            if (!part || !mem(reinterpret_cast<const void*>(part), info, sizeof(info))) { return; }
            uint16_t count = 0;
            std::memcpy(&count, info + 0x6C, 2);
            std::memcpy(&records, info + 0x28, 8);
            std::vector<uint8_t> all(static_cast<size_t>(count) * 0x50);
            const int first = before;
            before += count;
            if (count == 0 || count > 1000 || !mem(reinterpret_cast<const void*>(records), all.data(), all.size())) { continue; }
            const auto nameAt = [&](int b) { uint64_t at = 0; std::memcpy(&at, all.data() + 0x50 * static_cast<size_t>(b) + 0x30, 8); return at; };
            uint64_t lo = ~0ull, hi = 0;
            for (int b = 0; b < count; ++b) { lo = ValMin<uint64_t>(lo, nameAt(b)); hi = ValMax<uint64_t>(hi, nameAt(b)); }
            if (hi < lo || hi - lo > 0x40000) { continue; }
            std::vector<char> names(static_cast<size_t>(hi - lo) + 40);
            if (!mem(reinterpret_cast<const void*>(lo), names.data(), names.size())) { continue; }
            names.resize(names.size() + 64);
            bool eyes = false;
            for (int b = 0; b < count; ++b) { if (std::strstr(names.data() + (nameAt(b) - lo), "Eyeball") || std::strstr(names.data() + (nameAt(b) - lo), "FACIAL_")) { eyes = true; } }
            for (int b = 0; b < count; ++b) {
                SeatBit t{ first + b, static_cast<int>(p),{},{}, 0.0f };
                const char* const from = names.data() + (nameAt(b) - lo);
                for (int c = 0; c < 27 && from[c]; ++c) { t.name[c] = from[c] >= 32 && from[c] < 127 ? from[c] : '?'; }
                g_seatBits.push_back(t);
            }
            if (!eyes) { continue; }
            for (int b = 0; b < count && g_seatSlotN < kSeatSlots - 1; ++b) {
                int16_t up = -1;
                std::memcpy(&up, all.data() + 0x50 * static_cast<size_t>(b) + 0x46, 2);
                if (up >= 0) { continue; }
                const char* const name = names.data() + (nameAt(b) - lo);
                std::string upper(name, strnlen_s(name, 60));
                for (char& c : upper) { c = static_cast<char>(std::toupper(static_cast<unsigned char>(c))); }
                SeatSlot s{ first + b, -1, -1, false, 0, g_seatTable->hits[g_seatSlotN],{},{}, SeatOne(), true,{},{}, 0.0f, records + 0x50ull * b, true, SeatTag(upper.c_str()), SeatOne(), SeatOne(),{}, 0.0f, 0, false, SeatOne(),{} };
                for (int c = 0; c < 31 && name[c]; ++c) { s.name[c] = name[c]; }
                const int index = PED::GET_PED_BONE_INDEX(ped, s.tag);
                char m[600] = {};
                sprintf_s(m, sizeof(m), "TDBBike sit down: face piece %u starts with %s, bone %d, the game says %d", p, s.name, s.index, index);
                SeatSay(m);
                if (index != s.index) {
                    // the game doesn't know it by name: one of the bones right under it tells where it is
                    for (int c = 0; c < count && !s.proxy; ++c) {
                        int16_t above = -1;
                        std::memcpy(&above, all.data() + 0x50 * static_cast<size_t>(c) + 0x46, 2);
                        uint16_t id = 0;
                        std::memcpy(&id, all.data() + 0x50 * static_cast<size_t>(c) + 0x4A, 2);
                        if (above != b || id == 0 || PED::GET_PED_BONE_INDEX(ped, id) != first + c) { continue; }
                        float bind[8] = {};
                        std::memcpy(bind, all.data() + 0x50 * static_cast<size_t>(c), sizeof(bind));
                        s.proxy = true;
                        s.tag = id;
                        s.proxyTurn = SeatOfQuat(bind);
                        s.proxyAt = MakeVec(bind[4], bind[5], bind[6]);
                        sprintf_s(m, sizeof(m), "TDBBike sit down: %s is found through bone %d", s.name, first + c);
                        SeatSay(m);
                    }
                    if (!s.proxy) { continue; }
                }
                g_seatSlot[g_seatSlotN++] = s;
                ++g_seatFace;
            }
        }
    }
    int SeatSlotOf(int bone) { for (int k = 0; k < g_seatSlotN; ++k) { if (g_seatSlot[k].bone == bone) { return k; } } return -1; }
    void SeatQuat(const SeatM& r, float* q) {
        const float t = 1.0f + r.m[0][0] + r.m[1][1] + r.m[2][2];
        if (t > 0.5f) { q[3] = 0.5f * std::sqrt(t); const float k = 0.25f / q[3]; q[0] = (r.m[2][1] - r.m[1][2]) * k; q[1] = (r.m[0][2] - r.m[2][0]) * k; q[2] = (r.m[1][0] - r.m[0][1]) * k; return; }
        const int a = r.m[0][0] > r.m[1][1] && r.m[0][0] > r.m[2][2] ? 0 : r.m[1][1] > r.m[2][2] ? 1 : 2, b = (a + 1) % 3, c = (a + 2) % 3;
        q[a] = 0.5f * std::sqrt(ValMax(1e-6f, 1.0f + r.m[a][a] - r.m[b][b] - r.m[c][c]));
        const float k = 0.25f / q[a];
        q[b] = (r.m[b][a] + r.m[a][b]) * k;
        q[c] = (r.m[c][a] + r.m[a][c]) * k;
        q[3] = (r.m[c][b] - r.m[b][c]) * k;
    }
    SeatM SeatOfQuat(const float* q) {
        const float x = q[0], y = q[1], z = q[2], w = q[3];
        return SeatM{ { { 1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w) },{ 2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w) },{ 2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y) } } };
    }
    float SeatAngle(const SeatM& a, const SeatM& b) {
        const SeatM d = SeatMul(SeatT(a), b);
        return std::acos(ValMax(-1.0f, ValMin(1.0f, (d.m[0][0] + d.m[1][1] + d.m[2][2] - 1.0f) * 0.5f)));
    }
    // Where everything on her head is, against the head. First while she sits, then in a wheelie, to see what comes off.
    bool SeatHeadLook(Entity ped, bool first) {
        SeatM r{};
        Vector3 at{};
        float size = 1.0f;
        if (!g_seatHas[8] || !SeatAsk(ped, 8, r, at, size)) { return false; }
        const SeatM rt = SeatT(r);
        for (int k = g_seatBodyN; k < g_seatSlotN; ++k) {
            SeatSlot& s = g_seatSlot[k];
            if (s.face) { continue; }
            const Vector3 p = ENTITY::GET_WORLD_POSITION_OF_ENTITY_BONE(ped, s.index);
            const Vector3 h = SeatTurn(rt, MakeVec(p.x - at.x, p.y - at.y, p.z - at.z));
            if (first) { s.at = h; s.off = 0.0f; }
            else { s.off = ValMin(s.off, SeatFar(h, s.at)); }
        }
        for (SeatBit& t : g_seatBits) {
            const Vector3 p = ENTITY::GET_WORLD_POSITION_OF_ENTITY_BONE(ped, t.index);
            const Vector3 h = SeatTurn(rt, MakeVec(p.x - at.x, p.y - at.y, p.z - at.z));
            if (first) { t.at = h; t.off = 9.0f; }
            else { t.off = ValMin(t.off, SeatFar(h, t.at)); }
        }
        return true;
    }
    // Keeps the face pieces on the head. What a piece hangs from is worked out from where it is and what it was given, so it
    // doesn't matter whether that is her body as a whole or the game's own idea of the head.
    void SeatFace(Entity ped, bool first, bool settled) {
        SeatM hr{};
        Vector3 hp{};
        float hs = 1.0f;
        if (g_seatFace == 0 || !SeatAsk(ped, 8, hr, hp, hs)) { return; }
        const int keep = g_seatTag[8];
        for (int k = g_seatBodyN; k < g_seatSlotN; ++k) {
            SeatSlot& s = g_seatSlot[k];
            if (!s.face || s.gone) { continue; }
            SeatM r{};
            Vector3 p{};
            float size = 1.0f;
            g_seatTag[8] = s.tag;
            const bool ok = SeatAsk(ped, 8, r, p, size);
            g_seatTag[8] = keep;
            if (!ok) { continue; }
            if (s.proxy) {
                r = SeatMul(r, SeatT(s.proxyTurn));
                const Vector3 o = SeatTurn(r, s.proxyAt);
                p = MakeVec(p.x - o.x * size, p.y - o.y * size, p.z - o.z * size);
            }
            if (first) {
                s.rel = SeatMul(SeatT(hr), r);
                s.at = SeatTurn(SeatT(hr), MakeVec(p.x - hp.x, p.y - hp.y, p.z - hp.z));
                s.sent = s.turn;
                for (int a = 0; a < 3; ++a) { s.sentAt[a] = s.p[a]; }
                s.sentW = 0.0f;
                continue;
            }
            const Vector3 d = SeatTurn(hr, s.at), want = MakeVec(hp.x + d.x, hp.y + d.y, hp.z + d.z);
            s.off = SeatFar(p, want);
            // what it had last frame: the game's, blended with ours as the piece of code does it
            float g[8] = {}, q[4] = {};
            std::memcpy(g, g_seatTable->seen[k], sizeof(g));
            const float len = std::sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2] + g[3] * g[3]);
            if (!(len > 0.99f && len < 1.01f)) { continue; }
            SeatQuat(s.sent, q);
            const float side = g[0] * q[0] + g[1] * q[1] + g[2] * q[2] + g[3] * q[3] < 0.0f ? -1.0f : 1.0f;
            float n = 0.0f;
            for (int a = 0; a < 4; ++a) { q[a] = g[a] * (1.0f - s.sentW) + q[a] * side * s.sentW; n += q[a] * q[a]; }
            n = std::sqrt(ValMax(1e-6f, n));
            for (float& v : q) { v /= n; }
            const Vector3 had = MakeVec(g[4] + (s.sentAt[0] - g[4]) * s.sentW, g[5] + (s.sentAt[1] - g[5]) * s.sentW, g[6] + (s.sentAt[2] - g[6]) * s.sentW);
            const SeatM from = SeatMul(r, SeatT(SeatOfQuat(q))), fromT = SeatT(from);
            const Vector3 o = SeatTurn(from, had);                  // it hangs from p - o * size
            const Vector3 l = SeatTurn(fromT, MakeVec((want.x - p.x) / size + o.x, (want.y - p.y) / size + o.y, (want.z - p.z) / size + o.z));
            if (std::fabs(l.x) + std::fabs(l.y) + std::fabs(l.z) > 6.0f) { continue; }
            const float follow = settled ? 0.6f : 1.0f;
            s.turn = SeatMul(s.sent, SeatPart(SeatMul(SeatT(s.sent), SeatMul(fromT, SeatMul(hr, s.rel))), follow));
            s.p[0] = s.sentAt[0] + (l.x - s.sentAt[0]) * follow;
            s.p[1] = s.sentAt[1] + (l.y - s.sentAt[1]) * follow;
            s.p[2] = s.sentAt[2] + (l.z - s.sentAt[2]) * follow;
            s.sent = s.turn;
            for (int a = 0; a < 3; ++a) { s.sentAt[a] = s.p[a]; }
            s.sentW = 1.0f;
        }
    }
    // Hair may swing, and the points she looks at are meant to be elsewhere
    bool SeatLoose(const char* name) {
        char low[32] = {};
        for (int c = 0; c < 31 && name[c]; ++c) { low[c] = static_cast<char>(std::tolower(static_cast<unsigned char>(name[c]))); }
        for (const char* w : { "hair", "pony", "braid", "look", "ik_", "target", "camera" }) { if (std::strstr(low, w)) { return true; } }
        return !low[0];
    }
    // Takes in the game's own pose of every bone, as the pose pass left it: the middle of many frames
    void SeatWriteDown() {
        for (int k = 0; k < g_seatSlotN; ++k) {
            SeatSlot& s = g_seatSlot[k];
            const uint32_t h = g_seatTable->hits[k];
            if (h == s.hits) { continue; }
            s.hits = h;
            float v[8] = {};
            std::memcpy(v, g_seatTable->seen[k], sizeof(v));
            const float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3];
            if (!(len > 0.98f && len < 1.02f)) { continue; }        // caught halfway through being written
            const float dot = s.q[0] * v[0] + s.q[1] * v[1] + s.q[2] * v[2] + s.q[3] * v[3], side = dot < 0.0f ? -1.0f : 1.0f;
            for (int a = 0; a < 4; ++a) { s.q[a] += v[a] * side; }
            for (int a = 0; a < 3; ++a) { s.p[a] += v[4 + a]; }
            ++s.n;
        }
    }
    // Hands over the whole pose at once
    void SeatFindTwins() {
        static const FnSeatMemory mem = VhProc<FnSeatMemory>("memRead");
        const int head = SeatSlotOf(8);
        if (!mem || head < 0) { return; }
        float h[8] = {};
        std::memcpy(h, g_seatTable->seen[head], sizeof(h));
        for (int j = 0; j < 256; ++j) {
            const uint64_t record = g_seatTable->other[j].record;
            if (!record) { break; }
            SeatGuess& g = g_seatGuess[j];
            const uint32_t hits = g_seatTable->other[j].hits;
            if (g.done || hits == g.hits) { continue; }
            g.hits = hits;
            float v[8] = {}, d = 0.0f;
            std::memcpy(v, const_cast<const float*>(g_seatTable->other[j].raw), sizeof(v));
            const float side = h[0] * v[0] + h[1] * v[1] + h[2] * v[2] + h[3] * v[3] < 0.0f ? -1.0f : 1.0f;
            for (int a = 0; a < 4; ++a) { d = ValMax(d, std::fabs(h[a] - side * v[a])); }
            for (int a = 4; a < 7; ++a) { d = ValMax(d, std::fabs(h[a] - v[a])); }
            g.nearest = g.n == 0 ? d : ValMin(g.nearest, d);
            ++g.n;
            if (d < 0.02f) { ++g.same; }
            if (g.n < 10 || g.same * 10 < g.n * 7) { if (g.n > 200) { g.n /= 2; g.same /= 2; } continue; }
            g.done = true;
            // its bones, matched to hers by number, each with the same bone above it
            uint16_t index = 0;
            if (!mem(reinterpret_cast<const void*>(record + 0x48), &index, 2) || index > 4000) { continue; }
            const uint64_t start = record - 0x50ull * index;
            std::vector<uint8_t> all;
            for (size_t n = ValMax<size_t>(1024, index + 1u);; n = ValMax<size_t>(index + 1u, n * 3 / 4)) {        // as many as can be read
                all.resize(n * 0x50);
                if (mem(reinterpret_cast<const void*>(start), all.data(), all.size())) { break; }
                all.clear();
                if (n == index + 1u) { break; }
            }
            const int total = static_cast<int>(all.size() / 0x50);
            const auto word = [&](int b, int at) { uint16_t v2 = 0; std::memcpy(&v2, all.data() + 0x50 * static_cast<size_t>(b) + at, 2); return v2; };
            int took = 0, odd = 0, count = 0;
            for (int b = 0; b < total && word(b, 0x48) == b; ++b) {
                ++count;
                const int up = static_cast<int16_t>(word(b, 0x46));
                for (int k = 0; k < g_seatWatchN; ++k) {
                    if (up < 0 || up >= total || g_seatWatch[k].id != word(b, 0x4A) || static_cast<int16_t>(word(up, 0x46)) >= 0) { continue; }
                    if (g_seatTwinN < 120) { g_seatTwin[g_seatTwinN++] = SeatTwin{ start + 0x50ull * b, -1 - k }; ++took; }
                    break;
                }
                for (int k = 0; k < g_seatBodyN; ++k) {
                    const SeatSlot& s = g_seatSlot[k];
                    if (s.gone || s.id != word(b, 0x4A) || (s.up < 0) != (up < 0)) { continue; }
                    if (up >= 0) {
                        uint16_t above = 0;
                        for (int q = 0; q < g_seatBodyN; ++q) { if (g_seatSlot[q].index == s.up) { above = g_seatSlot[q].id; } }
                        if (up >= total || word(up, 0x4A) != above) { ++odd; continue; }
                    }
                    if (g_seatTwinN < 120) { g_seatTwin[g_seatTwinN++] = SeatTwin{ start + 0x50ull * b, k }; ++took; }
                    break;
                }
            }
            if (count > 200 || took > 14 + g_seatWatchN) { g_seatTwinN -= took; took = 0; }
            if (took > 0) { ++g_seatTwins; }
            char m[600] = {};
            sprintf_s(m, sizeof(m), "TDBBike sit down: found a copy of her with %d bones, holding %d of them, %d hang differently (head is bone %d, same %d of %d looks)", count, took, odd, index, g.same, g.n);
            SeatSay(m);
        }
    }
    // For the log: who else has a head
    void SeatTellOthers() {
        int others = 0, best = -1;
        for (int j = 0; j < 256 && g_seatTable->other[j].record; ++j) {
            ++others;
            if (!g_seatGuess[j].done && g_seatGuess[j].n > 3 && (best < 0 || g_seatGuess[j].nearest < g_seatGuess[best].nearest)) { best = j; }
        }
        char m[600] = {};
        sprintf_s(m, sizeof(m), "TDBBike sit down: %d copies held with %d bones, %d other heads seen, the nearest of those %.3f away in %d looks", g_seatTwins, g_seatTwinN, others, best < 0 ? 0.0f : g_seatGuess[best].nearest, best < 0 ? 0 : g_seatGuess[best].n);
        SeatSay(m);
    }
    bool SeatPeek(uint64_t at, void* out, size_t n) {
        SIZE_T got = 0;
        return ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(at), out, n, &got) && got == n;
    }
    // The menu is not always called once for every picture, so a move made in its steps stops and jumps. It gives where she is
    // now, a little later and later still, and a small thread of ours puts her where the clock says, every few milliseconds.
    struct SeatFrame { uint32_t n; SeatPut e[kSeatSlots]; };
    SeatFrame g_seatStep[3] = {};
    double g_seatFrom = 0.0, g_seatSpan = 0.0;              // when the first of them is, and how long after it the last
    bool g_seatMoves = false, g_seatFeeds = true, g_seatHands = false;      // the last: she is being handed back, so the game's own pose has to stay readable
    std::atomic<bool> g_seatBusy{ false };
    struct SeatGuard {
        SeatGuard() { for (int i = 0; g_seatBusy.exchange(true, std::memory_order_acquire) && i < 20000000; ++i) { YieldProcessor(); } }      // a few microseconds at most. Never for good
        ~SeatGuard() { g_seatBusy.store(false, std::memory_order_release); }
    };
    // The game never moves the hips against the root: it moves the root, and the hips go along. Much of what hangs loose on somebody (hair, a
    // chain, wide clothes, a watch) is worked out from that, by ways that don't know of hips that were moved by themselves, and stays behind by
    // just as much as those were. So what the hips are moved goes to the root, and all of the body stays exactly where it was meant to be.
    int SeatSlotOf(int bone);
    // A watch has a bone of its own under the root, which the game puts on the wrist of its own pose. It goes with ours instead: turned
    // as the forearm is, and round it as the hand is.
    SeatM SeatWrist(const SeatM& arm, const SeatSlot& hand) {
        const float n = std::sqrt(hand.p[0] * hand.p[0] + hand.p[1] * hand.p[1] + hand.p[2] * hand.p[2]);
        float q[4] = {};
        SeatQuat(hand.turn, q);
        if (n < 1e-4f) { return arm; }
        const Vector3 a = MakeVec(hand.p[0] / n, hand.p[1] / n, hand.p[2] / n);
        const float d = q[0] * a.x + q[1] * a.y + q[2] * a.z;
        if (d * d + q[3] * q[3] < 1e-6f) { return arm; }
        return SeatMul(arm, SeatAxis(a.x, a.y, a.z, 2.0f * std::atan2(d, q[3])));
    }
    // The left wrist against the root, by the slots as they are
    bool SeatWristNow(SeatM& r, Vector3& p) {
        int chain[32], n = 0;
        const int hand = SeatSlotOf(12), root = SeatSlotOf(0);
        if (hand < 0 || root < 0) { return false; }
        int k = hand;
        while (k != root) {
            if (n >= 32 || g_seatSlot[k].gone) { return false; }
            chain[n++] = k;
            int next = -1;
            for (int q = 0; q < g_seatBodyN && next < 0; ++q) { if (g_seatSlot[q].index == g_seatSlot[k].up) { next = q; } }
            if (next < 0) { return false; }
            k = next;
        }
        r = SeatOne();
        p = Vector3{};
        while (n-- > 0) {
            const SeatSlot& s = g_seatSlot[chain[n]];
            const Vector3 o = SeatTurn(r, MakeVec(s.p[0], s.p[1], s.p[2]));
            p = MakeVec(p.x + o.x, p.y + o.y, p.z + o.z);
            r = n == 0 ? SeatWrist(r, s) : SeatMul(r, s.turn);
        }
        return true;
    }
    Vector3 g_seatRootBase{};              // where the root would have been without that
    double g_seatRootAt = -1e9;            // when that was last done
    bool SeatRootShift(Vector3& d) {
        const int root = SeatSlotOf(0), hips = SeatSlotOf(1), spine = SeatSlotOf(2);
        if (root < 0 || hips < 0 || spine < 0 || !g_seatTable) { return false; }
        const SeatSlot& r = g_seatSlot[root], & h = g_seatSlot[hips], & b = g_seatSlot[spine];
        if (r.gone || !r.held || r.up >= 0 || h.gone || !h.held || b.gone || !b.held || h.up != r.index || b.up != r.index) { return false; }
        // where the game itself has the bottom of the back against the root: the chain, the hair and the shirt are all above that
        float v[8] = {};
        std::memcpy(v, g_seatTable->seen[spine], sizeof(v));
        const float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3];
        if (!(len > 0.98f && len < 1.02f) || !(std::fabs(v[4]) + std::fabs(v[5]) + std::fabs(v[6]) < 1.2f)) { return false; }
        d = MakeVec(b.p[0] - v[4], b.p[1] - v[5], b.p[2] - v[6]);
        return std::fabs(d.x) + std::fabs(d.y) + std::fabs(d.z) < 4.0f;
    }
    void SeatFill(SeatFrame& f, bool everything) {
        f.n = 0;
        Vector3 shift{};
        const bool moved = !everything && SeatRootShift(shift);
        const int rootSlot = moved ? SeatSlotOf(0) : -1, rootBone = moved ? g_seatSlot[rootSlot].index : -1;
        if (moved) { const SeatSlot& r = g_seatSlot[rootSlot]; g_seatRootBase = MakeVec(r.p[0], r.p[1], r.p[2]); g_seatRootAt = SeatMs(); }
        const auto at = [&](int k, float* p) {
            const SeatSlot& s = g_seatSlot[k];
            const Vector3 o = !moved ? Vector3{} : k == rootSlot ? SeatTurn(s.turn, shift) : k < g_seatBodyN && s.up == rootBone ? MakeVec(-shift.x, -shift.y, -shift.z) : Vector3{};
            p[0] = s.p[0] + o.x;
            p[1] = s.p[1] + o.y;
            p[2] = s.p[2] + o.z;
            p[3] = 1.0f;
            };
        for (int k = 0; k < g_seatSlotN; ++k) {
            const SeatSlot& s = g_seatSlot[k];
            if (s.gone || (!s.held && !everything)) { continue; }
            SeatPut& e = f.e[f.n++];
            e.record = s.record;
            e.slot = k;
            e.id = k >= g_seatBodyN || s.face ? 0u : s.up < 0 ? s.id | 0x20000u : s.id | 0x10000u;
            SeatQuat(s.turn, e.q);
            at(k, e.p);
        }
        SeatM wr{};
        Vector3 wp{};
        const bool wrist = moved && g_seatWatchN > 0 && SeatWristNow(wr, wp);
        const auto watch = [&](const SeatWatch& w, uint64_t record, uint32_t id) {
            if (f.n >= static_cast<uint32_t>(kSeatSlots)) { return; }
            const Vector3 o = SeatTurn(wr, w.at);
            SeatPut& e = f.e[f.n++];
            e.record = record;
            e.slot = kSeatSlots - 2;
            e.id = id;
            SeatQuat(SeatMul(g_seatWatchTurn, SeatMul(wr, w.rel)), e.q);
            e.p[0] = wp.x + o.x - shift.x + g_seatWatchMove.x;
            e.p[1] = wp.y + o.y - shift.y + g_seatWatchMove.y;
            e.p[2] = wp.z + o.z - shift.z + g_seatWatchMove.z;
            e.p[3] = 1.0f;
            };
        for (int k = 0; k < g_seatWatchN && wrist; ++k) {
            const SeatWatch& w = g_seatWatch[k];
            if (!w.on) { continue; }
            if (k == 0 && g_seatTable->undo[0] != 0xFFFFFFFFull) { watch(w, w.record, w.id | 0x10000u); continue; }      // all three ways: whoever asks the animation for it gets ours, and the place gets the game's own back
            watch(w, w.record, 0);                                 // no number: never into the animation itself. That place is not made anew each time, and it would stay there
            // The second way of posing goes by the number alone, and puts everything back by itself. So it gets this one as well, with a record
            // that no bone has (those are even), which the other two ways can't take for theirs
            watch(w, w.record + 1, w.id | 0x10000u);
        }
        for (int i = 0; i < g_seatTwinN && !everything && f.n < static_cast<uint32_t>(kSeatSlots); ++i) {
            if (g_seatTwin[i].slot < 0) {                          // a copy's own watch
                const SeatWatch& w = g_seatWatch[-1 - g_seatTwin[i].slot];
                if (wrist && w.on) { watch(w, g_seatTwin[i].record, 0); }
                continue;
            }
            const SeatSlot& s = g_seatSlot[g_seatTwin[i].slot];
            SeatPut& e = f.e[f.n++];
            e.record = g_seatTwin[i].record;
            e.slot = kSeatSlots - 1;                               // its own pose is of no use
            e.id = 0;
            SeatQuat(s.turn, e.q);
            at(g_seatTwin[i].slot, e.p);
        }
    }
    double g_seatFadeFrom = 0.0, g_seatFadeFor = 0.0;      // ours fades out from then, for so many ms (0: it does not)
    uint32_t g_seatPutBack = 0;                             // see putBack in the table
    double g_seatFadeLate = 0.0;                            // the part of it, 0 to 1, in which nothing happens yet
    void SeatFadeOut(double seconds, double late = 0.0) { SeatGuard g; g_seatFadeFrom = SeatMs(); g_seatFadeFor = seconds * 1000.0; g_seatFadeLate = late; }
    // u: 0 the first step, 1 the last. A smooth curve goes through all three
    void SeatShow(float u, float w, bool feed) {
        const LONG next = g_seatTable->active < 0 || g_seatTable->active > 1 ? 0 : g_seatTable->active + 1;
        SeatList& l = g_seatTable->list[next];
        const SeatFrame& a = g_seatStep[0], & b = g_seatStep[1], & c = g_seatStep[2];
        const bool still = u <= 0.0f || b.n != a.n || c.n != a.n;
        const float wa = still ? 1.0f : 2.0f * (u - 0.5f) * (u - 1.0f), wb = still ? 0.0f : 4.0f * u * (1.0f - u), wc = still ? 0.0f : 2.0f * u * (u - 0.5f);
        l.n = 0;
        if (g_seatFadeFor > 0.0) {
            const float left = static_cast<float>(ValMax(0.0, ValMin(1.0, (1.0 - (SeatMs() - g_seatFadeFrom) / g_seatFadeFor) / (1.0 - g_seatFadeLate))));
            w *= left * left * (3.0f - 2.0f * left);
        }
        l.w = w;
        uint64_t lo = ~0ull, hi = 0;
        for (uint32_t k = 0; k < a.n; ++k) {
            SeatPut& e = l.e[k];
            e = a.e[k];
            if (!still) {
                float sb = 0.0f, sc = 0.0f, n = 0.0f;
                for (int q = 0; q < 4; ++q) { sb += e.q[q] * b.e[k].q[q]; sc += e.q[q] * c.e[k].q[q]; }
                sb = sb < 0.0f ? -wb : wb;
                sc = sc < 0.0f ? -wc : wc;
                for (int q = 0; q < 4; ++q) { e.q[q] = e.q[q] * wa + b.e[k].q[q] * sb + c.e[k].q[q] * sc; n += e.q[q] * e.q[q]; }
                n = 1.0f / std::sqrt(ValMax(1e-6f, n));
                for (float& v : e.q) { v *= n; }
                for (int q = 0; q < 3; ++q) { e.p[q] = e.p[q] * wa + b.e[k].p[q] * wb + c.e[k].p[q] * wc; }
            }
            lo = ValMin<uint64_t>(lo, e.record);
            hi = ValMax<uint64_t>(hi, e.record);
        }
        l.lo = lo;
        l.hi = hi;
        l.n = a.n;
        InterlockedExchange(&g_seatTable->active, next);
        g_seatTable->putBack = g_seatPutBack;
        g_seatTable->feeding = !feed ? 0u : g_seatFadeFor > 0.0 ? 2u : 1u;
    }
    // Hands over her pose as it is now, and nothing moves until the next one. w: 0 only writes the game's pose down
    void SeatSend(float w, bool everything) {
        SeatGuard g;
        g_seatMoves = false;
        SeatFill(g_seatStep[0], everything);
        SeatShow(0.0f, w, w > 0.0f);
    }
    HANDLE g_seatThread = nullptr;
    std::atomic<bool> g_seatQuit{ false }, g_seatParked{ false };
    DWORD WINAPI SeatMover(LPVOID) {
        const HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, 0x00000002, TIMER_ALL_ACCESS);      // the finer kind, where Windows has it
        uint32_t fed = 0;
        double fedAt = -1e9;
        while (!g_seatQuit.load()) {
            bool moves = false;
            {
                SeatGuard g;
                moves = g_seatMoves && g_seatTable;
                if (moves) {
                    double now = SeatMs();
                    if (g_seatTable->fed != fed) { fed = g_seatTable->fed; fedAt = now; }
                    // No word from the menu for this long: the game stands still (photo mode). The hair and the watch stopped with it, so the
                    // body goes back to how it was at that moment, and does not run on without them
                    if (now - g_seatFrom > 200.0 && fedAt > g_seatFrom - 60.0) { now = ValMin(now, ValMax(g_seatFrom, fedAt)); }
                    SeatShow(static_cast<float>(ValMax(0.0, ValMin(1.0, (now - g_seatFrom) / g_seatSpan))), 1.0f, g_seatFeeds);
                }
            }
            LARGE_INTEGER in{};
            in.QuadPart = moves ? -30000 : -80000;                  // 3 or 8 thousandths of a second
            if (!timer || !SetWaitableTimer(timer, &in, 0, nullptr, nullptr, FALSE)) { Sleep(moves ? 1 : 8); }
            else { WaitForSingleObject(timer, 50); }
        }
        if (timer) { CloseHandle(timer); }
        g_seatParked.store(true);
        for (;;) { Sleep(INFINITE); }
    }
    void SeatMoverStart() { if (!g_seatThread) { g_seatQuit.store(false); g_seatParked.store(false); g_seatThread = CreateThread(nullptr, 0, SeatMover, nullptr, 0, nullptr); } }
    // Safe while the menu is being unloaded too: the thread is asleep outside our code, holding nothing, before it is ended
    void SeatMoverStop() {
        if (!g_seatThread) { return; }
        g_seatQuit.store(true);
        for (int i = 0; i < 200 && !g_seatParked.load(); ++i) { Sleep(1); }
        Sleep(2);
        if (g_seatParked.load()) { TerminateThread(g_seatThread, 0); }
        CloseHandle(g_seatThread);
        g_seatThread = nullptr;
    }
    void SeatHush() { SeatGuard g; g_seatMoves = g_seatHands = false; g_seatPutBack = 0; g_seatFadeFor = 0.0; if (g_seatTable) { g_seatTable->feeding = 0; g_seatTable->putBack = 0; InterlockedExchange(&g_seatTable->active, -1); } }
    // The game's own pose from just before she is taken over, to move her from and back to. For what hangs from the body's root it is in the bike's space
    struct SeatWas { bool have; uint32_t hits; SeatM turn; Vector3 at; };
    SeatWas g_seatWas[kSeatSlots] = {};
    void SeatWasMark() { g_seatHands = false; g_seatFadeFor = 0.0; for (int k = 0; k < g_seatSlotN; ++k) { g_seatWas[k].have = false; g_seatWas[k].hits = g_seatTable->hits[k]; } }
    int SeatWasRead(const SeatM& root, const Vector3& from, float size) {
        int n = 0;
        for (int k = 0; k < g_seatSlotN; ++k) {
            SeatWas& w = g_seatWas[k];
            const SeatSlot& s = g_seatSlot[k];
            if (g_seatTable->hits[k] == w.hits) { continue; }
            float v[8] = {};
            std::memcpy(v, g_seatTable->seen[k], sizeof(v));
            const float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3];
            if (!(len > 0.98f && len < 1.02f)) { continue; }
            w.turn = SeatOfQuat(v);
            w.at = MakeVec(v[4], v[5], v[6]);
            if (s.up == 0 && (s.bone == 1 || s.bone == 2)) {
                const Vector3 d = SeatTurn(root, w.at);
                w.turn = SeatMul(root, w.turn);
                w.at = MakeVec(from.x + d.x * size, from.y + d.y * size, from.z + d.z * size);
            }
            w.have = true;
            ++n;
        }
        return n;
    }
    struct Pose3 { SeatM turn; Vector3 at; };
    // How each hand holds the bars, for each bone that may be the one that steers: its turn and place against that bone
    struct SeatGrip { SeatM turn[3]; Vector3 at[3]; bool have[3]; };
    SeatGrip g_seatGrip[2] = {};
    SeatM SeatArc(const Vector3& a, const Vector3& b) {            // the shortest turn from one direction to another
        const float la = std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z), lb = std::sqrt(b.x * b.x + b.y * b.y + b.z * b.z);
        const float x = a.y * b.z - a.z * b.y, y = a.z * b.x - a.x * b.z, z = a.x * b.y - a.y * b.x, s = std::sqrt(x * x + y * y + z * z), c = a.x * b.x + a.y * b.y + a.z * b.z;
        if (la * lb < 1e-9f || s < 1e-7f * la * lb) { return SeatOne(); }
        return SeatAxis(x / s, y / s, z / s, std::atan2(s, c));
    }
    // Where a slot is, in the bike's space, by the pose we hold
    // (from: the pose of the bone called stop, the spine's root unless it is a leg)
    bool SeatHeldAt(int slot, const Pose3& from, float size, SeatM& r, Vector3& p, int stop = 2) {
        int chain[24], n = 0;
        for (int k = slot; k >= 0 && n < 24;) {
            if (g_seatSlot[k].bone == stop) { break; }
            chain[n++] = k;
            int up = -1;
            for (int q = 0; q < g_seatBodyN; ++q) { if (g_seatSlot[q].index == g_seatSlot[k].up) { up = q; } }
            if (up < 0) { return false; }
            k = up;
        }
        r = from.turn;
        p = from.at;
        while (n-- > 0) {
            const SeatSlot& s = g_seatSlot[chain[n]];
            const Vector3 o = SeatTurn(r, MakeVec(s.p[0] * size, s.p[1] * size, s.p[2] * size));
            p = MakeVec(p.x + o.x, p.y + o.y, p.z + o.z);
            r = SeatMul(r, s.turn);
        }
        return true;
    }
    // Bends one arm, or a leg (side 2 and 3: the foot goes where it should), so that the hand is where it should be: the elbow opens or closes, then the whole arm turns about the shoulder.
    // Gives how far short the hand stays, or a negative number when nothing was done.
    float SeatReach(int side, const Pose3& spine, float size, const SeatM& handTurn, const Vector3& handAt) {
        static const int kFirst[4] = { 10, 14, 17, 20 };
        const int stop = side < 2 ? 2 : 1, su = SeatSlotOf(kFirst[side]), sf = SeatSlotOf(kFirst[side] + 1), sh = SeatSlotOf(kFirst[side] + 2);
        if (su < 0 || sf < 0 || sh < 0 || g_seatSlot[su].gone || g_seatSlot[sf].gone || g_seatSlot[sh].gone) { return -1.0f; }
        SeatM ur{}, fr{}, hr{};
        Vector3 S{}, E{}, W{};
        if (!SeatHeldAt(su, spine, size, ur, S, stop) || !SeatHeldAt(sf, spine, size, fr, E, stop) || !SeatHeldAt(sh, spine, size, hr, W, stop)) { return -1.0f; }
        const SeatM shoulder = SeatMul(ur, SeatT(g_seatSlot[su].turn));
        const Vector3 es = MakeVec(S.x - E.x, S.y - E.y, S.z - E.z), ew = MakeVec(W.x - E.x, W.y - E.y, W.z - E.z), to = MakeVec(handAt.x - S.x, handAt.y - S.y, handAt.z - S.z);
        const auto len = [](const Vector3& v) { return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z); };
        const float a = len(es), b = len(ew), d0 = len(to);
        Vector3 n = MakeVec(es.y * ew.z - es.z * ew.y, es.z * ew.x - es.x * ew.z, es.x * ew.y - es.y * ew.x);
        const float nl = len(n);
        if (a < 0.02f || b < 0.02f || d0 < 0.02f || nl < 1e-5f) { return -1.0f; }
        n = MakeVec(n.x / nl, n.y / nl, n.z / nl);
        const float d = ValMax(std::fabs(a - b) + 0.01f, ValMin((a + b) * 0.995f, d0));
        const float is = std::atan2(nl, es.x * ew.x + es.y * ew.y + es.z * ew.z), should = std::acos(ValMax(-1.0f, ValMin(1.0f, (a * a + b * b - d * d) / (2.0f * a * b))));
        const SeatM bend = SeatAxis(n.x, n.y, n.z, should - is);
        const Vector3 ew2 = SeatTurn(bend, ew), sw = MakeVec(E.x + ew2.x - S.x, E.y + ew2.y - S.y, E.z + ew2.z - S.z);
        const SeatM swing = SeatArc(sw, to), ur2 = SeatMul(swing, ur), fr2 = SeatMul(swing, SeatMul(bend, fr));
        g_seatSlot[su].turn = SeatMul(SeatT(shoulder), ur2);
        g_seatSlot[sf].turn = SeatMul(SeatT(ur2), fr2);
        g_seatSlot[sh].turn = SeatMul(SeatT(fr2), handTurn);
        return std::fabs(d0 - d);
    }
    // ---- Wheelie tricks: a hand or foot taken off the bike and put back, on top of the way she is held.
    enum SeatTrick {
        kTrickNone, kTrickOneHand, kTrickFist, kTrickNoHands, kTrickDrag, kTrickFeetUp, kTrickTail, kTrickGround, kTrickLook, kTrickChill, kTrickSeat, kTrickRear, kTrickRearLeg, kTrickKneel, kTrickPegs, kTrickKick, kTrickOver, kTrickHip,
        kJumpSuper, kJumpSeatGrab, kJumpRock, kJumpScissor, kJumpNoHands, kJumpHeel, kJumpNac, kJumpCan, kJumpCliff, kJumpLazy, kJumpKiss, kTrickCount
    };
    constexpr int kTrickWheelies = kJumpSuper;             // the ones before it are for wheelies, the rest for jumps
    const char* const kTrickNames[kTrickCount] = { "", "One Hand", "Fist Pump", "No Hands", "Leg Out", "Feet Up", "Tail Grab", "Hand Drag", "Look Back", "Chill", "Seat Stand", "Tail Stand", "One Leg Tail Stand", "Kneel", "Peg Stand", "Kick Back", "Leg Over", "Hand On Hip",
        "Superman", "Seat Grab", "Rock Solid", "Scissor Kick", "No Hander", "Heel Clicker", "Nac Nac", "Can Can", "Cliffhanger", "Lazy Boy", "Kiss Of Death" };
    constexpr int kTrickMix = kTrickWheelies + 1;             // the last setting: a different one each time
    const char* const kTrickModes[kTrickMix + 1] = { "Off", "B Button", "One Hand", "Fist Pump", "No Hands", "Leg Out", "Feet Up", "Tail Grab", "Hand Drag", "Look Back", "Chill", "Seat Stand", "Tail Stand", "One Leg Tail Stand", "Kneel", "Peg Stand", "Kick Back", "Leg Over", "Hand On Hip", "Mix It Up" };
    constexpr int kJumpMix = kTrickCount - kJumpSuper + 2;
    const char* const kJumpModes[kJumpMix + 1] = { "Off", "B Button", "Superman", "Seat Grab", "Rock Solid", "Scissor Kick", "No Hander", "Heel Clicker", "Nac Nac", "Can Can", "Cliffhanger", "Lazy Boy", "Kiss Of Death", "Mix It Up" };
    float g_trickIn[kTrickCount] = {};     // how far into each one she is, 0 to 1
    float g_whip = 0.0f;                   // how far the bike is whipped: -1 all the way left, 1 right
    struct AirTime { bool air = false; float up = 0.0f, left = 0.0f; Vector3 v{}; };
    AirTime g_airTime;
    bool SeatTricking() {
        if (std::fabs(g_whip) > 0.01f) { return true; }
        for (float v : g_trickIn) { if (v > 0.001f) { return true; } }
        return false;
    }
    // The tricks were made on a dirt bike. On a superbike every place in them is moved to where the same part is on that one: its own
    // seat, pegs and bars as she was learnt on it, and its seat pad and tail. What is in between moves in between
    struct SeatFit { bool on = false; Vector3 hip{}, peg{}, hand{}; float up = 0.0f; int body = 0; float lift = 0.0f; };       // up: how much further up her back was when she was learnt than the tricks were made for; on a moped or a quad, how far forward it was      // lift: how much higher its seat is than on the bike the tricks of that body were made on
    SeatFit g_seatFit;
    // Where a moped and a quad have what she stands, kneels and holds on to, off the game's own two. Hips: how far ahead, how high,
    // and how far forward her back leans there, all told
    struct SeatHips { float y, z, lean; };
    struct SeatPlace {
        Vector3 tail, pad;                      // for all that is not named here: the foot stood on the tail, and beside the seat
        Vector3 seat[2], end[2], one, knees;    // her ankles, left and right, on the seat, on the tail, one foot on the tail, and kneeling
        Vector3 grab, look, up, over;           // the hand on the tail, and looking back; feet up; the leg that is over
        float seatToes, endToes, oneToes, kneeToes;
        SeatHips onSeat, onEnd, onOne, onKnees, onPegs, kicks;
    };
    const SeatPlace kSeatPlace[2] = {
        { { 0.085f, -0.520f, 0.612f },{ 0.10f, -0.250f, 0.590f },
          { { -0.070f, -0.220f, 0.566f },{ 0.070f, -0.310f, 0.588f } },{ { -0.065f, -0.500f, 0.609f },{ 0.065f, -0.520f, 0.612f } },{ -0.040f, -0.510f, 0.610f },{ 0.090f, -0.500f, 0.575f },
          { -0.140f, -0.420f, 0.620f },{ -0.125f, -0.380f, 0.605f },{ 0.150f, 0.480f, 0.900f },{ -0.420f, 0.250f, 0.300f },
          0.26f, 0.26f, 0.26f, -2.10f,{ -0.020f, 1.000f, 1.19f },{ -0.050f, 1.260f, 1.62f },{ -0.040f, 1.270f, 1.62f },{ -0.270f, 0.925f, 0.92f },{ 0.050f, 0.825f, 0.50f },{ 0.030f, 0.825f, 0.80f } },
        { { 0.200f, -0.640f, 0.523f },{ 0.10f, -0.250f, 0.470f },
          { { -0.070f, -0.240f, 0.462f },{ 0.070f, -0.330f, 0.484f } },{ { -0.250f, -0.640f, 0.523f },{ 0.250f, -0.640f, 0.523f } },{ -0.040f, -0.580f, 0.540f },{ 0.090f, -0.560f, 0.485f },
          { -0.215f, -0.560f, 0.510f },{ -0.190f, -0.520f, 0.510f },{ 0.150f, 0.460f, 0.850f },{ -0.440f, 0.100f, 0.360f },
          0.16f, 0.04f, 0.20f, -2.15f,{ -0.040f, 0.900f, 1.19f },{ -0.180f, 1.140f, 1.72f },{ -0.110f, 1.170f, 1.72f },{ -0.330f, 0.835f, 1.08f },{ 0.040f, 0.825f, 0.69f },{ 0.020f, 0.825f, 1.02f } }
    };
    SeatPlace SeatPlaced() {
        SeatPlace p = kSeatPlace[g_seatFit.body == 3 ? 1 : 0];
        for (Vector3* v : { &p.tail, &p.pad, &p.seat[0], &p.seat[1], &p.end[0], &p.end[1], &p.one, &p.knees, &p.grab, &p.look, &p.up, &p.over }) { v->z += g_seatFit.lift; }
        for (SeatHips* h : { &p.onSeat, &p.onEnd, &p.onOne, &p.onKnees, &p.onPegs, &p.kicks }) { h->z += g_seatFit.lift; }
        return p;
    }
    bool SeatUpright() { return g_seatFit.on && (g_seatFit.body == 2 || g_seatFit.body == 3); }          // a moped or a quad, which have places of their own
    Vector3 SeatFitted(const Vector3& p) {
        if (!g_seatFit.on) { return p; }
        const Vector3 from[5] = { { 0.0f, -0.186f, 0.568f },{ 0.172f, -0.146f, -0.015f },{ 0.336f, 0.222f, 0.693f },{ 0.10f, -0.74f, 0.560f },{ 0.11f, -0.25f, 0.535f } };
        const bool race = g_seatFit.body == 1;
        Vector3 tail = MakeVec(0.085f, -0.600f, 0.560f + g_seatFit.lift), pad = MakeVec(0.10f, -0.245f, 0.410f + g_seatFit.lift);
        if (g_seatFit.body == 4) {                                    // its tail and seat are taken to be as far from the hips as the Sanchez has them
            const float dy = g_seatFit.hip.y - from[0].y, dz = g_seatFit.hip.z - from[0].z;
            tail = MakeVec(from[3].x, from[3].y + dy, from[3].z + dz);
            pad = MakeVec(from[4].x, from[4].y + dy, from[4].z + dz);
        }
        else if (!race) { const SeatPlace at = SeatPlaced(); tail = at.tail; pad = at.pad; }
        const Vector3 to[5] = { g_seatFit.hip, g_seatFit.peg, g_seatFit.hand, tail, pad };
        const float side = p.x < 0.0f ? -1.0f : 1.0f;
        const float x = std::fabs(p.x);
        float all = 0.0f, mx = 0.0f, my = 0.0f, mz = 0.0f;
        for (int k = 0; k < 5; ++k) {
            const float dx = x - from[k].x, dy = p.y - from[k].y, dz = p.z - from[k].z, d = dx * dx + dy * dy + dz * dz + 0.0003f, w = 1.0f / (d * std::sqrt(d));
            all += w;
            mx += w * (to[k].x - from[k].x);
            my += w * (to[k].y - from[k].y);
            mz += w * (to[k].z - from[k].z);
        }
        const float near_ = ValMin(1.0f, x / 0.05f);                // nothing jumps from one side to the other
        return MakeVec(p.x + side * near_ * mx / all, p.y + my / all, p.z + mz / all);
    }
    // Her back lies flatter on a superbike: how much of that each trick takes out again, so she comes up for it
    float SeatFitLean(int trick) {
        switch (trick) {
        case kTrickOneHand: case kTrickDrag: return -0.05f;
        case kTrickFist: case kTrickFeetUp: case kTrickHip: return -0.30f;
        case kTrickNoHands: case kJumpNoHands: return -0.62f;
        case kTrickGround: return 0.0f;
        case kTrickRear: case kTrickRearLeg: return -0.02f;
        case kJumpNac: case kTrickOver: return -0.20f;
        default: return -0.34f;
        }
    }
    // Some tricks take her whole body off the seat. to: how far her hips go, in the bike's space. lean: how much further forward
    // her back is, or back when it is less than nothing.
    // Hand Drag, by how far back the bike is: how far her hips go forward (what 0), how far she leans forward (1), how far her shoulders turn (2)
    float SeatDragWay(float pitch, int what) {
        static const float kAt[6] = { 0.45f, 0.75f, 1.00f, 1.20f, 1.40f, 1.55f };
        static const float kWay[4][3][6] = {
            { { 0.00f, -0.12f, -0.27f, -0.34f, -0.37f, -0.37f },{ -0.45f, -0.22f, 0.06f, 0.27f, 0.40f, 0.36f },{ 0.82f, 0.82f, 0.80f, 0.75f, 0.70f, 0.68f } },
            { { 0.00f, -0.03f, -0.09f, -0.16f, -0.22f, -0.24f },{ -0.36f, -0.22f, -0.04f, 0.12f, 0.26f, 0.32f },{ 0.75f, 0.74f, 0.72f, 0.68f, 0.64f, 0.62f } },
            { { 0.05f, -0.07f, -0.22f, -0.28f, -0.30f, -0.24f },{ -0.50f, -0.22f, 0.22f, 0.36f, 0.40f, 0.24f },{ 0.75f, 0.80f, 0.85f, 0.85f, 0.80f, 0.70f } },
            { { 0.04f, -0.04f, -0.16f, -0.25f, -0.32f, -0.33f },{ -0.35f, -0.10f, 0.18f, 0.37f, 0.54f, 0.55f },{ 0.85f, 0.85f, 0.83f, 0.80f, 0.77f, 0.77f } } };
        const float* v = kWay[g_seatFit.on && g_seatFit.body < 4 ? g_seatFit.body : 0][what];
        if (pitch <= kAt[0]) { return v[0]; }
        for (int k = 1; k < 6; ++k) { if (pitch < kAt[k]) { const float x = (pitch - kAt[k - 1]) / (kAt[k] - kAt[k - 1]); return v[k - 1] + (v[k] - v[k - 1]) * x; } }
        return v[5];
    }
    void SeatTrickBody(float pitch, Vector3& to, float& lean, float& tilt) {
        // In a whip she stays up while the bike goes over: off the seat, towards the side that is on top now, and leaning that way
        const float whip = std::fabs(g_whip);
        to = MakeVec(-g_whip * 0.08f, -0.03f * whip, 0.13f * whip);
        lean = 0.35f * whip;
        tilt = -g_whip * 0.50f;
        const float a = ValMax(0.2f, ValMin(0.95f, pitch * 0.75f));        // stood on the bike she leans to stay upright
        for (int k = g_seatFit.on && g_seatFit.body == 1 ? static_cast<int>(kTrickOneHand) : static_cast<int>(kTrickTail); k < kTrickCount; ++k) {
            const float x = g_trickIn[k], w = x * x * (3.0f - 2.0f * x);
            if (w < 0.001f) { continue; }
            float side = 0.0f, y = 0.0f, z = 0.0f, l = 0.0f;
            if (k == kTrickTail) { l = -0.45f; }
            if (k == kTrickChill) { y = -0.04f; l = -0.42f; }
            if (k == kTrickGround) {
                // hung off the back of it by one arm, laid back: her backside slides further down the tail the higher the front is
                y = SeatDragWay(pitch, 0);
                l = SeatDragWay(pitch, 1);
                side = -0.09f;
                z = -0.10f * y;
                tilt -= 0.10f * w;
            }
            if (k == kTrickLook) { y = -0.03f; l = -0.16f; tilt -= 0.10f * w; }
            if (k == kTrickSeat) { y = 0.166f; z = 0.33f; l = 0.64f; }
            if (k == kTrickRear || k == kTrickRearLeg) { y = -0.076f; z = 0.612f; l = 1.19f; }        // stood on the tail with straight legs, folded over to the bars
            if (k == kTrickKneel) { y = -0.09f; z = 0.235f; l = 0.29f; }
            if (k == kTrickPegs) { y = 0.236f; z = 0.195f; l = 0.14f; }
            if (k == kTrickKick) { y = 0.20f; z = 0.20f; l = 0.50f; }
            if (k == kTrickOver) { side = -0.04f; y = -0.08f; z = 0.06f; l = 0.10f; }
            if (k == kTrickHip) { l = -0.12f; }
            if (k == kJumpSuper || k == kJumpRock || k == kJumpScissor) { y = -0.31f; z = 0.47f; l = 1.15f; }
            if (k == kJumpSeatGrab) { y = -0.31f; z = 0.38f; l = 1.05f; }
            if (k == kJumpHeel) { y = -0.073f; z = 0.088f; l = 0.073f; }
            if (k == kJumpNac) { side = -0.08f; y = -0.06f; z = 0.13f; l = 0.30f; }
            if (k == kJumpCan) { side = -0.04f; y = -0.08f; z = 0.06f; l = 0.10f; }
            if (k == kJumpCliff) { y = 0.18f; z = 0.60f; l = -0.40f; }
            if (k == kJumpLazy) { y = 0.02f; z = 0.0f; l = -1.55f; }
            if (k == kJumpKiss) { y = 0.14f; z = 0.88f; l = 2.45f; }
            if (SeatUpright()) {
                // a moped or a quad: she sits up straighter on it. up: how her back was when she was learnt
                const SeatPlace at = SeatPlaced();
                const SeatHips* h = k == kTrickSeat ? &at.onSeat : k == kTrickRear ? &at.onEnd : k == kTrickRearLeg ? &at.onOne : k == kTrickKneel ? &at.onKnees : k == kTrickPegs ? &at.onPegs : k == kTrickKick ? &at.kicks : nullptr;
                if (h) { y = h->y - g_seatFit.hip.y; z = h->z - g_seatFit.hip.z; l = h->lean - g_seatFit.up; }
                else if (k == kTrickGround) { z = (g_seatFit.body == 3 ? -0.20f : -0.12f) * y; l += (g_seatFit.body == 3 ? 0.33f : 0.10f) - g_seatFit.up; }
                else if (k == kTrickTail || k == kTrickLook) { l = (g_seatFit.body == 3 ? (k == kTrickTail ? -0.30f : -0.10f) : k == kTrickTail ? -0.20f : -0.08f) - g_seatFit.up; }
                else if (k == kTrickChill) { y = -0.03f; l = -0.26f - g_seatFit.up; }
                else if (k >= kJumpSuper || k == kTrickOver) { l += 0.551f - g_seatFit.up; }
            }
            else if (g_seatFit.on && g_seatFit.body == 4) {
                // the same as on the Sanchez, from where this one has its seat and with her back as upright as it was there
                if (y != 0.0f || z != 0.0f) {
                    const Vector3 p = SeatFitted(MakeVec(0.0f, -0.186f + y, 0.568f + z));
                    y = p.y - g_seatFit.hip.y;
                    z = p.z - g_seatFit.hip.z;
                }
                l += 0.551f - g_seatFit.up;
            }
            else if (g_seatFit.on) {
                if (y != 0.0f || z != 0.0f) {
                    const Vector3 p = SeatFitted(MakeVec(0.0f, -0.186f + y, 0.568f + z));
                    y = p.y - g_seatFit.hip.y;
                    z = p.z - g_seatFit.hip.z;
                }
                // straight legs on that higher tail, and still down to those low bars
                if (k == kTrickRear || k == kTrickRearLeg) { y = -0.030f - g_seatFit.hip.y; z = 1.045f + g_seatFit.lift - g_seatFit.hip.z; }
                if (k == kTrickGround) { y = SeatDragWay(pitch, 0); z = -0.12f * y; }
                l += SeatFitLean(k) + g_seatFit.up;
                if (k == kTrickKneel) { y = -0.215f - g_seatFit.hip.y; z = 0.690f + g_seatFit.lift - g_seatFit.hip.z; l = 0.52f + g_seatFit.up; }
                if (k == kTrickSeat) { y = -0.060f - g_seatFit.hip.y; z = 0.860f + g_seatFit.lift - g_seatFit.hip.z; }
            }
            to.x += side * w;
            to.y += y * w;
            to.z += z * w;
            lean += l * w;
        }
    }
    // Where a trick has the hand (limb 0 left, 1 right) or foot (2 left, 3 right), in the bike's space: right, ahead, up.
    // False when the trick leaves that one where it is. t: seconds, for the ones that move. pitch: how far back the bike is.
    bool SeatTrickAtDirt(int trick, int limb, float pitch, float t, const Vector3& hip, Vector3& to) {      // hip: that hip, or the shoulder
        const float side = limb % 2 ? 1.0f : -1.0f;
        if (trick == kTrickNone) {
            // whips: feet on the pegs, but the leg on top comes off as it goes flatter
            if (limb < 2) { return false; }
            const float off = side * g_whip < 0.0f ? ValMax(0.0f, ValMin(1.0f, (std::fabs(g_whip) - 0.35f) / 0.45f)) : 0.0f;
            to = MakeVec(side * (0.172f + 0.24f * off), -0.146f - 0.22f * off, -0.015f + 0.02f * off);
            return true;
        }
        if (trick == kTrickOneHand && limb == 0) { to = MakeVec(-0.47f, -0.13f, 0.60f + 0.012f * std::sin(t * 2.6f)); return true; }
        if (trick == kTrickFist && limb == 1) {
            // straight up at the sky from her shoulder
            const float k = 0.42f + 0.055f * std::sin(t * 7.5f);
            to = MakeVec(hip.x + 0.10f, hip.y + k * std::sin(pitch), hip.z + k * std::cos(pitch));
            return true;
        }
        if (trick == kTrickNoHands && limb < 2) { to = MakeVec(side * 0.60f, -0.02f + 0.02f * std::sin(t * 2.1f), 0.98f + 0.03f * std::sin(t * 3.0f + side)); return true; }
        if (trick == kTrickDrag && limb == 2) {
            // straight at the road wherever that is, and out to the side so it clears the wheel
            const float a = ValMax(0.35f, ValMin(1.35f, pitch));
            const Vector3 d = MakeVec(-0.42f, -std::sin(a), -std::cos(a) * 0.9f);
            const float k = 0.72f / std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
            to = MakeVec(hip.x + d.x * k, hip.y + d.y * k, hip.z + d.z * k + 0.015f * std::sin(t * 9.0f));
            return true;
        }
        if (trick == kTrickGround && limb == 0) {
            // straight down at the road from her shoulder, trailing a little. The road is under the back wheel, whichever way up the bike is
            static const float kAxle[4][3] = { { -0.68f, -0.18f, 0.31f },{ -0.67f, -0.20f, 0.32f },{ -0.56f, -0.07f, 0.235f },{ -0.69f, -0.056f, 0.235f } };       // how far ahead, how high, how big
            const float* const axle = kAxle[g_seatFit.on && g_seatFit.body < 4 ? g_seatFit.body : 0];
            const float s = std::sin(pitch), c = std::cos(pitch), high = (hip.y - axle[0]) * s + (hip.z - axle[1]) * c + axle[2];
            const float down = ValMax(0.10f, ValMin(0.55f, high - 0.115f + 0.010f * std::sin(t * 11.0f))), trail = 0.13f + 0.015f * std::sin(t * 3.1f);
            to = MakeVec(hip.x - 0.03f, hip.y - s * down - c * trail, hip.z - c * down + s * trail);
            // a quad has its mudguard and its wheel under there
            if (g_seatFit.on && g_seatFit.body == 3 && to.z < 0.56f && hip.z > 0.57f) { const float part = (hip.z - 0.56f) / (hip.z - to.z); to = MakeVec(hip.x - 0.03f - 0.10f * (1.0f - part), hip.y + (to.y - hip.y) * part, 0.56f); }
            return true;
        }
        if (trick == kTrickLook && limb == 0) { to = MakeVec(-0.10f, -0.47f, 0.545f); return true; }
        if (trick == kTrickTail && limb == 0) { to = MakeVec(-0.11f, -0.42f, 0.54f); return true; }
        if (trick == kTrickChill && limb < 2) { to = MakeVec(hip.x - side * 0.05f, hip.y + 0.01f, hip.z + 0.21f); return true; }
        if (trick == kTrickSeat && limb >= 2) { to = MakeVec(side * 0.058f, limb == 2 ? -0.20f : -0.30f, limb == 2 ? 0.470f : 0.478f); return true; }
        if (trick == kTrickRear && limb >= 2) { to = MakeVec(side * 0.065f, limb == 2 ? -0.73f : -0.75f, 0.532f); return true; }
        if (trick == kTrickRearLeg && limb == 2) { to = MakeVec(-0.045f, -0.74f, 0.540f); return true; }
        if ((trick == kTrickRearLeg || trick == kTrickKick) && limb == 3) {
            // straight out behind her, whichever way up the bike is, and a little below level
            const float a = ValMax(0.3f, ValMin(1.35f, pitch)) - (trick == kTrickRearLeg ? 0.20f : 0.30f) + 0.02f * std::sin(t * 2.0f), k = 0.755f;
            to = MakeVec(hip.x + (trick == kTrickKick ? 0.13f : 0.05f), hip.y - k * std::cos(a), hip.z + k * std::sin(a));
            return true;
        }
        if (trick == kTrickKneel && limb >= 2) { to = MakeVec(side * 0.10f, -0.445f, 0.440f); return true; }
        if ((trick == kTrickPegs && limb >= 2) || ((trick == kTrickKick || trick == kTrickOver) && limb == 2)) { to = MakeVec(side * 0.172f, -0.146f, -0.015f); return true; }
        if (trick == kTrickOver && limb == 3) { to = MakeVec(-0.46f, 0.20f, 0.36f + 0.012f * std::sin(t * 2.3f)); return true; }
        if (trick == kTrickHip && limb == 0) { to = MakeVec(-0.235f, -0.20f, 0.665f); return true; }
        // ---- jumps
        if ((trick == kJumpNoHands || trick == kJumpRock) && limb < 2) {
            if (trick == kJumpNoHands) { to = MakeVec(side * 0.60f, -0.04f, 1.02f + 0.03f * std::sin(t * 4.0f)); }
            else { to = MakeVec(hip.x + side * 0.42f, hip.y + 0.18f, hip.z + 0.10f); }
            return true;
        }
        if (trick == kJumpSeatGrab && limb == 0) { to = MakeVec(-0.13f, -0.20f, 0.47f); return true; }
        if (trick == kJumpScissor && limb >= 2) {
            const float up = 0.35f + side * 0.42f * std::sin(t * 9.0f);
            to = MakeVec(side * 0.13f, hip.y - 0.75f * std::cos(up), hip.z + 0.75f * std::sin(up));
            return true;
        }
        if (trick == kJumpHeel && limb >= 2) { to = MakeVec(side * (0.567f + 0.012f * std::sin(t * 2.4f)), 0.25f, 0.713f + 0.012f * std::sin(t * 2.9f + side)); return true; }       // round the outside of her arms, and held there: wide open, just above the grips
        if ((trick == kJumpNac || trick == kJumpCan) && limb == 2) { to = MakeVec(-0.172f, -0.146f, -0.015f); return true; }       // that foot stays on its peg
        if (trick == kJumpNac && limb == 3) { to = MakeVec(-0.42f, -0.55f, 0.36f); return true; }
        if (trick == kJumpCan && limb == 3) { to = MakeVec(-0.46f, 0.20f, 0.36f); return true; }
        if (trick == kJumpCliff) {
            if (limb >= 2) { to = MakeVec(side * 0.15f, 0.20f, 0.62f); }
            else { to = MakeVec(hip.x + side * 0.16f, hip.y + 0.02f, hip.z + 0.45f); }
            return true;
        }
        if (trick == kJumpLazy) {
            if (limb >= 2) { to = MakeVec(side * 0.13f, 0.45f, 0.84f); }
            else { to = MakeVec(hip.x + side * 0.12f, hip.y - 0.40f, hip.z + 0.20f); }
            return true;
        }
        if (trick == kJumpKiss && limb >= 2) { to = MakeVec(side * 0.07f, hip.y - 0.12f, hip.z + 0.75f); return true; }
        if ((trick == kJumpSuper || trick == kJumpRock || trick == kJumpSeatGrab) && limb >= 2) {
            // straight out behind, and higher the further back the bike is, to stay off the road
            const float up = 0.35f + 0.45f * ValMax(0.0f, pitch - 0.85f) + 0.03f * std::sin(t * 2.2f + side);
            to = MakeVec(side * 0.13f, hip.y - 0.76f * std::cos(up), hip.z + 0.76f * std::sin(up));
            return true;
        }
        if (trick == kTrickFeetUp && limb >= 2) { to = MakeVec(side * 0.16f, 0.46f, 0.86f); return true; }
        return false;
    }
    bool SeatTrickOverDirt(int trick, int limb, Vector3& by) {
        if (trick == kJumpNac && limb == 3) { by = MakeVec(0.12f, -0.75f, 1.25f); return true; }
        if ((trick == kJumpCan || trick == kTrickOver) && limb == 3) { by = MakeVec(0.16f, 0.10f, 1.20f); return true; }
        if (trick == kJumpHeel && limb >= 2) { by = MakeVec(limb == 3 ? 0.741f : -0.741f, 0.107f, 0.399f); return true; }
        return false;
    }
    bool SeatTrickAt(int trick, int limb, float pitch, float t, const Vector3& hip, Vector3& to) {
        if (!SeatTrickAtDirt(trick, limb, pitch, t, hip, to)) { return false; }
        if (SeatUpright()) {
            const SeatPlace at = SeatPlaced();
            const float side = limb % 2 ? 1.0f : -1.0f;
            if (limb >= 2) {
                if (trick == kTrickSeat) { to = at.seat[limb - 2]; return true; }
                if (trick == kTrickRear) { to = at.end[limb - 2]; return true; }
                if (trick == kTrickRearLeg && limb == 2) { to = at.one; return true; }
                if (trick == kTrickKneel) { to = MakeVec(side * at.knees.x, at.knees.y, at.knees.z); return true; }
                if (trick == kTrickFeetUp) { to = MakeVec(side * at.up.x, at.up.y, at.up.z); return true; }
                if ((trick == kTrickOver || trick == kJumpCan) && limb == 3) { to = MakeVec(at.over.x, at.over.y, at.over.z + 0.012f * std::sin(t * 2.3f)); return true; }
            }
            if (g_seatFit.body == 3 && trick == kTrickDrag && limb == 2) { to = MakeVec(-0.58f, -0.08f, 0.06f + 0.015f * std::sin(t * 9.0f)); return true; }         // out between the wheels
            if (g_seatFit.body == 3 && trick == kJumpNac && limb == 3) { to = MakeVec(-0.44f, -0.42f, 0.55f); return true; }
            if (limb == 0 && trick == kTrickTail) { to = at.grab; return true; }
            if (limb == 0 && trick == kTrickLook) { to = at.look; return true; }
            if (limb == 0 && trick == kTrickHip) { to = MakeVec(-0.235f, g_seatFit.hip.y - 0.014f, g_seatFit.hip.z + 0.097f); return true; }
            if (limb == 0 && trick == kTrickOneHand) { to = MakeVec(-0.47f, g_seatFit.hip.y + 0.05f, g_seatFit.hip.z + 0.06f + 0.012f * std::sin(t * 2.6f)); return true; }
            if (trick == kTrickNoHands || trick == kJumpNoHands) { to = MakeVec(to.x, g_seatFit.hip.y + 0.16f, to.z + g_seatFit.hip.z - 0.568f); return true; }
        }
        if (g_seatFit.on && g_seatFit.body == 1 && limb >= 2 && (trick == kTrickSeat || trick == kTrickRear || (trick == kTrickRearLeg && limb == 2) || trick == kTrickKneel)) {
            // what she stands or kneels on has a shape of its own on a superbike
            const float side = limb == 2 ? -1.0f : 1.0f;
            if (trick == kTrickSeat) { to = MakeVec(side * 0.070f, limb == 2 ? -0.30f : -0.37f, limb == 2 ? 0.382f : 0.408f); }
            else if (trick == kTrickKneel) { to = MakeVec(side * 0.090f, -0.490f, 0.490f); }
            else { to = MakeVec(trick == kTrickRearLeg ? -0.040f : side * 0.060f, limb == 2 ? -0.595f : -0.610f, 0.553f); }
            to.z += g_seatFit.lift;
        }
        else if (g_seatFit.on) {
            // a place on the bike, or one that goes by where her hip or shoulder is? Those are right as they are
            Vector3 other{};
            SeatTrickAtDirt(trick, limb, pitch, t, MakeVec(hip.x, hip.y + 0.5f, hip.z + 0.5f), other);
            if (std::fabs(other.y - to.y) + std::fabs(other.z - to.z) < 0.01f) { to = SeatFitted(to); }
            if (trick == kTrickOneHand && g_seatFit.body == 1) { to.x -= 0.07f; to.z += 0.13f; }            // clear of her own knee
        }
        return true;
    }
    // A leg going over the bike and not through it: the point it is drawn towards on its way
    bool SeatTrickOver(int trick, int limb, Vector3& by) {
        if (!SeatTrickOverDirt(trick, limb, by)) { return false; }
        by = SeatFitted(by);
        return true;
    }
    // Is she stood on that foot? Then the sole goes by what is under it, and not by her shin. toes: how far those come up from how the foot is on its peg
    bool SeatTrickSole(int trick, int limb, float& toes) {
        toes = 0.0f;
        if (SeatUpright()) {
            const SeatPlace at = SeatPlaced();
            if (trick == kTrickSeat) { toes = at.seatToes; return true; }
            if (trick == kTrickRear) { toes = at.endToes; return true; }
            if (trick == kTrickRearLeg && limb == 2) { toes = at.oneToes; return true; }
            if (trick == kTrickKneel) { toes = at.kneeToes; return true; }
        }
        if (trick == kTrickSeat) { toes = g_seatFit.on && g_seatFit.body == 1 ? 0.20f : 0.30f; return true; }
        if (trick == kTrickRear || (trick == kTrickRearLeg && limb == 2)) { toes = g_seatFit.on && g_seatFit.body == 1 ? 0.19f : 0.30f; return true; }
        if (trick == kTrickKneel) { toes = g_seatFit.on && g_seatFit.body == 1 ? -2.25f : -2.02f; return true; }              // toes out behind her
        return trick == kTrickNone || trick == kTrickPegs || (limb == 2 && (trick == kTrickKick || trick == kTrickOver || trick == kJumpNac || trick == kJumpCan));
    }
    // How far a knee is turned outwards, about the line from hip to foot
    float SeatTrickKnee(int trick, int limb) {
        const float side = limb % 2 ? 1.0f : -1.0f;
        return trick == kJumpHeel && limb >= 2 ? side * 0.99f : 0.0f;
    }
    // Her arms and legs, already on the bike, taken to wherever the tricks want them. off: from the bike's space to the one she is held in.
    void SeatTricks(const Pose3& spine, const Pose3& hips, float size, const Vector3& off, float pitch, float t, const SeatM* rest, const SeatM& back) {
        static const int kFirst[4] = { 10, 14, 17, 20 };
        for (int limb = 0; limb < 4; ++limb) {
            const Pose3& from = limb < 2 ? spine : hips;
            const int stop = limb < 2 ? 2 : 1, top = SeatSlotOf(kFirst[limb]), end = SeatSlotOf(kFirst[limb] + 2);
            if (top < 0 || end < 0 || g_seatSlot[top].gone || g_seatSlot[end].gone) { continue; }
            SeatM flat{};                                                  // the foot as it is on the peg, so flat on the seat too
            Vector3 none{};
            if (!SeatHeldAt(end, from, size, flat, none, stop)) { continue; }
            for (int k = 0; k < kTrickCount; ++k) {
                const float x = k == 0 ? ValMin(1.0f, std::fabs(g_whip) * 4.0f) : g_trickIn[k], w = x * x * (3.0f - 2.0f * x);
                if (w < 0.001f) { continue; }
                SeatM tr{}, er{};
                Vector3 T{}, W{}, to{};
                if (!SeatHeldAt(top, from, size, tr, T, stop) || !SeatHeldAt(end, from, size, er, W, stop)) { break; }
                if (!SeatTrickAt(k, limb, pitch, t, MakeVec(T.x - off.x, T.y - off.y, T.z - off.z), to)) { continue; }
                to = MakeVec(to.x + off.x, to.y + off.y, to.z + off.z);
                Vector3 at = SeatMix(W, to, w), by{};
                const bool over = SeatTrickOver(k, limb, by);
                if (over) {
                    by = MakeVec(by.x + off.x, by.y + off.y, by.z + off.z);
                    at = SeatMix(SeatMix(W, by, w), SeatMix(by, to, w), w);
                }
                // on the way it swings outwards, round the bike and not through it
                else if (k != kTrickNone) { at.x += (limb % 2 ? 1.0f : -1.0f) * (limb < 2 ? 0.05f : 0.16f) * std::sin(3.14159265f * w); }
                const SeatM was = g_seatSlot[end].turn;
                if (SeatReach(limb, from, size, er, at) < 0.0f) { continue; }
                const float knee = SeatTrickKnee(k, limb) * w;
                if (knee != 0.0f) {
                    const Vector3 d = MakeVec(at.x - T.x, at.y - T.y, at.z - T.z);
                    const float n = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
                    SeatM now{};
                    Vector3 same{};
                    if (n > 0.05f && SeatHeldAt(top, from, size, now, same, stop)) {
                        g_seatSlot[top].turn = SeatMul(g_seatSlot[top].turn, SeatMul(SeatT(now), SeatMul(SeatAxis(d.x / n, d.y / n, d.z / n, knee), now)));
                    }
                }
                float toes = 0.0f;
                if (limb >= 2 && SeatTrickSole(k, limb, toes)) {
                    const SeatM sole = SeatMul(SeatT(er), SeatMul(SeatAxis(1.0f, 0.0f, 0.0f, toes), flat)), now = g_seatSlot[end].turn;
                    g_seatSlot[end].turn = SeatMul(now, SeatPart(sole, w));
                    continue;
                }
                g_seatSlot[end].turn = SeatMul(was, SeatPart(SeatMul(SeatT(was), rest[limb]), w));       // the wrist or ankle goes back to how it hangs
            }
        }
    }
    // Which one is wanted now, from the pad or from the setting, and how far in each one is. holding: she is held in a wheelie
    void SeatTrickPick(bool holding, float dt) {
        static int s_now = kTrickNone, s_last = kTrickNone, s_pick = kTrickOneHand;
        static WORD s_was = 0;
        static float s_time = 0.0f;
        static uint32_t s_rand = 0;
        static bool s_ours = false;
        static float s_held = -1.0f;            // how long B has been down, -1 when that press is done with
        constexpr WORD kPad = XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_LEFT | XINPUT_GAMEPAD_DPAD_RIGHT | XINPUT_GAMEPAD_B;
        VhPad pad{};
        const WORD down = getPadState(&pad) ? static_cast<WORD>(pad.buttons & kPad) : static_cast<WORD>(0), hit = static_cast<WORD>(down & ~s_was), off = static_cast<WORD>(s_was & ~down);
        s_was = down;
        const int was = s_now;
        // Kept from the game while one of them is down, and after the wheelie until it is let go. Not all the time: the same
        // block takes A with it, and that is the handbrake
        s_ours = g_seatTrick == 1 && !g_menuOpen && down != 0 && (holding || s_ours);
        if (s_ours) { blockGameInput(VH_BLOCK_PAD_NAV); }
        if (!holding || g_seatTrick == 0 || g_menuOpen) {
            if (!g_menuOpen || !holding || g_seatTrick == 0) { s_now = kTrickNone; }
            if (!holding) { s_time = 0.0f; }
            s_held = -1.0f;
        }
        else if (g_seatTrick == 1) {
            // B is for the right thumb, as the left one is balancing (A is the handbrake and X the kick). Tap: a trick, the one
            // she did last, and then the next one each time. Hold: back on the bars
            if (hit & XINPUT_GAMEPAD_B) { s_held = 0.0f; }
            else if (s_held >= 0.0f && (down & XINPUT_GAMEPAD_B)) {
                s_held += dt;
                if (s_held > 0.35f) { s_now = kTrickNone; s_held = -1.0f; }
            }
            if ((off & XINPUT_GAMEPAD_B) && s_held >= 0.0f) {
                s_now = s_now == kTrickNone ? s_pick : s_now % (kTrickWheelies - 1) + 1;
                s_held = -1.0f;
            }
            // Or a trick each on the d-pad: tap to start, tap again to stop. Up goes round: no hands, feet up, off
            if (hit & XINPUT_GAMEPAD_DPAD_LEFT) { s_now = s_now == kTrickOneHand ? kTrickNone : kTrickOneHand; }
            else if (hit & XINPUT_GAMEPAD_DPAD_RIGHT) { s_now = s_now == kTrickFist ? kTrickNone : kTrickFist; }
            else if (hit & XINPUT_GAMEPAD_DPAD_DOWN) { s_now = s_now == kTrickDrag ? kTrickNone : kTrickDrag; }
            else if (hit & XINPUT_GAMEPAD_DPAD_UP) { s_now = s_now == kTrickNoHands ? kTrickFeetUp : s_now == kTrickFeetUp ? kTrickNone : kTrickNoHands; }
        }
        else {
            // by itself, a moment after the front comes up
            s_time += dt;
            if (s_now == kTrickNone && s_time > 0.6f) {
                s_now = g_seatTrick - 1;
                if (g_seatTrick == kTrickMix) {
                    s_rand = s_rand * 1664525u + 1013904223u + static_cast<uint32_t>(GetTickCount64());
                    s_now = 1 + static_cast<int>((s_rand >> 8) % (kTrickWheelies - 1));
                    if (s_now == s_last) { s_now = s_now % (kTrickWheelies - 1) + 1; }
                }
            }
        }
        if (s_now != was && s_now != kTrickNone) {
            s_last = s_now;
            if (g_seatTrick == 1) { s_pick = s_now; }
            char m[80] = {};
            sprintf_s(m, sizeof(m), "TDBBike wheelie trick: %s", kTrickNames[s_now]);
            logLine(m);
            if (g_seatTrick == 1) { ShowNotification(kTrickNames[s_now], kAccentOn); }
        }
        const float pace = holding ? kTrickPace[g_trickSpeed] : 1.0f;            // the front has dropped: quickly back on
        for (int k = 1; k < kTrickWheelies; ++k) {
            const float step = dt / pace / (k == kTrickHip ? 0.40f : k == kTrickRear || k == kTrickRearLeg ? 0.75f : k >= kTrickSeat ? 0.65f : k == kTrickGround ? 0.70f : k == kTrickLook ? 0.45f : k == kTrickFeetUp ? 0.55f : 0.32f);
            g_trickIn[k] = s_now == k ? ValMin(1.0f, g_trickIn[k] + step) : ValMax(0.0f, g_trickIn[k] - step * 1.3f);
        }
    }
    // The same for jumps. air: off the ground. left: how long until she lands, in seconds, as near as can be told.
    // Gives true while she has to be held for it. There is little time up there, so B works as it goes down and not as it comes up.
    bool SeatJumpPick(bool air, float left, float dt) {
        static int s_now = kTrickNone, s_last = kTrickNone, s_pick = kJumpSuper, s_before = kJumpSuper;
        static bool s_was = false, s_ours = false, s_done = false;
        static float s_held = -1.0f, s_up = 0.0f, s_early = 9.0f, s_pace = 1.0f;
        static uint32_t s_rand = 0;
        VhPad pad{};
        const bool down = getPadState(&pad) && (pad.buttons & XINPUT_GAMEPAD_B) != 0, fresh = down && !s_was;
        s_was = down;
        // a press just before the wheels leave the ground still counts
        s_early = fresh ? 0.0f : s_early + dt;
        const bool ready = air && s_up > 0.03f && left > 0.55f;
        const bool hit = ready && s_early < 0.35f;
        if (hit) { s_early = 9.0f; }
        if (fresh && air && !ready && g_jumpTrick == 1) {
            char m[120] = {};
            sprintf_s(m, sizeof(m), "TDBBike jump trick: B, but only %.2f s left before the landing (%.2f s in the air)", left, s_up);
            logLine(m);
        }
        s_up = air ? s_up + dt : 0.0f;
        if (!air) { s_done = false; }
        const int was = s_now;
        s_ours = g_jumpTrick == 1 && !g_menuOpen && down && (air || s_ours);
        if (s_ours) { blockGameInput(VH_BLOCK_PAD_NAV); }
        const auto next = [](int k) { return k + 1 < kTrickCount ? k + 1 : static_cast<int>(kJumpSuper); };
        const bool land = !air || left < 0.12f + 0.30f * s_pace;           // time to get back on, and a little over
        if (!air || g_jumpTrick == 0 || land) {
            if (air && s_now != kTrickNone) { s_done = true; }                 // back on for the landing, and staying there
            s_now = kTrickNone;
            s_held = -1.0f;
        }
        else if (g_jumpTrick == 1) {
            if (hit && !g_menuOpen) {
                s_before = s_pick;
                s_now = s_now == kTrickNone ? s_pick : next(s_now);
                s_held = down ? 0.0f : -1.0f;
            }
            else if (s_held >= 0.0f && down) {
                s_held += dt;
                if (s_held > 0.35f) { s_now = kTrickNone; s_held = -1.0f; s_pick = s_before; }       // that press was not for the next one
            }
            else { s_held = -1.0f; }
        }
        else if (s_now == kTrickNone && !s_done && s_up > 0.12f && left > 0.9f) {
            s_now = kJumpSuper + g_jumpTrick - 2;
            if (g_jumpTrick == kJumpMix) {
                s_rand = s_rand * 1664525u + 1013904223u + static_cast<uint32_t>(GetTickCount64());
                s_now = kJumpSuper + static_cast<int>((s_rand >> 8) % (kTrickCount - kJumpSuper));
                if (s_now == s_last) { s_now = next(s_now); }
            }
        }
        if (s_now != was && s_now != kTrickNone) {
            s_last = s_now;
            // as slow as was asked for, if there is time to get there, stay a moment and get back
            s_pace = ValMax(1.0f, ValMin(kTrickPace[g_trickSpeed], (left - 0.30f) / 0.75f));
            if (g_jumpTrick == 1) { s_pick = s_now; ShowNotification(kTrickNames[s_now], kAccentOn); }
            char m[100] = {};
            sprintf_s(m, sizeof(m), "TDBBike jump trick: %s, %.1f s before the landing", kTrickNames[s_now], left);
            logLine(m);
        }
        bool any = s_now != kTrickNone;
        for (int k = kJumpSuper; k < kTrickCount; ++k) {
            const float step = dt / s_pace / (k == kJumpKiss || k == kJumpNac || k == kJumpCan || k == kJumpHeel ? 0.42f : 0.32f);
            // on the way out she never takes longer than there is
            const float back = land ? ValMax(step * 1.4f, ValMin(dt / 0.22f, dt / ValMax(0.05f, left - 0.08f))) : step * 1.4f;
            g_trickIn[k] = s_now == k ? ValMin(1.0f, g_trickIn[k] + step) : ValMax(0.0f, g_trickIn[k] - back);
            any = any || g_trickIn[k] > 0.0f;
        }
        return any;
    }
    struct SeatPose { SeatM rel[kSeatN]; Vector3 at[3][2]; bool got[kSeatN]; int n; };
    // How she sits, kept in a file so it is only learnt once for each body and hair on each bike. key says whose it is.
    struct SeatKept { SeatM turn, rel; Vector3 at; float p[3]; int32_t gone, held; };
    struct SeatFile { uint32_t mark, key; int32_t n; SeatPose sat; float wob[2]; SeatGrip grip[2]; SeatM start[3]; SeatKept slot[kSeatSlots]; uint32_t sum; };
    SeatFile g_seatFile = {};
    bool g_seatForget = false;             // switched off and on again: learn afresh
    constexpr uint32_t kSeatFileMark = 0x31544953;       // "SIT1"
    uint32_t SeatSum(const void* data, size_t n, uint32_t h) {
        const uint8_t* p = static_cast<const uint8_t*>(data);
        for (size_t i = 0; i < n; ++i) { h = (h ^ p[i]) * 16777619u; }
        return h;
    }
    uint32_t SeatKey(const char* bike, uint64_t skin) {              // skin: two can have the same bones and not the same body
        uint32_t h = SeatSum(bike, std::strlen(bike), 2166136261u);
        h = SeatSum(&skin, sizeof(skin), h);
        for (int k = 0; k < g_seatSlotN; ++k) {
            const SeatSlot& s = g_seatSlot[k];
            const int32_t v[5] = { s.index, s.bone, s.up, s.id, s.face ? 1 : 0 };
            h = SeatSum(v, sizeof(v), h);
        }
        return h;
    }
    bool SeatFilePath(char* path, size_t size, uint32_t key, bool create) {
        char name[40] = {};
        sprintf_s(name, sizeof(name), "Seat Saves\\sit-%08X.bin", key);
        return GetDataFile(path, size, name, create);
    }
    bool SeatStore() {
        g_seatFile.sum = SeatSum(&g_seatFile, offsetof(SeatFile, sum), 2166136261u);
        char path[MAX_PATH] = {};
        FILE* f = nullptr;
        if (!SeatFilePath(path, sizeof(path), g_seatFile.key, true) || fopen_s(&f, path, "wb") != 0 || !f) { return false; }
        const bool whole = std::fwrite(&g_seatFile, sizeof(g_seatFile), 1, f) == 1;
        return std::fclose(f) == 0 && whole;
    }
    bool SeatSave(uint32_t key, const SeatPose& sat, const float* wob) {
        std::memset(&g_seatFile, 0, sizeof(g_seatFile));
        g_seatFile.mark = kSeatFileMark;
        g_seatFile.key = key;
        g_seatFile.n = g_seatSlotN;
        g_seatFile.sat = sat;
        for (int k = 0; k < 2; ++k) { g_seatFile.wob[k] = wob[k]; g_seatFile.grip[k] = g_seatGrip[k]; }
        for (int k = 0; k < 3; ++k) { g_seatFile.start[k] = g_seatBars.start[k]; }
        for (int k = 0; k < g_seatSlotN; ++k) {
            const SeatSlot& s = g_seatSlot[k];
            g_seatFile.slot[k] = SeatKept{ s.turn, s.rel, s.at,{ s.p[0], s.p[1], s.p[2] }, s.gone ? 1 : 0, s.held ? 1 : 0 };
        }
        return SeatStore();
    }
    // Were both her hands on the bars when she was learnt? One further back or lower than the other was resting or waving
    bool SeatBothHands(const SeatFile& was) {
        for (int k = 0; k < 3; ++k) {
            if (!was.grip[0].have[k] || !was.grip[1].have[k]) { continue; }
            const Vector3 l = SeatTurn(was.start[k], was.grip[0].at[k]), r = SeatTurn(was.start[k], was.grip[1].at[k]);
            return std::fabs(l.y - r.y) + std::fabs(l.z - r.z) <= 0.13f;
        }
        return true;                                                  // no bars to tell by
    }
    bool SeatLoad(uint32_t key, SeatPose& sat, float* wob, bool barred) {      // barred: a bike with handlebars like a dirt bike's
        char path[MAX_PATH] = {};
        FILE* f = nullptr;
        if (!SeatFilePath(path, sizeof(path), key, false) || fopen_s(&f, path, "rb") != 0 || !f) { return false; }
        const bool whole = std::fread(&g_seatFile, sizeof(g_seatFile), 1, f) == 1;
        std::fclose(f);
        if (!whole || g_seatFile.mark != kSeatFileMark || g_seatFile.key != key || g_seatFile.n != g_seatSlotN || g_seatFile.sum != SeatSum(&g_seatFile, offsetof(SeatFile, sum), 2166136261u)) { return false; }
        if (barred && !SeatBothHands(g_seatFile)) {
            logLine("TDBBike sit down: she was saved on this bike with a hand off the bars, so she is learnt again");
            return false;
        }
        sat = g_seatFile.sat;
        for (int k = 0; k < 2; ++k) { wob[k] = g_seatFile.wob[k]; g_seatGrip[k] = g_seatFile.grip[k]; }
        for (int k = 0; k < 3; ++k) { g_seatBars.start[k] = g_seatFile.start[k]; }
        for (int k = 0; k < g_seatSlotN; ++k) {
            const SeatKept& t = g_seatFile.slot[k];
            SeatSlot& s = g_seatSlot[k];
            s.turn = s.sent = t.turn;
            s.rel = t.rel;
            s.at = t.at;
            for (int a = 0; a < 3; ++a) { s.p[a] = s.sentAt[a] = t.p[a]; }
            s.sentW = s.off = 0.0f;
            s.gone = t.gone != 0;
            s.held = t.held != 0;
        }
        return true;
    }
    void SeatOff() {
        SeatHush();
        g_seatActive = false;
    }
    void OnSeatWheelie() {
        g_seatWheelie = !g_seatWheelie;
        if (g_seatWheelie) { g_seatForget = true; }
        SaveConfig();
        SeatSay(g_seatWheelie ? "TDBBike sit down: switched on" : "TDBBike sit down: switched off");
        ShowNotification(g_seatWheelie ? "Sit Down In Wheelies: ON" : "Sit Down In Wheelies: OFF", g_seatWheelie ? kAccentOn : kAccentOff);
    }
    // How long the bike has been off the ground, and how long until it lands: from how high it is and how fast it goes up or down.
    void TickAirTime() {
        static float s_z = 0.0f, s_rest = 0.5f, s_floor = 0.0f;
        static ULONGLONG s_ground = 0, s_still = 0;
        static Entity s_whose{};
        static double s_was = 0.0;
        static Vector3 s_at{};
        const double t = SeatMs();
        const float dt = ValMin(0.1f, static_cast<float>(t - s_was) / 1000.0f);
        s_was = t;
        const Entity veh = GetPlayerVehicleSafe(false);
        if (!veh.valid()) { s_whose = Entity{}; g_airTime = AirTime{}; return; }
        const ULONGLONG now = GetTickCount64();
        const Vector3 at = ENTITY::GET_ENTITY_COORDS(veh, TRUE);
        const float high = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(veh, FALSE);
        Vector3& v = g_airTime.v;
        if (s_whose != veh) { s_whose = veh; s_z = at.z; s_at = at; v = Vector3{}; s_rest = 0.5f; s_floor = at.z - 0.5f; s_ground = s_still = now; }
        if (dt > 0.001f) {
            const float k = ValMin(1.0f, dt / 0.05f);
            const auto lim = [](float x) { return ValMax(-90.0f, ValMin(90.0f, x)); };
            v = MakeVec(v.x + (lim((at.x - s_at.x) / dt) - v.x) * k, v.y + (lim((at.y - s_at.y) / dt) - v.y) * k, v.z + (ValMax(-40.0f, ValMin(40.0f, (at.z - s_z) / dt)) - v.z) * k);
        }
        s_z = at.z;
        s_at = at;
        // The game can say "not in the air" for a moment in the middle of a jump. High up and still going up or down is in the air
        const bool known = high > 0.05f, still = std::fabs(v.z) < 0.4f;
        if (!still) { s_still = now; }
        const bool flying = g_airTime.air && (!known || high > s_rest + 0.8f) && now - s_still < 200;
        if (!ENTITY::IS_ENTITY_IN_AIR(veh) && !flying) {
            s_ground = now;
            s_floor = at.z - s_rest;
            if (high > 0.05f && high < 1.2f && std::fabs(ENTITY::GET_ENTITY_FORWARD_VECTOR(veh).z) < 0.2f) { s_rest += (high - s_rest) * 0.05f; }
        }
        // On a big jump it can also lose the ground below and call the height nothing. Then it is taken to be where it was last seen
        if (known) { s_floor = at.z - high; }
        const float fall = ValMax(0.0f, at.z - s_floor - s_rest);
        g_airTime.air = now - s_ground > 60;
        g_airTime.up = static_cast<float>(now - s_ground) / 1000.0f;
        g_airTime.left = (v.z + std::sqrt(ValMax(0.0f, v.z * v.z + 19.6f * fall))) / 9.8f;
        if (!known && g_airTime.air) { g_airTime.left = ValMax(g_airTime.left, at.z - s_floor - s_rest < 0.0f ? 0.65f : 0.0f); }      // below where it took off, and no ground in sight
    }
    // ---- Moving about in a wheelie. Each thing goes from where it was to somewhere new and stays there until the next time, or
    // is done and over with. All by the clock, so it can be asked for a moment ahead too.
    struct SeatGlide {
        float from = 0.0f, to = 0.0f, over = 1.0f;
        double at = -100.0;
        float Part(double t) const { const float x = ValMax(0.0f, ValMin(1.0f, static_cast<float>(t - at) / over)); return x * x * x * (x * (x * 6.0f - 15.0f) + 10.0f); }
        float At(double t) const { return from + (to - from) * Part(t); }
        float Hump(double t) const { const float x = static_cast<float>(t - at) / over; return x <= 0.0f || x >= 1.0f ? 0.0f : std::sin(3.14159265f * x) * std::sin(3.14159265f * x); }       // there and back
        void Go(double t, float where, float seconds) { from = At(t); to = where; at = t; over = seconds; }
        void Once(double t, float seconds) { at = t; over = seconds; }
    };
    struct SeatFidget {
        SeatGlide slideX, slideY, lean, tilt, twist, knees, look, nod, cock, shrug[2], ahead[2], elbow[2];       // these stay
        SeatGlide grip[2], foot[2], heave;                                      // and these are over in a moment
        double next[7] = {};
        uint32_t rand = 0x1D872B41u;
        float effort = 0.0f, pitch = 0.0f, speed = 0.0f;
        double strained = -100.0;
        float Rand() { rand ^= rand << 13; rand ^= rand >> 17; rand ^= rand << 5; return (rand & 0xFFFFFF) / 16777216.0f; }
        float Either(float a) { return (Rand() * 2.0f - 1.0f) * a; }
        // much: 0 none to 1.5 loads. effort: how hard the front is coming up (over 0) or dropping (under 0)
        void Tick(double t, float dt, float now, float much) {
            speed = ValMax(-3.0f, ValMin(3.0f, (now - pitch) / ValMax(dt, 0.004f)));
            pitch = now;
            effort += (ValMax(-1.0f, ValMin(1.0f, speed * 1.1f)) - effort) * ValMin(1.0f, dt / 0.11f);
            if (much <= 0.0f) { return; }
            const float often = 1.0f / (0.45f + 0.55f * much);
            const bool hard = std::fabs(effort) > 0.75f && t - strained > 1.4 && (effort > 0.0f || now > 0.55f);
            if (hard) { strained = t; }
            // slides about on the seat, now and then right across it, with her weight off it for a moment
            if (t > next[0] || (hard && t - slideY.at > 0.6)) {
                const float quick = hard ? 0.34f : 0.42f + 0.25f * Rand();
                slideX.Go(t, Either(0.045f), quick);
                slideY.Go(t, hard ? (effort < 0.0f ? -0.055f : 0.035f) + Either(0.015f) : -0.012f + Either(0.042f), quick);
                heave.Once(t, quick);
                next[0] = t + (1.1f + 1.9f * Rand()) * often;
            }
            // one hand opens and takes hold again. When it was hard work the other one follows
            if (t > next[1] || (hard && t - ValMax(grip[0].at, grip[1].at) > 0.7)) {
                const int d = grip[0].at > grip[1].at ? 1 : 0;
                grip[d].Once(t + (hard ? 0.12 : 0.0), 0.34f + 0.12f * Rand());
                if (hard || Rand() < 0.35f) { grip[1 - d].Once(t + 0.50 + 0.15 * Rand(), 0.36f); }
                next[1] = t + (1.5f + 2.3f * Rand()) * often;
            }
            if (t > next[2]) {
                lean.Go(t, Either(0.070f), 0.55f + 0.5f * Rand());
                tilt.Go(t, Either(0.065f), 0.60f + 0.5f * Rand());
                twist.Go(t, Either(0.085f), 0.60f + 0.5f * Rand());
                next[2] = t + (0.8f + 1.3f * Rand()) * often;
            }
            if (t > next[3]) {
                if (Rand() < 0.6f) { foot[Rand() < 0.5f ? 0 : 1].Once(t, 0.38f + 0.15f * Rand()); }
                knees.Go(t, Either(0.16f), 0.45f + 0.3f * Rand());
                next[3] = t + (1.6f + 2.4f * Rand()) * often;
            }
            // each shoulder and each elbow by itself
            if (t > next[5]) {
                const int d = Rand() < 0.5f ? 0 : 1;
                shrug[d].Go(t, -0.04f + Rand() * 0.17f, 0.45f + 0.4f * Rand());
                ahead[d].Go(t, Either(0.13f), 0.50f + 0.4f * Rand());
                elbow[d].Go(t, -0.10f + Rand() * 0.42f, 0.45f + 0.4f * Rand());
                if (Rand() < 0.5f) { elbow[1 - d].Go(t + 0.1, -0.10f + Rand() * 0.34f, 0.6f); shrug[1 - d].Go(t + 0.1, -0.03f + Rand() * 0.10f, 0.6f); }
                next[5] = t + (0.7f + 1.2f * Rand()) * often;
            }
            if (t > next[6]) { cock.Go(t, Either(0.13f), 0.5f + 0.4f * Rand()); next[6] = t + (1.0f + 1.8f * Rand()) * often; }
            // a look to the side or down at the wheel, and back ahead
            if (t > next[4]) {
                const bool away = std::fabs(look.to) < 0.05f && std::fabs(nod.to) < 0.05f;
                look.Go(t, away ? Either(0.36f) : 0.0f, 0.32f);
                nod.Go(t, away ? -0.16f * Rand() : 0.0f, 0.32f);
                next[4] = t + (away ? 0.6f + 0.6f * Rand() : (1.8f + 2.8f * Rand()) * often);
            }
        }
    };
    extern const char* volatile g_step;
    void TickSeatWheelie() {
        typedef SeatPose Pose;
        g_step = "start";
        static ULONGLONG s_mount = 0;
        static int s_tries = 0, s_warm = 0;
        static bool s_loaded = false;
        static Entity s_bike{};
        static bool s_ours = false, s_broken = false;
        static Pose s_sat{};               // how she sits
        static SeatM s_root{};             // where the body's root is on the bike now
        static Vector3 s_from{}, s_l1{}, s_l2{};
        static float s_size = 1.0f, s_head = 0.0f, s_shake = 0.0f;
        static int s_calm = 0, s_shot = 0;
        static bool s_ready = false;
        static int s_again = 0;
        static bool s_noBars = false;
        static float s_short[2] = {}, s_steer = 0.0f;
        static int s_bar = 0;
        static const SeatBike* s_kind = nullptr;
        static ULONGLONG s_since = 0;
        static int s_check = 0;            // looks at what is on her head: 1 to 3 to find what came off, 4 to 6 to see that it is back
        static int s_need = 0, s_turn = 0, s_ref = 0, s_lines = 0, s_bad = 0;
        static float s_wob[2] = {}, s_w = 0.0f, s_off = 0.0f, s_usual = 0.0f, s_busy = 0.0f;
        static double s_credit = 0.0, s_lookMs = 0.0, s_setMs = 0.0, s_was = 0.0;
        static ULONGLONG s_flat = 0, s_far = 0, s_next = 0, s_slow = 0, s_say = 0, s_pause = 0;
        static int s_stops = 0;
        const ULONGLONG now = GetTickCount64();
        const double begin = SeatMs();
        const float frame = static_cast<float>(ValMin(1000.0, begin - s_was)), dt = ValMin(0.1f, frame / 1000.0f);
        s_was = begin;
        const Entity ped = PLAYER::PLAYER_PED_ID();
        const Entity veh = GetPlayerVehicleSafe(false);
        // A new skin is a new body, on the same bike too: learnt afresh, or known from before
        static Entity s_ped{};
        static uint64_t s_skin = 0;
        static ULONGLONG s_skinNext = 0;
        if (ped != s_ped || now >= s_skinNext) {
            s_skinNext = now + 500;
            const uint64_t skin = WModelKey(ped);
            if (ped != s_ped || (skin != 0 && skin != s_skin)) {
                if (s_skin != 0 && s_bike.valid()) { logLine("TDBBike sit down: another skin, starting again for her"); }
                SeatOff();
                s_bike = Entity{};
                s_w = 0.0f;
                s_flat = 0;
                s_pause = 0;
                s_ped = ped;
                s_skin = skin;
            }
        }
        if (veh.valid() && veh != s_bike) { s_broken = false; }      // a new bike gets a fresh go
        static bool s_saidOff = false;
        if (g_seatWheelie) { s_saidOff = false; }
        else if (veh.valid() && !s_saidOff) { s_saidOff = true; SeatSay("TDBBike sit down: it is switched off in the menu"); }
        if (!g_seatWheelie || s_broken || !veh.valid()) { SeatOff(); s_w = 0.0f; s_flat = 0; if (!g_seatWheelie || !veh.valid()) { s_broken = false; s_bike = Entity{}; } return; }      // off the bike she may change clothes
        if (veh != s_bike) {
            SeatOff();
            s_bike = veh;
            s_ours = false;
            s_sat = Pose{};
            s_ready = s_loaded = false;
            s_mount = now;
            s_tries = s_warm = 0;
            s_shot = s_again = 0;
            s_since = 0;
            s_noBars = false;
            s_bar = 0;
            s_steer = s_short[0] = s_short[1] = 0.0f;
            g_seatBars = SeatBars{};
            g_seatGrip[0] = g_seatGrip[1] = SeatGrip{};
            g_seatSlotN = g_seatBodyN = 0;
            s_w = s_off = s_usual = s_busy = s_wob[0] = s_wob[1] = 0.0f;
            s_need = s_turn = s_ref = s_lines = s_bad = s_stops = 0;
            s_slow = s_pause = 0;
            const uint64_t key = WModelKey(veh);
            for (const SeatBike& b : kSeatBikes) { if (ModelKeyFromName(b.name) == key) { s_ours = true; s_kind = &b; } }
            if (!s_ours) {
                static std::string s_name;
                static SeatBike s_scooter{};
                std::string donor;
                const std::string name = AddOnCarName(key, &donor);
                const int body = donor == "sanchez" ? 0 : donor == "alvinov1" ? 1 : donor == "nimbe" ? 2 : donor == "blazer4" ? 3 : -1;
                if (!name.empty() && body >= 0) {
                    static const float kLow[4] = { kSeatBikes[0].low, kSeatRaceLow, 0.57f, 0.48f }, kHigh[4] = { kSeatBikes[0].high, kSeatRaceHigh, 0.72f, 0.67f };
                    s_name = name;
                    s_scooter = SeatBike{ s_name.c_str(), kLow[body], kHigh[body], body == 1, body };
                    s_kind = &s_scooter;
                    s_ours = true;
                }
            }
            if (s_ours) {
                for (int i = 0; i < kSeatN; ++i) {
                    g_seatTag[i] = SeatTag(kSeatBones[i].name);
                    g_seatIdx[i] = i == 0 ? 0 : PED::GET_PED_BONE_INDEX(ped, g_seatTag[i]);
                    g_seatHas[i] = g_seatIdx[i] >= 0;
                    int u = kSeatBones[i].up;
                    while (u > 0 && !g_seatHas[u]) { u = kSeatBones[u].up; }
                    g_seatUp[i] = ValMax(0, u);
                    if (i > 0 && g_seatHas[i]) { ++s_need; }
                }
                char m[600] = {};
                sprintf_s(m, sizeof(m), "TDBBike sit down: build 20, on, waiting for a flat ride to learn %d bones", s_need);
                SeatSay(m);
                if (!g_seatHas[1] || !g_seatHas[2] || !g_seatHas[6]) { s_broken = true; logLine("TDBBike sit down: this body has other bones"); return; }
            }
        }
        if (!s_ours) { return; }
        if (now < s_pause) { SeatHush(); return; }

        // Known already? Then she is ready about a second after getting on. Asked twice, as her hair can load late.
        if (!s_ready && s_tries < 2) {
            if (now - s_mount < 1000u * (s_tries + 1)) { return; }
            ++s_tries;
            if (!SeatHook(ped) || !SeatFindSlots(ped)) { g_seatSlotN = g_seatBodyN = 0; }
            else {
                g_seatBars = SeatBars{};
                s_noBars = !SeatFindBars(veh);
                if (!g_seatForget && SeatLoad(SeatKey(s_kind->race ? (std::string(s_kind->name) + " 2").c_str() : s_kind->name, s_skin), s_sat, s_wob, s_kind->body != 2 && s_kind->body != 3)) {
                    s_loaded = true;
                    s_tries = 2;
                    s_warm = 10;
                    s_check = 3;
                    logLine("TDBBike sit down: build 20, ready, she is known on this bike");
                }
            }
            if (s_tries == 2 && !s_loaded) { ShowNotification(s_kind->race ? "Bike Tricks: Ride Flat For A Second" : "Sit Down: New Look, Ride Flat For A Second", kAccentOn); }
            return;
        }
        if (s_warm > 0) {
            SeatSend(0.0f, true);                                     // a few frames of only writing the game's pose down, to start from
            if (--s_warm == 0) { SeatHush(); s_ready = true; }
            return;
        }
        const Vector3 fwd = ENTITY::GET_ENTITY_FORWARD_VECTOR(veh);
        const float pitch = std::asin(ValMax(-1.0f, ValMin(1.0f, fwd.z)));
        if (!g_seatActive) { s_usual += (frame - s_usual) * (s_usual > 0.0f ? 0.03f : 1.0f); }

        // Looks are rationed to a millisecond or so a frame, however long the game takes over one
        const auto look = [&](int i, SeatLook& l) {
            const double t = SeatMs();
            const bool ok = SeatLookAt(ped, veh, i, l);
            const double ms = SeatMs() - t;
            s_lookMs += (ms - s_lookMs) * 0.1;
            s_credit -= ms;
            return ok;
            };
        s_credit = ValMin(1.0, s_credit + 1.0);

        g_step = "ready, jumps";
        // Jumps: tricks, and whips
        bool jump = false;
        if (s_ready) {
            jump = SeatJumpPick(g_airTime.air, g_airTime.left, dt);
            jump = jump || std::fabs(g_whip) > 0.01f;
        }

        g_step = "learning";
        // How she sits: riding flat and straight with the stick let go for half a second
        if (std::fabs(pitch) < 0.05f && !g_seatActive && !jump) {
            VhPad pad{};
            static ULONGLONG s_wait = 0;
            const bool still = !getPadState(&pad) || (std::abs(static_cast<int>(pad.thumbLX)) < 9000 && std::abs(static_cast<int>(pad.thumbLY)) < 9000);
            if (!still || ENTITY::IS_ENTITY_IN_AIR(veh) || std::fabs(ENTITY::GET_ENTITY_ROTATION(veh, 2).y) > 6.0f || ENTITY::GET_ENTITY_SPEED(veh) < 4.0f) {
                s_flat = 0;
                SeatHush();
                if (!s_ready && ENTITY::GET_ENTITY_SPEED(veh) > 4.0f && now >= s_wait) {
                    s_wait = now + 5000;
                    char m[600] = {};
                    sprintf_s(m, sizeof(m), "TDBBike sit down: still learning, %d of %d bones, waiting because of %s", s_sat.n, s_need, !still ? "the left stick" : ENTITY::IS_ENTITY_IN_AIR(veh) ? "being in the air" : "leaning");
                    SeatSay(m);
                }
                return;
            }
            if (s_flat == 0) { s_flat = now; }
            if (now - s_flat < 500 || s_credit <= 0.0) { return; }
            if (!s_ready) {
                if (g_seatSlotN == 0) {
                    if (!SeatHook(ped) || !SeatFindSlots(ped)) { s_broken = true; logLine("TDBBike sit down: her bones were not found"); ShowNotification("Sit Down: Can't Work On This Game", kAccentOff); return; }
                }
                SeatSend(0.0f, true);                                     // only writes the game's pose down
                SeatWriteDown();
                SeatFindTwins();
                // all of her in one frame, against the frames before it: the same for 20 frames means she sits still
                static Pose s_seen{};
                s_seen = Pose{};
                bool whole = true;
                float moved = 0.0f;
                for (int i = 1; i < kSeatN && whole; ++i) {
                    if (!g_seatHas[i]) { continue; }
                    SeatLook l{};
                    whole = look(i, l);
                    s_seen.rel[i] = l.rel;
                    s_seen.got[i] = true;
                    ++s_seen.n;
                    if (i < 3) { s_seen.at[i][0] = l.at[0]; s_seen.at[i][1] = l.at[1]; }
                    if (s_sat.got[i]) { moved = ValMax(moved, SeatAngle(s_sat.rel[i], l.rel)); if (i < 3) { moved = ValMax(moved, SeatFar(s_sat.at[i][0], l.at[0]) * 4.0f); } }
                }
                static ULONGLONG s_tell = 0;
                if (!whole) {
                    if (++s_bad > 200) { s_broken = true; SeatOff(); logLine("TDBBike sit down: the game gave no places for her bones"); ShowNotification("Sit Down: Can't Read Her Pose", kAccentOff); }
                    return;
                }
                const float high = s_seen.at[1][0].z;
                // a bigger body sits higher: the longer the ride is flat and the hips stay out of reach, the more of that is taken for sitting
                static float s_highFor = 0.0f, s_highWas = 0.0f;
                static ULONGLONG s_highOf = 0;
                if (s_highOf != s_mount) { s_highOf = s_mount; s_highFor = 0.0f; }
                if (std::fabs(high - s_highWas) > 0.04f) { s_highFor = 0.0f; }
                s_highWas = high;
                const float more = s_highFor > 4.0f ? 0.13f : s_highFor > 1.5f ? 0.07f : 0.0f;
                const bool up = high < s_kind->low - more || high > s_kind->high + more;
                if (high < s_kind->low || high > s_kind->high) { s_highFor += dt; }
                if (s_since == 0) { s_since = now; }
                const bool late = now - s_since > 3000;            // she never quite stops moving: good enough after 3 seconds
                // how the hands sit on the bars, as the game puts them there
                bool oneHand = false;
                {
                    SeatM bt[3], E{};
                    Vector3 bp[3] = {};
                    bool have[3] = {};
                    const bool anew = s_shot == 0 || up || s_sat.n < s_need;
                    if (g_seatBars.skeleton == 0 && !s_noBars) { s_noBars = !SeatFindBars(veh); }
                    if (SeatReadBars(bt, bp, have)) {
                        const Vector3 o = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(veh, MakeVec(0.0f, 0.0f, 0.0f));
                        for (int k = 0; k < 3; ++k) {
                            const Vector3 q = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(veh, MakeVec(k == 0 ? 1.0f : 0.0f, k == 1 ? 1.0f : 0.0f, k == 2 ? 1.0f : 0.0f));
                            E.m[0][k] = q.x - o.x;
                            E.m[1][k] = q.y - o.y;
                            E.m[2][k] = q.z - o.z;
                        }
                        Vector3 hands[2] = {};
                        for (int side = 0; side < 2; ++side) {
                            SeatM hr{};
                            Vector3 hp{};
                            float hs = 1.0f;
                            if (!SeatAsk(ped, side ? 16 : 12, hr, hp, hs)) { continue; }
                            hr = SeatMul(SeatT(E), hr);
                            hp = SeatTurn(SeatT(E), MakeVec(hp.x - o.x, hp.y - o.y, hp.z - o.z));
                            hands[side] = hp;
                            for (int k = 0; k < 3; ++k) {
                                SeatGrip& g = g_seatGrip[side];
                                if (!have[k]) { g.have[k] = false; continue; }
                                const SeatM t = SeatMul(SeatT(bt[k]), hr);
                                const Vector3 a = SeatTurn(SeatT(bt[k]), MakeVec(hp.x - bp[k].x, hp.y - bp[k].y, hp.z - bp[k].z));
                                g.turn[k] = anew || !g.have[k] ? t : SeatMul(g.turn[k], SeatPart(SeatMul(SeatT(g.turn[k]), t), 0.2f));
                                g.at[k] = anew || !g.have[k] ? a : SeatMix(g.at[k], a, 0.2f);
                                g.have[k] = true;
                                g_seatBars.start[k] = bt[k];
                            }
                        }
                        // she rides along with one hand off the bars at times: that is no way to learn where they go
                        oneHand = std::fabs(hands[0].x + hands[1].x) + std::fabs(hands[0].y - hands[1].y) + std::fabs(hands[0].z - hands[1].z) > 0.13f;
                        // a moped or a quad may just have her sit like that: taken for good after a while
                        static float s_oneFor = 0.0f;
                        static ULONGLONG s_oneOf = 0;
                        if (s_oneOf != s_mount) { s_oneOf = s_mount; s_oneFor = 0.0f; }
                        if (oneHand && (s_kind->body == 2 || s_kind->body == 3)) { s_oneFor += dt; oneHand = s_oneFor < 15.0f; }
                    }
                }
                if (up || oneHand || s_sat.n < s_need || (moved > 0.17f && !late)) {
                    if (s_sat.n >= s_need) { ++s_again; }
                    s_sat = s_seen;
                    s_shot = 0;
                    for (int k = 0; k < g_seatSlotN; ++k) { SeatSlot& s = g_seatSlot[k]; s.n = 0; for (float& v : s.q) { v = 0.0f; } for (float& v : s.p) { v = 0.0f; } }
                    if (oneHand && !up && now >= s_tell) {
                        s_tell = now + 6000;
                        s_since = 0;
                        SeatSay("TDBBike sit down: waiting for both her hands on the bars");
                        ShowNotification(s_kind->race ? "Bike Tricks: Give It Some Gas, Both Hands On" : "Sit Down: Give It Some Gas, Both Hands On", kAccentOn);
                    }
                    if (up && now >= s_tell) {
                        s_tell = now + 3000;
                        s_since = 0;
                        char m[600] = {};
                        sprintf_s(m, sizeof(m), "TDBBike sit down: waiting for the rider to sit, the hips are %.2f up, wanted %.2f to %.2f", high, s_kind->low - more, s_kind->high + more);
                        logLine(m);
                    }
                    return;
                }
                for (int i = 1; i < 3; ++i) { for (int k = 0; k < 2; ++k) { s_sat.at[i][k] = SeatMix(s_sat.at[i][k], s_seen.at[i][k], 0.1f); } }
                if (++s_shot >= 20) {
                    s_shot = 0;
                    for (int i = 1; i < kSeatN; ++i) { s_sat.rel[i] = s_seen.rel[i]; }
                    // every bone's own turn against its parent, out of those frames
                    int gone = 0, fixed = 0, straight = 0;
                    float most = 0.0f;
                    const bool whole2 = SeatReadDone(ped);
                    for (int k = 0; k < g_seatSlotN; ++k) {
                        SeatSlot& s = g_seatSlot[k];
                        s.gone = s.n < 10;
                        if (s.gone) { if (k < g_seatBodyN) { ++gone; } else if (s.held) { char m[600] = {}; sprintf_s(m, sizeof(m), "TDBBike sit down: %s is not in the pose pass", s.name); SeatSay(m); } continue; }
                        const float len = std::sqrt(s.q[0] * s.q[0] + s.q[1] * s.q[1] + s.q[2] * s.q[2] + s.q[3] * s.q[3]);
                        for (float& v : s.q) { v /= ValMax(1e-6f, len); }
                        for (float& v : s.p) { v /= s.n; }
                        s.turn = SeatOfQuat(s.q);
                        // the finished pose counts: the game bends her further after the step we hold her at (hands to the bars)
                        SeatM dr{};
                        float dp[3] = {};
                        if (!s.face && whole2 && SeatDoneLocal(s.index, s.up, dr, dp)) {
                            const float d = SeatAngle(s.turn, dr);
                            if (k < g_seatBodyN) { most = ValMax(most, d); ++straight; if (d > 0.07f) { ++fixed; } }
                            s.turn = dr;
                            for (int a = 0; a < 3; ++a) { s.p[a] = dp[a]; }
                        }
                        else if (s.bone >= 3 && g_seatIdx[g_seatUp[s.bone]] == s.up) { s.turn = s_sat.rel[s.bone]; }
                    }
                    const int hips = SeatSlotOf(1), spine = SeatSlotOf(2);
                    static int s_hangs = 0;
                    const bool hangs = hips < 0 || spine < 0 || g_seatSlot[hips].gone || g_seatSlot[spine].gone || g_seatSlot[hips].up != 0;
                    if (!hangs) { s_hangs = 0; }
                    else if (++s_hangs < 6) { logLine("TDBBike sit down: the hips are not there yet, trying again"); SeatOff(); s_bike = Entity{}; return; }
                    if (hangs) { s_hangs = 0; s_broken = true; SeatOff(); logLine("TDBBike sit down: her hips hang from something else"); ShowNotification("Sit Down: Can't Work On This Game", kAccentOff); return; }
                    SeatHeadLook(ped, true);
                    SeatFace(ped, true, false);
                    SeatHush();
                    s_ready = true;
                    s_check = 0;
                    char m[600] = {};
                    sprintf_s(m, sizeof(m), "TDBBike sit down: holding %d bones and %d on her head, %d not in the pose pass, root %s, spine hangs from %d, %d bent afterwards (most %.0f degrees), hips at %.2f %.2f %.2f, %.2f ms a look", g_seatBodyN - gone, g_seatSlotN - g_seatBodyN - g_seatFace, gone,
                        SeatSlotOf(0) >= 0 && !g_seatSlot[SeatSlotOf(0)].gone ? "too" : "not", g_seatSlot[spine].up, fixed, most * 57.29578f, s_sat.at[1][0].x, s_sat.at[1][0].y, s_sat.at[1][0].z, s_lookMs);
                    SeatSay(m);
                    sprintf_s(m, sizeof(m), "TDBBike sit down: %d face pieces, she moved %d times while learning, %d bones taken from the finished pose", g_seatFace, s_again, straight);
                    SeatSay(m);
                    for (int k = g_seatBodyN; k < g_seatSlotN; ++k) {
                        const SeatSlot& s = g_seatSlot[k];
                        if (!s.face) { continue; }
                        sprintf_s(m, sizeof(m), "TDBBike sit down: %s %s, given %.3f %.3f %.3f, on the head at %.3f %.3f %.3f", s.name, s.gone ? "is not in the pose pass" : "can be held", s.p[0], s.p[1], s.p[2], s.at.x, s.at.y, s.at.z);
                        SeatSay(m);
                    }
                    sprintf_s(m, sizeof(m), "TDBBike sit down: bars are bones %d %d %d, hands on them at %.2f %.2f %.2f and %.2f %.2f %.2f", g_seatBars.index[0], g_seatBars.index[1], g_seatBars.index[2],
                        g_seatGrip[0].at[0].x, g_seatGrip[0].at[0].y, g_seatGrip[0].at[0].z, g_seatGrip[1].at[0].x, g_seatGrip[1].at[0].y, g_seatGrip[1].at[0].z);
                    SeatSay(m);
                    g_seatForget = false;
                    sprintf_s(m, sizeof(m), "TDBBike sit down: learnt on %s: hips %.3f up (wanted %.2f to %.2f), %.3f up and %.3f ahead on the bike as a whole, bars %s", s_kind->name, s_sat.at[1][0].z, s_kind->low, s_kind->high,
                        s_sat.at[1][1].z, s_sat.at[1][1].y, g_seatBars.skeleton != 0 ? "found" : "not found");
                    logLine(m);
                    logLine(SeatSave(SeatKey(s_kind->race ? (std::string(s_kind->name) + " 2").c_str() : s_kind->name, s_skin), s_sat, s_wob) ? "TDBBike sit down: build 20, learnt and saved" : "TDBBike sit down: build 20, learnt, but it could not be saved");
                    ShowNotification(s_kind->race ? "Bike Tricks: Ready, Wheelie And Tap B" : "Sit Down: Learnt, Wheelie Away", kAccentOn);
                }
                return;
            }
            // learnt: only how steady each way of placing her is gets looked at
            if (now < s_next) { return; }
            s_next = now + 150;
            s_turn = s_turn % 2 + 1;
            const int i = s_turn;
            SeatLook l{};
            if (!look(i, l) || l.at[0].z < s_kind->low - 0.13f || l.at[0].z > s_kind->high + 0.13f) { return; }
            for (int k = 0; k < 2; ++k) {
                if (i == 1) { const float d = SeatFar(l.at[k], s_sat.at[1][k]); s_wob[k] += (d * d - s_wob[k]) * 0.05f; }
            }
            return;
        }
        s_flat = 0;
        if (!s_ready) { SeatHush(); return; }

        g_step = "taking hold";
        // From about 9 degrees it comes in, all of it by 20. In the air she can stand.
        const bool out = ENTITY::IS_ENTITY_IN_AIR(veh) || std::fabs(ENTITY::GET_ENTITY_ROTATION(veh, 2).y) > 60.0f;
        const float x = ValMax(0.0f, ValMin(1.0f, (pitch - 0.16f) / 0.19f)), want = jump ? 1.0f : out ? 0.0f : x * x * (3.0f - 2.0f * x);
        // How far down she is goes by time and not by the angle, or she would bob with the bike
        static float s_ramp = 0.0f, s_back = 0.0f;
        static bool s_low = false;
        static int s_wait2 = 0;
        static ULONGLONG s_waitAt = 0;
        if (s_w <= 0.0f && s_back <= 0.0f) { s_ramp = 0.0f; }
        // The game has its own landing for when the front comes down, so she is given back before it touches: as soon as it is
        // dropping and less than a fifth of a second away. If it is caught after all she is taken again
        static float s_pitchWas = 0.0f, s_drop = 0.0f;
        static bool s_landing = false;
        s_drop += (ValMax(-4.0f, ValMin(4.0f, (pitch - s_pitchWas) / ValMax(dt, 0.004f))) - s_drop) * ValMin(1.0f, dt / 0.05f);
        s_pitchWas = pitch;
        if (s_drop < -0.55f && pitch < -s_drop * 0.20f) { s_landing = true; }
        else if (s_drop > -0.15f && pitch > 0.20f) { s_landing = false; }
        else if (s_drop > 0.30f && pitch > 0.17f) { s_landing = false; }
        if (pitch < 0.05f) { s_landing = false; }
        s_low = !out && !s_landing && pitch > (s_low ? 0.10f : 0.17f);
        // On a superbike only the tricks are ours: the game has her until one starts, and again when it is over
        const bool race = s_kind->race;
        if (race) { SeatTrickPick(s_low && !jump, dt); }
        // Letting go is one short move, from however she is to whatever the game does with her, with no pose of ours in between.
        // Once begun it is finished
        static bool s_giving = false;
        if (!g_seatActive) { s_giving = false; }
        const bool wanted = jump || (s_low && (!race || SeatTricking()));
        if (g_seatActive && !wanted && !s_giving) { s_giving = true; s_wait2 = 0; }
        const bool hold = wanted && !s_giving;
        const float rate = (hold ? 1.0f : -1.0f) / (jump || s_landing || pitch < 0.10f ? 0.18f : 0.30f);
        const auto ease = [](float v) { v = ValMax(0.0f, ValMin(1.0f, v)); return v * v * (3.0f - 2.0f * v); };
        if (!g_seatActive && !hold) { if (!race) { SeatTrickPick(false, 1.0f); } SeatOff(); s_w = s_ramp = s_back = 0.0f; return; }

        // The hips hang from the body's root, so they are put on the seat from wherever the root is now. Every other bone keeps
        // the turn it had against its parent when she sat. Nothing of the game's own wheelie pose is left to shake her.
        const double t0 = SeatMs();
        SeatLook l{};
        if (!look(1, l)) { return; }
        if (!g_seatActive) {
            s_ref = s_wob[1] < s_wob[0] * 0.8f ? 1 : 0;             // whichever way of placing the bike has held her steadiest on the seat
            s_far = now;
            s_calm = 0;
            s_root = l.root;
            s_from = l.from[s_ref];
            s_size = l.size;
            s_head = 0.0f;
            // First a frame or two of only writing down how the game has her
            if (s_wait2 == 0 || now - s_waitAt > 200) { s_wait2 = 0; SeatFindWatch(ped); SeatSend(0.0f, true); SeatWasMark(); }
            s_waitAt = now;
            const int hips = SeatSlotOf(1);
            if (++s_wait2 < 2 || (hips >= 0 && g_seatTable->hits[hips] == g_seatWas[hips].hits && s_wait2 < 6)) { return; }
            SeatWasRead(s_root, s_from, s_size);
            s_wait2 = 0;
            s_ramp = 0.0f;
            s_back = 1.0f;
            for (int k = g_seatBodyN; k < g_seatSlotN; ++k) { g_seatSlot[k].sentW = 0.0f; }
        }
        if (hold) { s_ramp = ValMax(0.0f, ValMin(1.0f, s_ramp + rate * dt)); }
        s_w = ease(s_ramp);
        s_calm = s_w > 0.98f ? s_calm + 1 : 0;
        if (g_seatActive) { SeatFixWatch(ped); }
        if (s_check < (kSeatDebug ? 6 : 3) && s_calm >= 20 && s_calm % 12 == 0) {
            if (s_check % 3 == 0) { for (int k = g_seatBodyN; k < g_seatSlotN; ++k) { g_seatSlot[k].off = 9.0f; } }
            if (SeatHeadLook(ped, false) && ++s_check % 3 == 0) {
                int lines = 0;
                bool more = false;
                for (int k = g_seatBodyN; k < g_seatSlotN; ++k) {
                    SeatSlot& s = g_seatSlot[k];
                    if (s.face || !(s.off > 0.035f)) { continue; }
                    const bool loose = SeatLoose(s.name), was = s.held;
                    if (!loose && !s.gone && !s.held) { s.held = more = true; if (g_seatFile.n == g_seatSlotN) { g_seatFile.slot[k].held = 1; } }
                    if (++lines > 24) { continue; }
                    char m[600] = {};
                    sprintf_s(m, sizeof(m), "TDBBike sit down: %s %s is %.0f cm off her head (bone %d, under %d)%s", s_check == 3 ? "found" : "still", s.name, s.off * 100.0f, s.index, s.up,
                        loose ? ", left loose" : s.gone ? ", not in the pose pass" : was ? ", held already" : ", held from now on");
                    SeatSay(m);
                }
                char m[600] = {};
                sprintf_s(m, sizeof(m), "TDBBike sit down: %s look at her head, %d of %d bones off", s_check == 3 ? "first" : "second", lines, g_seatSlotN - g_seatBodyN);
                SeatSay(m);
                if (more && g_seatFile.n == g_seatSlotN) { SeatStore(); }
                if (kSeatDebug) {
                    SeatTellOthers();
                    {
                        int skeletons = 0;
                        for (int k = 0; k < 8; ++k) { if (g_seatTable->skeleton[k]) { ++skeletons; } }
                        sprintf_s(m, sizeof(m), "TDBBike sit down: second way: used %u times, %u with a head, %u hers on %d skeletons, %u bones held, %u could not be", g_seatTable->calls, g_seatTable->heads, g_seatTable->hers, skeletons, g_seatTable->put, g_seatTable->none);
                        SeatSay(m);
                        sprintf_s(m, sizeof(m), "TDBBike sit down: early look-ups: %u answered with her sitting, %u had nothing to change", g_seatTable->fed, g_seatTable->missed);
                        SeatSay(m);
                    }
                    if (SeatReadDone(ped)) {
                        int bent = 0, worst = -1;
                        float most = 0.0f;
                        for (int k = 0; k < g_seatBodyN; ++k) {
                            const SeatSlot& s = g_seatSlot[k];
                            SeatM dr{};
                            float dp[3] = {};
                            if (s.gone || s.bone == 8 || (s.bone >= 10 && s.bone <= 16 && s.bone != 13) || !SeatDoneLocal(s.index, s.up, dr, dp)) { continue; }
                            const float d = SeatAngle(s.turn, dr);
                            if (d > 0.07f) { ++bent; }
                            if (d > most) { most = d; worst = k; }
                        }
                        sprintf_s(m, sizeof(m), "TDBBike sit down: %d of her bones end up bent away from how we hold them, most is bone %d by %.0f degrees", bent, worst < 0 ? -1 : g_seatSlot[worst].index, most * 57.29578f);
                        SeatSay(m);
                    }
                    if (s_check == 3) {
                        int by[10] = {}, off[10] = {}, told = 0;
                        for (const SeatBit& t : g_seatBits) {
                            const float d = std::sqrt(t.at.x * t.at.x + t.at.y * t.at.y + t.at.z * t.at.z);
                            if (d > 0.5f || t.part > 9) { continue; }
                            ++by[t.part];
                            if (t.off < 0.03f) { continue; }
                            ++off[t.part];
                            if (++told > 30) { continue; }
                            sprintf_s(m, sizeof(m), "TDBBike sit down: piece %d %s (bone %d) %.0f cm off, sat %.2f m from her head", t.part, t.name, t.index, t.off * 100.0f, d);
                            SeatSay(m);
                        }
                        for (int k = 1; k < 10; ++k) { if (by[k]) { sprintf_s(m, sizeof(m), "TDBBike sit down: piece %d has %d bones by her head, %d off", k, by[k], off[k]); SeatSay(m); } }
                    }
                }
            }
        }
        g_step = "looked";
        const float follow = s_calm > 12 ? 0.25f : 0.7f;            // once she is down the root is held as well, and hardly moves
        s_root = SeatMul(s_root, SeatPart(SeatMul(SeatT(s_root), l.root), follow));
        s_from = SeatMix(s_from, l.from[s_ref], follow);
        s_head += (ValMin(0.6f, ValMax(0.0f, pitch)) - s_head) * ValMin(1.0f, dt / 0.15f);
        s_off = SeatFar(l.at[s_ref], s_sat.at[1][s_ref]);
        const Vector3 at = l.at[s_ref];
        s_shake += (SeatFar(at, MakeVec(2.0f * s_l1.x - s_l2.x, 2.0f * s_l1.y - s_l2.y, 2.0f * s_l1.z - s_l2.z)) - s_shake) * 0.1f;
        s_l2 = s_l1;
        s_l1 = at;
        const SeatM rootT = SeatT(s_root);
        // Tricks, only while she is held properly
        if (!race) { SeatTrickPick(!jump && s_low && want > 0.9f && s_ramp > 0.85f, dt); }
        static float s_trickTime = 0.0f, s_inWas[kTrickCount] = {}, s_whipWas = 0.0f;
        s_trickTime = SeatTricking() ? s_trickTime + dt : 0.0f;
        g_step = "twins";
        SeatFindTwins();
        SeatFace(ped, false, s_ramp >= 1.0f && !SeatTricking());
        g_step = "bars";
        // where the bars are turned to
        SeatM bt[3];
        Vector3 bp[3] = {};
        bool have[3] = {};
        const bool bars = SeatReadBars(bt, bp, have);
        if (bars) {
            for (int k = 0; k < 3; ++k) { if (have[k]) { g_seatBars.most[k] = ValMax(g_seatBars.most[k], SeatAngle(g_seatBars.start[k], bt[k])); } }
            for (int k = 0; k < 3; ++k) { if (have[k] && (!have[s_bar] || g_seatBars.most[k] > g_seatBars.most[s_bar] + 0.03f)) { s_bar = k; } }
            if (have[s_bar]) { s_steer = SeatAngle(g_seatBars.start[s_bar], bt[s_bar]); }
        }
        g_step = "places on the bike";
        const Vector3& barA = s_sat.at[2][s_ref], & barC = s_sat.at[2][1], off = MakeVec(barA.x - barC.x, barA.y - barC.y, barA.z - barC.z);     // the bars are given from the bike as a whole
        g_seatFit.on = false;
        g_seatFit.lift = 0.0f;
        g_seatFit.body = s_kind->body;
        if (s_kind->body > 0) {
            // where this bike has things, as she was learnt on it
            const Pose3 flat{ s_sat.rel[1], s_sat.at[1][s_ref] };
            int n = 0;
            Vector3 feet{}, hands{};
            for (int d = 0; d < 2; ++d) {
                const int k = SeatSlotOf(d ? 22 : 19);
                SeatM r{};
                Vector3 p{};
                if (k < 0 || g_seatSlot[k].gone || !SeatHeldAt(k, flat, s_size, r, p, 1) || !bars || !have[s_bar] || !g_seatGrip[d].have[s_bar]) { continue; }
                const Vector3 h = SeatTurn(bt[s_bar], g_seatGrip[d].at[s_bar]);
                feet = MakeVec(feet.x + std::fabs(p.x - off.x) * 0.5f, feet.y + (p.y - off.y) * 0.5f, feet.z + (p.z - off.z) * 0.5f);
                hands = MakeVec(hands.x + std::fabs(bp[s_bar].x + h.x) * 0.5f, hands.y + (bp[s_bar].y + h.y) * 0.5f, hands.z + (bp[s_bar].z + h.z) * 0.5f);
                ++n;
            }
            if (n == 2) { g_seatFit.hip = MakeVec(0.0f, s_sat.at[1][s_ref].y - off.y, s_sat.at[1][s_ref].z - off.z); g_seatFit.peg = feet; g_seatFit.hand = hands; g_seatFit.on = true; }
            // how high the hips were on the bikes the tricks were made on: the Alvino, the Nimbe and the Street Blazer
            static const float kMadeAt[5] = { 0.568f, 0.443f, 0.623f, 0.503f, 0.568f };
            g_seatFit.lift = s_kind->moved && s_kind->body < 4 && g_seatFit.on ? ValMax(-0.16f, ValMin(0.16f, g_seatFit.hip.z - kMadeAt[s_kind->body])) : 0.0f;
            const int neck = SeatSlotOf(7);
            SeatM nr{};
            Vector3 np{};
            g_seatFit.up = 0.0f;
            if (neck >= 0 && !g_seatSlot[neck].gone && SeatHeldAt(neck, Pose3{ s_sat.rel[2], barA }, s_size, nr, np, 2)) {
                const Vector3& hip = s_sat.at[1][s_ref];
                const float back = std::atan2(np.y - hip.y, np.z - hip.z);
                g_seatFit.up = race ? ValMax(-0.6f, ValMin(0.8f, 0.893f - back)) : ValMax(-0.4f, ValMin(0.9f, back));
            }
        }
        const bool giving = !hold;
        if (giving) {
            s_back -= dt / 0.13f;
            if (s_back <= 0.0f) { if (!race) { SeatTrickPick(false, 1.0f); } SeatOff(); s_w = s_ramp = s_back = 0.0f; return; }
        }
        else if (hold) { s_back = 1.0f; }
        static SeatM s_keepTurn[kSeatSlots];
        static Vector3 s_keepAt[kSeatSlots];
        for (int k = 0; k < g_seatSlotN; ++k) { s_keepTurn[k] = g_seatSlot[k].turn; s_keepAt[k] = MakeVec(g_seatSlot[k].p[0], g_seatSlot[k].p[1], g_seatSlot[k].p[2]); }
        g_step = "arms and legs";
        // A bigger rider needs more room between the bars and the body: longer arms from the same spot on the seat only fold up. So
        // the arms and legs are measured, whoever it is, and someone bigger than Lucia sits back until the arms are nearly out.
        static float s_big = 0.0f, s_room = 0.0f;
        if (!g_seatActive && !race) {
            const auto bone = [&](int b) { const int k = SeatSlotOf(b); return k < 0 || g_seatSlot[k].gone ? 0.0f : std::sqrt(s_keepAt[k].x * s_keepAt[k].x + s_keepAt[k].y * s_keepAt[k].y + s_keepAt[k].z * s_keepAt[k].z) * s_size; };
            const float arm = (bone(11) + bone(12) + bone(15) + bone(16)) * 0.5f, leg = (bone(18) + bone(19) + bone(21) + bone(22)) * 0.5f;
            const bool whole = bone(11) > 0.0f && bone(12) > 0.0f && bone(15) > 0.0f && bone(16) > 0.0f && bone(18) > 0.0f && bone(19) > 0.0f && bone(21) > 0.0f && bone(22) > 0.0f;
            s_big = whole ? ease((arm + leg - 1.378f) / 0.045f) : 0.0f;
            s_room = 0.0f;
            float out = 0.0f;
            if (s_big > 0.0f) {
                const SeatM back = SeatAxis(1.0f, 0.0f, 0.0f, 0.10f);
                const Vector3& a = s_sat.at[1][s_ref], & b = s_sat.at[2][s_ref], up = SeatTurn(back, MakeVec(b.x - a.x, b.y - a.y, b.z - a.z));
                const Pose3 spine{ SeatMul(back, s_sat.rel[2]), MakeVec(a.x + up.x, a.y - 0.195f + up.y, a.z + 0.012f + up.z) };
                float need = 0.0f;
                int sides = 0;
                for (int d = 0; d < 2; ++d) {
                    SeatM r{};
                    Vector3 S{};
                    const int k = SeatSlotOf(d ? 14 : 10);
                    if (!bars || !have[s_bar] || !g_seatGrip[d].have[s_bar] || k < 0 || !SeatHeldAt(k, spine, s_size, r, S, 2)) { continue; }
                    const Vector3 h = SeatTurn(bt[s_bar], g_seatGrip[d].at[s_bar]);
                    const Vector3 H = MakeVec(bp[s_bar].x + h.x + off.x, bp[s_bar].y + h.y + off.y, bp[s_bar].z + h.z + off.z);
                    out += SeatFar(S, H) / arm;
                    float e = 0.0f;
                    while (e < 0.11f && SeatFar(MakeVec(S.x, S.y - e, S.z), H) < 0.92f * arm) { e += 0.005f; }
                    need += e;
                    ++sides;
                }
                s_room = ValMax(0.04f, sides ? need / sides : 0.07f) * s_big;
                out = sides ? out / sides : 0.0f;
            }
            static float s_told = -1.0f;
            if (whole && std::fabs(arm + leg - s_told) > 0.004f) {
                s_told = arm + leg;
                char m[200] = {};
                sprintf_s(m, sizeof(m), "TDBBike sit down: arms %.3f, legs %.3f: %.0f%% of the way to a big rider, arms were %.0f%% out, sits %.0f cm further back", arm, leg, s_big * 100.0f, out * 100.0f, s_room * 100.0f);
                logLine(m);
            }
        }
        g_step = "style";
        // Her own way of sitting in a wheelie. How far in; her back's lean for the balance, forward when it goes too far up;
        // how far into a turn, -1 left to 1 right; and her head, which goes there first. All of them slow, as a body is
        static SeatFidget s_fid;
        static float s_sit[6] = {}, s_sitWas[6] = {};       // and the last: the stick forward (over 0: down over the bars) or back (hanging off them). Then how settled she is: at the balance point, with little going on
        static WheelieSit s_way{};
        if (!g_seatActive) { for (float& v : s_sit) { v = 0.0f; } s_way = kWheelieSit[g_wheelieSit]; }
        {
            const bool in = hold && !jump && !race && g_wheelieSit > 0;
            s_sit[0] = ValMax(0.0f, ValMin(1.0f, s_sit[0] + (in ? dt / 0.55f : -dt / 0.18f)));
            VhPad pad{};
            if (!getPadState(&pad) || (g_menuOpen && !g_menuLive)) { pad = VhPad{}; }
            const float roll = ENTITY::GET_ENTITY_ROTATION(veh, 2).y * 0.01745329f, lx = static_cast<float>(pad.thumbLX) / 32767.0f, stick = std::fabs(lx) < 0.15f ? 0.0f : lx;
            const float turnTo = ValMax(-1.0f, ValMin(1.0f, stick * 0.65f + roll * 1.6f));
            s_sit[1] += (ValMax(-0.17f, ValMin(0.05f, (pitch - 0.80f) * 0.55f)) * (1.0f - 0.75f * s_sit[5]) + ValMax(0.0f, ValMin(0.34f, (pitch - 1.12f) * 0.75f)) - s_sit[1]) * ValMin(1.0f, dt / 0.20f);
            s_sit[2] += (turnTo - s_sit[2]) * ValMin(1.0f, dt / 0.26f);
            s_sit[3] += (turnTo - s_sit[3]) * ValMin(1.0f, dt / 0.13f);
            // However high the front is: once it is up and no longer going anywhere fast she has it balanced, sits right back and
            // lets it run. Pulling it up, a hard drop or a yank wakes her up again
            static float s_rough = 1.0f;
            if (!g_seatActive || s_sit[0] <= 0.0f) { s_rough = 1.0f; }
            const float busy = std::fabs(s_fid.speed);
            s_rough += (busy - s_rough) * ValMin(1.0f, dt / (busy > s_rough ? 0.22f : 0.42f));
            const float settled = ease((0.95f - s_rough) / 0.45f);
            s_sit[5] += (settled - s_sit[5]) * ValMin(1.0f, dt / (settled > s_sit[5] ? 0.45f : 0.22f));
            const float ly = static_cast<float>(pad.thumbLY) / 32767.0f * (1.0f - 0.65f * s_sit[5]) * (pad.thumbLY < 0 ? 1.0f - ease((pitch - 0.95f) / 0.35f) : 1.0f);       // past the top there is nothing to pull up
            s_sit[4] += ((std::fabs(ly) < 0.18f ? 0.0f : ValMax(-1.0f, ValMin(1.0f, ly))) - s_sit[4]) * ValMin(1.0f, dt / (0.24f + 0.22f * s_sit[5]));
            // one style goes over into the next
            if (g_wheelieSit > 0) {
                const float part = ValMin(1.0f, dt / 0.25f);
                float* const at3 = &s_way.back;
                const float* const to3 = &kWheelieSit[g_wheelieSit].back;
                for (size_t k = 0; k < sizeof(WheelieSit) / sizeof(float); ++k) { at3[k] += (to3[k] - at3[k]) * part; }
            }
        }
        g_step = "fidget";
        const double clock = begin / 1000.0;
        const float much = g_wheelieSit > 0 ? (g_fidget == 0 ? 0.0f : g_fidget == 1 ? 0.55f : g_fidget == 2 ? 1.0f : 1.5f) : 0.0f;
        if (hold && !jump) { s_fid.Tick(clock, dt, pitch, much * (1.0f - 0.50f * s_sit[5])); }
        g_step = "pose";
        static float s_effort = 0.0f, s_effortWas = 0.0f;
        s_effortWas = s_effort;
        s_effort = s_fid.effort;
        float effort = s_effort;
        float sit[6] = { s_sit[0], s_sit[1], s_sit[2], s_sit[3], s_sit[4], s_sit[5] };
        const float reachBack = s_kind->body == 2 ? 0.55f : 1.0f;        // a scooter's seat is short
        Vector3 seat{};
        // Her whole pose with the tricks as far in as they are, and this much of it hers and not the game's
        const auto build = [&](float share, float time) {
            const float time2 = static_cast<float>(std::fmod(begin / 1000.0, 1000.0)) + (time - s_trickTime);
            const bool tricks = SeatTricking();
            Vector3 rise{};
            float lean = 0.0f, tilt = 0.0f;
            if (tricks) { SeatTrickBody(pitch, rise, lean, tilt); }
            // A trick that moves her body starts from how she sits on the flat, so the sit makes way for it
            float free_ = 1.0f;
            for (int k = kTrickFeetUp; k < kTrickCount; ++k) { free_ = ValMin(free_, 1.0f - ease(g_trickIn[k])); }
            const float st = ease(sit[0]) * free_ * reachBack;
            const float into = 1.28f * sit[2] * s_way.turn * st, inside = std::fabs(into);
            // moving about, and the work of it: pulling back on the bars when the front drops, over them when it comes up
            const double tick = clock + (time - s_trickTime);
            const float rest = ValMax(0.0f, ValMin(1.0f, sit[5]));
            const float fid = 0.80f * ValMin(1.3f, much) * st * (1.0f - 0.40f * rest), work = 0.85f * (effort > 0.0f ? ValMax(0.0f, effort - 0.28f) : ValMin(0.0f, effort + 0.28f) * ease((pitch - 0.38f) / 0.25f)) * st * (1.0f - 0.55f * rest);
            const SeatFidget& F = s_fid;
            const float heave = F.heave.Hump(tick) * fid, down = ValMax(0.0f, sit[4]) * st, off2 = ValMax(0.0f, -sit[4]) * st;
            const float even = sit[1];
            // and does not slide or get pushed so far up to the bars
            const float room = s_room * ValMin(1.0f, s_way.back / 0.145f), onward = F.slideY.At(tick) * fid + 0.045f * work + 0.040f * down, ahead2 = onward > 0.0f ? onward * (1.0f - 0.5f * s_big) : onward;
            rise = MakeVec(rise.x + s_way.side * st + 0.060f * into + F.slideX.At(tick) * fid, rise.y - (s_way.back + room + 0.050f * rest) * st + 0.025f * inside + ahead2 - 0.065f * off2, rise.z + (s_way.up + 0.005f * rest) * st + 0.024f * heave);
            lean += (even + s_way.lean + 0.010f * s_way.sway * std::sin(time2 * 1.7f)) * st + 0.09f * inside + F.lean.At(tick) * fid + 0.05f * heave + 0.13f * work + 0.26f * down - 0.23f * off2;
            tilt += (s_way.tilt + 0.012f * s_way.sway * std::sin(time2 * 1.1f)) * st + 0.21f * into + (F.tilt.At(tick) - 0.9f * F.slideX.At(tick)) * fid;
            const float looks = ease(g_trickIn[kTrickLook]), drags = ease(g_trickIn[kTrickGround]);
            const float twist = s_way.twist * st - 0.20f * into + F.twist.At(tick) * fid + 0.62f * looks + (g_seatFit.on && g_seatFit.body == 3 ? 0.55f * ease(g_trickIn[kTrickTail]) : 0.0f) + SeatDragWay(pitch, 2) * drags;       // the throttle shoulder ahead of the other, and both round into the turn
            const float look2 = -0.44f * ValMax(-1.2f, ValMin(1.2f, sit[3] * s_way.turn)) * st + F.look.At(tick) * fid + (1.18f + 0.10f * std::sin(time2 * 1.3f)) * looks + 1.05f * drags, nod = F.nod.At(tick) * fid + 0.10f * drags;      // her eyes go where the bike will
            // Her back is no plank: it curls and straightens, and her shoulders come after her hips. a: forward, b: to the right, c: round to the left
            const auto after = [&](const SeatGlide& g) { return (g.At(tick - 0.17) - g.At(tick)) * fid; };
            const auto alive = [&](float quick, float where) { return (0.6f * std::sin(time2 * quick + where) + 0.4f * std::sin(time2 * quick * 1.73f + where * 2.3f)) * fid; };
            const float curl = 0.32f * down - 0.18f * off2 + 0.10f * work + 0.05f * heave + 1.2f * after(F.lean) + 0.035f * alive(1.35f, 0.4f);
            const float bow = 1.2f * after(F.tilt) + 0.10f * into + 0.030f * alive(1.05f, 2.0f) - 0.32f * drags, round = 1.2f * after(F.twist) + 0.030f * alive(0.90f, 3.7f);
            const SeatM back = SeatMul(SeatAxis(0.0f, 1.0f, 0.0f, tilt), SeatAxis(1.0f, 0.0f, 0.0f, -lean)), chest = SeatMul(back, SeatAxis(0.0f, 0.0f, 1.0f, twist)), seatOn = SeatMul(back, SeatAxis(0.0f, 0.0f, 1.0f, twist * 0.3f));
            const Vector3& sat1 = s_sat.at[1][s_ref], & sat2 = s_sat.at[2][s_ref];
            Pose3 hipsAt{}, spineAt{};
            Vector3 pull{};
            const Vector3 apart = SeatTurn(back, MakeVec(sat2.x - sat1.x, sat2.y - sat1.y, sat2.z - sat1.z));
            // Her hands stay on the bars, wherever those are turned to
            const auto reach = [&](const Pose3& spine) {
                if (!bars || !have[s_bar]) { return; }
                for (int side = 0; side < 2; ++side) {
                    const SeatGrip& g = g_seatGrip[side];
                    if (!g.have[s_bar]) { continue; }
                    const Vector3 h = SeatTurn(bt[s_bar], g.at[s_bar]);
                    // taking hold again: the hand comes up and back off the bar a little, rolls over it and settles
                    const float loose = F.grip[side].Hump(tick) * ValMin(1.2f, fid), roll = loose * (side ? 0.34f : 0.26f);
                    const SeatM over = SeatAxis(1.0f, 0.0f, 0.0f, roll);
                    s_short[side] = SeatReach(side, spine, s_size, SeatMul(over, SeatMul(bt[s_bar], g.turn[s_bar])), MakeVec(bp[s_bar].x + h.x + off.x + (side ? -0.012f : 0.012f) * loose, bp[s_bar].y + h.y + off.y - 0.030f * loose, bp[s_bar].z + h.z + off.z + 0.034f * loose));
                }
                };
            if (drags > 0.0f) {
                // a long reach from the bars down to the road: her arms give a little
                for (int k = 0; k < g_seatSlotN; ++k) {
                    SeatSlot& s = g_seatSlot[k];
                    if (s.gone || (s.bone != 11 && s.bone != 12 && s.bone != 15 && s.bone != 16)) { continue; }
                    const float more = 1.0f + 0.10f * drags;
                    s.p[0] = s_keepAt[k].x * more;
                    s.p[1] = s_keepAt[k].y * more;
                    s.p[2] = s_keepAt[k].z * more;
                }
            }
            // Again where a hand falls short of the bars, each time that much nearer
            for (int go = 0; go < 4; ++go) {
                hipsAt = Pose3{ SeatMul(seatOn, s_sat.rel[1]), MakeVec(sat1.x + rise.x + pull.x, sat1.y + rise.y + pull.y, sat1.z + rise.z + pull.z) };
                spineAt = Pose3{ SeatMul(chest, s_sat.rel[2]), MakeVec(hipsAt.at.x + apart.x, hipsAt.at.y + apart.y, hipsAt.at.z + apart.z) };
                seat = hipsAt.at;
                for (int k = 0; k < g_seatSlotN; ++k) {
                    SeatSlot& s = g_seatSlot[k];
                    if (s.gone || (s.bone != 1 && s.bone != 2) || s.up != 0) { continue; }
                    const Vector3& to = s.bone == 1 ? hipsAt.at : spineAt.at;
                    const Vector3 m = SeatTurn(rootT, MakeVec(to.x - s_from.x, to.y - s_from.y, to.z - s_from.z));
                    const float far_ = tricks ? 1.3f : 0.6f;
                    const auto cap = [far_](float v) { return ValMax(-far_, ValMin(far_, v)); };
                    s.turn = SeatMul(rootT, s.bone == 1 ? hipsAt.turn : spineAt.turn);
                    s.p[0] = cap(m.x / s_size);
                    s.p[1] = cap(m.y / s_size);
                    s.p[2] = cap(m.z / s_size);
                }
                // the head stays level, up to about 35 degrees, and looks ahead when a trick has her back leaning
                const int head = SeatSlotOf(8);
                if (head >= 0 && !g_seatSlot[head].gone) {
                    SeatM sat = s_sat.rel[8];
                    for (int u = g_seatUp[8]; u > 0; u = g_seatUp[u]) { sat = SeatMul(s_sat.rel[u], sat); }
                    const SeatM kept = g_seatSlot[head].turn;
                    g_seatSlot[head].turn = SeatMul(kept, SeatMul(SeatT(sat), SeatMul(SeatMul(SeatMul(SeatAxis(0.0f, 0.0f, 1.0f, look2 - twist), SeatAxis(1.0f, 0.0f, 0.0f, ValMax(-1.05f, ValMin(0.9f, lean - s_head + nod + 0.35f * curl - 0.07f * work)))), SeatAxis(0.0f, 1.0f, 0.0f, -tilt * 0.6f * ValMin(1.0f, st * 4.0f) + 0.6f * F.cock.At(tick) * fid)), sat)));
                }
                if (st > 0.0f || drags > 0.0f) {
                    // turns one bone, and all that hangs from it, about the bike's directions
                    const auto bend = [&](int bone, float a, float b, float c) {
                        const int k = SeatSlotOf(bone);
                        if (k < 0 || g_seatSlot[k].gone) { return; }
                        SeatM sat = s_sat.rel[bone];
                        for (int u = g_seatUp[bone]; u > 0; u = g_seatUp[u]) { sat = SeatMul(s_sat.rel[u], sat); }
                        const SeatM turn = SeatMul(SeatAxis(0.0f, 0.0f, 1.0f, c), SeatMul(SeatAxis(0.0f, 1.0f, 0.0f, b), SeatAxis(1.0f, 0.0f, 0.0f, -a)));
                        g_seatSlot[k].turn = SeatMul(g_seatSlot[k].turn, SeatMul(SeatT(sat), SeatMul(turn, sat)));
                        };
                    static const float kShare[4] = { 0.18f, 0.24f, 0.30f, 0.28f };
                    for (int k = 0; k < 4; ++k) { bend(3 + k, curl * kShare[k], bow * kShare[k], round * kShare[k]); }
                    // the neck takes part of it back, so she still looks ahead, and has a life of its own
                    bend(7, -0.55f * curl - 0.05f * work + 0.030f * alive(1.9f, 1.1f), -0.5f * bow + 0.5f * F.cock.At(tick) * fid + 0.025f * alive(1.6f, 5.0f), -0.5f * round);
                    for (int d = 0; d < 2; ++d) {
                        const float up = F.shrug[d].At(tick) * fid + 0.10f * down + 0.07f * std::fabs(work) + 0.09f * F.grip[d].Hump(tick) * fid + 0.022f * alive(1.45f, 1.0f + 2.0f * d) + (d ? 0.32f : -0.48f) * drags, out = F.ahead[d].At(tick) * fid + 0.10f * down - 0.08f * off2 + (d ? 0.25f : -0.22f) * drags;
                        bend(d ? 13 : 9, 0.0f, d ? -up : up, d ? out : -out);
                    }
                }
                reach(spineAt);
                if (go > 2 || (st <= 0.0f && !tricks) || (s_short[0] < 0.003f && s_short[1] < 0.003f)) { break; }
                const auto holds = [&](int side) {
                    float on = 1.0f;
                    Vector3 none{};
                    for (int k = 1; k < kTrickCount; ++k) { if (g_trickIn[k] > 0.0f && SeatTrickAtDirt(k, side, pitch, time, none, none)) { on = ValMin(on, 1.0f - ease(g_trickIn[k])); } }
                    return on;
                    };
                for (int side = 0; side < 2; ++side) {
                    const int k = SeatSlotOf(side ? 14 : 10), e = SeatSlotOf(side ? 16 : 12);
                    SeatM r{};
                    Vector3 S{}, H{};
                    if (s_short[side] < 0.003f || k < 0 || e < 0 || !SeatHeldAt(k, spineAt, s_size, r, S, 2) || !SeatHeldAt(e, spineAt, s_size, r, H, 2)) { continue; }
                    const float n = ValMax(0.05f, SeatFar(S, H)), much = ValMin(0.12f, s_short[side] * 1.25f) * holds(side) / n;
                    pull = MakeVec(pull.x + (H.x - S.x) * much, pull.y + (H.y - S.y) * much, pull.z + (H.z - S.z) * much * 0.4f);
                }
                for (int k = 0; k < g_seatSlotN; ++k) { if (g_seatSlot[k].bone >= 3 && g_seatSlot[k].bone <= 16) { g_seatSlot[k].turn = s_keepTurn[k]; } }
            }
            seat = hipsAt.at;
            if (st > 0.0f || tricks) {
                // an elbow or a knee turned out, about the line from shoulder to hand or from hip to foot, which both stay put
                const auto swivel = [&](int limb, const Pose3& from, float turn) {
                    static const int kTop[4] = { 10, 14, 17, 20 };
                    const int top = SeatSlotOf(kTop[limb]), end = SeatSlotOf(kTop[limb] + 2), stop = limb < 2 ? 2 : 1;
                    SeatM tr{}, er{};
                    Vector3 T{}, E{};
                    if (top < 0 || end < 0 || g_seatSlot[top].gone || g_seatSlot[end].gone || !SeatHeldAt(top, from, s_size, tr, T, stop) || !SeatHeldAt(end, from, s_size, er, E, stop)) { return; }
                    const Vector3 d = MakeVec(E.x - T.x, E.y - T.y, E.z - T.z);
                    const float n = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
                    if (n < 0.05f) { return; }
                    g_seatSlot[top].turn = SeatMul(g_seatSlot[top].turn, SeatMul(SeatT(tr), SeatMul(SeatAxis(d.x / n, d.y / n, d.z / n, turn), tr)));
                    SeatReach(limb, from, s_size, er, E);
                    };
                for (int d = 0; d < 2; ++d) { swivel(d, spineAt, (d ? -1.0f : 1.0f) * (s_way.elbow * st + 0.34f * ValMax(0.0f, d ? -into : into) + 0.22f * std::fabs(work) + 0.25f * F.grip[d].Hump(tick) * fid + F.elbow[d].At(tick) * fid + 0.50f * down + 0.05f * alive(1.7f, 2.5f * d))); }
                // her feet stay on the pegs, where they were with her sat as on the flat
                const Pose3 flat{ s_sat.rel[1], sat1 };
                for (int d = 0; d < 2; ++d) {
                    const int k = SeatSlotOf(d ? 22 : 19);
                    SeatM r{};
                    Vector3 p{};
                    if (k >= 0 && !g_seatSlot[k].gone && SeatHeldAt(k, flat, s_size, r, p, 1)) {
                        const float step = F.foot[d].Hump(tick) * ValMin(1.2f, fid);          // a foot lifts and is put down again
                        SeatReach(2 + d, hipsAt, s_size, SeatMul(SeatAxis(1.0f, 0.0f, 0.0f, -0.22f * step), r), MakeVec(p.x + (d ? 0.012f : -0.012f) * step, p.y - 0.022f * step, p.z + 0.030f * step));
                        swivel(2 + d, hipsAt, (d ? 1.0f : -1.0f) * (s_way.knee * st + F.knees.At(tick) * fid + 0.62f * ValMax(0.0f, d ? into : -into)));
                    }
                }
            }
            // and then her hands and feet
            if (tricks) {
                const auto was = [&](int bone) { const int k = SeatSlotOf(bone); return k >= 0 ? s_keepTurn[k] : SeatOne(); };
                const SeatM rest[4] = { was(12), was(16), was(19), was(22) };
                SeatTricks(spineAt, hipsAt, s_size, off, pitch, time, rest, back);
                if (drags > 0.0f) {
                    // the arm hangs untwisted: its elbow points behind her back, as an arm does, and the hand goes round with it
                    const int top = SeatSlotOf(10), mid = SeatSlotOf(11), end = SeatSlotOf(12);
                    SeatM tr{}, no{};
                    Vector3 T{}, E{}, W{};
                    if (top >= 0 && mid >= 0 && end >= 0 && SeatHeldAt(top, spineAt, s_size, tr, T, 2) && SeatHeldAt(mid, spineAt, s_size, no, E, 2) && SeatHeldAt(end, spineAt, s_size, no, W, 2)) {
                        Vector3 d = MakeVec(W.x - T.x, W.y - T.y, W.z - T.z);
                        const float n = ValMax(0.05f, std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z));
                        d = MakeVec(d.x / n, d.y / n, d.z / n);
                        const auto across = [&](const Vector3& v) { const float a = v.x * d.x + v.y * d.y + v.z * d.z; return MakeVec(v.x - a * d.x, v.y - a * d.y, v.z - a * d.z); };
                        const Vector3 is = across(MakeVec(E.x - T.x, E.y - T.y, E.z - T.z)), should = across(SeatTurn(chest, MakeVec(-0.15f, -1.0f, 0.25f)));
                        const float sn = d.x * (is.y * should.z - is.z * should.y) + d.y * (is.z * should.x - is.x * should.z) + d.z * (is.x * should.y - is.y * should.x), cs = is.x * should.x + is.y * should.y + is.z * should.z;
                        if (std::fabs(sn) + std::fabs(cs) > 1e-5f) { g_seatSlot[top].turn = SeatMul(g_seatSlot[top].turn, SeatMul(SeatT(tr), SeatMul(SeatAxis(d.x, d.y, d.z, std::atan2(sn, cs) * drags), tr))); }
                    }
                }
            }
            if (share < 1.0f) {
                // part of the way between the game's pose and hers
                SeatM fr[2] = {}, none{};
                Vector3 fp[2] = {}, now2{};
                bool foot[2] = {};
                for (int d = 0; d < 2; ++d) { const int k = SeatSlotOf(d ? 22 : 19); foot[d] = k >= 0 && !g_seatSlot[k].gone && SeatHeldAt(k, hipsAt, s_size, fr[d], fp[d], 1); }
                Pose3 hips2 = hipsAt, spine2 = spineAt;
                for (int k = 0; k < g_seatSlotN; ++k) {
                    SeatSlot& s = g_seatSlot[k];
                    const SeatWas& w = g_seatWas[k];
                    if (s.gone || s.face || !w.have) { continue; }
                    const bool hung = s.up == 0 && (s.bone == 1 || s.bone == 2);
                    const SeatM t = hung ? (s.bone == 1 ? hipsAt.turn : spineAt.turn) : s.turn;
                    const Vector3 p = hung ? (s.bone == 1 ? hipsAt.at : spineAt.at) : MakeVec(s.p[0], s.p[1], s.p[2]);
                    SeatM m = SeatMul(w.turn, SeatPart(SeatMul(SeatT(w.turn), t), share));
                    Vector3 a = SeatMix(w.at, p, share);
                    if (hung) {
                        (s.bone == 1 ? hips2 : spine2) = Pose3{ m, a };
                        a = SeatTurn(rootT, MakeVec((a.x - s_from.x) / s_size, (a.y - s_from.y) / s_size, (a.z - s_from.z) / s_size));
                        m = SeatMul(rootT, m);
                    }
                    s.turn = m;
                    s.p[0] = a.x;
                    s.p[1] = a.y;
                    s.p[2] = a.z;
                }
                // her hands and feet don't leave the bike on the way
                if (!tricks && !giving) {
                    reach(spine2);
                    for (int d = 0; d < 2; ++d) {
                        const int k = SeatSlotOf(d ? 22 : 19);
                        if (!foot[d] || !SeatHeldAt(k, hips2, s_size, none, now2, 1)) { continue; }
                        const float far_ = SeatFar(now2, fp[d]);
                        if (far_ < 0.15f) { SeatReach(2 + d, hips2, s_size, none, SeatMix(now2, fp[d], share)); }
                    }
                }
            }
            };
        const auto putBack = [&]() { for (int k = 0; k < g_seatSlotN; ++k) { SeatSlot& s = g_seatSlot[k]; s.turn = s_keepTurn[k]; s.p[0] = s_keepAt[k].x; s.p[1] = s_keepAt[k].y; s.p[2] = s_keepAt[k].z; } };
        if (giving) {
            // its own pose, written down again now that nothing of ours is in its way, takes over bit by bit
            static SeatM s_last[kSeatSlots];
            static Vector3 s_lastAt[kSeatSlots];
            if (++s_wait2 == 1) { SeatFadeOut(0.13); }
            build(s_wait2 == 1 ? ease(s_ramp) : 0.0f, s_trickTime);
            if (s_wait2 == 1) {
                for (int k = 0; k < g_seatSlotN; ++k) { s_last[k] = g_seatSlot[k].turn; s_lastAt[k] = MakeVec(g_seatSlot[k].p[0], g_seatSlot[k].p[1], g_seatSlot[k].p[2]); g_seatWas[k].hits = g_seatTable->hits[k]; }
            }
            static SeatM s_its[kSeatSlots];
            static Vector3 s_itsAt[kSeatSlots];
            for (int k = 0; k < g_seatSlotN; ++k) { s_its[k] = g_seatSlot[k].turn; s_itsAt[k] = MakeVec(g_seatSlot[k].p[0], g_seatSlot[k].p[1], g_seatSlot[k].p[2]); }
            const bool going = true;
            const float ahead = 0.08f;
            SeatGuard g;
            for (int n = 0; n < (going ? 3 : 1); ++n) {
                const float mine = 1.0f;
                for (int k = 0; k < g_seatSlotN; ++k) {
                    SeatSlot& s = g_seatSlot[k];
                    if (s.gone || s.face) { continue; }
                    const Vector3 p = SeatMix(s_itsAt[k], s_lastAt[k], mine);
                    s.turn = SeatMul(s_its[k], SeatPart(SeatMul(SeatT(s_its[k]), s_last[k]), mine));
                    s.p[0] = p.x;
                    s.p[1] = p.y;
                    s.p[2] = p.z;
                }
                SeatFill(g_seatStep[n], false);
            }
            g_seatFrom = SeatMs();
            g_seatSpan = ahead * 1000.0;
            g_seatMoves = going;
            g_seatFeeds = true;                                    // what hangs from her fades along
            SeatShow(0.0f, 1.0f, true);
            putBack();
        }
        else {
            const bool moves = SeatTricking() || s_ramp < 1.0f || rate < 0.0f || s_sit[0] > 0.0f;
            static float s_every = 0.02f;
            s_every += (dt - s_every) * 0.1f;
            const float span = ValMax(0.03f, ValMin(0.15f, s_every * 3.0f));
            float in[kTrickCount], speed[kTrickCount];
            const float whip = g_whip, turn = (g_whip - s_whipWas) / ValMax(dt, 0.001f);
            for (int k = 0; k < kTrickCount; ++k) { in[k] = g_trickIn[k]; speed[k] = (in[k] - s_inWas[k]) / ValMax(dt, 0.001f); }
            static SeatFrame s_step[3];
            for (int n = 0; n < (moves ? 3 : 1); ++n) {
                const float later = span * 0.5f * n;
                for (int k = 0; k < kTrickCount && n > 0; ++k) { g_trickIn[k] = ValMax(0.0f, ValMin(1.0f, in[k] + speed[k] * later)); }
                for (int k = 0; k < 6 && n > 0; ++k) { sit[k] = s_sit[k] + (s_sit[k] - s_sitWas[k]) / ValMax(dt, 0.001f) * later; }
                if (n > 0) { effort = ValMax(-1.0f, ValMin(1.0f, s_effort + (s_effort - s_effortWas) / ValMax(dt, 0.001f) * later)); }
                if (n > 0) { g_whip = ValMax(-1.0f, ValMin(1.0f, whip + turn * later)); }
                build(ease(s_ramp + rate * later), s_trickTime + later);
                if (n == 0) { s_off = SeatFar(l.at[s_ref], seat); }
                SeatFill(s_step[n], false);
                putBack();
            }
            g_step = "handing over";
            for (int k = 0; k < kTrickCount; ++k) { g_trickIn[k] = in[k]; }
            g_whip = whip;
            SeatGuard g;
            for (int n = 0; n < (moves ? 3 : 1); ++n) { g_seatStep[n].n = s_step[n].n; std::memcpy(g_seatStep[n].e, s_step[n].e, sizeof(SeatPut) * s_step[n].n); }
            g_seatFrom = SeatMs();
            g_seatSpan = span * 1000.0;
            g_seatMoves = moves;
            g_seatFeeds = true;
            SeatShow(0.0f, 1.0f, true);
        }
        g_step = "handed over";
        // For the log: how evenly the menu and the game's posing took turns while she moved
        {
            static int s_steps = 0, s_told = 0;
            static char s_line[400] = {};
            static uint32_t s_hits = 0;
            bool going = false;
            for (int k = 0; k < kTrickCount; ++k) { going = going || std::fabs(g_trickIn[k] - s_inWas[k]) > 1e-5f; }
            const int hips = SeatSlotOf(1);
            const uint32_t h = hips >= 0 ? g_seatTable->hits[hips] : 0;
            if (going && s_steps < 30 && s_told < 30) {
                const size_t at2 = std::strlen(s_line);
                if (at2 < sizeof(s_line) - 24) { sprintf_s(s_line + at2, sizeof(s_line) - at2, " %.0f/%u", frame, h - s_hits); }
                ++s_steps;
            }
            else if (!going && s_steps > 0) {
                char m[480] = {};
                sprintf_s(m, sizeof(m), "TDBBike moves: ms/poses each step:%s", s_line);
                logLine(m);
                s_line[0] = 0;
                s_steps = 0;
                ++s_told;
            }
            s_hits = h;
        }
        for (int k = 0; k < kTrickCount; ++k) { s_inWas[k] = g_trickIn[k]; }
        s_whipWas = g_whip;
        for (int k = 0; k < 6; ++k) { s_sitWas[k] = s_sit[k]; }
        g_seatActive = true;
        s_setMs += (SeatMs() - t0 - s_setMs) * 0.1;
        s_busy += (frame - s_busy) * (s_busy > 0.0f ? 0.08f : 1.0f);

        g_step = "checks";
        // It lets go by itself if she isn't going where she is sent, or if it costs frames
        const char* stop = nullptr;
        if (s_w < 0.97f || s_off < 0.12f) { s_far = now; }
        else if (now - s_far > 1500) { stop = "her hips did not follow"; }
        if (s_busy < 40.0f || s_busy < s_usual * 2.0f) { s_slow = 0; }
        else if (s_slow == 0) { s_slow = now; }
        else if (now - s_slow > 700) { stop = "it cost too many frames"; }
        if (SeatTricking()) { s_far = now; s_slow = 0; stop = nullptr; }       // never in the middle of a trick
        if (stop || (kSeatDebug && s_w > 0.9f && s_lines < 12 && now >= s_say)) {
            s_say = now + 700;
            ++s_lines;
            char m[600] = {};
            sprintf_s(m, sizeof(m), "TDBBike sit down: %s at %.0f degrees, root at %.3f %.3f %.3f, hips off by %.3f, shake %.4f (way %d, wobble %.3f %.3f), look %.2f ms, all %.2f ms, frame %.0f ms, usually %.0f", stop ? stop : "on",
                pitch * 57.29578f, s_from.x, s_from.y, s_from.z, s_off, s_shake, s_ref, std::sqrt(s_wob[0]), std::sqrt(s_wob[1]), s_lookMs, s_setMs, s_busy, s_usual);
            logLine(m);
            sprintf_s(m, sizeof(m), "TDBBike sit down: bars turned %.0f degrees (by %s, most %.0f %.0f %.0f), hands short by %.3f %.3f", s_steer * 57.29578f, kSeatBarNames[s_bar], g_seatBars.most[0] * 57.29578f, g_seatBars.most[1] * 57.29578f, g_seatBars.most[2] * 57.29578f, s_short[0], s_short[1]);
            SeatSay(m);
            for (int k = g_seatBodyN; k < g_seatSlotN; ++k) {
                const SeatSlot& s = g_seatSlot[k];
                if (!s.face || s.gone) { continue; }
                sprintf_s(m, sizeof(m), "TDBBike sit down: %s off by %.3f, the game gave %.3f %.3f %.3f, we gave %.3f %.3f %.3f", s.name, s.off, g_seatTable->seen[k][4], g_seatTable->seen[k][5], g_seatTable->seen[k][6], s.p[0], s.p[1], s.p[2]);
                SeatSay(m);
            }
        }
        if (stop) {
            // A breather, and then it carries on. The game stutters now and then, and that is no reason to give up on her
            s_pause = now + 2500;
            s_far = s_slow = 0;
            if (++s_stops < 5) { SeatOff(); s_w = 0.0f; return; }
            char path[MAX_PATH] = {};
            if (s_loaded && SeatFilePath(path, sizeof(path), g_seatFile.key, false)) { std::remove(path); }      // learnt afresh the next time she gets on
            s_broken = true; SeatOff(); s_w = 0.0f; ShowNotification("Sit Down: Didn't Take, Let Go", kAccentOff);
        }
    }
    struct ParkBone { int index, part, up, id; char name[40]; };       // up: its place among all of them, or -1
    // Every bone of a skeleton: its own ones and those of the pieces that were added to it
    void ParkListBones(uint64_t skel, std::vector<ParkBone>& out) {
        out.clear();
        uint32_t parts = 0;
        if (!skel || !SeatPeek(skel + 0x14, &parts, 4) || parts > 16) { return; }
        int first = 0;
        for (uint32_t p = 0; p < parts; ++p) {
            uint64_t part = 0, records = 0;
            uint16_t count = 0;
            if (!SeatPeek(skel + 0x18 + 8ull * p, &part, 8) || !part || !SeatPeek(part + 0x6C, &count, 2) || !SeatPeek(part + 0x28, &records, 8) || count > 3000) { return; }
            std::vector<uint8_t> all(static_cast<size_t>(count) * 0x50);
            if (count > 0 && !SeatPeek(records, all.data(), all.size())) { return; }
            for (int b = 0; b < count; ++b) {
                const uint8_t* const r = all.data() + 0x50 * static_cast<size_t>(b);
                int16_t up = -1;
                uint16_t id = 0;
                uint64_t at = 0;
                std::memcpy(&up, r + 0x46, 2);
                std::memcpy(&id, r + 0x4A, 2);
                std::memcpy(&at, r + 0x30, 8);
                ParkBone n{ first + b, static_cast<int>(p), up < 0 ? -1 : first + up, id,{} };
                if (at) { SeatPeek(at, n.name, sizeof(n.name) - 1); }
                for (char& c : n.name) { if (c && (c < 33 || c > 126)) { c = 0; break; } }
                n.name[sizeof(n.name) - 1] = 0;
                out.push_back(n);
            }
            first += count;
        }
    }
    uint64_t ParkSkeleton(Entity ped) {
        typedef void* (__fastcall* FnRef)(const Entity*);
        typedef void* (__fastcall* FnSkel)(void*);
        static const FnGameFn fn = reinterpret_cast<FnGameFn>(&GameFnAny);
        static const FnRef ref = fn ? reinterpret_cast<FnRef>(fn("entity.ref")) : nullptr;
        static const FnSkel skeleton = fn ? reinterpret_cast<FnSkel>(fn("ped.skeleton")) : nullptr;
        return ref && skeleton ? reinterpret_cast<uint64_t>(BonesOf(skeleton, ThingOf(ref, &ped))) : 0;
    }
    void ApplyGodMode(Entity playerPed, bool invincible);
    bool SeatRootDone(Entity ped, SeatM& r, Vector3& p) {               // the root in the finished pose, in the body's own space
        const uint64_t skel = ParkSkeleton(ped);
        const int root = SeatSlotOf(0);
        uint64_t at = 0;
        int32_t n[2] = {};
        int16_t place = -1;
        float v[8] = {};
        if (root < 0 || !skel || !SeatPeek(skel, &at, 8) || !SeatPeek(skel + 0x1D4, n, 8) || n[0] < 1 || n[1] < n[0] || n[1] > 4000) { return false; }
        const int index = g_seatSlot[root].index;
        if (index < 0 || index >= n[0] || !SeatPeek(at + static_cast<uint64_t>(n[1]) * 96 + 0x30 + static_cast<uint64_t>(index) * 2, &place, 2) || place < 0 || place >= n[1]) { return false; }
        if (!SeatPeek(at + static_cast<uint64_t>(n[1]) * 48 + 0x30 + static_cast<uint64_t>(place) * 48, v, sizeof(v))) { return false; }
        const float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + v[3] * v[3];
        if (!(len > 0.98f && len < 1.02f)) { return false; }
        r = SeatOfQuat(v);
        p = MakeVec(v[4], v[5], v[6]);
        return true;
    }
    bool SeatRootBack(Entity ped, const SeatM& up, float size, Vector3& at) {
        const double ago = SeatMs() - g_seatRootAt;
        const int root = SeatSlotOf(0);
        if (!g_seatTable || root < 0 || ago > 250.0) { return false; }
        Vector3 base = g_seatRootBase, p{};
        const LONG a = g_seatTable->active;
        if (a < 0 || a > 2 || g_seatTable->list[a].w <= 0.0f) { const float* const v = g_seatTable->seen[root]; base = MakeVec(v[4], v[5], v[6]); }      // just let go: the game's own
        SeatM r{};
        if (!SeatRootDone(ped, r, p)) { return false; }
        const Vector3 d = SeatTurn(SeatMul(up, SeatT(r)), MakeVec(base.x - p.x, base.y - p.y, base.z - p.z));
        at = MakeVec(at.x + d.x * size, at.y + d.y * size, at.z + d.z * size);
        return true;
    }
    // Just before a move, while the game has all of the body: is there a watch, and how does it sit on the wrist?
    // Which bones a watch has: "Watch_Root" and whatever else of that name hangs from the root by itself
    bool SeatWatchName(const char* name) {
        const char* const want = "watch";
        for (; *name; ++name) {
            int k = 0;
            while (k < 5 && name[k] && std::tolower(static_cast<unsigned char>(name[k])) == want[k]) { ++k; }
            if (k == 5) { return true; }
        }
        return false;
    }
    void SeatListWatch(Entity ped) {
        g_seatWatchN = 0;
        g_seatTable->undo[0] = 0xFFFFFFFFull;
        const int root = SeatSlotOf(0);
        const uint64_t skel = ParkSkeleton(ped);
        if (!skel || root < 0 || !g_seatRecords || g_seatSlotN > kSeatSlots - 2) { return; }
        std::vector<ParkBone> all;
        ParkListBones(skel, all);
        for (const ParkBone& b : all) {
            if (b.part != 0 || b.up != g_seatSlot[root].index || g_seatWatchN >= kSeatWatches || !SeatWatchName(b.name)) { continue; }
            SeatWatch& w = g_seatWatch[g_seatWatchN++];
            w = SeatWatch{};
            w.index = b.index;
            w.id = static_cast<uint16_t>(b.id);
            w.record = g_seatRecords + 0x50ull * b.index;
        }
    }
    void SeatFindWatch(Entity ped) {
        const int arm = SeatSlotOf(11), hand = SeatSlotOf(12);
        for (SeatWatch& w : g_seatWatch) { w.on = false; }
        g_seatWatchTurn = SeatOne();
        g_seatWatchMove = Vector3{};
        g_seatWatchStuck = 0;
        if (g_seatWatchN == 0 || arm < 0 || hand < 0 || !SeatReadDone(ped)) { return; }
        SeatM a{}, h{};
        float ap[3] = {}, hp[3] = {};
        if (!SeatDoneBone(g_seatSlot[arm].index, a, ap) || !SeatDoneBone(g_seatSlot[hand].index, h, hp)) { return; }
        SeatSlot s = g_seatSlot[hand];
        s.turn = SeatMul(SeatT(a), h);
        const Vector3 l = SeatTurn(SeatT(a), MakeVec(hp[0] - ap[0], hp[1] - ap[1], hp[2] - ap[2]));
        s.p[0] = l.x;
        s.p[1] = l.y;
        s.p[2] = l.z;
        const SeatM wrist = SeatWrist(a, s);
        for (int k = 0; k < g_seatWatchN; ++k) {
            SeatWatch& w = g_seatWatch[k];
            SeatM m{};
            float p[3] = {};
            if (!SeatDoneBone(w.index, m, p)) { continue; }
            const Vector3 at = SeatTurn(SeatT(wrist), MakeVec(p[0] - hp[0], p[1] - hp[1], p[2] - hp[2]));
            if (std::fabs(at.x) + std::fabs(at.y) + std::fabs(at.z) > 0.15f) { continue; }         // not on the wrist
            static SeatM s_rel{};
            static Vector3 s_at{};
            static uint64_t s_of = 0;
            const float far2 = SeatFar(at, Vector3{});
            if (k > 0 || s_of != w.record || far2 <= SeatFar(s_at, Vector3{}) + 0.01f) {
                w.rel = SeatMul(SeatT(wrist), m);
                w.at = at;
                if (k == 0) { s_rel = w.rel; s_at = at; s_of = w.record; }
            }
            else { w.rel = s_rel; w.at = s_at; }
            g_seatTable->ids[w.id >> 3] |= static_cast<uint8_t>(1u << (w.id & 7));
            w.on = true;
        }
    }
    // The game bends her a little more after our pose. A hand on the bars it puts back on them, a free one ends up somewhere else than we worked
    // out. So every frame it is looked at how far the watch came out from where it belongs on the wrist, and that much is put right in the next
    void SeatFixWatch(Entity ped) {
        static int s_lines = 0;
        int& s_stuck = g_seatWatchStuck;
        static ULONGLONG s_say = 0;
        static float s_first = 0.0f;
        const int root = SeatSlotOf(0), arm = SeatSlotOf(11), hand = SeatSlotOf(12);
        const SeatWatch& w = g_seatWatch[0];
        if (g_seatWatchN == 0 || !w.on || root < 0 || arm < 0 || hand < 0 || s_stuck > 60 || !SeatReadDone(ped)) { return; }
        SeatM o{}, a{}, h{}, is{};
        float op[3] = {}, ap[3] = {}, hp[3] = {}, at[3] = {};
        if (!SeatDoneBone(g_seatSlot[root].index, o, op) || !SeatDoneBone(g_seatSlot[arm].index, a, ap) || !SeatDoneBone(g_seatSlot[hand].index, h, hp) || !SeatDoneBone(w.index, is, at)) { return; }
        SeatSlot s = g_seatSlot[hand];
        s.turn = SeatMul(SeatT(a), h);
        const Vector3 l = SeatTurn(SeatT(a), MakeVec(hp[0] - ap[0], hp[1] - ap[1], hp[2] - ap[2])), was = g_seatWatchMove;
        s.p[0] = l.x;
        s.p[1] = l.y;
        s.p[2] = l.z;
        const SeatM wrist = SeatWrist(a, s), back = SeatT(o);
        const Vector3 q = SeatTurn(wrist, w.at), off = SeatTurn(back, MakeVec(hp[0] + q.x - at[0], hp[1] + q.y - at[1], hp[2] + q.z - at[2]));
        const float far2 = SeatFar(off, Vector3{});
        if (!(far2 < 1.5f)) { return; }
        constexpr float kPart = 0.25f;                             // of what is still off, each frame
        Vector3 to = MakeVec(was.x + off.x * kPart, was.y + off.y * kPart, was.z + off.z * kPart);
        const float much = SeatFar(to, Vector3{});
        if (much > 0.7f) { to = MakeVec(to.x * 0.7f / much, to.y * 0.7f / much, to.z * 0.7f / much); }
        const SeatM turn = SeatMul(back, SeatMul(SeatMul(SeatMul(wrist, w.rel), SeatT(is)), o));      // what its turn is off by, against the root
        float quat[4] = {}, n = 0.0f;
        SeatQuat(SeatMul(SeatPart(turn, kPart), g_seatWatchTurn), quat);
        for (const float v : quat) { n += v * v; }
        n = std::sqrt(ValMax(1e-6f, n));
        for (float& v : quat) { v /= n; }
        if (std::isfinite(much) && std::isfinite(n)) { g_seatWatchMove = to; g_seatWatchTurn = SeatOfQuat(quat); }
        // if it does not answer to that at all, it is left as it was
        s_stuck = much > 0.69f && far2 > 0.1f ? s_stuck + 1 : 0;
        if (s_stuck > 60) { g_seatWatchMove = Vector3{}; g_seatWatchTurn = SeatOne(); logLine("TDBBike watch: it does not go where it is put, left alone"); return; }
        s_first = ValMax(s_first, far2);
        const ULONGLONG now = GetTickCount64();
        if (now >= s_say && s_lines < 60) {
            s_say = now + 800;
            ++s_lines;
            char m[200] = {};
            sprintf_s(m, sizeof(m), "TDBBike watch: %.1f cm and %.0f degrees off now, %.1f cm at most since the last line, put right by %.1f cm", far2 * 100.0f, SeatAngle(SeatOne(), turn) * 57.29578f, s_first * 100.0f, SeatFar(g_seatWatchMove, Vector3{}) * 100.0f);
            logLine(m);
            s_first = 0.0f;
        }
    }
    int g_seatWhereNext = -1;
    bool g_seatWhereNot[192] = {};
    // Keeps the piece of code told which body is ours and which are other people's. In the pose pass there is nothing at hand that says so
    // directly, only somewhere on the stack: at the head bone a few samples of it are written down, and the place is looked for that
    // always holds somebody's skeleton (or what belongs to it), and the right one
    struct SeatPerson { uint64_t key[4]; };
    bool SeatPersonOf(Entity ped, SeatPerson& p) {
        typedef void* (__fastcall* FnRef)(const Entity*);
        typedef void* (__fastcall* FnSkel)(void*);
        static const FnGameFn fn = reinterpret_cast<FnGameFn>(&GameFnAny);
        static const FnRef ref = fn ? reinterpret_cast<FnRef>(fn("entity.ref")) : nullptr;
        static const FnSkel skeleton = fn ? reinterpret_cast<FnSkel>(fn("ped.skeleton")) : nullptr;
        void* const e = ref && skeleton ? ThingOf(ref, &ped) : nullptr;
        const uint64_t skel = e ? reinterpret_cast<uint64_t>(BonesOf(skeleton, e)) : 0;
        uint64_t pose = 0;
        if (!skel || !SeatPeek(skel, &pose, 8) || !pose) { return false; }
        p.key[0] = skel;
        p.key[1] = pose;
        p.key[2] = reinterpret_cast<uint64_t>(e);
        p.key[3] = pose + 0x30;
        return true;
    }
    const char* const kSeatKeys[4] = { "skeleton", "pose", "person", "pose start" };
    // who: everybody, ours first. Gives 0 nothing found, 1 found but nobody else was near to tell it by, 2 found
    int SeatWhere(const std::vector<SeatPerson>& who, int count) {
        SeatTable& t = *g_seatTable;
        struct Found { int at; int64_t inside; int kind, people; std::vector<int> is; int agree; };
        std::vector<Found> all;
        int longest = 192;
        for (int s = 0; s < count; ++s) { longest = ValMin(longest, static_cast<int>(t.sampleLen[s])); }
        const auto person = [&](uint64_t v, int kind) { for (size_t i = 0; i < who.size(); ++i) { if (who[i].key[kind] == v) { return static_cast<int>(i); } } return -1; };
        const auto test = [&](int at, int64_t inside, const std::vector<uint64_t>& v) {
            for (int kind = 0; kind < 4; ++kind) {
                Found f{ at, inside, kind, 0,{}, 0 };
                for (int s = 0; s < count; ++s) { const int p = person(v[static_cast<size_t>(s)], kind); if (p < 0) { break; } if (std::find(f.is.begin(), f.is.end(), p) == f.is.end()) { ++f.people; } f.is.push_back(p); }
                if (static_cast<int>(f.is.size()) == count) { all.push_back(f); }
            }
            };
        std::vector<uint64_t> v(static_cast<size_t>(count));
        for (int at = 0; at < longest; ++at) {
            if ((at >= 4 && at < 19) || g_seatWhereNot[at]) { continue; }     // our own things, and places that turned out wrong
            bool pointers = true;
            for (int s = 0; s < count; ++s) { v[static_cast<size_t>(s)] = t.sample[s][at]; pointers = pointers && v[static_cast<size_t>(s)] > 0x10000 && v[static_cast<size_t>(s)] < 0x7FFFFFFF0000ull; }
            if (!pointers) { continue; }
            test(at * 8, -1, v);
        }
        if (all.empty()) {                                         // or it is in something that a place on the stack points to
            for (int at = 0; at < longest; ++at) {
                if ((at >= 4 && at < 19) || g_seatWhereNot[at]) { continue; }
                std::vector<std::array<uint64_t, 32>> in(static_cast<size_t>(count));
                bool read = true;
                for (int s = 0; s < count && read; ++s) { const uint64_t p = t.sample[s][at]; read = p > 0x10000 && p < 0x7FFFFFFF0000ull && (p & 7) == 0 && SeatPeek(p, in[static_cast<size_t>(s)].data(), 256); }
                for (int q = 0; q < 32 && read; ++q) { for (int s = 0; s < count; ++s) { v[static_cast<size_t>(s)] = in[static_cast<size_t>(s)][static_cast<size_t>(q)]; } test(at * 8, q * 8, v); }
            }
        }
        const Found* best = nullptr;
        for (Found& f : all) {
            for (const Found& g : all) { if (g.is == f.is) { ++f.agree; } }
            if (!best || ValMin(f.people, 2) > ValMin(best->people, 2) || (ValMin(f.people, 2) == ValMin(best->people, 2) && f.agree > best->agree) || (ValMin(f.people, 2) == ValMin(best->people, 2) && f.agree == best->agree && f.at >= 184 && best->at < 184)) { best = &f; }      // rather in the frame of the pose pass itself (from 184) than in a register
        }
        char m[300] = {};
        if (!best) {
            sprintf_s(m, sizeof(m), "TDBBike whose body: nothing in %d samples of %d places says whose they are, %d people about", count, longest, static_cast<int>(who.size()));
            logLine(m);
            return 0;
        }
        t.where = -1;
        t.inside = best->inside;
        t.kind = best->kind;
        t.mine[1] = who[0].key[best->kind];
        sprintf_s(m, sizeof(m), "TDBBike whose body: the %s at %d (%d), %d people in %d samples, %d of %d places agree", kSeatKeys[best->kind], best->at, static_cast<int>(best->inside), best->people, count, best->agree, static_cast<int>(all.size()));
        logLine(m);
        const int at = best->at;
        g_seatWhereNext = at;
        return best->people > 1 ? 2 : 1;
    }
    void SeatWho() {
        static ULONGLONG s_next = 0, s_since = 0, s_again = 0;
        static int s_fails = 0, s_lost = 0, s_lines = 0;
        static uint32_t s_was[6] = {}, s_hit = 0, s_rest = 0;
        static bool s_on = false;
        if (!g_seatTable) { return; }
        SeatTable& t = *g_seatTable;
        const ULONGLONG now = GetTickCount64();
        const bool on = t.active >= 0;
        const bool ended = !on && s_on;
        if (!on && !ended && now < s_next) { return; }
        static std::vector<SeatPerson> who(1);
        const Entity me = PLAYER::PLAYER_PED_ID();
        SeatPerson mine{};
        if (!ENTITY::DOES_ENTITY_EXIST(me) || !SeatPersonOf(me, mine)) { return; }
        const bool all2 = now >= s_next || mine.key[0] != who[0].key[0] || (t.learn && t.samples >= 8 && now >= s_again);
        if (all2) {
            s_next = now + 200;
            who.clear();
            who.push_back(mine);
            if (WorldListReady()) {
                static Entity all[900];
                const int n = ValMin(900, g_worldGetAll(0, all, 900));
                for (int i = 0; i < n && who.size() < 600; ++i) {
                    SeatPerson p{};
                    if (all[i].valid() && !WSame(all[i], me) && SeatPersonOf(all[i], p) && p.key[0] != who[0].key[0]) { who.push_back(p); }
                }
            }
        }
        who[0] = mine;
        // the place is looked for
        const int wasKind = t.kind, wasNext = g_seatWhereNext;
        if (all2 && t.learn && t.samples >= 8 && now >= s_again) {
            int count = 0;
            while (count < 16 && t.sampleLen[count] > 0) { ++count; }
            int found = 0;
            if (count >= 8) {
                g_seatWhereNext = -1;
                found = SeatWhere(who, count);
                if (found == 0) { ++s_fails; }
                if (found == 2 || s_fails >= 12) { t.learn = 0; }
            }
            for (int k = 0; k < 16; ++k) { t.sampleLen[k] = 0; }
            t.samples = 0;
            s_again = now + (found == 1 ? 1500 : 250);
            s_since = now;
        }
        // everybody else goes into the list that is not in use, and then that one is
        if (all2 || t.kind != wasKind || g_seatWhereNext != wasNext) {
            const uint32_t next = (t.which & 1u) ^ 1u;
            std::memset(t.others[next], 0, sizeof(t.others[next]));
            for (size_t i = 1; i < who.size(); ++i) {
                for (int k = 0; k < 2; ++k) {
                    const uint64_t v = who[i].key[k == 0 ? 0 : t.kind & 3];
                    size_t h = static_cast<size_t>(((v >> 4) ^ (v >> 14)) & 1023u);
                    while (t.others[next][k][h] != 0 && t.others[next][k][h] != v) { h = (h + 1) & 1023u; }
                    t.others[next][k][h] = v;
                }
            }
            t.mine[0] = who[0].key[0];
            t.mine[1] = who[0].key[t.kind & 3];
            InterlockedExchange(reinterpret_cast<volatile LONG*>(&t.which), static_cast<LONG>(next));
        }
        t.mine[0] = who[0].key[0];
        t.mine[1] = who[0].key[t.kind & 3];
        if (g_seatWhereNext >= 0) { t.where = g_seatWhereNext; g_seatWhereNext = -1; }
        // the place must go on giving us, or it was the wrong one
        if (!on || !s_on || t.where < 0 || t.hit[1] != s_hit || t.deny[1] + t.unknown[1] == s_rest) { s_since = now; }
        s_hit = t.hit[1];
        s_rest = t.deny[1] + t.unknown[1];
        if (on && t.where >= 0 && now - s_since > 250) {
            char m[200] = {};
            sprintf_s(m, sizeof(m), "TDBBike whose body: we are not at that place any more (%u others, %u unknown), looking again", t.deny[1], t.unknown[1]);
            logLine(m);
            if (t.where / 8 < 192) { g_seatWhereNot[t.where / 8] = true; }
            t.where = -1;
            t.learn = ++s_lost < 5 ? 1u : 0u;
        }
        const uint32_t is[6] = { t.hit[1], t.deny[1], t.unknown[1], t.hit[0], t.deny[0], t.unknown[0] };
        if (on && !s_on) { std::memcpy(s_was, is, sizeof(is)); }
        if (!on && s_on && s_lines < 25) {
            ++s_lines;
            char m[300] = {};
            sprintf_s(m, sizeof(m), "TDBBike whose body: pose pass ours %u, others left alone %u, unknown %u; early look-ups ours %u, others %u, unknown %u; %d people about, place %d", is[0] - s_was[0], is[1] - s_was[1], is[2] - s_was[2], is[3] - s_was[3], is[4] - s_was[4], is[5] - s_was[5], static_cast<int>(who.size()) - 1, t.where);
            logLine(m);
        }
        s_on = on;
    }
    // Skeletons that were taken for a piece of hers, but are somebody else's body
    void SeatNotOthers() {
        static uint64_t s_fine[8] = {};
        static ULONGLONG s_clear = 0;
        static ULONGLONG s_look = 0;
        const ULONGLONG now = GetTickCount64();
        if (!g_seatTable || now < s_look) { return; }
        s_look = now + 200;
        if (now > s_clear) {
            s_clear = now + 30000;
            for (int k = 0; k < 8; ++k) { s_fine[k] = 0; if (g_seatTable->sure[k] >= kSeatNot) { g_seatTable->skeleton[k] = 0; g_seatTable->sure[k] = 0; } }
        }
        bool look = false;
        for (int k = 0; k < 8; ++k) { const uint32_t is = g_seatTable->sure[k]; look = look || (is > 0 && is < kSeatNot && g_seatTable->skeleton[k] != s_fine[k]); }
        if (!look || !WorldListReady()) { return; }
        static Entity all[900];
        const Entity me = PLAYER::PLAYER_PED_ID();
        const int n = ValMin(900, g_worldGetAll(0, all, 900));
        if (n < 0) { return; }
        uint64_t theirs[900];
        int have = 0;
        for (int i = 0; i < n; ++i) { if (all[i].valid() && !WSame(all[i], me) && ENTITY::DOES_ENTITY_EXIST(all[i])) { theirs[have++] = ParkSkeleton(all[i]); } }
        for (int k = 0; k < 8; ++k) {
            const uint64_t it = g_seatTable->skeleton[k];
            if (!it || g_seatTable->sure[k] == 0 || g_seatTable->sure[k] >= kSeatNot || it == s_fine[k]) { continue; }
            bool other = false;
            for (int i = 0; i < have && !other; ++i) { other = theirs[i] == it; }
            if (other) { g_seatTable->sure[k] = kSeatNot; }
            else { s_fine[k] = it; }
        }
    }

    // =========================================================================
    // 2-Stroke Engine. The game's own hidden 2-stroke is a vehicle part, and only a few factory versions of four models
    // come with it. These put it on the one you are riding, or take it off. Nobody else's bike changes.
    // =========================================================================
    // One of the custom bikes: the part to fit, and in OWN the one it came with. 0: it can't have it
    uint32_t AddOnTwoStroke(uint64_t key, uint32_t* own);
    bool AddOnIsTwoStroke(uint64_t key);       // the real one is a 2-stroke (engine=2stroke in its bike.txt)
    uint32_t TwoStrokePart(uint64_t key) {
        switch (key) {
        case 0x10D323D555AC74DBull: return 0x56776C55u;   // sanchez
        case 0xF72D33977C9E3BBBull: return 0x56776C55u;   // blazer4, the Street Blazer: the Sanchez's part (see kBlazerTwoStroke)
        case 0x502184DCCEADEC47ull: return 0x5175B4D1u;   // manchez
        case 0x0664E3ECEF2012C2ull: return 0x75533A05u;   // cliffhanger
        default: return AddOnTwoStroke(key, nullptr);
        }
    }
    // The Street Blazer's own 2-stroke part changes its whole sound setup, not only the engine, and did nothing when fitted
    // from the menu. So the menu fits the Sanchez's part, and only looks for this one to spot a factory 2-stroke.
    constexpr uint32_t kBlazerTwoStroke = 0xBBBE389Du;
    bool g_twoStroke = false;              // what the bike you are on has now (the menu row shows it)
    ULONGLONG g_twoStrokeNextRead = 0;     // a part change shows a frame or more later, so the next look waits

    bool HasVehiclePart(Entity veh, uint32_t part) {
        static uint32_t s_parts[512];
        const int n = ValMin(512, getVehicleParts(veh, s_parts, 512));
        for (int i = 0; i < n; ++i) { if (s_parts[i] == part) { return true; } }
        return false;
    }
    bool HasTwoStroke(Entity veh, uint32_t part) {
        return HasVehiclePart(veh, part) || HasVehiclePart(veh, kBlazerTwoStroke);
    }
    bool SetTwoStroke(Entity veh, uint32_t part, bool on) {
        bool ok = true;
        if (on) {
            // some custom bikes come with a silent engine part in the same place: that one off first
            uint32_t own = 0;
            if (AddOnTwoStroke(WModelKey(veh), &own) != 0 && own != part && HasVehiclePart(veh, own)) { removeVehiclePart(veh, own); }
            ok = HasTwoStroke(veh, part) || addVehiclePart(veh, part);
        }
        else {
            if (HasVehiclePart(veh, kBlazerTwoStroke)) { ok = removeVehiclePart(veh, kBlazerTwoStroke) != FALSE; }
            if (HasVehiclePart(veh, part)) { ok = removeVehiclePart(veh, part) && ok; }
        }
        char m[160] = {};
        sprintf_s(m, sizeof(m), "TDBBike 2-stroke: model 0x%llX, part 0x%08X, %s: %s", static_cast<unsigned long long>(WModelKey(veh)),
            static_cast<unsigned>(part), on ? "on" : "off", ok ? "taken" : "refused");
        logLine(m);
        if (!ok) { return false; }
        g_twoStroke = on;
        g_twoStrokeNextRead = GetTickCount64() + 700;
        return true;
    }
    void OnTwoStroke() {
        const Entity veh = GetPlayerVehicleSafe(true);
        if (!veh.valid()) { return; }
        const uint32_t part = TwoStrokePart(WModelKey(veh));
        if (part == 0) { ShowNotification("No 2-Stroke For This One", kAccentOff); return; }
        const bool on = !HasTwoStroke(veh, part);
        if (!SetTwoStroke(veh, part, on)) { ShowNotification("Game Rejected The 2-Stroke Engine", kAccentOff); return; }
        ShowNotification(on ? "2-Stroke Engine: ON" : "2-Stroke Engine: OFF", on ? kAccentOn : kAccentOff);
    }
    bool g_twoStrokeRecheck = false;       // Always was just switched on: do the bike you are already on too
    void OnTwoStrokeAlways() {
        g_twoStrokeAlways = !g_twoStrokeAlways;
        g_twoStrokeRecheck = g_twoStrokeAlways;
        SaveConfig();
        ShowNotification(g_twoStrokeAlways ? "Always 2-Stroke: ON" : "Always 2-Stroke: OFF", g_twoStrokeAlways ? kAccentOn : kAccentOff);
    }
    void TickTwoStroke() {
        const ULONGLONG now = GetTickCount64();
        if (now < g_twoStrokeNextRead) { return; }
        g_twoStrokeNextRead = now + 250;
        static Entity s_last{};
        const Entity veh = GetPlayerVehicleSafe(false);
        const uint32_t part = veh.valid() ? TwoStrokePart(WModelKey(veh)) : 0;
        const bool fresh = veh != s_last || g_twoStrokeRecheck;
        s_last = veh;
        g_twoStrokeRecheck = false;
        if (part == 0) { g_twoStroke = false; return; }
        g_twoStroke = HasTwoStroke(veh, part);
        // Only as you get on, so switching it off by hand stays off for that ride
        if ((g_twoStrokeAlways || AddOnIsTwoStroke(WModelKey(veh))) && fresh && !g_twoStroke) { SetTwoStroke(veh, part, true); }
    }


    // Skinnier or fatter wheels. The game has wheel width steps among its parts, each with how much it changes the width. They
    // are found in the game's own catalogue, which ViceHook reads (a few seconds the first time).
    struct WheelStep { uint32_t id; std::string slot; float width; };
    std::vector<WheelStep> g_wheelSteps;
    Entity g_wheelVeh{};                    // the one these two are about
    float g_wheelWidth = 0.0f;
    std::vector<uint32_t> g_wheelOwn;       // the width parts it came with

    // 1: ready, 0: still being read, -1: can not be had
    int WheelStepsRead() {
        typedef int (*FnCatalog)(const char*, char*, int);
        typedef BOOL(*FnPartValue)(uint32_t, uint32_t, float*);
        if (!g_wheelSteps.empty()) { return 1; }
        const FnCatalog get = VhProc<FnCatalog>("catalogGet");
        const FnPartValue value = VhProc<FnPartValue>("vehiclePartValue");
        if (!get || !value) { return -1; }
        const int n = get("part", nullptr, 0);
        if (n <= 0) { return n; }
        std::vector<char> text(static_cast<size_t>(n) + 1, '\0');
        if (get("part", text.data(), n + 1) <= 0) { return -1; }
        const std::string all(text.data());
        auto field = [&all](size_t from, size_t to, const char* name) {
            const std::string k = std::string("\"") + name + "\"";
            size_t a = all.find(k, from);
            if (a == std::string::npos || a >= to) { return std::string(); }
            a = all.find('"', a + k.size());
            const size_t b = a == std::string::npos ? a : all.find('"', a + 1);
            return b == std::string::npos ? std::string() : all.substr(a + 1, b - a - 1);
            };
        for (size_t a = all.find('{'); a != std::string::npos;) {
            const size_t next = all.find('{', a + 1), to = next == std::string::npos ? all.size() : next;
            const uint32_t id = static_cast<uint32_t>(std::strtoul(field(a, to, "key").c_str(), nullptr, 16));
            float w = 0.0f, other = 0.0f;
            // only the ones for width and nothing else
            if (id != 0 && value(id, 0x96BEECA0u, &w) && std::fabs(w) < 0.6f && !value(id, 0x50A76E0Eu, &other) && !value(id, 0x3D37E0DFu, &other)) {
                g_wheelSteps.push_back(WheelStep{ id, field(a, to, "slot"), w });
            }
            a = next;
        }
        std::sort(g_wheelSteps.begin(), g_wheelSteps.end(), [](const WheelStep& x, const WheelStep& y) { return x.slot != y.slot ? x.slot < y.slot : x.width < y.width; });
        char m[200] = {};
        sprintf_s(m, sizeof(m), "TDBBike wheel width: %d steps found", static_cast<int>(g_wheelSteps.size()));
        logLine(m);
        for (size_t i = 0; i < g_wheelSteps.size() && i < 80; ++i) {
            sprintf_s(m, sizeof(m), "TDBBike wheel width: slot %s, part %08X, %+.3f", g_wheelSteps[i].slot.c_str(), static_cast<unsigned>(g_wheelSteps[i].id), g_wheelSteps[i].width);
            logLine(m);
        }
        return g_wheelSteps.empty() ? -1 : 1;
    }
    // way: -1 skinnier, 1 fatter, 0 back to how it came
    void WheelWidth(int way) {
        const Entity veh = GetPlayerVehicleSafe(true);
        if (!veh.valid()) { return; }
        const int got = WheelStepsRead();
        if (got == 0) { ShowNotification("Reading The Game's Wheel Parts. Press It Again In A Few Seconds", kAccentOn); return; }
        if (got < 0) { ShowNotification("Could Not Read The Game's Wheel Parts", kAccentOff); logLine("TDBBike wheel width: the catalogue could not be read, or has no width steps"); return; }
        static uint32_t s_parts[512];
        const int n = ValMin(512, getVehicleParts(veh, s_parts, 512));
        std::vector<const WheelStep*> on;
        for (const WheelStep& w : g_wheelSteps) { if (std::find(s_parts, s_parts + ValMax(n, 0), w.id) != s_parts + ValMax(n, 0)) { on.push_back(&w); } }
        if (g_wheelVeh != veh) {
            g_wheelVeh = veh;
            g_wheelOwn.clear();
            g_wheelWidth = on.empty() ? 0.0f : on[0]->width;
            for (const WheelStep* w : on) { g_wheelOwn.push_back(w->id); }
        }
        float to = g_wheelWidth;
        if (way != 0) {
            bool found = false;
            for (const WheelStep& w : g_wheelSteps) {
                if ((w.width - g_wheelWidth) * way > 0.004f && (!found || (w.width - to) * way < 0.0f)) { to = w.width; found = true; }
            }
            if (!found) { ShowNotification(way < 0 ? "That's As Skinny As They Go" : "That's As Fat As They Go", kAccentOff); return; }
        }
        for (const WheelStep* w : on) { removeVehiclePart(veh, w->id); }
        int put = 0, no = 0;
        if (way == 0) {
            for (uint32_t id : g_wheelOwn) { if (addVehiclePart(veh, id)) { ++put; } else { ++no; } }
            to = 0.0f;
            for (const WheelStep& w : g_wheelSteps) { if (!g_wheelOwn.empty() && w.id == g_wheelOwn[0]) { to = w.width; } }
        }
        else {
            // one for each slot (front and back can have their own), the nearest to the width wanted
            for (size_t i = 0; i < g_wheelSteps.size();) {
                size_t best = i, k = i;
                for (; k < g_wheelSteps.size() && g_wheelSteps[k].slot == g_wheelSteps[i].slot; ++k) {
                    if (std::fabs(g_wheelSteps[k].width - to) < std::fabs(g_wheelSteps[best].width - to)) { best = k; }
                }
                if (std::fabs(g_wheelSteps[best].width - to) < 0.06f) { if (addVehiclePart(veh, g_wheelSteps[best].id)) { ++put; } else { ++no; } }
                i = k;
            }
        }
        g_wheelWidth = to;
        char m[200] = {};
        sprintf_s(m, sizeof(m), "TDBBike wheel width: model 0x%llX, %d on before, now %+.3f, %d taken, %d refused", static_cast<unsigned long long>(WModelKey(veh)),
            static_cast<int>(on.size()), to, put, no);
        logLine(m);
        if (way != 0 && put == 0) { ShowNotification("Game Rejected That Wheel Width", kAccentOff); return; }
        if (way == 0) { ShowNotification("Wheel Width: Stock", kAccentOn); return; }
        sprintf_s(m, sizeof(m), "Wheel Width: %+.2f", to);
        ShowNotification(m, kAccentOn);
    }
    void WheelsSkinnier() { WheelWidth(-1); }
    void WheelsFatter() { WheelWidth(1); }
    void WheelsStock() { WheelWidth(0); }
    // =========================================================================
    // Bike Life Wheelie and Bike Life Hooligan. The Don Bro's own tunes, on the bike you are on and no other of its kind. Some of its numbers
    // are its own, but most are its model's, shared by every one of that model. So those are only ours while you ride the bike, and are put back
    // the moment you get off, let go of it, or the mod is loaded again. Which record each number is in, and where, was read off a
    // stock Sanchez in the game (build 1.0.2.1). On any other build a bike whose numbers make no sense there is left alone.
    // =========================================================================
    enum HandWay { kHandRecord, kHandVice, kHandDrive, kHandPower };       // a record, ViceHook's own field, the final drive, the engine's power
    // at2: a second place that has to say the same. unit: from the tune's own unit to the game's. lo, hi: what makes sense on a bike, in the game's unit, whichever sign it has
    struct HandKey { const char* key; HandWay way; uint32_t kind, at, at2; float unit, lo, hi, tune[2]; };      // tune: Wheelie, and Hooligan: his Superleggera's, with the wheelie numbers of the first
    constexpr uint32_t kHandLean = 0x53C1E998u, kHandBody = 0xB4E0F8B0u, kHandWheels = 0xEDF48412u, kHandGears = 0x6FDD2F18u, kHandEngine = 0x88D3A1A3u;
    constexpr float kHandDeg = 0.01745329f;
    HandKey g_hand[] = {
        { "leanback", kHandRecord, kHandLean, 0x0C, 0, 1.0f, 0.0f, 500.0f,{ 27.0f, 27.0f } },
        { "wheeliehold", kHandRecord, kHandLean, 0x48, 0, 1.0f, 0.0f, 5000.0f,{ 950.0f, 950.0f } },
        { "leanforward", kHandRecord, kHandLean, 0x08, 0, 1.0f, 0.0f, 500.0f,{ 20.0f, 20.0f } },
        { "stoppiehold", kHandRecord, kHandLean, 0x4C, 0, 1.0f, 0.0f, 5000.0f,{ 52.0f, 52.0f } },
        { "wheelieangle", kHandRecord, kHandLean, 0x38, 0, kHandDeg, 0.0f, 1.6f,{ 10.0f, 10.0f } },
        { "stoppieangle", kHandRecord, kHandLean, 0x3C, 0, -kHandDeg, 0.0f, 1.6f,{ 8.0f, 8.0f } },
        { "maxlean", kHandRecord, kHandLean, 0x14, 0, kHandDeg, 0.1f, 1.6f,{ 53.0f, 60.0f } },
        { "wheelieturn", kHandRecord, kHandLean, 0x40, 0, -1.0f, 0.0f, 200.0f,{ 75.0f, 75.0f } },
        { "leanspeed", kHandRecord, kHandLean, 0x20, 0, 1.0f, 0.05f, 20.0f,{ 1.35f, 1.7f } },
        { "brakes", kHandRecord, kHandWheels, 0xB4, 0, 1.0f, 0.01f, 10.0f,{ 1.2f, 1.4f } },
        { "brakebias", kHandRecord, kHandWheels, 0xB8, 0, 1.0f, 0.0f, 1.0f,{ 0.6f, 0.6f } },
        { "handbrake", kHandRecord, kHandWheels, 0xCC, 0, 1.0f, 0.01f, 10.0f,{ 1.6f, 1.95f } },
        { "rolling", kHandRecord, kHandBody, 0x34, 0, 1.0f, 0.05f, 20.0f,{ 0.95f, 1.0f } },
        { "tipping", kHandRecord, kHandBody, 0x30, 0x3C, 1.0f, 0.05f, 20.0f,{ 1.35f, 1.06f } },
        { "balanceheight", kHandRecord, kHandBody, 0x28, 0, 1.0f, 0.0f, 2.0f,{ 0.14f, 0.14f } },
        { "balanceforward", kHandRecord, kHandBody, 0x24, 0, 1.0f, 0.0f, 2.0f,{ 0.02f, 0.02f } },
        { "weight", kHandVice, 0x4BC594CBu, 0, 0, 1.0f, 20.0f, 3000.0f,{ 165.0f, 190.0f } },
        { "topspeed", kHandVice, 0xB52D7A76u, 0, 0, 1.0f, 5.0f, 200.0f,{ 42.0f, 82.0f } },
        { "finaldrive", kHandDrive, kHandGears, 0x18, 0, 1.0f, 0.1f, 50.0f,{ 2.7f, 5.3f } },        // these two: the record says what the bike was made with, and it gets as many times that
        { "torque", kHandPower, kHandEngine, 0x20, 0, 1.0f, 1.0f, 2000.0f,{ 66.0f, 95.0f } },
    };
    constexpr float kHandGears2 = 5.3f;        // Hooligan's gearing is not a number but goes by the top speed: long enough for it to be reached. Another number than this one in hooligan.txt is that much snappier or longer
    const char* const kHandNames[2] = { "Bike Life Wheelie", "Bike Life Hooligan" };
    constexpr int kHandN = sizeof(g_hand) / sizeof(g_hand[0]), kHandAnchors = 9;       // the first so many have to be there, or nothing is changed
    bool g_handOn = false, g_hoolOn = false;       // the bike you are on has it (the menu rows show it)
    struct HandHeld { Entity veh{}; float was[kHandN] = {}, want[kHandN] = {}; bool set[kHandN] = {}; float power = 1.0f; int which = 0; };
    struct HandPut { uint64_t rec, table, at; float was, put; };
    std::vector<HandPut> g_handPuts;                        // what is in the game's records now, and what was there
    Entity g_handNow{};                                     // for this one
    std::vector<HandHeld> g_handHeld;
    typedef BOOL(*FnHandlingSet)(Entity, uint32_t, float);
    typedef BOOL(*FnHandlingGet)(Entity, uint32_t, float*);
    typedef void (*FnHandlingReset)(Entity);
    typedef BOOL(*FnGameSet)(Entity, const char*, double);
    typedef BOOL(*FnGameGet)(Entity, const char*, double*);

    struct HandRecord { uint64_t at; uint32_t kind, size; };
    // A vehicle's own handling records, with what kind each is. The way in is ViceHook's (src/handling.cpp and patterns.cpp, MIT)
    bool HandRecords(Entity veh, std::vector<HandRecord>& out) {
        typedef void* (*FnGame)(const char*);
        typedef void* (*FnFind)(const char*, int*);
        typedef void* (__fastcall* FnRef)(const Entity*);
        typedef uint8_t* (__fastcall* FnStore)(uint32_t);
        static FnRef s_any = nullptr;
        static FnStore s_store = nullptr;
        static bool s_tried = false;
        out.clear();
        if (!s_tried) {
            s_tried = true;
            const FnGame fn = reinterpret_cast<FnGame>(&GameFnAny);
            const FnFind find = reinterpret_cast<FnFind>(PatternAny());
            void* const ref = fn ? fn("entity.ref") : nullptr;
            uint8_t begins[10] = {};
            const uint8_t want[6] = { 0x56, 0x48, 0x83, 0xEC, 0x20, 0xE8 };
            if (ref && SeatPeek(reinterpret_cast<uint64_t>(ref), begins, sizeof(begins)) && std::memcmp(begins, want, sizeof(want)) == 0) {      // as in SeatFindBars
                int32_t rel = 0;
                std::memcpy(&rel, begins + 6, 4);
                s_any = reinterpret_cast<FnRef>(reinterpret_cast<uint64_t>(ref) + 10 + static_cast<int64_t>(rel));
            }
            int count = 0;
            void* const at = find ? find("89 C8 25 00 00 3E 00 3D 00 00 04 00 75 3A 81 E1 FF FF 01 00 0F AF 0D ? ? ? ? 48 8B 05 ? ? ? ? 83 C1 17 0F B7 04 48 48 3D FF FF 00 00 74 17 48 8B 0D ? ? ? ? 48 0F AF 81 78 01 00 00 48 03 81 70 01 00 00 C3 31 C0 C3 CC CC CC CC CC 56 57 53", &count) : nullptr;
            if (at && count == 1) { s_store = reinterpret_cast<FnStore>(at); }
            if (!s_any || !s_store) {
                char m[160] = {};
                sprintf_s(m, sizeof(m), "TDBBike handling: the way to the records was not found (things %s, records %d)", s_any ? "yes" : "no", count);
                logLine(m);
            }
        }
        if (!s_any || !s_store) { return false; }
        const uint64_t thing = reinterpret_cast<uint64_t>(s_any(&veh));
        uint32_t id = 0;
        if (!thing || !SeatPeek(thing + 0x9C, &id, 4)) { return false; }
        const uint64_t part = reinterpret_cast<uint64_t>(s_store(id));
        uint64_t whose = 0, list = 0;
        int32_t n = 0;
        // the store has to say it is this vehicle's
        if (!part || !SeatPeek(part + 0x08, &whose, 8) || !SeatPeek(part + 0x24, &n, 4) || !SeatPeek(part + 0x28, &list, 8) || (whose & ~0xFull) != (thing & ~0xFull) || n < 1 || n > 64) { return false; }
        std::vector<uint64_t> all(static_cast<size_t>(n));
        if (!SeatPeek(list, all.data(), all.size() * 8)) { return false; }
        for (const uint64_t r : all) {
            uint64_t table = 0, f = 0, desc = 0;
            uint8_t c[8] = {};
            uint32_t kind = 0;
            int32_t rel = 0;
            if (!r || !SeatPeek(r, &table, 8) || !SeatPeek(table + 8, &f, 8) || !SeatPeek(f, c, 8) || c[0] != 0x48 || c[1] != 0x8B || c[2] != 0x05 || c[7] != 0xC3) { continue; }      // mov rax, [there]; ret
            std::memcpy(&rel, c + 3, 4);
            if (!SeatPeek(f + 7 + static_cast<int64_t>(rel), &desc, 8) || !desc || !SeatPeek(desc + 0x68, &kind, 4) || kind == 0) { continue; }
            uint32_t size = 0x300;                                 // up to the next one, as how big each is isn't known
            for (const uint64_t o : all) { if (o > r && o - r < size) { size = static_cast<uint32_t>(o - r); } }
            uint8_t b[0x300];
            while (size > 0x40 && !SeatPeek(r, b, size)) { size -= 0x20; }
            out.push_back(HandRecord{ r, kind, size & ~3u });
        }
        return !out.empty();
    }
    uint64_t HandFind(const std::vector<HandRecord>& all, uint32_t kind, uint32_t where) {
        uint64_t at = 0;
        for (const HandRecord& r : all) {
            if (r.kind != kind || where + 4 > r.size) { continue; }
            if (at) { return 0; }                                  // two of that kind: which one is not known
            at = r.at + where;
        }
        return at;
    }
    bool HandPoke(uint64_t at, float v) {
        SIZE_T put = 0;
        return std::isfinite(v) && WriteProcessMemory(GetCurrentProcess(), reinterpret_cast<void*>(at), &v, 4, &put) && put == 4;
    }
    bool HandSane(int k, float v) { const float a = std::fabs(v); return std::isfinite(v) && a >= g_hand[k].lo && a <= g_hand[k].hi; }
    bool HandRead(const std::vector<HandRecord>& all, int k, float& v) {
        const uint64_t at = HandFind(all, g_hand[k].kind, g_hand[k].at);
        return at && SeatPeek(at, &v, 4) && HandSane(k, v);
    }
    // One of the numbers as the bike has it now, in the game's own unit
    bool HandGet(Entity veh, const std::vector<HandRecord>& all, int k, float& v) {
        const HandKey& h = g_hand[k];
        if (h.way == kHandVice) { const FnHandlingGet get = VhProc<FnHandlingGet>("vehicleHandlingGet"); return get && get(veh, h.kind, &v) && HandSane(k, v); }
        if (h.way == kHandDrive) {
            const FnGameGet get = VhProc<FnGameGet>("gameFieldGet");
            double d = 0.0;
            if (!get || !get(veh, "vehicle.gearbox.final_drive", &d) || !(d > 0.01 && d < 200.0)) { return false; }
            v = static_cast<float>(d);
            return true;
        }
        float other = 0.0f;
        return HandRead(all, k, v) && (h.at2 == 0 || (SeatPeek(HandFind(all, h.kind, h.at2), &other, 4) && std::fabs(other - v) < 1e-4f));
    }
    bool HandSet(Entity veh, const std::vector<HandRecord>& all, int k, float v) {
        const HandKey& h = g_hand[k];
        if (h.way == kHandVice) { const FnHandlingSet set = VhProc<FnHandlingSet>("vehicleHandlingSet"); return set && set(veh, h.kind, v); }
        if (h.way == kHandDrive) { const FnGameSet set = VhProc<FnGameSet>("gameFieldSet"); return set && set(veh, "vehicle.gearbox.final_drive", v); }
        const uint64_t at = h.way == kHandRecord ? HandFind(all, h.kind, h.at) : 0, at2 = h.at2 ? HandFind(all, h.kind, h.at2) : 0;
        return at && (h.at2 == 0 || at2) && HandPoke(at, v) && (h.at2 == 0 || HandPoke(at2, v));
    }
    // What was there before anything of ours. Kept in memory that stays when the mod is loaded again, as the bikes stay as well: a number that
    // reads exactly as we once put it has its stock written down here
    struct HandStock { uint64_t model; int32_t key; float was, put; };
    struct HandStocks { uint64_t mark; int32_t n, pad; HandStock e[4096]; };
    HandStocks* HandBook() {
        static HandStocks* s_book = nullptr;
        if (s_book) { return s_book; }
        constexpr uint64_t kMark = 0x31304B4F4F424454ull;
        char v[40] = {};
        uint64_t mark = 0;
        if (GetEnvironmentVariableA("TDBBIKELIFE_STOCK", v, sizeof(v)) > 0) {
            const uint64_t at = std::strtoull(v, nullptr, 16);
            if (at && SeatPeek(at, &mark, 8) && mark == kMark) { s_book = reinterpret_cast<HandStocks*>(at); return s_book; }
        }
        s_book = static_cast<HandStocks*>(VirtualAlloc(nullptr, sizeof(HandStocks), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
        if (s_book) {
            s_book->mark = kMark;
            sprintf_s(v, sizeof(v), "%llX", static_cast<unsigned long long>(reinterpret_cast<uint64_t>(s_book)));
            SetEnvironmentVariableA("TDBBIKELIFE_STOCK", v);
        }
        return s_book;
    }
    bool HandNear(float a, float b) { return std::fabs(a - b) <= ValMax(1e-6f, std::fabs(b) * 1e-4f); }
    bool HandStockOf(uint64_t model, int k, float& v) {
        const HandStocks* const b = HandBook();
        for (int i = b ? b->n - 1 : -1; i >= 0; --i) { if (b->e[i].model == model && b->e[i].key == k && HandNear(v, b->e[i].put)) { v = b->e[i].was; return true; } }
        return false;
    }
    void HandNote(uint64_t model, int k, float was, float put) {
        HandStocks* const b = HandBook();
        if (!b || HandNear(was, put)) { return; }
        for (int i = 0; i < b->n; ++i) { if (b->e[i].model == model && b->e[i].key == k && HandNear(put, b->e[i].put)) { b->e[i].was = was; return; } }
        if (b->n < 4096) { b->e[b->n++] = HandStock{ model, k, was, put }; }
    }
    // Ours out of the records again. Only where it is still ours, in what is still that record. Needs nothing of the game, so it can be done while the mod goes
    void HandTakeOut() {
        for (const HandPut& p : g_handPuts) {
            uint64_t table = 0;
            float v = 0.0f;
            if (SeatPeek(p.rec, &table, 8) && table == p.table && SeatPeek(p.at, &v, 4) && HandNear(v, p.put)) { HandPoke(p.at, p.was); }
        }
        g_handPuts.clear();
        g_handNow = Entity{};
    }
    void HandPutIn(HandHeld& h, const std::vector<HandRecord>& all) {
        HandTakeOut();
        for (int k = 0; k < kHandN; ++k) {
            const HandKey& g = g_hand[k];
            if (g.way != kHandRecord || !h.set[k]) { continue; }
            for (const uint32_t where : { g.at, g.at2 }) {
                const uint64_t at = where ? HandFind(all, g.kind, where) : 0;
                uint64_t table = 0;
                if (!at || !SeatPeek(at - where, &table, 8)) { continue; }
                if (HandPoke(at, h.want[k])) { g_handPuts.push_back(HandPut{ at - where, table, at, h.was[k], h.want[k] }); }
            }
        }
        g_handNow = h.veh;
    }
    // handling.txt (Wheelie) and hooligan.txt beside settings.cfg, as TDB Garage writes them, take the place of the tunes that are built in
    void HandReadFile(int which) {
        const char* const name = which ? "hooligan.txt" : "handling.txt";
        char path[MAX_PATH + 40] = {}, line[200] = {};
        FILE* f = nullptr;
        if (!GetDataFile(path, sizeof(path), name, false) || fopen_s(&f, path, "r") != 0 || !f) { return; }
        int read = 0;
        while (std::fgets(line, sizeof(line), f)) {
            char* const is = std::strchr(line, '=');
            if (line[0] == '#' || !is) { continue; }
            char* end = is;
            while (end > line && std::isspace(static_cast<unsigned char>(end[-1]))) { --end; }
            *end = '\0';
            char* stop = nullptr;
            const float v = std::strtof(is + 1, &stop);
            if (stop == is + 1 || !std::isfinite(v) || v < 0.0f || v > 5000.0f) { continue; }
            for (HandKey& h : g_hand) { if (std::strcmp(h.key, line) == 0) { h.tune[which] = v; ++read; } }
        }
        std::fclose(f);
        char m[100] = {};
        sprintf_s(m, sizeof(m), "TDBBike handling: %d numbers out of %s", read, name);
        logLine(m);
    }
    // 0 to 4 as in kSeatBikes, or -1 for what is no bike or quad
    int BikeBody(uint64_t key) {
        for (const SeatBike& b : kSeatBikes) { if (ModelKeyFromName(b.name) == key) { return b.body; } }
        std::string donor;
        if (AddOnCarName(key, &donor).empty()) { return -1; }
        return donor == "sanchez" ? 0 : donor == "alvinov1" ? 1 : donor == "nimbe" ? 2 : donor == "blazer4" ? 3 : -1;
    }
    HandHeld* HandHeldOf(Entity veh) {
        for (HandHeld& h : g_handHeld) { if (h.veh == veh) { return &h; } }
        return nullptr;
    }
    float HandTune(const char* key, int which) { for (const HandKey& h : g_hand) { if (std::strcmp(h.key, key) == 0) { return h.tune[which]; } } return 0.0f; }
    void HandSay(int which, const char* what, uint32_t colour) {
        char m[96] = {};
        sprintf_s(m, sizeof(m), "%s: %s", kHandNames[which], what);
        ShowNotification(m, colour);
    }
    // A custom bike's own handling can be one of these tunes already. 0: neither, 1: Wheelie, 2: Hooligan
    std::map<uint64_t, int> g_handOwn;
    bool HandSame(Entity veh, const std::vector<HandRecord>& all, int which) {
        for (int k = 0; k < kHandAnchors; ++k) {
            const HandKey& g = g_hand[k];
            float v = 0.0f;
            if (!HandGet(veh, all, k, v) || std::fabs(v - g.tune[which] * (g.unit < 0.0f && v > 0.0f ? -g.unit : g.unit)) >= 0.001f) { return false; }
        }
        return true;
    }
    int HandOwn(Entity veh) {
        const uint64_t model = WModelKey(veh);
        const auto it = g_handOwn.find(model);
        if (it != g_handOwn.end()) { return it->second; }
        static ULONGLONG s_next = 0;
        const ULONGLONG now = GetTickCount64();
        if (now < s_next || g_handNow.valid() || HandHeldOf(veh)) { return 0; }        // only read while nothing of ours is in there
        s_next = now + 500;
        const int body = AddOnCarName(model).empty() ? -1 : BikeBody(model);
        std::vector<HandRecord> all;
        float v = 0.0f;
        if (body < 0 || body == 3) { return g_handOwn[model] = 0; }
        if (!HandRecords(veh, all) || !HandGet(veh, all, 0, v)) { return 0; }          // not there yet: again in a moment
        return g_handOwn[model] = HandSame(veh, all, 0) ? 1 : HandSame(veh, all, 1) ? 2 : 0;
    }
    // Top speed times gearing of the game's own bike it is built on: how long its gears really are. A custom one's top speed says nothing about that
    constexpr float kHandReach[3] = { 49.2f * 3.5f, 75.5f * 4.5f, 39.0f * 3.5f };
    void BikeHandling(int which) {
        const Entity veh = GetPlayerVehicleSafe(true);
        if (!veh.valid()) { return; }
        const int body = BikeBody(WModelKey(veh));
        if (body < 0 || body == 3) { HandSay(which, body == 3 ? "Not For Quads" : "Get On A Bike First", kAccentOff); return; }
        std::vector<HandRecord> all;
        const uint64_t model = WModelKey(veh);
        if (HandHeld* const held = HandHeldOf(veh)) {
            // back to how it came
            const int old = held->which;
            if (g_handNow == veh) { HandTakeOut(); }
            const FnHandlingReset reset = VhProc<FnHandlingReset>("vehicleHandlingReset");
            if (reset) { reset(veh); }
            for (int k = 0; k < kHandN; ++k) { if (held->set[k] && g_hand[k].way == kHandDrive) { HandSet(veh, all, k, held->was[k]); } }
            if (held->power != 1.0f) { VEHICLE::SET_VEHICLE_CHEAT_POWER_INCREASE(veh, 1.0f); }
            g_handHeld.erase(g_handHeld.begin() + (held - g_handHeld.data()));
            g_handOn = g_hoolOn = false;
            if (old == which) { HandSay(which, "OFF", kAccentOff); return; }      // or else the other one was on: straight over to this one
        }
        HandTakeOut();
        HandReadFile(0);
        HandReadFile(1);
        const bool custom = !AddOnCarName(model).empty();
        if (custom && HandRecords(veh, all) && HandSame(veh, all, which)) {      // without ours on it, it is this one
            g_handOwn[model] = which + 1;
            (which ? g_hoolOn : g_handOn) = true;
            HandSay(which, "ON, It Comes With It", kAccentOn);
            return;
        }
        all.clear();
        if (!HandRecords(veh, all)) { HandSay(which, "Can't Read This Bike", kAccentOff); return; }
        // Every one of the lean and wheelie numbers has to be there, and make sense, before anything is changed
        HandHeld h;
        h.veh = veh;
        h.which = which;
        bool had[kHandN] = {}, same[2] = { true, true }, noted = false;
        float top = 0.0f;
        int missing = -1;
        for (int k = 0; k < kHandN; ++k) {
            const HandKey& g = g_hand[k];
            float own = 0.0f;
            if (g.way == kHandPower) { had[k] = HandRead(all, k, h.was[k]); h.want[k] = g.tune[which]; continue; }
            had[k] = HandGet(veh, all, k, h.was[k]);
            noted = (had[k] && HandStockOf(model, k, h.was[k])) || noted;                     // how it really came, whatever it reads just now
            if (g.key[0] == 't' && g.way == kHandVice && had[k]) { top = h.was[k]; }
            const float unit = g.unit < 0.0f && h.was[k] > 0.0f ? -g.unit : g.unit;          // the way round this bike has it
            h.want[k] = g.tune[which] * unit;
            if (g.way == kHandDrive) {
                had[k] = had[k] && HandRead(all, k, own);
                // Hooligan: as much longer as its top speed is higher, so that it doesn't run out of revs before it gets there
                const float longer = top > 1.0f ? ValMax(0.30f, ValMin(1.10f, top / ValMax(1.0f, HandTune("topspeed", 1)))) : 0.70f;
                const float reach = custom && body < 3 && own > 0.0f ? ValMax(0.30f, ValMin(1.60f, kHandReach[body] / (ValMax(1.0f, HandTune("topspeed", 1)) * own))) : longer;
                h.want[k] = !had[k] ? 0.0f : which ? h.was[k] * reach * g.tune[1] / kHandGears2 : h.was[k] * g.tune[0] / own;
            }
            if (k < kHandAnchors) {
                if (!had[k] && missing < 0) { missing = k; }
                for (int t = 0; t < 2; ++t) { same[t] = same[t] && std::fabs(h.was[k] - g.tune[t] * unit) < 0.001f; }
            }
        }
        if (missing >= 0) {
            char m[160] = {};
            sprintf_s(m, sizeof(m), "TDBBike handling: this bike's %s is not where it should be (reads %.4g). Nothing was changed", g_hand[missing].key, h.was[missing]);
            logLine(m);
            HandSay(which, "Can't Read This Bike", kAccentOff);
            return;
        }
        if (!noted && !custom && (same[0] || same[1])) {                      // it came with these numbers, or an older build of this mod left them in
            HandSay(which, "Bike Has This Tune Already", kAccentOff);
            logLine("TDBBike handling: these numbers were there already. If they should not be, start the game again");
            return;
        }
        int put = 0;
        std::string line = which ? "TDBBike handling: Hooligan: " : "TDBBike handling: Wheelie: ";
        for (int k = 0; k < kHandN; ++k) {
            char one[80] = {};
            bool ok = false;
            if (g_hand[k].way == kHandPower) {
                if (had[k]) { h.power = ValMax(0.3f, ValMin(which ? 5.0f : 3.0f, g_hand[k].tune[which] / h.was[k])); ok = true; }
                sprintf_s(one, sizeof(one), "power x%.2f%s; ", h.power, ok ? "" : " NOT SET");
            }
            else {
                ok = h.set[k] = had[k] && HandSet(veh, all, k, h.want[k]);
                if (ok) { HandNote(model, k, h.was[k], h.want[k]); }
                sprintf_s(one, sizeof(one), "%s %.4g to %.4g%s; ", g_hand[k].key, h.was[k], h.want[k], ok ? "" : " NOT SET");
            }
            if (ok) { ++put; }
            line += one;
            if (line.size() > 170) { logLine(line.c_str()); line = "TDBBike handling: "; }
        }
        if (put > 0) { logLine(line.c_str()); }
        HandPutIn(h, all);
        g_handHeld.push_back(h);
        (which ? g_hoolOn : g_handOn) = true;
        char m[80] = {};
        sprintf_s(m, sizeof(m), "ON (%d Of %d)", put, kHandN);
        HandSay(which, m, kAccentOn);
    }
    void OnBikeWheelie() { BikeHandling(0); }
    void OnBikeHooligan() { BikeHandling(1); }
    // Power lasts a frame. The rest stays, unless the game puts its own back: then ours goes in again
    void TickBikeHandling() {
        static ULONGLONG s_next = 0;
        static int s_lines = 0;
        const Entity veh = GetPlayerVehicleSafe(false);
        HandHeld* const held = veh.valid() ? HandHeldOf(veh) : nullptr;
        const int came = held || !veh.valid() ? 0 : HandOwn(veh);
        g_handOn = held ? held->which == 0 : came == 1;
        g_hoolOn = held ? held->which == 1 : came == 2;
        // the model's own numbers are ours only while you are on the bike
        const bool changed = g_handNow.valid() && (!held || g_handNow != veh);
        if (changed) { HandTakeOut(); }
        if (held && g_handNow != veh) { std::vector<HandRecord> its; if (HandRecords(veh, its)) { HandPutIn(*held, its); } }
        if (held && held->power != 1.0f) { VEHICLE::SET_VEHICLE_CHEAT_POWER_INCREASE(veh, held->power); }
        const ULONGLONG now = GetTickCount64();
        if (now < s_next) { return; }
        s_next = now + 500;
        for (size_t i = 0; i < g_handHeld.size();) { if (ENTITY::DOES_ENTITY_EXIST(g_handHeld[i].veh)) { ++i; } else { g_handHeld.erase(g_handHeld.begin() + static_cast<std::ptrdiff_t>(i)); } }
        HandHeld* const h = veh.valid() ? HandHeldOf(veh) : nullptr;
        std::vector<HandRecord> all;
        if (!h || !HandRecords(veh, all)) { return; }
        for (int k = 0; k < kHandN; ++k) {
            float v = 0.0f;
            if (!h->set[k] || g_hand[k].way == kHandVice || !HandGet(veh, all, k, v) || std::fabs(v - h->want[k]) <= std::fabs(h->want[k]) * 1e-4f) { continue; }
            const bool ok = HandSet(veh, all, k, h->want[k]);
            if (s_lines < 20) {
                ++s_lines;
                char m[160] = {};
                sprintf_s(m, sizeof(m), "TDBBike handling: the game had put %s back to %.4g, %s", g_hand[k].key, v, ok ? "set again" : "and it would not go in again");
                logLine(m);
            }
        }
    }


    // =========================================================================
    // My Garage: keeps your own cars, every part of them (paint, rims, body parts, performance parts), because the game's
    // own delivery app does not bring add-on cars back. One text file: TDBBikeLife\garage.txt (garage.bak is the one before).
    // How the parts are read and put back comes from the ViceHook repo's Garage mod (MIT).
    // =========================================================================
    struct GarageCar {
        uint64_t key = 0;
        std::string name;
        std::vector<uint32_t> parts;
        Entity out{};          // the copy of it in the world now
    };
    std::vector<GarageCar> g_garage;
    std::vector<std::string> g_garageKeep;   // lines of the file that were not understood: written back as they were
    bool g_garageLoaded = false;
    bool g_garageDirty = true;               // the page is built again
    int g_garageSel = 0;
    ULONGLONG g_garageDeleteUntil = 0;

    // The game's model key for a name: the low half of MurmurHash3 x64 128. Names here are folder names, so any length.
    uint64_t ModelKeyFromName(const std::string& name) {
        auto rotl = [](uint64_t x, int r) { return (x << r) | (x >> (64 - r)); };
        auto fmix = [](uint64_t k) {
            k ^= k >> 33; k *= 0xFF51AFD7ED558CCDull;
            k ^= k >> 33; k *= 0xC4CEB9FE1A85EC53ull;
            return k ^ (k >> 33);
            };
        std::string s(name);
        for (char& c : s) { c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); }
        const uint64_t c1 = 0x87C37B91114253D5ull, c2 = 0x4CF5AD432745937Full;
        uint64_t h1 = 0, h2 = 0;
        const size_t len = s.size(), whole = len / 16;
        for (size_t i = 0; i <= whole; ++i) {
            uint8_t b[16] = {};
            const size_t left = len - i * 16;
            std::memcpy(b, s.data() + i * 16, left < 16 ? left : 16);
            uint64_t k1 = 0, k2 = 0;
            std::memcpy(&k1, b, 8);
            std::memcpy(&k2, b + 8, 8);
            k1 *= c1; k1 = rotl(k1, 31); k1 *= c2;
            k2 *= c2; k2 = rotl(k2, 33); k2 *= c1;
            if (i == whole) { h2 ^= k2; h1 ^= k1; break; }   // the tail, zero-filled: mixes the same as the short form
            h1 ^= k1; h1 = rotl(h1, 27); h1 += h2; h1 = h1 * 5 + 0x52DCE729;
            h2 ^= k2; h2 = rotl(h2, 31); h2 += h1; h2 = h2 * 5 + 0x38495AB5;
        }
        h1 ^= len; h2 ^= len;
        h1 += h2; h2 += h1;
        h1 = fmix(h1); h2 = fmix(h2);
        return h1 + h2;
    }
    // An add-on is a folder named after its model, with what it was built on in a text file in it: donor=sanchez, and, if it has
    // one, the name to show: shown=Yamaha YZ450F. This mod's own are in TDBBikeLife\\Bikes, with bike.txt; those of TDB Garage and
    // Czft in carloader\\new, with car.txt. They are read once, as the game takes new ones only when it starts
    struct AddOn { std::string name, donor, shown; uint64_t key; std::string engine; };
    const std::vector<AddOn>& AddOns() {
        static std::vector<AddOn> s_all;
        static bool s_read = false;
        char path[MAX_PATH + 40] = {};
        if (s_read || !g_hModule || GetModuleFileNameA(g_hModule, path, MAX_PATH) == 0) { return s_all; }
        s_read = true;
        const auto line = [](const char* text, const char* key, std::string& to) {
            const size_t n = std::strlen(key);
            if (std::strncmp(text, key, n) != 0) { return; }
            to = text + n;
            while (!to.empty() && std::isspace(static_cast<unsigned char>(to.back()))) { to.pop_back(); }
            if (to.size() > 40) { to.resize(40); }
            };
        const auto look = [&](const std::string& in, const char* file) {
            WIN32_FIND_DATAA fd{};
            const HANDLE h = FindFirstFileA((in + "*").c_str(), &fd);
            if (h == INVALID_HANDLE_VALUE) { return false; }
            do {
                if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0 || fd.cFileName[0] == '.') { continue; }
                AddOn a{ fd.cFileName, "", "", ModelKeyFromName(fd.cFileName) };
                bool there = false;
                for (const AddOn& o : s_all) { there = there || o.key == a.key; }
                if (there) { continue; }
                FILE* f = nullptr;
                if (fopen_s(&f, (in + a.name + "\\" + file).c_str(), "r") == 0 && f) {
                    char text[256] = {};
                    while (std::fgets(text, sizeof(text), f)) { line(text, "donor=", a.donor); line(text, "shown=", a.shown); if (a.shown.empty()) { line(text, "title=", a.shown); } line(text, "engine=", a.engine); }
                    std::fclose(f);
                }
                s_all.push_back(a);
            } while (FindNextFileA(h, &fd));
            FindClose(h);
            return true;
            };
        std::string dir(path);
        // up from the .asi, folder by folder, until one has them in it
        bool own = false, cars = false;
        for (int up = 0; up < 4; ++up) {
            const size_t cut = dir.find_last_of('\\');
            if (cut == std::string::npos) { break; }
            dir.resize(cut);
            if (!own) { own = look(dir + "\\TDBBikeLife\\Bikes\\", "bike.txt"); }
            if (!cars) { cars = look(dir + "\\carloader\\new\\", "car.txt"); }
        }
        return s_all;
    }
    std::string AddOnCarName(uint64_t key, std::string* donor) {
        for (const AddOn& a : AddOns()) {
            if (a.key != key) { continue; }
            if (donor && !a.donor.empty()) { *donor = a.donor; }
            return a.name;
        }
        return "";
    }
    bool SoundTakesOver(uint64_t key);       // with the engine sounds, further down
    uint32_t AddOnTwoStroke(uint64_t key, uint32_t* own) {
        for (const AddOn& a : AddOns()) {
            if (a.key != key) { continue; }
            if (a.donor != "sanchez" && a.donor != "blazer4" && a.donor != "nimbe") { return 0; }      // not a superbike
            char name[64] = {};
            sprintf_s(name, sizeof(name), "%.40s_56776c55", a.name.c_str());        // what its own copy of the Sanchez's part is called
            const uint32_t its = Joaat(name);
            if (own) { *own = its; }
            return a.engine == "2stroke" && !SoundTakesOver(key) ? 0x56776C55u : 0u;
        }
        return 0;
    }
    bool AddOnIsTwoStroke(uint64_t key) {
        for (const AddOn& a : AddOns()) { if (a.key == key) { return a.engine == "2stroke"; } }
        return false;
    }
    // The add-ons that are bikes, mopeds or quads, and that the game really has taken in
    const std::vector<AddOn>& CustomBikes() {
        static std::vector<AddOn> s_bikes;
        static bool s_done = false;
        if (s_done) { return s_bikes; }
        s_done = true;
        for (const AddOn& a : AddOns()) {
            const bool bike = a.donor == "sanchez" || a.donor == "alvinov1" || a.donor == "nimbe" || a.donor == "blazer4";
            if (!bike) { continue; }
            const bool has = ModelValid(a.key);
            char m[200] = {};
            sprintf_s(m, sizeof(m), "TDBBike custom bike: %.60s, built on %.40s: %s", a.name.c_str(), a.donor.c_str(), has ? "ready" : "its files are there, but the game did not take it in");
            logLine(m);
            if (!has) { continue; }
            s_bikes.push_back(a);
            std::string& s = s_bikes.back().shown;
            if (s.empty()) { s = ToUpper(a.name); }
        }
        std::sort(s_bikes.begin(), s_bikes.end(), [](const AddOn& x, const AddOn& y) { return x.shown < y.shown; });
        return s_bikes;
    }
    void SpawnCustomBike(int i) {
        const std::vector<AddOn>& all = CustomBikes();
        if (i >= 0 && i < static_cast<int>(all.size())) { SpawnModelKey(all[static_cast<size_t>(i)].key, all[static_cast<size_t>(i)].shown.c_str()); }
    }
    const std::vector<MenuItem>& GetCustomBikeItems() {
        static std::vector<MenuItem> s_items;
        if (s_items.empty()) {
            const std::vector<AddOn>& all = CustomBikes();
            static const char* const kOn[4][2] = { { "sanchez", "DIRT BIKES" },{ "alvinov1", "SUPERBIKES" },{ "nimbe", "MOPEDS" },{ "blazer4", "QUADS" } };
            for (const auto& on : kOn) {
                bool head = false;
                for (size_t i = 0; i < all.size(); ++i) {
                    if (all[i].donor != on[0]) { continue; }
                    if (!head) { head = true; s_items.push_back(MakeHeader(on[1])); }
                    s_items.push_back(MenuItem{ all[i].shown.c_str(), "Spawns it in front of you.", "Spawn Inside Vehicle puts you straight on it.",
                        ItemKind::Action, PageId::CustomBikes, nullptr, nullptr, SpawnCustomBike, static_cast<int>(i) });
                }
            }
        }
        return s_items;
    }

    std::string CarModelName(uint64_t key) {
        std::string n;
        for (int g = 0; g < kVehicles.count && n.empty(); ++g) {
            for (int i = 0; i < kVehicles.groups[g].count; ++i) {
                if (kVehicles.groups[g].models[i].key == key) { n = kVehicles.groups[g].models[i].name; break; }
            }
        }
        if (n.empty()) { n = AddOnCarName(key); }
        if (n.empty()) { n = "Add-on car"; }
        if (n[0] >= 'a' && n[0] <= 'z') { n[0] = static_cast<char>(n[0] - 32); }
        return n;
    }

    // Written to a new file first, then swapped in, so a crash half way never costs you the garage
    bool SaveGarage() {
        char path[MAX_PATH + 40] = {}, tmp[MAX_PATH + 40] = {}, bak[MAX_PATH + 40] = {};
        if (!GetDataFile(path, sizeof(path), "garage.txt", true) || !GetDataFile(tmp, sizeof(tmp), "garage.tmp", true)
            || !GetDataFile(bak, sizeof(bak), "garage.bak", true)) {
            return false;
        }
        FILE* f = nullptr;
        if (fopen_s(&f, tmp, "w") != 0 || !f) { return false; }
        std::fprintf(f, "# TDB Bike Life garage: car=<model key>|<name>|<parts>. You can change a name here with the game closed.\n");
        for (const GarageCar& c : g_garage) {
            std::fprintf(f, "car=%016llX|%s|", static_cast<unsigned long long>(c.key), c.name.c_str());
            for (size_t i = 0; i < c.parts.size(); ++i) { std::fprintf(f, "%s%08X", i ? "," : "", static_cast<unsigned>(c.parts[i])); }
            std::fprintf(f, "\n");
        }
        for (const std::string& l : g_garageKeep) { std::fprintf(f, "%s\n", l.c_str()); }
        const bool wrote = std::ferror(f) == 0;
        if (std::fclose(f) != 0 || !wrote) { return false; }
        CopyFileA(path, bak, FALSE);   // fails the first time, when there is no garage yet: fine
        return MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING) != 0;
    }
    void LoadGarage() {
        if (g_garageLoaded) { return; }
        g_garageLoaded = true;
        char path[MAX_PATH + 40] = {};
        FILE* f = nullptr;
        if (!GetDataFile(path, sizeof(path), "garage.txt", false) || fopen_s(&f, path, "r") != 0 || !f) { return; }
        std::string text;
        char buf[4096];
        size_t got = 0;
        while ((got = std::fread(buf, 1, sizeof(buf), f)) > 0) { text.append(buf, got); }
        std::fclose(f);
        size_t at = 0;
        while (at < text.size()) {
            size_t end = text.find('\n', at);
            if (end == std::string::npos) { end = text.size(); }
            std::string line = text.substr(at, end - at);
            at = end + 1;
            if (!line.empty() && line.back() == '\r') { line.pop_back(); }
            if (line.empty() || line[0] == '#') { continue; }
            GarageCar c;
            const size_t p1 = line.find('|'), p2 = p1 == std::string::npos ? p1 : line.rfind('|');
            if (line.compare(0, 4, "car=") == 0 && p2 != std::string::npos && p2 > p1) {
                c.key = std::strtoull(line.substr(4, p1 - 4).c_str(), nullptr, 16);
                c.name = line.substr(p1 + 1, p2 - p1 - 1);
                const char* s = line.c_str() + p2 + 1;
                while (*s) {
                    char* next = nullptr;
                    const unsigned long id = std::strtoul(s, &next, 16);
                    if (next == s) { break; }
                    c.parts.push_back(static_cast<uint32_t>(id));
                    s = *next == ',' ? next + 1 : next;
                }
            }
            if (c.key != 0 && !c.name.empty() && !c.parts.empty()) { g_garage.push_back(c); }
            else { g_garageKeep.push_back(line); }
        }
    }

    std::vector<uint32_t> ReadCarParts(Entity v) {
        std::vector<uint32_t> p(1024);
        const int n = getVehicleParts(v, p.data(), static_cast<int>(p.size()));
        p.resize(n > 0 ? ValMin(n, 1024) : 0);
        return p;
    }
    bool SameEnt(const Entity& x, const Entity& y) { return x.a == y.a && x.b == y.b; }

    // Makes V exactly the saved car: off with what it hasn't, then on with everything it has. Returns the parts refused.
    int PutCarParts(Entity v, const std::vector<uint32_t>& want) {
        // a car just made gets its own parts a moment later
        for (int i = 0; i < 120 && ReadCarParts(v).size() <= 3; ++i) { WAIT(0); }
        for (uint32_t id : ReadCarParts(v)) {
            if (std::find(want.begin(), want.end(), id) == want.end()) { removeVehiclePart(v, id); }
        }
        int refused = 0;
        for (uint32_t id : want) { if (!addVehiclePart(v, id)) { ++refused; } }
        return refused;
    }

    // ---- Claim. A tracker is a part like any other, in the slot "tracker", and it is what makes the mod shops send a car
    // away. Claiming takes it off and marks the car as yours and not stolen. The three owner's marks (decorators) and
    // 0x61DEA2C9752A9062 are the ones other open trainers set; ViceHook.log says what each car had.
    constexpr uint32_t kTrackerParts[4] = { 0x8BC8BE8Du, 0xBCD8A25Fu, 0x3A402C7Eu, 0x6CFDDD3Eu };   // basic_tracker, advanced_tracker, integrated_tracker, one with no known name
    bool IsTracker(uint32_t part) {
        return std::find(std::begin(kTrackerParts), std::end(kTrackerParts), part) != std::end(kTrackerParts);
    }
    int CountTrackers(const std::vector<uint32_t>& parts) {
        return static_cast<int>(std::count_if(parts.begin(), parts.end(), IsTracker));
    }
    void YoursMarks(Entity v) {
        VEHICLE::SET_VEHICLE_IS_STOLEN(v, FALSE);
        VEHICLE::SET_VEHICLE_HAS_BEEN_OWNED_BY_PLAYER(v, TRUE);
        vh::invoke<void>(0x61DEA2C9752A9062ull, v, FALSE);          // can't be stolen: stops the tracker's own reports
        DECORATOR::DECOR_SET_BOOL(v, static_cast<int>(0x05C88851u), TRUE);
        DECORATOR::DECOR_SET_BOOL(v, static_cast<int>(0x2819DF1Cu), TRUE);
        DECORATOR::DECOR_SET_BOOL(v, static_cast<int>(0xEFBEAB71u), FALSE);
        VEHICLE::SET_VEHICLE_INFLUENCES_WANTED_LEVEL(v, FALSE);
    }
    // Returns the trackers still on it (0 = clean), -1 when the car could not be read
    int ClaimCar(Entity v) {
        const std::vector<uint32_t> before = ReadCarParts(v);
        if (before.empty()) { return -1; }
        const BOOL stolen = VEHICLE::IS_VEHICLE_STOLEN(v);
        for (uint32_t id : before) { if (IsTracker(id)) { removeVehiclePart(v, id); } }
        YoursMarks(v);
        for (int i = 0; i < 12; ++i) { WAIT(0); }                   // a part comes off a few frames later
        const int left = CountTrackers(ReadCarParts(v));
        char m[200] = {};
        sprintf_s(m, sizeof(m), "TDBBike claim: model 0x%llX, trackers %d before, %d after, stolen %d before, %d after",
            static_cast<unsigned long long>(WModelKey(v)), CountTrackers(before), left, stolen ? 1 : 0, VEHICLE::IS_VEHICLE_STOLEN(v) ? 1 : 0);
        logLine(m);
        return left;
    }
    // What the menu has spawned. The marks go on at once, a tracker comes off a moment later as a new vehicle has no parts to read yet,
    // and for as long as it is around it is looked at now and then: getting on it, or a script, can make it stolen again
    struct Yours { Entity v; int looks, trackers; };
    std::vector<Yours> g_yours;
    void MarkYours(Entity v) {
        YoursMarks(v);
        g_yours.push_back(Yours{ v, 0, 0 });
        if (g_yours.size() > 32) { g_yours.erase(g_yours.begin()); }
    }
    void YoursTick() {
        static ULONGLONG s_next = 0;
        const ULONGLONG now = GetTickCount64();
        if (g_yours.empty() || now < s_next) { return; }
        s_next = now + 250;
        g_yours.erase(std::remove_if(g_yours.begin(), g_yours.end(), [](const Yours& y) { return !ENTITY::DOES_ENTITY_EXIST(y.v); }), g_yours.end());
        for (Yours& y : g_yours) {
            if (y.looks < 40) {
                ++y.looks;
                for (uint32_t id : ReadCarParts(y.v)) { if (IsTracker(id)) { ++y.trackers; removeVehiclePart(y.v, id); } }
                if (y.looks == 8) {
                    char m[160] = {};
                    sprintf_s(m, sizeof(m), "TDBBike spawned: model 0x%llX is yours, %d trackers taken off, stolen: %s", static_cast<unsigned long long>(WModelKey(y.v)), y.trackers, VEHICLE::IS_VEHICLE_STOLEN(y.v) ? "yes" : "no");
                    logLine(m);
                }
            }
            if (VEHICLE::IS_VEHICLE_STOLEN(y.v)) { YoursMarks(y.v); }
        }
    }
    void ClaimThisVehicle() {
        const Entity v = GetPlayerVehicleSafe(true);
        if (!ENTITY::DOES_ENTITY_EXIST(v)) { return; }
        const int left = ClaimCar(v);
        if (left < 0) { ShowNotification("Could Not Read This Vehicle", kAccentOff); }
        else if (left > 0) { ShowNotification("The Tracker Would Not Come Off", kAccentOff); }
        else { ShowNotification("Claimed: It Is Yours, No Tracker", kAccentOn); }
    }
    void ToggleAutoClaim() {
        g_autoClaim = !g_autoClaim;
        SaveConfig();
        ShowNotification(g_autoClaim ? "Auto-Claim: ON" : "Auto-Claim: OFF", g_autoClaim ? kAccentOn : kAccentOff);
    }

    void StoreCar(GarageCar& c, const std::vector<uint32_t>& parts, Entity v, const char* what) {
        const std::vector<uint32_t> before = c.parts;
        c.parts = parts;
        c.out = v;
        g_garageDirty = true;
        if (!SaveGarage()) {
            c.parts = before;
            ShowNotification("Could Not Write garage.txt", kAccentOff);
            return;
        }
        char m[128] = {};
        sprintf_s(m, sizeof(m), "%s: %.60s (%d parts)", what, c.name.c_str(), static_cast<int>(c.parts.size()));
        ShowNotification(m, kAccentOn);
    }
    void SaveCarToGarage() {
        const Entity v = GetPlayerVehicleSafe(true);
        if (!ENTITY::DOES_ENTITY_EXIST(v)) { return; }
        const std::vector<uint32_t> parts = ReadCarParts(v);
        if (parts.empty()) { ShowNotification("Could Not Read This Vehicle", kAccentOff); return; }
        const uint64_t key = WModelKey(v);
        for (GarageCar& c : g_garage) {
            if (c.key == key && SameEnt(c.out, v)) { StoreCar(c, parts, v, "Updated"); return; }
        }
        const std::string base = CarModelName(key);
        std::string name = base;
        for (int n = 2; std::any_of(g_garage.begin(), g_garage.end(), [&](const GarageCar& c) { return c.name == name; }); ++n) {
            name = base + " " + std::to_string(n);
        }
        GarageCar c;
        c.key = key;
        c.name = name;
        c.parts = parts;
        c.out = v;
        g_garage.push_back(c);
        g_garageDirty = true;
        if (!SaveGarage()) {
            g_garage.pop_back();
            ShowNotification("Could Not Write garage.txt", kAccentOff);
            return;
        }
        char m[128] = {};
        sprintf_s(m, sizeof(m), "Saved: %.60s (%d parts)", name.c_str(), static_cast<int>(parts.size()));
        ShowNotification(m, kAccentOn);
    }

    GarageCar* SelectedGarageCar() {
        return g_garageSel >= 0 && g_garageSel < static_cast<int>(g_garage.size()) ? &g_garage[g_garageSel] : nullptr;
    }
    // park: on the nearest road, you walk to it. Else in front of you, with you in it.
    void BringGarageCar(bool park) {
        GarageCar* c = SelectedGarageCar();
        const Entity ped = PLAYER::PLAYER_PED_ID();
        if (!c || !ENTITY::DOES_ENTITY_EXIST(ped)) { return; }
        if (c->out.valid() && ENTITY::DOES_ENTITY_EXIST(c->out) && SameEnt(GetPlayerVehicleSafe(false), c->out)) {
            ShowNotification("You Are Already In It", kAccentAction);
            return;
        }
        if (!LoadVehicleModel(c->key)) {
            ShowNotification("Car Not In The Game (still saved)", kAccentOff);
            return;
        }
        const Vector3 me = ENTITY::GET_ENTITY_COORDS(ped, TRUE);
        Vector3 pos = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(ped, MakeVec(0.0f, 6.0f, 0.0f));
        float above = ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(ped, FALSE);
        if (!(above > 0.0f && above < 3.0f)) { above = 1.0f; }
        pos.z = pos.z - above + 0.4f;
        float heading = ENTITY::GET_ENTITY_HEADING(ped);
        int metres = -1;
        if (park) {
            alignas(16) Vector3 node {};
            alignas(16) float nodeHeading[4] = {};
            const bool road = PATHFIND::GET_CLOSEST_VEHICLE_NODE_WITH_HEADING(me, reinterpret_cast<Any>(&node),
                reinterpret_cast<Any>(nodeHeading), 1, 3.0f, FALSE) != FALSE;
            const float dx = node.x - me.x, dy = node.y - me.y;
            const float away = std::sqrt(dx * dx + dy * dy);
            if (road && away > 4.0f && away < 150.0f) {
                pos = MakeVec(node.x, node.y, node.z + 0.5f);
                heading = nodeHeading[0];
                metres = static_cast<int>(away);
            }
        }
        // only one of each: the old copy goes when the new one comes
        const Entity old = c->out;
        Entity v{};
        const bool made = CreateVehicleAt(c->key, pos, heading, v);
        ModelRelease(c->key);
        if (!made || !ENTITY::DOES_ENTITY_EXIST(v)) { ShowNotification("Spawn Failed", kAccentOff); return; }
        if (old.valid() && ENTITY::DOES_ENTITY_EXIST(old) && WModelKey(old) == c->key) { DeleteVehicleEntity(old); }
        c->out = v;
        const int refused = PutCarParts(v, c->parts);
        if (g_autoClaim) { ClaimCar(v); }
        if (ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(v, FALSE) > 0.8f) { ENTITY::PLACE_ENTITY_ON_GROUND_PROPERLY(v, TRUE); }
        if (!park) { PED::SET_PED_INTO_VEHICLE(ped, v, -1); }
        char m[128] = {};
        if (refused > 0) { sprintf_s(m, sizeof(m), "%.50s: %d parts not in this game", c->name.c_str(), refused); }
        else if (metres >= 0) { sprintf_s(m, sizeof(m), "%.60s delivered, %d m away", c->name.c_str(), metres); }
        else { sprintf_s(m, sizeof(m), "%.60s is here", c->name.c_str()); }
        ShowNotification(m, refused > 0 ? kAccentOff : kAccentOn);
    }
    void SpawnGarageCar() { BringGarageCar(false); }
    void DeliverGarageCar() { BringGarageCar(true); }
    void UpdateGarageCar() {
        GarageCar* c = SelectedGarageCar();
        const Entity v = GetPlayerVehicleSafe(true);
        if (!c || !ENTITY::DOES_ENTITY_EXIST(v)) { return; }
        if (WModelKey(v) != c->key) { ShowNotification("That Is A Different Model", kAccentOff); return; }
        const std::vector<uint32_t> parts = ReadCarParts(v);
        if (parts.empty()) { ShowNotification("Could Not Read This Vehicle", kAccentOff); return; }
        StoreCar(*c, parts, v, "Updated");
    }
    void DeleteGarageCar() {
        GarageCar* c = SelectedGarageCar();
        if (!c) { return; }
        const ULONGLONG now = GetTickCount64();
        if (now > g_garageDeleteUntil) {
            g_garageDeleteUntil = now + 4000;
            ShowNotification("Press Again To Delete It For Good", kAccentOff);
            return;
        }
        g_garageDeleteUntil = 0;
        const GarageCar gone = *c;
        g_garage.erase(g_garage.begin() + g_garageSel);
        if (!SaveGarage()) {
            g_garage.insert(g_garage.begin() + g_garageSel, gone);
            ShowNotification("Could Not Write garage.txt", kAccentOff);
            return;
        }
        g_garageDirty = true;
        g_pageSelection[static_cast<int>(PageId::Garage)] = 0;
        g_pageScroll[static_cast<int>(PageId::Garage)] = 0;
        g_currentPage = PageId::Garage;
        ShowNotification(("Deleted: " + gone.name).c_str(), kAccentOff);
    }
    void OpenGarageCar(int i) {
        g_garageSel = i;
        g_garageDeleteUntil = 0;
        g_pageSelection[static_cast<int>(PageId::GarageCarPage)] = 0;
        g_pageScroll[static_cast<int>(PageId::GarageCarPage)] = 0;
        g_currentPage = PageId::GarageCarPage;
    }

    const std::vector<MenuItem>& GetGarageItems() {
        static std::vector<MenuItem> s_items;
        static std::vector<std::string> s_names, s_counts;
        LoadGarage();
        if (g_garageDirty) {
            g_garageDirty = false;
            s_items.clear();
            s_names.clear();
            s_counts.clear();
            for (const GarageCar& c : g_garage) {
                s_names.push_back(c.name);
                s_counts.push_back(std::to_string(c.parts.size()) + " parts saved.");
            }
            if (!g_garage.empty()) { s_items.push_back(MakeHeader("MY CARS")); }
            for (size_t i = 0; i < g_garage.size(); ++i) {
                s_items.push_back(MakeSubIdx(s_names[i].c_str(), s_counts[i].c_str(), "Deliver, spawn, update or delete it.",
                    OpenGarageCar, static_cast<int>(i)));
            }
            s_items.push_back(MakeHeader("THE CAR YOU ARE IN"));
            s_items.push_back(MakeAction("Claim This Vehicle", "Takes its tracker off and marks it as yours,",
                "so the mod shops let it in.", ClaimThisVehicle));
            s_items.push_back(MakeAction("Save This Vehicle", "Saves the car you are in, with every part on it.",
                "A car from this garage is updated, not doubled.", SaveCarToGarage));
            s_items.push_back(MakeHeader("OPTIONS"));
            s_items.push_back(MakeToggle("Auto-Claim", "Claims every car you deliver or spawn", "from this garage.", &g_autoClaim, ToggleAutoClaim));
        }
        return s_items;
    }
    const std::vector<MenuItem>& GetGarageCarItems() {
        static const std::vector<MenuItem> s_items = {
            MakeHeader("GET IT"),
            MakeAction("Deliver It", "Parks it on the nearest road, so you", "can walk over to it.", DeliverGarageCar),
            MakeAction("Spawn It Here", "Puts it in front of you, with you", "in the driver's seat.", SpawnGarageCar),
            MakeHeader("CHANGE IT"),
            MakeAction("Update Saved Build", "Saves the car you are in over this one.", "Use it after a trip to the mod shop.", UpdateGarageCar),
            MakeAction("Delete From Garage", "Forgets this car. Press it twice.", "", DeleteGarageCar)
        };
        return s_items;
    }
    // Bike Life: everything about how the rider sits, moves and does tricks on a bike
    const std::vector<MenuItem>& GetBikeLifeItems() {
        static const std::vector<MenuItem> kItems = {
            MakeHeader("RIDER & BIKE"),
            MakeToggle("God Mode", "Come off as hard as you like: your rider", "can't get hurt. Off again next time you play.", &g_godMode, ToggleGodMode),
            MakeAction("Fix & Wash Vehicle", "Repairs the one you are on or in,", "and cleans off all the dirt and mud.", RepairCurrentVehicle),
            MakeHeader("RIDING POSITION"),
            MakeToggle("Sit Down In Wheelies", "Keeps your rider on the seat in a wheelie. Superbikes", "get the tricks only. Off and on learns the pose again.", &g_seatWheelie, OnSeatWheelie),
            MakeCycle("Wheelie Sit", "How your rider sits in a wheelie. Balances with the", "bike and hangs off into the turn when you steer.", &g_wheelieSit, 0, 4, 1, kWheelieSits, SaveConfig),
            MakeCycle("Fidgeting", "In a wheelie your rider slides about, regrips the", "bars and shifts their feet. More when it is hard work.", &g_fidget, 0, 3, 1, kFidgets, SaveConfig),
            MakeHeader("TRICKS"),
            MakeCycle("Wheelie Tricks", "In a wheelie: tap B for tricks, hold B to stop.", "Or pick one to do by itself in every wheelie.", &g_seatTrick, 0, kTrickMix, 1, kTrickModes, SaveConfig),
            MakeCycle("Jump Tricks", "In the air: tap B for motocross tricks, hold B to stop.", "Your rider gets back on before you land.", &g_jumpTrick, 0, kJumpMix, 1, kJumpModes, SaveConfig),
            MakeCycle("Trick Speed", "How quickly your rider moves in and out of tricks.", "Quicker on a small jump, to be back on in time.", &g_trickSpeed, 0, 3, 1, kTrickSpeeds, SaveConfig),
            MakeHeader("THE BIKE"),
            MakeToggle("Bike Life Wheelie", "The Don Bro's own wheelie tune, on the bike you are on.", "Off puts it back to how it came. Not for quads.", &g_handOn, OnBikeWheelie),
            MakeToggle("Bike Life Hooligan", "Stupid fast and flicks about, but still wheelies.", "Off puts it back to how it came. Not for quads.", &g_hoolOn, OnBikeHooligan),
            MakeToggle("2-Stroke Engine", "The game's own hidden 2-stroke, on a Sanchez,", "Manchez, Cliffhanger, Street Blazer or RMZ 250.", &g_twoStroke, OnTwoStroke),
            MakeToggle("Always 2-Stroke", "Fits it to any of those when you", "get on. Remembered next time you play.", &g_twoStrokeAlways, OnTwoStrokeAlways),
            MakeAction("Skinnier Wheels", "One step thinner each press, for dirt bikes.", "For the one you are on, until you put it away.", WheelsSkinnier),
            MakeAction("Fatter Wheels", "One step wider each press.", "", WheelsFatter),
            MakeAction("Stock Wheels", "Back to the width it came with.", "", WheelsStock)
        };
        return kItems;
    }


    const std::vector<MenuItem>& GetEngineSoundItems();      // further down, with the player
    const std::vector<MenuItem>& GetVehicleSpawnerItems() {
        static std::vector<MenuItem> s_items;
        if (s_items.empty()) {
            s_items.push_back(MakeHeader("YOUR OWN"));
            s_items.push_back(MakeSub("My Garage", "Your own bikes and cars, saved with every part.", "Deliver or spawn them any time.", PageId::Garage));
            if (!CustomBikes().empty()) { s_items.push_back(MakeSub("Engine Sounds", "Real engine recordings for the custom bikes.", "Pick one for each, or the game's own.", PageId::EngineSounds)); }
            if (!CustomBikes().empty()) { s_items.push_back(MakeSub("Custom Bikes", "Bikes the game never had. Click one and ride it.", "Sits, tricks and handling work on them too.", PageId::CustomBikes)); }
            s_items.push_back(MakeHeader("BASE GAME"));
            const SpawnClass* classes = GetSpawnClasses();
            for (int c = 1; c <= 1; ++c) {          // bikes and quads: this is a bike mod
                s_items.push_back(MenuItem{
                    classes[c].name, classes[c].descLine1, classes[c].descLine2,
                    ItemKind::Submenu, PageId::SpawnGroups, nullptr, nullptr,
                    OpenSpawnClass, c
                    });
            }
            s_items.push_back(MakeHeader("SPAWN OPTIONS"));
            s_items.push_back(MenuItem{
                "Spawn Inside Vehicle",
                "Warps you into the driver's seat of",
                "each vehicle you spawn.",
                ItemKind::Toggle, PageId::VehicleSpawner,
                &g_spawnInVehicle, ToggleSpawnInVehicle
                });
            s_items.push_back(MenuItem{
                "Auto-Delete Previous",
                "Removes your last spawned vehicle",
                "before spawning a new one.",
                ItemKind::Toggle, PageId::VehicleSpawner,
                &g_spawnDeletePrev, ToggleSpawnDeletePrev
                });
            s_items.push_back(MenuItem{
                "Delete Current Vehicle",
                "Removes the vehicle you are currently",
                "sitting in from the world.",
                ItemKind::Action, PageId::VehicleSpawner,
                nullptr, DeleteCurrentVehicle
                });
        }
        return s_items;
    }

    // Categories of the selected class. Rebuilt only when the class changes.
    const std::vector<MenuItem>& GetSpawnGroupItems() {
        static std::vector<MenuItem> s_items;
        static std::vector<std::string> s_labels;
        static std::vector<std::string> s_counts;
        static int s_builtForClass = -1;

        if (s_builtForClass != g_spawnClass) {
            s_builtForClass = g_spawnClass;
            s_items.clear();
            s_labels.clear();
            s_counts.clear();

            std::vector<int> groups;
            for (int g = 0; g < kVehicles.count; ++g) {
                if (ClassifyGroup(kVehicles.groups[g].title) == g_spawnClass) {
                    groups.push_back(g);
                }
            }

            // Fill strings first so the c_str() pointers stay valid
            for (int g : groups) {
                s_labels.push_back(MakeGroupLabel(kVehicles.groups[g].title));
                char buf[48] = {};
                sprintf_s(buf, sizeof(buf), "%d vehicle%s in this category.",
                    VehicleGroup(g).count, VehicleGroup(g).count == 1 ? "" : "s");
                s_counts.push_back(buf);
            }
            for (size_t i = 0; i < groups.size(); ++i) {
                s_items.push_back(MenuItem{
                    s_labels[i].c_str(), s_counts[i].c_str(), "Select to browse and spawn.",
                    ItemKind::Submenu, PageId::SpawnModels, nullptr, nullptr,
                    OpenSpawnGroup, groups[i]
                    });
            }
        }
        return s_items;
    }

    // Vehicles of the selected category. Rebuilt only when the category changes.
    const std::vector<MenuItem>& GetSpawnModelItems() {
        static std::vector<MenuItem> s_items;
        static std::vector<std::string> s_labels;
        static int s_builtForGroup = -1;

        if (s_builtForGroup != g_spawnGroup) {
            s_builtForGroup = g_spawnGroup;
            s_items.clear();
            s_labels.clear();

            if (g_spawnGroup >= 0 && g_spawnGroup < kVehicles.count) {
                const SpawnGroup group = VehicleGroup(g_spawnGroup);
                for (int i = 0; i < group.count; ++i) {
                    std::string label(group.models[i].name);
                    if (!label.empty() && label[0] >= 'a' && label[0] <= 'z') {
                        label[0] = static_cast<char>(label[0] - 32);
                    }
                    s_labels.push_back(label);
                }
                for (int i = 0; i < group.count; ++i) {
                    s_items.push_back(MenuItem{
                        s_labels[i].c_str(),
                        "Spawns this vehicle in front of you.",
                        group.models[i].name,
                        ItemKind::Action, PageId::SpawnModels, nullptr, nullptr,
                        SpawnSelectedModel, i
                        });
                }
            }
        }
        return s_items;
    }

    // =========================================================================
    // Body shape, car values, carry limits, relationship and clothing pieces. They use newer ViceHook functions that are
    // looked up at run time: on an older ViceHook you get a "Needs A Newer ViceHook" toast and nothing else happens.
    // =========================================================================
    template <class F> F VhProc(const char* name) {
        const HMODULE vh = GetModuleHandleW(L"ViceHook.dll");
        return vh ? reinterpret_cast<F>(GetProcAddress(vh, name)) : nullptr;
    }
    const std::vector<MenuItem>& GetWeatherItems() {
        static const std::vector<MenuItem> kItems = {
            MakeSub("Every Weather Type", "All of the game's weather types,", "one row each.", PageId::WeatherTypes),
            MakeHeader("TIME"),
            MakeToggle("Freeze Time", "Keeps the clock where it is now, or at", "the time you pick below.", &g_freezeTime, ToggleFreezeTime),
            MakeCycle("Preset Times", "Left/right sets the clock straight away.", "Shows the current time of day.", &g_timeIdx, 0, kTimeCount - 1, 1, kTimeNames, OnTimeChanged),
            MakeCycle("Change Hour", "Left/right moves the clock one hour at a time.", "Shows the current hour.", &g_hourIdx, 0, 23, 1, kHourNames, OnHourChanged),
            MakeHeader("WEATHER"),
            MakeCycle("Weather", "Left/right switches the weather straight away.", "", &g_weatherIdx, 0, kWeatherCount - 1, 1, kWeatherLabels, ApplyWeather),
            MakeToggle("Freeze Weather", "Keeps the weather as it is now, or the", "one you pick. It stays on next time you play.", &g_freezeWeather, ToggleFreezeWeather),
            MakeAction("Reset Weather", "Hands the weather back to the game", "and takes the freeze off.", ResetWeather)
        };
        return kItems;
    }


    const std::vector<MenuItem>& GetWeatherTypeItems() {
        static std::vector<MenuItem> s_items;
        static std::vector<std::string> s_desc;
        if (s_items.empty()) {
            constexpr int kCount = static_cast<int>(sizeof(kWeatherTypes) / sizeof(kWeatherTypes[0]));
            s_desc.reserve(kCount);
            for (int i = 0; i < kCount; ++i) {
                s_desc.push_back(std::string("Becomes ") + kWeatherTypes[i].becomes + ".");
            }
            for (int i = 0; i < kCount; ++i) {
                s_items.push_back(MakeActionIdx(kWeatherTypes[i].name, s_desc[i].c_str(),
                    "Select to switch to it.", SetAnyWeatherType, i));
            }
        }
        return s_items;
    }

    const std::vector<MenuItem>& GetSettingsItems() {
        static const std::vector<MenuItem> kItems = {
            MakeHeader("SOUND & ALERTS"),
            MakeToggle("Menu Sounds", "Plays a tone on navigation,", "toggles and button presses.", &g_menuSounds, ToggleMenuSounds),
            MakeToggle("Notifications", "Shows the pop-up toasts. Errors", "are always shown.", &g_notifications, ToggleNotifications),
            MakeHeader("APPEARANCE"),
            MakeCycle("Theme Colour", "Changes the menu accent colour.", "", &g_theme, 0, 4, 1, kThemeNames, OnThemeChanged),
            MakeCycle("Title Style", "Script = the original look. Plain uses", "the overlay font. Banner = banner.png.", &g_titleStyle, 0, 2, 1, kTitleStyleNames, SaveConfig),
            MakeHeader("CONTROLS"),
            MakeToggle("Features Work With Menu Open", "Leaning in a wheelie keeps reading your left stick", "while the menu is open.", &g_menuLive, ToggleMenuLive),
            MakeCycle("Menu Key", "The keyboard key that opens the menu", "(RB+X always works).", &g_menuKeyIdx, 0, kMenuKeyCount - 1, 1, kMenuKeyNames, OnMenuKeyChanged),
            MakeHeader("RESET"),
            MakeAction("Reset Settings", "Restores sounds, notifications, theme, title", "style, menu key and Features With Menu Open.", ResetSettings)
        };
        return kItems;
    }

    // Section header rows can't be selected: moving skips over them
    void StepOffHeader(const std::vector<MenuItem>& items, int& selection, int dir) {
        const int n = static_cast<int>(items.size());
        for (int guard = 0; guard < n && items[selection].kind == ItemKind::Header; ++guard) {
            selection = (selection + dir + n) % n;
        }
    }
    int StepSelection(const std::vector<MenuItem>& items, int selection, int dir) {
        const int n = static_cast<int>(items.size());
        int next = selection;
        for (int guard = 0; guard < n; ++guard) {
            next = (next + dir + n) % n;
            if (items[next].kind != ItemKind::Header) {
                return next;
            }
        }
        return selection;
    }
    const std::vector<MenuItem>& GetActivePageItems() {
        switch (g_currentPage) {
        case PageId::BikeLife:
            return GetBikeLifeItems();
        case PageId::VehicleSpawner:
            return GetVehicleSpawnerItems();
        case PageId::SpawnGroups:
            return GetSpawnGroupItems();
        case PageId::SpawnModels:
            return GetSpawnModelItems();
        case PageId::CustomBikes:
            return GetCustomBikeItems();
        case PageId::EngineSounds:
            return GetEngineSoundItems();
        case PageId::Weather:
            return GetWeatherItems();
        case PageId::WeatherTypes:
            return GetWeatherTypeItems();
        case PageId::Garage:
            return GetGarageItems();
        case PageId::GarageCarPage:
            return GetGarageCarItems();
        case PageId::Settings:
            return GetSettingsItems();
        case PageId::Main:
        default:
            return GetMainMenuItems();
        }
    }


    int& GetActivePageSelection() {
        const int idx = static_cast<int>(g_currentPage);
        if (idx >= 0 && idx < static_cast<int>(PageId::Count)) {
            return g_pageSelection[idx];
        }
        return g_pageSelection[0];
    }

    const char* GetActiveBreadcrumb() {
        static char s_crumb[96] = {};
        switch (g_currentPage) {
        case PageId::VehicleSpawner:
            return "MAIN MENU  >  VEHICLE SPAWNER";
        case PageId::Garage:
            return "SPAWNER  >  MY GARAGE";
        case PageId::GarageCarPage: {
            const GarageCar* gc = SelectedGarageCar();
            sprintf_s(s_crumb, sizeof(s_crumb), "GARAGE  >  %.60s", gc ? ToUpper(gc->name).c_str() : "");
            return s_crumb;
        }
        case PageId::SpawnGroups:
            sprintf_s(s_crumb, sizeof(s_crumb), "SPAWNER  >  %s", GetSpawnClasses()[g_spawnClass].crumb);
            return s_crumb;
        case PageId::SpawnModels: {
            const char* groupTitle = (g_spawnGroup >= 0 && g_spawnGroup < kVehicles.count)
                ? kVehicles.groups[g_spawnGroup].title : "";
            sprintf_s(s_crumb, sizeof(s_crumb), "%s  >  %s",
                GetSpawnClasses()[g_spawnClass].crumb,
                ToUpper(MakeGroupLabel(groupTitle)).c_str());
            return s_crumb;
        }
        case PageId::BikeLife:
            return "MAIN MENU  >  TDB BIKE LIFE";
        case PageId::Settings:
            return "MAIN MENU  >  SETTINGS";
        case PageId::CustomBikes:
            return "SPAWNER  >  CUSTOM BIKES";
        case PageId::EngineSounds:
            return "SPAWNER  >  ENGINE SOUNDS";
        case PageId::Weather:
            return "MAIN MENU  >  WEATHER & TIME";
        case PageId::WeatherTypes:
            return "WEATHER  >  EVERY TYPE";
        case PageId::Main:
        default:
            return "MAIN MENU";
        }
    }
    PageId GetParentPage(PageId page) {
        switch (page) {
        case PageId::SpawnModels:
            return PageId::SpawnGroups;
        case PageId::SpawnGroups:
        case PageId::Garage:
        case PageId::CustomBikes:
        case PageId::EngineSounds:
            return PageId::VehicleSpawner;
        case PageId::GarageCarPage:
            return PageId::Garage;
        case PageId::WeatherTypes:
            return PageId::Weather;
        default:
            return PageId::Main;
        }
    }


    // =========================================================================
    // Input Helpers (Keyboard + XInput Controller)
    // =========================================================================
    // Key state from ViceHook's keyboard handler. blockGameKey also hides a key from
    // GetAsyncKeyState (the layer filters it), so the menu's own keys would stop working
    // once they are blocked from the game. The handler still sees blocked keys, so the
    // menu reads those from here, and GetAsyncKeyState is kept as a fallback.
    volatile LONG g_hookKeyDown[256] = {};
    volatile LONG g_hookKeyEdge[256] = {};   // set on a fresh press, cleared when read

    void KeyboardHook(DWORD key, WORD /*repeats*/, BYTE /*scanCode*/, BOOL /*isExtended*/,
        BOOL /*isWithAlt*/, BOOL wasDownBefore, BOOL isUpNow) {
        if (key >= 256) {
            return;
        }
        if (isUpNow) {
            g_hookKeyDown[key] = 0;
        }
        else {
            g_hookKeyDown[key] = 1;
            if (!wasDownBefore) {
                g_hookKeyEdge[key] = 1;
            }
        }
    }

    bool IsKeyDown(int vkCode) {
        if (vkCode < 0 || vkCode >= 256) {
            return false;
        }
        return g_hookKeyDown[vkCode] != 0 || (GetAsyncKeyState(vkCode) & 0x8000) != 0;
    }

    bool IsKeyJustPressed(int vkCode) {
        static bool s_wasDown[256] = {};
        if (vkCode < 0 || vkCode >= 256) {
            return false;
        }
        const bool edge = InterlockedExchange(&g_hookKeyEdge[vkCode], 0) != 0;
        const bool isDown = IsKeyDown(vkCode);
        const bool justPressed = (isDown && !s_wasDown[vkCode]) || edge;
        s_wasDown[vkCode] = isDown;
        return justPressed;
    }

    // Read through ViceHook, which merges XInput and SDL pads and is never blocked by
    // blockGameInput (so the menu keeps working while the game is cut off from the pad).
    WORD GetActiveGamepadButtons() {
        VhPad pad{};
        if (getPadState(&pad)) {
            return pad.buttons;
        }
        return 0;
    }

    // Lag check: every ten seconds on a bike or in a car, how the game is running and how much of that is this menu
    struct LagCheck {
        double began = 0.0, mark = 0.0, tricks = 0.0;
        void Start() { began = SeatMs(); }
        void Tricks(bool end) { if (end) { tricks = SeatMs() - mark; } else { mark = SeatMs(); } }
        ~LagCheck() {
            static double s_was = 0.0, s_from = 0.0, s_worst = 0.0, s_menu = 0.0, s_menuWorst = 0.0, s_tricks = 0.0, s_tricksWorst = 0.0;
            static int s_n = 0, s_slow = 0, s_lines = 0;
            const double now = SeatMs(), frame = began - s_was, menu = now - began;
            const bool on = s_was > 0.0 && frame < 1000.0;
            s_was = began;
            if (!on) { s_n = 0; }
            if (s_n == 0) { s_from = began; s_worst = s_menu = s_menuWorst = s_tricks = s_tricksWorst = 0.0; s_slow = 0; s_n = 1; return; }
            ++s_n;
            s_worst = ValMax(s_worst, frame);
            if (frame > 50.0) { ++s_slow; }
            s_menu += menu;
            s_menuWorst = ValMax(s_menuWorst, menu);
            s_tricks += tricks;
            s_tricksWorst = ValMax(s_tricksWorst, tricks);
            if (began - s_from < 10000.0) { return; }
            if (s_lines < 90 && GetPlayerVehicleSafe(false).valid()) {
                ++s_lines;
                const double n = s_n - 1;
                char m[260] = {};
                sprintf_s(m, sizeof(m), "TDBBike lag check: %.0f fps, slowest frame %.0f ms, %d over 50 ms | this menu %.2f ms a frame (most %.1f), of that the tricks %.2f (most %.1f)",
                    n * 1000.0 / (began - s_from), s_worst, s_slow, s_menu / n, s_menuWorst, s_tricks / n, s_tricksWorst);
                logLine(m);
            }
            s_n = 0;
        }
    };
    // =========================================================================
    // Every Frame
    // =========================================================================
    // =========================================================================
    // If something in here goes wrong, only that part stops for a moment, and the log says exactly where. The menu and the
    // sounds carry on. Faults inside the game's own code are ViceHook's to deal with, as before.
    // =========================================================================
    const char* volatile g_step = "";       // how far the wheelie had got, for the log
    struct Guard { const char* name; int faults; ULONGLONG again; };
    LONG FaultNote(EXCEPTION_POINTERS* x, const char* what) {
        if (!x || !x->ExceptionRecord || !x->ContextRecord) { return EXCEPTION_CONTINUE_SEARCH; }
        const EXCEPTION_RECORD& e = *x->ExceptionRecord;
        const CONTEXT& c = *x->ContextRecord;
        if (e.ExceptionCode != 0xC0000005u && e.ExceptionCode != 0xC000001Du && e.ExceptionCode != 0xC0000094u && e.ExceptionCode != 0xC0000096u) { return EXCEPTION_CONTINUE_SEARCH; }
        const uint64_t base = reinterpret_cast<uint64_t>(g_hModule);
        int32_t pe = 0;
        uint32_t size = 0;
        if (!SeatPeek(base + 0x3C, &pe, 4) || !SeatPeek(base + static_cast<uint64_t>(pe) + 0x50, &size, 4) || c.Rip < base || c.Rip >= base + size) { return EXCEPTION_CONTINUE_SEARCH; }
        char m[600] = {};
        sprintf_s(m, sizeof(m), "TDBBike FAULT in %s (after: %s): 0x%08X at +0x%llX, %s 0x%llX", what, g_step, static_cast<unsigned>(e.ExceptionCode), static_cast<unsigned long long>(c.Rip - base),
            e.NumberParameters > 1 && e.ExceptionInformation[0] == 1 ? "writing" : "reading", static_cast<unsigned long long>(e.NumberParameters > 1 ? e.ExceptionInformation[1] : 0));
        logLine(m);
        sprintf_s(m, sizeof(m), "TDBBike FAULT rax %llX rbx %llX rcx %llX rdx %llX rsi %llX rdi %llX rbp %llX rsp %llX r8 %llX r9 %llX r10 %llX r11 %llX r12 %llX r13 %llX r14 %llX r15 %llX",
            static_cast<unsigned long long>(c.Rax), static_cast<unsigned long long>(c.Rbx), static_cast<unsigned long long>(c.Rcx), static_cast<unsigned long long>(c.Rdx), static_cast<unsigned long long>(c.Rsi), static_cast<unsigned long long>(c.Rdi),
            static_cast<unsigned long long>(c.Rbp), static_cast<unsigned long long>(c.Rsp), static_cast<unsigned long long>(c.R8), static_cast<unsigned long long>(c.R9), static_cast<unsigned long long>(c.R10), static_cast<unsigned long long>(c.R11),
            static_cast<unsigned long long>(c.R12), static_cast<unsigned long long>(c.R13), static_cast<unsigned long long>(c.R14), static_cast<unsigned long long>(c.R15));
        logLine(m);
        uint8_t code[128] = {};
        if (SeatPeek(c.Rip - 64, code, sizeof(code))) {
            int n = sprintf_s(m, sizeof(m), "TDBBike FAULT code, 64 before it and 64 from it:");
            for (const uint8_t b : code) { n += sprintf_s(m + n, sizeof(m) - static_cast<size_t>(n), " %02X", b); }
            logLine(m);
        }
        // who called it: whatever on the stack points into this file
        uint64_t stack[256] = {};
        if (SeatPeek(c.Rsp, stack, sizeof(stack))) {
            int n = sprintf_s(m, sizeof(m), "TDBBike FAULT called from:"), found = 0;
            for (const uint64_t v : stack) { if (v > base + 0x1000 && v < base + size && found < 24) { ++found; n += sprintf_s(m + n, sizeof(m) - static_cast<size_t>(n), " +%llX", static_cast<unsigned long long>(v - base)); } }
            logLine(m);
        }
        return EXCEPTION_EXECUTE_HANDLER;
    }
    // Nothing in this one may need tidying up after, or the compiler refuses it
    __declspec(noinline) bool FaultRun(void (*what)(), const char* name) {
        __try { what(); return true; }
        __except (FaultNote(GetExceptionInformation(), name)) { return false; }
    }
    void Guarded(void (*what)(), Guard& g) {
        if (g.faults > 0 && (g.faults > 3 || GetTickCount64() < g.again)) { return; }
        if (FaultRun(what, g.name)) { return; }
        ++g.faults;
        g.again = GetTickCount64() + 3000;
        g_seatBusy.store(false);
        for (float& v : g_trickIn) { v = 0.0f; }
        g_whip = 0.0f;
        SeatOff();
        char m[160] = {};
        sprintf_s(m, sizeof(m), "TDBBike: %s stopped, %s", g.name, g.faults > 3 ? "and stays off until the mod is loaded again" : "trying again in 3 seconds");
        logLine(m);
        if (g.faults > 3) { ShowNotification("Part Of The Mod Stopped, See The Log", kAccentOff); }
    }
    void MaintainActiveFeatures() {
        LagCheck lag;
        lag.Start();
        if (!ENTITY::DOES_ENTITY_EXIST(PLAYER::PLAYER_PED_ID())) {
            return;
        }
        if (g_godMode) { ApplyGodMode(PLAYER::PLAYER_PED_ID(), true); }      // every frame: a new body after dying doesn't have it
        static Guard s_part[7] = { { "weather", 0, 0 },{ "2-stroke", 0, 0 },{ "handling", 0, 0 },{ "air time", 0, 0 },{ "whose body", 0, 0 },{ "wheelie sit", 0, 0 },{ "other bodies", 0, 0 } };
        Guarded(TickWeather, s_part[0]);
        Guarded(TickTwoStroke, s_part[1]);
        Guarded(TickBikeHandling, s_part[2]);
        lag.Tricks(false);
        Guarded(TickAirTime, s_part[3]);
        Guarded(SeatWho, s_part[4]);
        Guarded(TickSeatWheelie, s_part[5]);
        Guarded(SeatNotOthers, s_part[6]);
        lag.Tricks(true);
    }


    // Keys kept from the game while the menu is open (blockGameKey, renewed every frame).
    // The first group is the menu's own keys, so they never act in game as well. The
    // second group is a guess from GTA V's default bindings (weapon wheel, crouch): if
    // this game binds them elsewhere, change or add virtual-key codes here. WASD and the
    // mouse are left alone so you can still move, look and shoot.
    const int kBlockedKeys[] = {
        VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT, VK_RETURN, VK_BACK,
        VK_NUMPAD0, VK_NUMPAD2, VK_NUMPAD4, VK_NUMPAD5, VK_NUMPAD6, VK_NUMPAD8,
        VK_TAB, VK_LCONTROL
    };

    // After the menu closes, keep blocking until the blocked buttons and keys are let go
    // (plus a short grace period). Otherwise the B press that closes the menu is still
    // held on the next frame and the game takes it as a new press (crouch).
    ULONGLONG g_releaseBlockUntil = 0;

    bool BlockedInputStillHeld() {
        constexpr WORD kPadNav = XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_DOWN |
            XINPUT_GAMEPAD_DPAD_LEFT | XINPUT_GAMEPAD_DPAD_RIGHT |
            XINPUT_GAMEPAD_A | XINPUT_GAMEPAD_B;
        if ((GetActiveGamepadButtons() & kPadNav) != 0) {
            return true;
        }
        for (int vk : kBlockedKeys) {
            if (IsKeyDown(vk)) {
                return true;
            }
        }
        return IsKeyDown(MenuKey());
    }

    void SuppressGameControls() {
        const ULONGLONG now = GetTickCount64();

        if (g_menuOpen) {
            g_releaseBlockUntil = now + 200;
        }
        else {
            if (g_releaseBlockUntil == 0) {
                return;
            }
            if (BlockedInputStillHeld()) {
                g_releaseBlockUntil = now + 200;
            }
            else if (now >= g_releaseBlockUntil) {
                g_releaseBlockUntil = 0;
                return;
            }
        }

        // Pad: ViceHook can only keep the d-pad, A and B from the game (the sticks,
        // triggers, bumpers, X and Y always reach it), which leaves movement, camera and
        // triggers working. The phone, and probably the weapon wheel, sit on the d-pad.
        blockGameInput(VH_BLOCK_PAD_NAV);

        for (int vk : kBlockedKeys) {
            blockGameKey(vk);
        }
        blockGameKey(MenuKey());   // the menu key itself (changeable in Settings)
    }

    // =========================================================================
    // Menu Sounds
    // Short tones generated in memory and played through Windows, so no audio files are
    // needed. They follow the Windows volume, not the game's. Turn them off in Settings
    // (g_menuSounds), or change kMenuSoundVolume (0.0 .. 1.0).
    // =========================================================================
    constexpr float kMenuSoundVolume = 0.15f;

    enum class Sfx { Nav = 0, Select, Back, ToggleOn, ToggleOff, Open, Close, Error, Count };

    struct ToneNote {
        float freq;
        int ms;
    };

    // Builds a mono 16-bit WAV of the notes in malloc'd memory. It is deliberately never
    // freed: a sound still playing when the plugin reloads must not lose its data.
    uint8_t* BuildSfx(const std::vector<ToneNote>& notes) {
        constexpr int kRate = 44100;
        constexpr float kPi = 3.14159265f;
        std::vector<int16_t> pcm;
        for (const ToneNote& note : notes) {
            const int count = kRate * note.ms / 1000;
            for (int i = 0; i < count; ++i) {
                const float t = static_cast<float>(i) / static_cast<float>(kRate);
                const float attack = ValMin(1.0f, static_cast<float>(i) / (0.003f * static_cast<float>(kRate)));
                const float decay = std::pow(1.0f - static_cast<float>(i) / static_cast<float>(count), 1.3f);
                const float v = std::sin(2.0f * kPi * note.freq * t) * attack * decay * kMenuSoundVolume;
                pcm.push_back(static_cast<int16_t>(v * 32767.0f));
            }
        }

        const uint32_t dataBytes = static_cast<uint32_t>(pcm.size() * sizeof(int16_t));
        const uint32_t total = 44 + dataBytes;
        uint8_t* wav = static_cast<uint8_t*>(std::malloc(total));
        if (!wav) {
            return nullptr;
        }

        auto put32 = [&](size_t at, uint32_t v) { std::memcpy(wav + at, &v, 4); };
        auto put16 = [&](size_t at, uint16_t v) { std::memcpy(wav + at, &v, 2); };
        std::memcpy(wav + 0, "RIFF", 4);
        put32(4, total - 8);
        std::memcpy(wav + 8, "WAVEfmt ", 8);
        put32(16, 16);
        put16(20, 1);                       // PCM
        put16(22, 1);                       // mono
        put32(24, kRate);
        put32(28, kRate * 2);
        put16(32, 2);
        put16(34, 16);
        std::memcpy(wav + 36, "data", 4);
        put32(40, dataBytes);
        std::memcpy(wav + 44, pcm.data(), dataBytes);
        return wav;
    }

    void PlayMenuSound(Sfx sfx) {
        if (!g_menuSounds) {
            return;
        }

        static uint8_t* s_sounds[static_cast<int>(Sfx::Count)] = {};
        static bool s_built = false;
        if (!s_built) {
            s_built = true;
            s_sounds[static_cast<int>(Sfx::Nav)] = BuildSfx({ { 700.0f, 22 } });
            s_sounds[static_cast<int>(Sfx::Select)] = BuildSfx({ { 440.0f, 35 },{ 660.0f, 55 } });
            s_sounds[static_cast<int>(Sfx::Back)] = BuildSfx({ { 330.0f, 40 },{ 220.0f, 60 } });
            s_sounds[static_cast<int>(Sfx::ToggleOn)] = BuildSfx({ { 330.0f, 40 },{ 495.0f, 70 } });
            s_sounds[static_cast<int>(Sfx::ToggleOff)] = BuildSfx({ { 495.0f, 40 },{ 330.0f, 70 } });
            s_sounds[static_cast<int>(Sfx::Open)] = BuildSfx({ { 262.0f, 45 },{ 330.0f, 45 },{ 392.0f, 70 } });
            s_sounds[static_cast<int>(Sfx::Close)] = BuildSfx({ { 392.0f, 45 },{ 330.0f, 45 },{ 262.0f, 70 } });
            s_sounds[static_cast<int>(Sfx::Error)] = BuildSfx({ { 160.0f, 70 },{ 120.0f, 110 } });
        }

        const uint8_t* data = s_sounds[static_cast<int>(sfx)];
        if (data) {
            // Async: returns at once, and a new sound cuts off the previous one
            PlaySoundA(reinterpret_cast<LPCSTR>(data), nullptr, SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
        }
    }

    // Steps a Cycle item's value (wrapping) and runs its change callback
    void AdjustCycle(const MenuItem& item, int dir) {
        if (item.cycleValue == nullptr) {
            return;
        }
        int v = *item.cycleValue + dir * item.cycleStep;
        if (v > item.cycleMax) {
            v = item.cycleMin;
        }
        else if (v < item.cycleMin) {
            v = item.cycleMax;
        }
        *item.cycleValue = v;
        if (item.onActivate != nullptr) {
            item.onActivate();
        }
    }

    void UpdateMenuInput() {
        const WORD currButtons = GetActiveGamepadButtons();
        const WORD justPressedButtons = static_cast<WORD>(currButtons & ~g_prevPadButtons);
        g_prevPadButtons = currButtons;

        // Open / Close Menu: menu key (F1 by default) or RB + X
        const bool keyToggleMenu = IsKeyJustPressed(MenuKey());
        const bool rbHeld = (currButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
        const bool xHeld = (currButtons & XINPUT_GAMEPAD_X) != 0;
        const bool padToggleMenu =
            (rbHeld && ((justPressedButtons & XINPUT_GAMEPAD_X) != 0)) ||
            (xHeld && ((justPressedButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0));

        if (keyToggleMenu || padToggleMenu) {
            g_menuOpen = !g_menuOpen;
            PlayMenuSound(g_menuOpen ? Sfx::Open : Sfx::Close);
            ShowNotification(
                g_menuOpen ? "TDB Bike Life: OPEN" : "TDB Bike Life: CLOSED",
                kAccentAction
            );
            return;
        }

        if (!g_menuOpen) {
            for (int k = 0; k < 256; ++k) {
                g_hookKeyEdge[k] = 0;   // game keypresses while closed must not move the menu
            }
            return;
        }

        const auto& items = GetActivePageItems();
        if (items.empty()) {
            return;
        }
        int& selection = GetActivePageSelection();
        const int itemCount = static_cast<int>(items.size());

        // Up / Down Navigation (edge-triggered + smooth hold-to-scroll)
        const bool upJust =
            IsKeyJustPressed(VK_UP) ||
            IsKeyJustPressed(VK_NUMPAD8) ||
            ((justPressedButtons & XINPUT_GAMEPAD_DPAD_UP) != 0);

        const bool downJust =
            IsKeyJustPressed(VK_DOWN) ||
            IsKeyJustPressed(VK_NUMPAD2) ||
            ((justPressedButtons & XINPUT_GAMEPAD_DPAD_DOWN) != 0);

        const bool upHeld =
            IsKeyDown(VK_UP) ||
            IsKeyDown(VK_NUMPAD8) ||
            ((currButtons & XINPUT_GAMEPAD_DPAD_UP) != 0);

        const bool downHeld =
            IsKeyDown(VK_DOWN) ||
            IsKeyDown(VK_NUMPAD2) ||
            ((currButtons & XINPUT_GAMEPAD_DPAD_DOWN) != 0);

        // Read every frame so the edge state stays current
        const bool leftJust =
            IsKeyJustPressed(VK_LEFT) ||
            IsKeyJustPressed(VK_NUMPAD4) ||
            ((justPressedButtons & XINPUT_GAMEPAD_DPAD_LEFT) != 0);
        const bool rightJust =
            IsKeyJustPressed(VK_RIGHT) ||
            IsKeyJustPressed(VK_NUMPAD6) ||
            ((justPressedButtons & XINPUT_GAMEPAD_DPAD_RIGHT) != 0);

        const ULONGLONG now = GetTickCount64();
        const int selectionBefore = selection;
        if (selection < 0 || selection >= itemCount) { selection = 0; }
        StepOffHeader(items, selection, 1);
        if (upJust) {
            selection = StepSelection(items, selection, -1);
            g_nextNavTick = now + 260;
        }
        else if (downJust) {
            selection = StepSelection(items, selection, 1);
            g_nextNavTick = now + 260;
        }
        else if (upHeld && now >= g_nextNavTick) {
            selection = StepSelection(items, selection, -1);
            g_nextNavTick = now + 110;
        }
        else if (downHeld && now >= g_nextNavTick) {
            selection = StepSelection(items, selection, 1);
            g_nextNavTick = now + 110;
        }
        if (selection != selectionBefore) {
            PlayMenuSound(Sfx::Nav);
        }
        else if ((leftJust || rightJust) && items[selection].kind == ItemKind::Cycle) {
            AdjustCycle(items[selection], rightJust ? 1 : -1);
            PlayMenuSound(Sfx::Select);
        }

        // Select / Activate: Enter / Numpad 5 / A
        const bool selectPressed =
            IsKeyJustPressed(VK_RETURN) ||
            IsKeyJustPressed(VK_NUMPAD5) ||
            ((justPressedButtons & XINPUT_GAMEPAD_A) != 0);

        if (selectPressed) {
            const MenuItem& chosen = items[selection];
            if (chosen.kind == ItemKind::Cycle) {
                AdjustCycle(chosen, 1);   // A / Enter steps forward
                PlayMenuSound(Sfx::Select);
                return;
            }
            if (chosen.kind == ItemKind::Toggle && chosen.toggleState != nullptr && chosen.onActivate != nullptr) {
                // Judge the sound by what happened: on, off, or nothing changed (error)
                const bool before = *chosen.toggleState;
                chosen.onActivate();
                const bool after = *chosen.toggleState;
                PlayMenuSound(after == before ? Sfx::Error : (after ? Sfx::ToggleOn : Sfx::ToggleOff));
                return;
            }

            PlayMenuSound(Sfx::Select);   // before the call: spawning waits for the game

            if (chosen.onActivateIndexed != nullptr) {
                chosen.onActivateIndexed(chosen.param);
            }
            else if (chosen.kind == ItemKind::Submenu && chosen.onActivate == nullptr) {
                g_currentPage = chosen.targetPage;
            }
            else if (chosen.onActivate != nullptr) {
                chosen.onActivate();
            }
            return;
        }

        // Back / Close: Backspace / Numpad 0 / B
        const bool backPressed =
            IsKeyJustPressed(VK_BACK) ||
            IsKeyJustPressed(VK_NUMPAD0) ||
            ((justPressedButtons & XINPUT_GAMEPAD_B) != 0);

        if (backPressed) {
            if (g_currentPage != PageId::Main) {
                g_currentPage = GetParentPage(g_currentPage);
                PlayMenuSound(Sfx::Back);
            }
            else {
                g_menuOpen = false;
                PlayMenuSound(Sfx::Close);
                ShowNotification("TDB Bike Life: CLOSED", kAccentAction);
            }
        }
    }

    // =========================================================================
    // Menu Renderer (Vice City 80s Hot-Pink & Black Card Style)
    // =========================================================================
    void RenderMenu() {
        if (!g_menuOpen) {
            return;
        }

        const auto& items = GetActivePageItems();
        if (items.empty()) {
            return;
        }

        const int itemCount = static_cast<int>(items.size());
        int& selection = GetActivePageSelection();
        if (selection < 0 || selection >= itemCount) {
            selection = 0;
        }
        StepOffHeader(items, selection, 1);

        // Scrolling window so long pages (vehicle lists) stay on screen
        const int visibleCount = ValMin(itemCount, kMaxVisibleRows);
        int scrollStart = 0;
        {
            const int pageIdx = static_cast<int>(g_currentPage);
            int& scroll = g_pageScroll[(pageIdx >= 0 && pageIdx < static_cast<int>(PageId::Count)) ? pageIdx : 0];
            if (selection < scroll) {
                scroll = selection;
            }
            if (selection >= scroll + visibleCount) {
                scroll = selection - visibleCount + 1;
            }
            scroll = ValMax(0, ValMin(scroll, itemCount - visibleCount));
            // keep a section heading in view when the row right under it is the first one shown
            while (scroll > 0 && items[scroll - 1].kind == ItemKind::Header
                && selection < scroll - 1 + visibleCount) {
                --scroll;
            }
            scrollStart = scroll;
        }

        const float listHeight = static_cast<float>(visibleCount) * kRowHeight;
        const float headerH = HeaderHeight();
        const float totalCardHeight = headerH + listHeight + kFooterHeight;

        // 1. Main Card Outer Border + Deep Black Background
        DrawOutlinedBox(kMenuX, kMenuY, kMenuWidth, totalCardHeight, kMenuBg, kVicePink);

        // 2. Neon Hot-Pink Title Banner + Crisp White Divider Strip
        drawRect(kMenuX, kMenuY, kMenuWidth, headerH, kVicePink);
        drawRect(kMenuX, kMenuY + headerH - 0.0025f, kMenuWidth, 0.0025f, kPureWhite);

        // Centered Vice City script title in pure white with deep black 3D shadow
        RenderViceCityHeaderTitle();

        // Section breadcrumb bar cleanly spaced below the title
        drawText(
            GetActiveBreadcrumb(),
            kMenuX + kRowTextPadX,
            kMenuY + 0.048f + (headerH - kHeaderHeight),
            kHeaderSubScale,
            kPureWhite,
            kBodyFont
        );

        // 3. Menu Rows
        float rowY = kMenuY + headerH;
        for (int i = scrollStart; i < scrollStart + visibleCount; ++i) {
            const MenuItem& item = items[i];
            const bool isSelected = (i == selection);

            if (item.kind == ItemKind::Header) {
                drawText(item.label, kMenuX + kRowTextPadX, rowY + kRowTextPadY + 0.002f, kRowTextScale * 0.78f, kVicePink, kBodyFont);
                drawRect(kMenuX + kRowTextPadX, rowY + kRowHeight - 0.0035f, kMenuWidth - 2.0f * kRowTextPadX, 0.0014f, kVicePink);
                rowY += kRowHeight;
                continue;
            }

            if (isSelected) {
                drawRect(kMenuX, rowY, kMenuWidth, kRowHeight, kSelectedRowBg);
            }

            const uint32_t labelColor = isSelected ? kSelectedText : kNormalText;
            drawText(
                item.label,
                kMenuX + kRowTextPadX,
                rowY + kRowTextPadY,
                kRowTextScale,
                labelColor,
                kBodyFont
            );

            // Right-side indicator (Submenu arrow or [ON] / [OFF] state)
            if (item.kind == ItemKind::Submenu) {
                const uint32_t arrowColor = isSelected ? kSelectedText : kVicePink;
                drawText(
                    ">",
                    kMenuX + kMenuWidth - 0.018f,
                    rowY + kRowTextPadY,
                    kRowTextScale,
                    arrowColor,
                    kBodyFont
                );
            }
            else if (item.kind == ItemKind::Cycle && item.cycleValue != nullptr) {
                char valueText[32] = {};
                if (item.cycleNames != nullptr) {
                    sprintf_s(valueText, sizeof(valueText), "%.31s", item.cycleNames[*item.cycleValue - item.cycleMin]);
                }
                else {
                    sprintf_s(valueText, sizeof(valueText), "%d", *item.cycleValue);
                }
                const uint32_t valueColor = isSelected ? kSelectedText : kNormalText;
                const uint32_t arrowColor = isSelected ? kSelectedText : kVicePink;
                drawText("<", kMenuX + kMenuWidth - 0.094f, rowY + kRowTextPadY, kRowTextScale, arrowColor, kBodyFont);
                drawText(valueText, kMenuX + kMenuWidth - 0.056f, rowY + kRowTextPadY, kRowTextScale, valueColor, 1);   // centred
                drawText(">", kMenuX + kMenuWidth - 0.018f, rowY + kRowTextPadY, kRowTextScale, arrowColor, kBodyFont);
            }
            else if (item.kind == ItemKind::Toggle && item.toggleState != nullptr) {
                const bool enabled = *(item.toggleState);
                const char* badgeText = enabled ? "[ON]" : "[OFF]";
                uint32_t badgeColor = enabled ? kStateOnColor : kStateOffColor;
                if (isSelected && !enabled) {
                    badgeColor = kSelectedText;
                }
                drawText(
                    badgeText,
                    kMenuX + kMenuWidth - 0.036f,
                    rowY + kRowTextPadY,
                    kRowTextScale,
                    badgeColor,
                    kBodyFont
                );
            }

            rowY += kRowHeight;
        }

        // 4. Hot-Pink Footer Bar (Controls hint + Counter)
        const float footerY = kMenuY + headerH + listHeight;
        drawRect(kMenuX, footerY, kMenuWidth, kFooterHeight, kVicePink);

        static char s_mainHint[40] = {};
        sprintf_s(s_mainHint, sizeof(s_mainHint), "RB+X / %s TOGGLE", kMenuKeyNames[g_menuKeyIdx]);
        const char* footerHint = (g_currentPage == PageId::Main)
            ? s_mainHint
            : (items[selection].kind == ItemKind::Cycle ? "< > CHANGE  •  B BACK" : "A / ENTER SELECT  •  B BACK");
        drawText(
            footerHint,
            kMenuX + kRowTextPadX,
            footerY + 0.006f,
            kFooterTextScale,
            kPureWhite,
            kBodyFont
        );

        char counterBuf[24] = {};
        int shownIndex = selection + 1;
        int shownCount = itemCount;
        for (int h = 0; h < itemCount; ++h) {
            if (items[h].kind == ItemKind::Header) {
                --shownCount;
                if (h < selection) { --shownIndex; }
            }
        }
        sprintf_s(counterBuf, sizeof(counterBuf), "%d / %d", shownIndex, shownCount);
        drawText(
            counterBuf,
            kMenuX + kMenuWidth - 0.036f,
            footerY + 0.006f,
            kFooterTextScale,
            kPureWhite,
            kBodyFont
        );

        // 5. Separated Description Box Below Footer
        const float descY = footerY + kFooterHeight + kDescGapY;
        DrawOutlinedBox(kMenuX, descY, kMenuWidth, kDescHeight, kMenuBg, kVicePinkDim);
        drawRect(kMenuX + 0.005f, descY + 0.006f, kDescBarWidth, kDescHeight - 0.012f, kVicePink);

        const MenuItem& activeItem = items[selection];
        drawText(
            activeItem.descLine1,
            kMenuX + 0.014f,
            descY + 0.007f,
            kDescTextScale,
            kNormalText,
            kBodyFont
        );
        drawText(
            activeItem.descLine2,
            kMenuX + 0.014f,
            descY + 0.025f,
            kDescTextScale,
            kNormalText,
            kBodyFont
        );
    }
    // =========================================================================
    // Script Entry Point
    // =========================================================================
    // TDB Hook has all of this in it already, and both would hold the same rider and open on the same buttons. So with that one
    // loaded this mod stays out of the way.
    bool HookIsLoaded() {
        static ULONGLONG s_next = 0;
        static bool s_there = false;
        const ULONGLONG now = GetTickCount64();
        if (now < s_next) { return s_there; }
        s_next = now + 2000;
        s_there = GetModuleHandleA("TDBHook.asi") != nullptr;
        typedef int (*FnCount)();
        typedef int (*FnInfo)(int, char*, int, uint32_t*);
        const FnCount count = VhProc<FnCount>("getPluginCount");
        const FnInfo info = VhProc<FnInfo>("getPluginInfo");
        for (int i = 0, n = count && info ? count() : 0; i < n && !s_there; ++i) {
            char name[64] = {};
            uint32_t error = 1;
            if (info(i, name, sizeof(name), &error) > 0 && error == 0 && _stricmp(name, "TDBHook.asi") == 0) { s_there = true; }
        }
        return s_there;
    }

    // Shows a line once, after the player has been in the world for a moment (so it is not lost behind a loading screen).
    void AnnounceLoaded(bool hook) {
        static int s_announced = -1;
        static ULONGLONG s_readySince = 0;
        if (s_announced == (hook ? 1 : 0)) {
            return;
        }
        if (!ENTITY::DOES_ENTITY_EXIST(PLAYER::PLAYER_PED_ID())) {
            s_readySince = 0;
            return;
        }
        const ULONGLONG now = GetTickCount64();
        if (s_readySince == 0) {
            s_readySince = now;
        }
        if (now - s_readySince < 2500) {
            return;
        }
        s_announced = hook ? 1 : 0;
        if (hook) {
            logLine("TDBBike: TDB Hook is loaded and has Bike Life in it already, so TDB Bike Life does nothing. Take TDBHook.asi out of the mods folder to use it");
            ShowNotification("TDB Bike Life Is Off: TDB Hook Is Loaded", kAccentOff);
            return;
        }
        // The riding needs calls that older ViceHooks do not have
        for (const char* need : { "getGameBase", "memRead", "gameFn", "pedBoneRotationSet", "pedBoneRotationClear" }) {
            if (VhProc<FARPROC>(need)) { continue; }
            char m[120] = {};
            sprintf_s(m, sizeof(m), "TDBBike: this ViceHook has no %s. The riding and the tricks need a newer one", need);
            logLine(m);
            ShowNotification("TDB Bike Life Needs A Newer ViceHook", kAccentOff);
            return;
        }
        char msg[64] = {};
        sprintf_s(msg, sizeof(msg), "TDB Bike Life Loaded - %s / RB+X", kMenuKeyNames[g_menuKeyIdx]);
        ShowNotification(msg, kAccentAction);   // theme colour
        PlayMenuSound(Sfx::Open);
    }

    // ---- VISE (vise_core.dll) brings a ViceHook.dll of its own. What it does not do the way ViceHook does is done here: its gameFn
    // is empty, and it neither looks for anything in the game nor puts hooks in as long as a mod's ViceHookOnLoad runs.
    bool OnVise() { static const bool s_is = GetModuleHandleW(L"vise_core.dll") != nullptr; return s_is; }
    // Looks for bytes in one stretch of memory that can be read. The longest run of known bytes is looked for by its first four
    void OwnSearch(const uint8_t* lo, const uint8_t* hi, const std::vector<int>& pat, size_t run, size_t runLen, std::vector<uint8_t*>& out) {
        if (static_cast<size_t>(hi - lo) < pat.size() || runLen < 4) { return; }
        uint8_t w[4] = {};
        for (size_t i = 0; i < 4; ++i) { w[i] = static_cast<uint8_t>(pat[run + i]); }
        uint32_t want = 0;
        std::memcpy(&want, w, 4);
        const uint8_t* const last = hi - pat.size();
        for (const uint8_t* m = lo; m <= last; ++m) {
            uint32_t is = 0;
            std::memcpy(&is, m + run, 4);
            if (is != want) { continue; }
            size_t k = 0;
            while (k < pat.size() && (pat[k] < 0 || m[k] == pat[k])) { ++k; }
            if (k == pat.size()) { out.push_back(const_cast<uint8_t*>(m)); if (out.size() >= 16) { return; } }
        }
    }
    void* OwnPattern(const char* bytes, int* count) {       // as ViceHook's patternFind: the first one, and how many (16 at most)
        if (count) { *count = 0; }
        std::vector<int> pat;
        for (const char* p = bytes; p && *p;) {
            if (*p == ' ') { ++p; continue; }
            if (*p == '?') { pat.push_back(-1); while (*p == '?') { ++p; } continue; }
            char two[3] = { p[0], p[1], 0 };
            pat.push_back(static_cast<int>(std::strtoul(two, nullptr, 16)));
            p += p[1] ? 2 : 1;
        }
        size_t run = 0, runLen = 0;
        for (size_t i = 0; i < pat.size();) {
            size_t j = i;
            while (j < pat.size() && pat[j] >= 0) { ++j; }
            if (j - i > runLen) { run = i; runLen = j - i; }
            i = j == i ? i + 1 : j;
        }
        const auto baseOf = VhProc<uintptr_t(*)()>("getGameBase");
        const uint64_t base = baseOf ? static_cast<uint64_t>(baseOf()) : 0;
        if (!base || runLen < 4) { return nullptr; }
        // the game's code, by its sections. In each, the stretches that can be read
        struct Part { uint64_t at, size; };
        std::vector<Part> parts;
        uint32_t pe = 0, sig = 0;
        uint16_t sections = 0, optional = 0;
        if (SeatPeek(base + 0x3C, &pe, 4) && pe < 0x1000 && SeatPeek(base + pe, &sig, 4) && sig == 0x4550 && SeatPeek(base + pe + 6, &sections, 2) && SeatPeek(base + pe + 20, &optional, 2)) {
            for (int i = 0; i < sections && i < 96; ++i) {
                uint32_t h[10] = {};
                if (SeatPeek(base + pe + 24 + optional + 40ull * i, h, 40) && (h[9] & 0x20000000u) && h[2] && h[3] && h[3] < 0x20000000u) { parts.push_back(Part{ base + h[3], h[2] }); }
            }
        }
        if (parts.empty()) { return nullptr; }
        std::vector<uint8_t*> out;
        for (const Part& part : parts) {
            const uint64_t end = part.at + part.size;
            uint64_t from = 0, at = part.at;
            while (at < end && out.size() < 16) {
                MEMORY_BASIC_INFORMATION m{};
                if (VirtualQuery(reinterpret_cast<const void*>(at), &m, sizeof(m)) != sizeof(m) || m.RegionSize == 0) { break; }
                const uint64_t next = ValMin<uint64_t>(end, reinterpret_cast<uint64_t>(m.BaseAddress) + m.RegionSize);
                const bool can = m.State == MEM_COMMIT && (m.Protect & (PAGE_NOACCESS | PAGE_GUARD | PAGE_EXECUTE)) == 0;
                if (can && !from) { from = at; }
                if (from && (!can || next >= end)) {
                    OwnSearch(reinterpret_cast<const uint8_t*>(from), reinterpret_cast<const uint8_t*>(can ? next : at), pat, run, runLen, out);
                    from = 0;
                }
                at = next;
            }
        }
        if (count) { *count = static_cast<int>(out.size()); }
        return out.empty() ? nullptr : out.front();
    }
    void* (*PatternAny())(const char*, int*) { return OnVise() ? &OwnPattern : VhProc<void* (*)(const char*, int*)>("patternFind"); }
    // The functions of the game that are asked for by name. The bytes and the places are from ViceHook's patterns.cpp (MIT), build 1.0.2.1
    void* GameFnAny(const char* name) {
        const auto theirs = VhProc<void* (*)(const char*)>("gameFn");
        if (void* const at = theirs ? theirs(name) : nullptr) { return at; }
        if (!OnVise()) { return nullptr; }
        struct Known { const char* name; const char* bytes; uint32_t rva; };
        static const Known kKnown[2] = {
            { "entity.ref", "56 48 83 EC 20 E8 ? ? ? ? 48 85 C0 74 1E 48 89 C6 48 8B 00 BA 59 16 82 94 48 89 F1 FF 50 08 84 C0 74 09 48 89 F0", 0x526E340 },
            { "ped.skeleton", "56 48 83 EC 20 48 89 CE E8 43 00 00 00 48 85 C0 74 1E 48 8B 88 70 01 00 00 48 8B 90 A0 01 00 00 E8 ? ? ? ? 48 85 C0 74 06 48 83 C4 20 5E C3 48 8B 8E F0 00 00 00", 0x4E258A0 },
        };
        static void* s_at[2] = {};
        static bool s_looked[2] = {};
        for (int i = 0; i < 2; ++i) {
            if (std::strcmp(name, kKnown[i].name) != 0) { continue; }
            if (!s_looked[i]) {
                s_looked[i] = true;
                int n = 0;
                void* const at = OwnPattern(kKnown[i].bytes, &n);
                if (at && n == 1) { s_at[i] = at; }
                else {           // another mod's jump on its first bytes: it can be called all the same, where it is known to be
                    const auto baseOf = VhProc<uintptr_t(*)()>("getGameBase");
                    const auto version = VhProc<uint32_t(*)()>("getGameVersion");
                    const uint64_t there = baseOf ? static_cast<uint64_t>(baseOf()) + kKnown[i].rva : 0;
                    uint8_t b[2] = {};
                    if (n == 0 && there > kKnown[i].rva && version && version() == 1794606036 && SeatPeek(there, b, 2) && (b[0] == 0xE9 || (b[0] == 0xFF && b[1] == 0x25))) { s_at[i] = reinterpret_cast<void*>(there); }
                }
                char m[120] = {};
                sprintf_s(m, sizeof(m), "TDBBike on VISE: %s %s", name, s_at[i] ? "found" : "NOT found");
                logLine(m);
            }
            return s_at[i];
        }
        return nullptr;
    }

    // =========================================================================
    // The bikes in TDBBikeLife\Bikes, put into the game as it starts. How the game takes in a streamed file, and how a file
    // from a folder goes in with them or in place of one, is from vicerpf-modloader by Ethan Aldrich (MIT, see
    // THIRD_PARTY_NOTICES.md). What a new vehicle is made of is from his vicerpf's notes (MIT too).
    // Nothing of the game on disk is touched: take the folder out, start again, and all is as it was.
    // =========================================================================
    constexpr uint32_t kBkNone = 0x0FFFFFFFu;      // the game's answer for a file it did not take
    constexpr uint32_t kBkNoSlot = 0x3FFFFFu;      // a store's answer for a name it does not have
    constexpr int kBkEntry = 0x2A8 / 8, kBkHash32 = 0x2B0 / 8, kBkHash64 = 0x2B8 / 8, kBkType = 0x2C0 / 8, kBkResource = 0x308 / 8, kBkId = 0x3D0 / 8;
    constexpr int kBkFind = 0x10 / 8, kBkWide = 0xC8 / 8;
    struct BkFile {
        char path[256];
        char key[72];              // the name the game knows it by, "yz450sm/hullinfo". Empty: the file's own name
        uint32_t handle, type, hash, index, slot;
        uint64_t hash64;
        bool resource, ready, stock, added;   // stock: it took the place of one of the game's. added: the game had none of its name
    };
    struct BkDevice {              // the game's own kind of device that reads from a folder: the name, then the path from nameOffset on
        void* table;
        void* below;
        char name[256];
        int32_t nameOffset, none;
    };
    static_assert(sizeof(BkDevice) == 0x118);
    // Kept outside the mod, so a reload of it finds what the game was given before
    struct BkTable {
        uint64_t mark;
        uint32_t n, rawId;
        bool prepared, started, said, listTried;
        uint64_t packTable;        // the functions of one of the game's own archives, for the look file
        uint64_t lastOfType[256];
        BkFile f[256];
        uint32_t handling;         // of the bikes: 0 not needed, 1 waiting for the game to read its own, 2 in, 3 could not be done
        BkDevice device;
        uint64_t soundRows[4];     // where the game keeps its four lists of who sounds like what, and how long they are
        uint32_t soundN[4], muted; // muted: a bit for each of our bikes that has the electric one's sound now
    };
    using FnBkRegister = uint32_t * (*)(uint32_t*, uint32_t);
    using FnBkStartup = uint64_t(*)();
    using FnBkCollection = void* (*)(void*, uint32_t);
    using FnBkStore = void* (*)(uint32_t);
    using FnBkH32 = uint32_t(*)(void*, uint32_t);
    using FnBkH64 = uint64_t(*)(void*, uint32_t);
    using FnBkHook = int (*)(HMODULE, void*, void*, void**, const void*, int);
    using FnBkPattern = void* (*)(const char*, int*);
    using FnBkSwap = int (*)(const char*, uint64_t, uint32_t, uint32_t, const void*);
    using FnBkReads = int (*)(int);
    BkTable* g_bk = nullptr;
    FnBkRegister g_bkRegister = nullptr;
    FnBkStartup g_bkStartup = nullptr;
    FnBkCollection g_bkCollection = nullptr;
    FnBkStore g_bkStore = nullptr;
    FnBkH32 g_bkH32 = nullptr;
    FnBkH64 g_bkH64 = nullptr;
    void** g_bkRegistry = nullptr;
    void** g_bkRaw = nullptr;
    uint8_t* g_bkRegisterAt = nullptr;
    bool g_bkResources = false;
    std::atomic<bool> g_bkInStartup{ false };
    std::atomic<DWORD> g_bkStarter{ 0 };                     // the thread that puts the bikes in, while it does so beside the game (BikesBegin)
    void BkAwait() {                                          // the game came while that is only half done: it waits, for a few seconds at most
        const DWORD me = GetCurrentThreadId();
        for (int i = 0; i < 5000; ++i) { const DWORD who = g_bkStarter.load(); if (who == 0 || who == me) { return; } Sleep(1); }
    }
    std::mutex g_bkLock, g_bkLogLock;
    std::string g_bkDir;                 // ...\TDBBikeLife
    std::vector<std::string> g_bkBikes;  // the ones that go in
    std::vector<int> g_bkSwaps;
    std::atomic<bool> g_bkTrouble{ false }, g_bkQuiet{ false };

    void BkLog(const char* fmt, ...) {
        char text[700] = {};
        va_list a;
        va_start(a, fmt);
        std::vsnprintf(text, sizeof(text) - 1, fmt, a);
        va_end(a);
        // bikes.log is only there until the bikes have shown to work. After that it is written again only if something goes wrong
        bool bad = false;
        for (const char* w : { "STOPPED", "PROBLEM", "NOT ", "OFF", "refused", "damaged", "cut short" }) { bad = bad || std::strstr(text, w) != nullptr; }
        if (bad) { g_bkTrouble = true; }
        if (g_bkQuiet && !bad) { return; }
        std::lock_guard<std::mutex> hold(g_bkLogLock);
        char v[4] = {};
        static bool s_new = GetEnvironmentVariableA("TDBBIKELIFE_BIKES", v, sizeof(v)) == 0;   // the first time in this game: a new log
        FILE* f = nullptr;
        if (fopen_s(&f, (g_bkDir + "\\bikes.log").c_str(), s_new ? "w" : "a") == 0 && f) {
            std::fprintf(f, "%s\n", text);
            std::fclose(f);
            s_new = false;
        }
    }
    template <class R, class... A> R BkCall(void* o, int slot, A... a) {
        return reinterpret_cast<R(*)(void*, A...)>((*static_cast<void***>(o))[slot])(o, a...);
    }
    uint8_t* BkTarget(uint8_t* at, size_t end) {      // where a rip-relative instruction of END bytes points
        int32_t rel = 0;
        std::memcpy(&rel, at + end - 4, 4);
        return at + end + rel;
    }
    uint32_t BkJoaat(const char* s) {
        uint32_t h = 0;
        for (; *s; ++s) { h += static_cast<unsigned char>(std::tolower(static_cast<unsigned char>(*s))); h += h << 10; h ^= h >> 6; }
        h += h << 3; h ^= h >> 11; h += h << 15;
        return h;
    }
    // Why the game could not use this file, or nullptr. A model or a resource says in its first 16 bytes how long it is
    const char* BkWrong(const std::string& path, bool model) {
        if (path.size() > 250) { return "its path is too long for the game"; }
        FILE* f = nullptr;
        if (fopen_s(&f, path.c_str(), "rb") != 0 || !f) { return "it is not there"; }
        uint8_t h[16] = {};
        const size_t got = std::fread(h, 1, 16, f);
        std::fseek(f, 0, SEEK_END);
        const long size = std::ftell(f);
        std::fclose(f);
        if (got < 16) { return "it is cut short"; }
        if (std::memcmp(h, "RSC8", 4) != 0) { return model ? "it is not a model of this game" : std::memcmp(h, "PSIN", 4) != 0 ? "it is not a file of this game" : nullptr; }
        uint32_t a = 0, b = 0;
        std::memcpy(&a, h + 8, 4);
        std::memcpy(&b, h + 12, 4);
        return h[4] && 16ull + (a & 0x7FFFFFF0u) + (b & 0xFFFFFFF0u) == static_cast<uint64_t>(size) ? nullptr : "it is cut short or damaged";
    }
    void BkPut(const std::string& path, const std::string& key) {
        if (g_bk->n >= 256) { return; }
        BkFile& f = g_bk->f[g_bk->n++];
        std::memset(&f, 0, sizeof(f));
        strcpy_s(f.path, sizeof(f.path), path.c_str());
        strcpy_s(f.key, sizeof(f.key), key.c_str());
        f.index = kBkNone;
        f.slot = kBkNoSlot;
    }

    // The game asks a file from a folder for its name. A bike's records are all called the same in their folders, so ours get told apart here
    const BkFile* BkOurs(void* self, uint32_t handle) {
        if (!g_bk || !g_bkRaw || self != *g_bkRaw) { return nullptr; }
        for (uint32_t i = 0; i < g_bk->n; ++i) { const BkFile& f = g_bk->f[i]; if (f.ready && f.key[0] && f.handle == handle) { return &f; } }
        return nullptr;
    }
    uint32_t BkOnH32(void* self, uint32_t handle) { const BkFile* const f = BkOurs(self, handle); return f ? f->hash : g_bkH32(self, handle); }
    uint64_t BkOnH64(void* self, uint32_t handle) { const BkFile* const f = BkOurs(self, handle); return f ? f->hash64 : g_bkH64(self, handle); }
    bool BkHookNames() {
        void* const raw = g_bkRaw ? *g_bkRaw : nullptr;
        const FnBkHook hook = VhProc<FnBkHook>("hookInstall");
        if (!raw || !hook || g_bkH32) { return g_bkH32 && g_bkH64; }
        void** const vt = *static_cast<void***>(raw);
        const int a = hook(g_hModule, vt[kBkHash32], reinterpret_cast<void*>(&BkOnH32), reinterpret_cast<void**>(&g_bkH32), nullptr, 0);
        const int b = hook(g_hModule, vt[kBkHash64], reinterpret_cast<void*>(&BkOnH64), reinterpret_cast<void**>(&g_bkH64), nullptr, 0);
        if (!a || !b) { BkLog("STOPPED: the game's name lookup could not be hooked (%d, %d)", a, b); }
        return a && b;
    }
    bool BkHand(BkFile& f, void* raw) {
        const uint16_t entry = static_cast<uint16_t>(BkCall<uint64_t>(raw, kBkEntry, static_cast<const char*>(f.path)));
        if (entry == 0xFFFF) { BkLog("the game's file reader refused %s", f.path); return false; }
        f.handle = g_bk->rawId << 16 | entry;
        f.type = BkCall<uint32_t>(raw, kBkType, f.handle);
        f.resource = g_bkResources && BkCall<bool>(raw, kBkResource, f.handle);
        if (f.key[0]) { f.hash = BkJoaat(f.key); f.hash64 = ModelKeyFromName(f.key); }
        else { f.hash = BkCall<uint32_t>(raw, kBkHash32, f.handle); f.hash64 = BkCall<uint64_t>(raw, kBkHash64, f.handle); }
        f.ready = true;
        const char* const name = std::strrchr(f.path, '\\');
        BkLog("  %-22s type %u, %08X %016llX, handle %08X%s", f.key[0] ? f.key : name ? name + 1 : f.path, f.type, f.hash, static_cast<unsigned long long>(f.hash64), f.handle, f.resource ? ", resource" : "");
        return true;
    }
    // Every file of ours handed to the game's own reader of single files, once
    void BkPrepare() {
        std::lock_guard<std::mutex> hold(g_bkLock);
        if (g_bk->prepared) { return; }
        void* const raw = *g_bkRaw;
        if (!raw) { BkLog("STOPPED: the game's file reader is not made yet"); g_bk->n = 0; g_bk->prepared = true; return; }
        g_bk->rawId = BkCall<uint32_t>(raw, kBkId);
        if (!BkHookNames()) { g_bk->n = 0; g_bk->prepared = true; return; }
        for (uint32_t i = 0; i < g_bk->n; ++i) {
            BkFile& f = g_bk->f[i];
            if (i == 0) { continue; }                 // the list of vehicles is not made yet
            BkHand(f, raw);
        }
        g_bk->prepared = true;      // last, as another thread goes on past this once it is set
    }
    uint32_t BkSlot(const BkFile& f) {
        void* const store = g_bkStore ? g_bkStore(f.type) : nullptr;
        if (!store) { return kBkNoSlot; }
        const bool wide = BkCall<bool>(store, kBkWide);
        struct { uint32_t kind; uint64_t key; } key{ wide ? 4u : 3u, wide ? f.hash64 : f.hash };
        uint32_t slot = 0xFFFFFFFFu;
        BkCall<void*>(store, kBkFind, &slot, &key);
        return slot & kBkNoSlot;
    }
    bool BkStill(const BkFile& f) { return f.index != kBkNone && f.slot != kBkNoSlot && BkSlot(f) == f.slot; }
    // The files the game has none of go in once its own of that type have been quiet for a while. Called with the lock held
    void BkAddNew(uint64_t quiet) {
        const uint64_t now = GetTickCount64();
        for (uint32_t i = 0; i < g_bk->n; ++i) {
            BkFile& f = g_bk->f[i];
            if (!f.ready || f.added || f.stock) { continue; }
            const uint64_t last = g_bk->lastOfType[f.type & 0xFF];
            if (!last || now - last < quiet) { continue; }
            const char* const name = f.key[0] ? f.key : std::strrchr(f.path, '\\') + 1;
            if (std::strcmp(f.key, "vehiclecontent") == 0) { continue; }       // that one only ever takes the place of the game's
            uint32_t index = kBkNone;
            g_bkRegister(&index, f.handle);
            if (index == kBkNone) { f.ready = false; BkLog("NOT added, the game refused it: %s", name); continue; }
            f.added = true;
            f.index = index;
            f.slot = BkSlot(f);
            BkLog("added: %s (index %08X, slot %06X%s)", name, index, f.slot, f.slot == kBkNoSlot ? ", but the game does not find it by that name" : "");
        }
    }
    using FnBkPackOpen = int64_t(*)(void*, const char*, bool);
    extern std::atomic<int> g_bkSoundState;
    extern FnBkPackOpen g_bkPackOpen;
    uint64_t BkOnStartup() {
        BkAwait();
        g_bkInStartup = true;
        const uint64_t r = g_bkStartup();
        g_bkInStartup = false;
        std::lock_guard<std::mutex> hold(g_bkLock);
        for (uint32_t i = 0; i < g_bk->n; ++i) {
            BkFile& f = g_bk->f[i];
            if (!g_bkStore || !(f.added || f.stock) || f.slot == kBkNoSlot || BkStill(f)) { continue; }
            f.index = kBkNone;
            f.slot = kBkNoSlot;
            if (f.added) { f.added = f.stock = false; }
        }
        BkAddNew(0);
        uint32_t in = 0;
        for (uint32_t i = 0; i < g_bk->n; ++i) { in += g_bk->f[i].added || g_bk->f[i].stock ? 1 : 0; }
        if (g_bk->n && !g_bk->f[0].stock) { BkLog("PROBLEM: the game's list of vehicles never came by, so it does not know our bikes"); }
        if (g_bkPackOpen && g_bkSoundState != 2) { static bool s_told = false; if (!s_told) { s_told = true; BkLog("PROBLEM: sounds: %s", g_bkSoundState == 0 ? "the game did not open its list while this was watching, so it was before, or it goes another way" : g_bkSoundState == 1 ? "the game has not read all of its list yet" : "left as they are"); } }
        BkLog("the game's start-up files are in, and %u of our %u with them", in, g_bk->n);
        return r;
    }
    bool BkMakeContent(void* pack, uint32_t handle);
    uint32_t* BkOnRegister(uint32_t* out, uint32_t handle) {
        BkAwait();
        if (!g_bk->prepared) { BkPrepare(); }
        uint32_t type = 0xFFFFFFFFu;
        BkFile* swapped = nullptr;
        const uint32_t original = handle;
        bool before = false, again = false;
        if (g_bk->n && handle >> 16 != g_bk->rawId) {
            if (void* const pack = g_bkCollection(*g_bkRegistry, handle)) {
                type = BkCall<uint32_t>(pack, kBkType, handle);
                std::lock_guard<std::mutex> hold(g_bkLock);
                bool ours = false;
                for (uint32_t i = 0; i < g_bk->n && !ours; ++i) { ours = g_bk->f[i].ready && g_bk->f[i].type == type; }
                if (ours) {
                    const uint32_t hash = BkCall<uint32_t>(pack, kBkHash32, handle);
                    const uint64_t hash64 = BkCall<uint64_t>(pack, kBkHash64, handle);
                    static const uint32_t s_list = BkJoaat("vehiclecontent");
                    static const uint64_t s_list64 = ModelKeyFromName("vehiclecontent");
                    if (!g_bk->f[0].ready && !g_bk->listTried && ((hash && hash == s_list) || (hash64 && hash64 == s_list64))) { g_bk->listTried = true; BkMakeContent(pack, handle); }
                    for (uint32_t i = 0; i < g_bk->n; ++i) {
                        BkFile& f = g_bk->f[i];
                        if (!f.ready || f.type != type || !((hash && f.hash == hash) || (hash64 && f.hash64 == hash64))) { continue; }
                        if ((f.stock || f.added) && BkStill(f)) { f.stock = again = true; *out = f.index; break; }
                        if (g_bkResources && BkCall<bool>(pack, kBkResource, handle) != f.resource) { f.ready = false; BkLog("not used, the game's own is of another kind: %s", f.path); break; }
                        before = f.stock;
                        f.stock = true;
                        handle = f.handle;
                        swapped = &f;
                        g_bk->packTable = reinterpret_cast<uint64_t>(*static_cast<void**>(pack));
                        break;
                    }
                }
                else { type = 0xFFFFFFFFu; }
            }
        }
        if (!again) { g_bkRegister(out, handle); }
        const bool refused = swapped && *out == kBkNone;
        if (refused) { g_bkRegister(out, original); }
        if (type != 0xFFFFFFFFu) {
            std::lock_guard<std::mutex> hold(g_bkLock);
            if (swapped && !refused) {
                swapped->index = *out;
                swapped->slot = BkSlot(*swapped);
                BkLog("in place of the game's %08X: %s (index %08X, slot %06X)", original, swapped->key[0] ? swapped->key : swapped->path, *out, swapped->slot);
            }
            else if (swapped) {
                swapped->stock = before;
                if (*out != kBkNone) { swapped->ready = false; BkLog("NOT used, the game refused it and kept its own: %s", swapped->path); }
            }
            if (*out == kBkNone) { return out; }
            if (!g_bkInStartup) { BkAddNew(2000); }
            g_bk->lastOfType[type & 0xFF] = GetTickCount64();
        }
        return out;
    }

    // ---- The textures. The game reads which ones a model needs from the archive it is in, and asks for them as the model loads.
    // A model from a folder has no archive, so the game asks for none and draws it without. Here it gets that list: from the
    // model itself, as every texture its shaders name goes on it. (What such a list is, is from vicerpf's notes.)
    struct BkList { uint32_t room, n; uint64_t* at; };
    struct BkStand { void** table; uint32_t file; };        // stands in for the archive, for the one function that asks
    using FnBkCount = uint32_t(*)(void*, uint32_t);
    using FnBkCopy = void (*)(void*, uint32_t, BkList*);
    FnBkCollection g_bkCollectionWas = nullptr;
    FnBkCount g_bkCount = nullptr;
    FnBkCopy g_bkCopy = nullptr;
    void* g_bkAsksFrom = nullptr;
    uint8_t* g_bkNoteAt = nullptr;
    void* g_bkStandTable[160];
    BkStand g_bkStand[256];
    std::vector<uint64_t> g_bkTextures[256];
    std::atomic<bool> g_bkGiven[256];
    using FnBkNote = uint64_t(*)(uint32_t, uint32_t, void*);
    FnBkNote g_bkNote = nullptr;
    struct BkRow { uint32_t at, n; uint64_t none; };        // a list as an archive's table has it: where it starts from here, and how many
    BkRow g_bkRow[256];
    int BkStandOf(const void* o) {
        const BkStand* const s = static_cast<const BkStand*>(o);
        return s >= g_bkStand && s < g_bkStand + 256 ? static_cast<int>(s - g_bkStand) : -1;
    }
    uint64_t BkNothing() { return 0; }
    uint64_t BkArchive() { return 9; }                      // the kind of device an archive is
    // What an archive's table says of a file: nothing, but that it has textures
    void* BkValue(void* self, uint64_t column, uint32_t) {
        const int i = BkStandOf(self);
        return i >= 0 && column == 0x97C27D974803FFECull && g_bkRow[i].n ? &g_bkRow[i] : nullptr;
    }
    // Anything else asked of the stand-in is answered by the reader the file really is in
    template <int Slot> uint64_t BkPass(void*, uint64_t a, uint64_t b, uint64_t c, uint64_t d) {
        void* const raw = *g_bkRaw;
        return reinterpret_cast<uint64_t(*)(void*, uint64_t, uint64_t, uint64_t, uint64_t)>((*static_cast<void***>(raw))[Slot])(raw, a, b, c, d);
    }
    template <int... Slot> void BkPassAll(std::integer_sequence<int, Slot...>) {
        ((g_bkStandTable[Slot] = reinterpret_cast<void*>(&BkPass<Slot>)), ...);
    }
    int BkFileOf(uint32_t handle) {       // the model of ours with this handle, if it has textures
        if (!g_bk || handle >> 16 != g_bk->rawId) { return -1; }
        for (uint32_t i = 0; i < g_bk->n; ++i) { if (g_bk->f[i].ready && g_bk->f[i].handle == handle) { return g_bkTextures[i].empty() ? -1 : static_cast<int>(i); } }
        return -1;
    }
    // As the game takes a file in it notes, once, whether it has textures to ask for
    uint64_t BkOnNote(uint32_t index, uint32_t handle, void* pack) {
        const int i = g_bkRaw && pack == *g_bkRaw ? BkFileOf(handle) : -1;
        return g_bkNote(index, handle, i < 0 ? pack : &g_bkStand[i]);
    }
    std::vector<uint64_t> BkTexturesOf(const char* path) {
        std::vector<uint64_t> out;
        FILE* f = nullptr;
        uint8_t h[16] = {};
        if (fopen_s(&f, path, "rb") != 0 || !f) { return out; }
        uint32_t size = 0;
        if (std::fread(h, 1, 16, f) == 16) { std::memcpy(&size, h + 8, 4); size &= 0x7FFFFFF0u; }
        std::vector<uint8_t> d(size <= 64u * 1024 * 1024 ? size : 0);
        const bool whole = !d.empty() && std::fread(d.data(), 1, d.size(), f) == d.size();
        std::fclose(f);
        if (!whole) { return out; }
        constexpr size_t kNo = static_cast<size_t>(-1);
        const auto u64 = [&](size_t at) { uint64_t v = 0; if (at < d.size() && d.size() - at >= 8) { std::memcpy(&v, d.data() + at, 8); } return v; };
        const auto u32 = [&](size_t at) { uint32_t v = 0; if (at < d.size() && d.size() - at >= 4) { std::memcpy(&v, d.data() + at, 4); } return v; };
        const auto to = [&](size_t at) { const uint64_t v = at == kNo ? 0 : u64(at); return v >= 0x50000000u && v - 0x50000000u < d.size() ? static_cast<size_t>(v - 0x50000000u) : kNo; };
        const auto plus = [&](size_t at, size_t n) { return at == kNo ? kNo : at + n; };
        const size_t group = to(plus(to(0x18), 0x10)), shaders = to(plus(group, 0x10));
        if (shaders == kNo) { return out; }
        for (uint32_t i = 0; i < (u32(group + 0x18) & 0xFFFF); ++i) {
            const size_t shader = to(shaders + 8 * i), textures = to(plus(shader, 0x10)), params = to(plus(shader, 0x20));
            if (textures == kNo || params == kNo || params + 2 > d.size()) { continue; }
            for (uint32_t k = 0; k < d[params + 1]; ++k) {
                const size_t name = to(plus(to(textures + 8 * (u32(params + 12 + 8 * k) / 4)), 0x30));
                const uint64_t key = name == kNo ? 0 : u64(name + 8);
                // left out: "no texture", and the one kind that is in the model itself
                if (key && key != 0x5D7A3A87CC19967Dull && u32(params + 8 + 8 * k) != 0x2C8D7182u) { out.push_back(key); }
            }
        }
        std::sort(out.begin(), out.end());
        out.erase(std::unique(out.begin(), out.end()), out.end());
        return out;
    }
    void* BkOnCollection(void* registry, uint32_t handle) {
        if (_ReturnAddress() == g_bkAsksFrom) { const int i = BkFileOf(handle); if (i >= 0) { return &g_bkStand[i]; } }
        return g_bkCollectionWas(registry, handle);
    }
    uint32_t BkOnCount(void* pack, uint32_t handle) {
        const int i = BkStandOf(pack);
        return i < 0 ? g_bkCount(pack, handle) : static_cast<uint32_t>(g_bkTextures[i].size());
    }
    void BkOnCopy(void* pack, uint32_t handle, BkList* to) {
        const int i = BkStandOf(pack);
        if (i < 0) { g_bkCopy(pack, handle, to); return; }
        for (const uint64_t key : g_bkTextures[i]) { if (to->n < to->room) { to->at[to->n++] = key; } }
        if (!g_bkGiven[i].exchange(true)) { BkLog("textures: the game was given the list of %s, %u of them", std::strrchr(g_bk->f[i].path, '\\') + 1, to->n); }
    }
    void BkTexturesStart() {
        const FnBkPattern find = reinterpret_cast<FnBkPattern>(PatternAny());
        const FnBkHook hook = VhProc<FnBkHook>("hookInstall");
        int a = 0, b = 0, c = 0;
        uint8_t* count = static_cast<uint8_t*>(find("48 83 EC 28 48 8B 01 41 89 D0 48 BA EC FF 03 48 97 7D C2 97 FF 90 F8 03 00 00", &a));
        uint8_t* copy = static_cast<uint8_t*>(find("56 57 53 48 83 EC 40 48 8B 01 4C 89 C6 41 89 D0 48 BA EC FF 03 48 97 7D C2 97", &b));
        uint8_t* asks = static_cast<uint8_t*>(find("89 FA E8 ? ? ? ? 48 83 C4 20 48 85 C0 0F 84 ? ? ? ? 49 89 C6 48 8B 00 48 83 EC 20 4C 89 F1 FF 90 D8 01 00 00 48 83 C4 20 83 F8 09 0F 85 ? ? ? ? 48 83 EC 20 4C 89 F1 89 FA E8", &c));
        // more than one alike: the ones this build is known to use
        const auto baseOf = VhProc<uintptr_t(*)()>("getGameBase");
        const uint64_t base = baseOf ? static_cast<uint64_t>(baseOf()) : 0;
        const auto known = [&](uint8_t*& at, int& n, uint32_t rva, size_t same) {
            uint8_t x[32] = {}, y[32] = {};
            if (base && at && n > 1 && SeatPeek(base + rva, x, same) && SeatPeek(reinterpret_cast<uint64_t>(at), y, same) && std::memcmp(x, y, same) == 0) { at = reinterpret_cast<uint8_t*>(base + rva); n = 1; }
            };
        known(count, a, 0x518C4C0, 26);
        known(copy, b, 0x4657A0, 26);
        known(asks, c, 0x528F330, 3);
        BkLog("textures: the game's three functions for them: %d, %d, %d found", count ? a : 0, copy ? b : 0, asks ? c : 0);
        if (!count || !copy || !asks || a != 1 || b != 1 || c != 1 || BkTarget(asks + 2, 5) != reinterpret_cast<uint8_t*>(g_bkCollection) || BkTarget(asks + 61, 5) != count) {
            BkLog("textures: OFF, this build of the game does it another way. The bikes will look see-through");
            return;
        }
        for (void*& f : g_bkStandTable) { f = reinterpret_cast<void*>(&BkNothing); }
        BkPassAll(std::make_integer_sequence<int, 0x440 / 8>());
        g_bkStandTable[0x3E8 / 8] = reinterpret_cast<void*>(&BkNothing);
        g_bkStandTable[0x3F8 / 8] = reinterpret_cast<void*>(&BkValue);
        g_bkStandTable[0x1D8 / 8] = reinterpret_cast<void*>(&BkArchive);
        size_t all = 0;
        for (uint32_t i = 0; i < g_bk->n; ++i) {
            const char* const path = g_bk->f[i].path;
            const size_t len = std::strlen(path);
            g_bkStand[i] = BkStand{ g_bkStandTable, i };
            if (len < 4 || std::strcmp(path + len - 4, ".zft") != 0) { continue; }
            g_bkTextures[i] = BkTexturesOf(path);
            all += g_bkTextures[i].size();
            g_bkRow[i] = BkRow{ 8, static_cast<uint32_t>(g_bkTextures[i].size()), 0 };
            if (g_bkTextures[i].empty()) { BkLog("textures: none found in %s", path); }
        }
        g_bkAsksFrom = asks + 7;
        const int x = hook(g_hModule, count, reinterpret_cast<void*>(&BkOnCount), reinterpret_cast<void**>(&g_bkCount), nullptr, 0);
        const int y = x ? hook(g_hModule, copy, reinterpret_cast<void*>(&BkOnCopy), reinterpret_cast<void**>(&g_bkCopy), nullptr, 0) : 0;
        const int z = y ? hook(g_hModule, reinterpret_cast<void*>(g_bkCollection), reinterpret_cast<void*>(&BkOnCollection), reinterpret_cast<void**>(&g_bkCollectionWas), nullptr, 0) : 0;   // last: nothing gets a stand-in before this
        // the last thing the function that takes a file in does: it notes whether the file has textures
        uint8_t* const last = g_bkRegisterAt + 0x1D1;
        const bool there = std::memcmp(last, "\x44\x89\xF1\x89\xF2\x49\x89\xF8\xE8", 9) == 0;
        g_bkNoteAt = there ? BkTarget(last + 8, 5) : nullptr;
        const int w = z && there ? hook(g_hModule, g_bkNoteAt, reinterpret_cast<void*>(&BkOnNote), reinterpret_cast<void**>(&g_bkNote), nullptr, 0) : 0;
        BkLog(z && w ? "textures: ready, %zu names in all" : z ? "textures: only half on, the game's note of them was not found (%zu names)" : "textures: OFF, the hooks were refused (%zu names)", all);
    }

    // Which bikes there are to put in. One with something missing keeps all of them out, as the list of vehicles names them all
    bool BkRead() {
        const std::string bikes = g_bkDir + "\\Bikes\\";
        WIN32_FIND_DATAA fd{};
        const HANDLE h = FindFirstFileA((bikes + "*").c_str(), &fd);
        if (h == INVALID_HANDLE_VALUE) { return false; }
        std::vector<std::string> names;
        do { if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && fd.cFileName[0] != '.' && fd.cFileName[0] != '_') { names.push_back(fd.cFileName); } } while (FindNextFileA(h, &fd));
        FindClose(h);
        if (names.empty()) { return false; }
        bool good = names.size() <= 22;
        if (!good) { BkLog("STOPPED: %zu bikes, and the game has room for 22", names.size()); return false; }
        const auto want = [&](const std::string& path, bool model) {
            const char* const why = BkWrong(path, model);
            if (why) { good = false; BkLog("STOPPED: %s: %s", path.c_str(), why); }
            };
        for (const std::string& b : names) {
            if (b.size() > 15) { good = false; BkLog("STOPPED: %s: a name can have 15 letters at most", b.c_str()); continue; }
            for (const char* m : { "", "_mid", "_hi" }) { want(bikes + b + "\\" + b + m + ".zft", true); }
            for (const char* r : { "vehicleinfo", "vehicleinfostr", "vehicleclass", "hullinfo", "handlinginfo", "lights" }) { want(bikes + b + "\\" + r + ".zmt", false); }
        }
        if (!good) { return false; }
        g_bkBikes = names;
        return true;
    }
    void BkFill() {
        const std::string bikes = g_bkDir + "\\Bikes\\";
        BkPut(g_bkDir + "\\Cache\\vehiclecontent.zmt", "vehiclecontent");       // the first one, made when the game's own comes by
        for (const std::string& b : g_bkBikes) {
            for (const char* m : { "", "_mid", "_hi" }) { BkPut(bikes + b + "\\" + b + m + ".zft", ""); }
            for (const char* r : { "vehicleinfo", "vehicleinfostr", "vehicleclass", "hullinfo", "handlinginfo", "lights" }) { BkPut(bikes + b + "\\" + r + ".zmt", b + "/" + r); }
        }
    }
    bool BkFind() {
        const FnBkPattern find = reinterpret_cast<FnBkPattern>(PatternAny());
        if (!find) { BkLog("STOPPED: this ViceHook is too old"); return false; }
        const auto one = [&](const char* what, const char* bytes) {
            int n = 0;
            uint8_t* const at = static_cast<uint8_t*>(find(bytes, &n));
            BkLog("  %s: %d found", what, at ? n : 0);
            return at && n == 1 ? at : nullptr;
            };
        BkLog("looking for the game's functions");
        uint8_t* reg = one("takes in a file", "41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC 48 49 89 CE 48 8B 0D ? ? ? ? 89 D6 E8 ? ? ? ? 48 89 C7 48 8B 00 89 F2 48 89 F9 FF 90 C0 02 00 00");
        if (!reg) {      // another mod's jump may sit on its first bytes
            reg = one("the same with another mod's hook on it", "49 89 CE 48 8B 0D ? ? ? ? 89 D6 E8 ? ? ? ? 48 89 C7 48 8B 00 89 F2 48 89 F9 FF 90 C0 02 00 00");
            if (reg) { reg -= 16; if (reg[0] != 0xE9 && !(reg[0] == 0xFF && reg[1] == 0x25)) { reg = nullptr; } }
        }
        uint8_t* const single = one("reads single files", "56 57 53 48 83 EC 20 48 89 CE 48 89 D7 48 89 D1 B2 01 E8 ? ? ? ? 48 85 C0 74 ? 48 89 C3 48 8B 00 48 89 D9 FF 90 D0 01 00 00 84 C0 75 07 48 8B 1D");
        uint8_t* const sets = one("the start-up files", "48 83 EC 28 48 8D 4C 24 20 E8 ? ? ? ? E8 ? ? ? ? E8 ? ? ? ? 48 8D 0D");
        if (!reg || !single || !sets) { BkLog("STOPPED: this is a build of the game the loader does not know, or it could not be searched (%s)", OnVise() ? "VISE" : "ViceHook"); return false; }
        const uint8_t* const after = reg + 50;
        const bool store = after[0] == 0x89 && after[1] == 0xC1 && after[2] == 0xE8 && after[7] == 0x48 && after[8] == 0x85 && after[9] == 0xC0 && after[10] == 0x74
            && std::memcmp(reg + 0xBE, "\xFF\x90\xC8\x00\x00\x00", 6) == 0 && std::memcmp(reg + 0xED, "\xFF\x50\x10", 3) == 0;
        if (!store) { BkLog("STOPPED: the game looks its files up another way in this build"); return false; }
        g_bkResources = std::memcmp(reg + 0x49, "\xFF\x90\x08\x03\x00\x00", 6) == 0;
        g_bkStore = reinterpret_cast<FnBkStore>(BkTarget(reg + 52, 5));
        g_bkRegistry = reinterpret_cast<void**>(BkTarget(reg + 19, 7));
        g_bkCollection = reinterpret_cast<FnBkCollection>(BkTarget(reg + 28, 5));
        g_bkRaw = reinterpret_cast<void**>(BkTarget(single + 47, 7));
        g_bkRegisterAt = reg;
        const FnBkHook hook = VhProc<FnBkHook>("hookInstall");
        const int a = hook ? hook(g_hModule, reg, reinterpret_cast<void*>(&BkOnRegister), reinterpret_cast<void**>(&g_bkRegister), nullptr, 0) : 0;
        const int b = a ? hook(g_hModule, sets, reinterpret_cast<void*>(&BkOnStartup), reinterpret_cast<void**>(&g_bkStartup), nullptr, 0) : 0;
        if (a && b) { return true; }
        BkLog("STOPPED: hooks refused (%d, %d)", a, b);
        const auto off = VhProc<BOOL(*)(int)>("hookRemove");
        if (a && off) { off(a); }
        return false;
    }
    // ---- The bikes' handling. All of the game's handling is one file, vehiclehandling.zmt. As the game goes to read it, the file is
    // read here first, the way the game would, our bikes' records (Bikes\<name>\handling.bin) go in after its own, and the game is
    // given the outcome. How the game picks where to read from, and how to have it read a file from a folder, is from vicerpf-modloader.
    using FnBkDevice = void* (*)(const char*, bool);
    FnBkDevice g_bkDevice = nullptr;
    void* g_bkDisk = nullptr;
    void** g_bkRelative = nullptr;
    std::recursive_mutex g_bkHandLock;
    std::vector<uint8_t> BkWhole(const std::string& path) {
        std::vector<uint8_t> d;
        FILE* f = nullptr;
        if (fopen_s(&f, path.c_str(), "rb") != 0 || !f) { return d; }
        std::fseek(f, 0, SEEK_END);
        const long n = std::ftell(f);
        std::fseek(f, 0, SEEK_SET);
        d.resize(n > 0 ? static_cast<size_t>(n) : 0);
        if (!d.empty() && std::fread(d.data(), 1, d.size(), f) != d.size()) { d.clear(); }
        std::fclose(f);
        return d;
    }
    // What a bike's bike.txt says of WHAT, or ""
    std::string BkSays(const std::string& bike, const std::string& what) {
        const std::vector<uint8_t> d = BkWhole(g_bkDir + "\\Bikes\\" + bike + "\\bike.txt");
        const std::string text = "\n" + std::string(d.begin(), d.end()) + "\n", key = "\n" + what + "=";
        const size_t at = text.find(key);
        if (at == std::string::npos) { return ""; }
        const size_t from = at + key.size();
        std::string v = text.substr(from, text.find_first_of("\r\n", from) - from);
        while (!v.empty() && (v.back() == ' ' || v.back() == '\t')) { v.pop_back(); }
        return v;
    }
    struct BkBlock { uint32_t kind; std::vector<uint8_t> d; };
    // SRC with the records of PARTS in it. Empty, and WHY, if anything is not as expected: the game then keeps its own
    std::vector<uint8_t> BkMerge(const std::vector<uint8_t>& src, const std::vector<std::vector<uint8_t>>& parts, std::string& why) {
        const auto u16 = [](const std::vector<uint8_t>& d, size_t at) { uint16_t v = 0; if (at + 2 <= d.size()) { std::memcpy(&v, d.data() + at, 2); } return v; };
        const auto u32 = [](const std::vector<uint8_t>& d, size_t at) { uint32_t v = 0; if (at + 4 <= d.size()) { std::memcpy(&v, d.data() + at, 4); } return v; };
        const auto u64 = [](const std::vector<uint8_t>& d, size_t at) { uint64_t v = 0; if (at + 8 <= d.size()) { std::memcpy(&v, d.data() + at, 8); } return v; };
        const auto big = [](const std::vector<uint8_t>& d, size_t at) { return at + 4 <= d.size() ? static_cast<uint32_t>(d[at]) << 24 | d[at + 1] << 16 | d[at + 2] << 8 | d[at + 3] : 0u; };
        const auto put = [](std::vector<uint8_t>& d, size_t at, const void* v, size_t n) { if (at + n > d.size()) { return false; } std::memcpy(d.data() + at, v, n); return true; };
        const auto putBig = [](uint8_t* p, uint32_t v) { p[0] = static_cast<uint8_t>(v >> 24); p[1] = static_cast<uint8_t>(v >> 16); p[2] = static_cast<uint8_t>(v >> 8); p[3] = static_cast<uint8_t>(v); };
        const auto no = [&](const char* s) { why = s; return std::vector<uint8_t>(); };
        size_t root = 0, tail = 0;
        for (size_t at = 0; at < src.size();) {
            const size_t n = big(src, at + 4);
            if (n < 8 || n > src.size() - at) { return no("its sections do not add up"); }
            if (at == 0) { if (std::memcmp(src.data(), "PSIN", 4) != 0) { return no("it is another kind of file"); } tail = n; }
            if (std::memcmp(src.data() + at, "LRSC", 4) == 0) { root = at; }
            at += n;
        }
        if (!root || tail >= src.size() || std::memcmp(src.data() + src.size() - 20, "CHKS", 4) != 0) { return no("a part of it is missing"); }
        std::vector<BkBlock> bl(u16(src, root + 8 + 0x3C));
        size_t at = 8 + 16 * bl.size();
        for (size_t i = 0; i < bl.size(); ++i) {
            const size_t n = u32(src, 8 + 16 * i + 4);
            at = (at + 15) & ~static_cast<size_t>(15);
            if (at + n > tail) { return no("its blocks do not add up"); }
            bl[i].kind = u32(src, 8 + 16 * i);
            bl[i].d.assign(src.begin() + at, src.begin() + at + n);
            at += n;
        }
        const uint64_t top = u64(src, root + 8 + 0x10);
        const size_t rb = static_cast<size_t>(top & 0xFFFFF) - 1, ro = static_cast<size_t>(top >> 20 & 0xFFFFFFFFFull);
        if (rb >= bl.size() || bl[rb].kind != 0xC182020Bu || bl[rb].d.size() != 16 || ro != 0) { return no("it starts another way"); }
        const uint64_t list = u64(bl[rb].d, 0);
        const uint16_t have = u16(bl[rb].d, 8);
        const size_t lb = static_cast<size_t>(list & 0xFFFFF) - 1, lo = static_cast<size_t>(list >> 20 & 0xFFFFFFFFFull);
        if (lb >= bl.size() || lo + 8ull * have > bl[lb].d.size() || !have || have + parts.size() > 0xFFFF) { return no("its list is another way"); }
        std::vector<uint64_t> rows;
        // the row of a vehicle of the game's: its block and place
        const auto rowOf = [&](uint32_t name, size_t& block, size_t& place) {
            for (uint32_t i = 0; i < have; ++i) {
                const uint64_t r = u64(bl[lb].d, lo + 8ull * i);
                block = static_cast<size_t>(r & 0xFFFFF) - 1; place = static_cast<size_t>(r >> 20 & 0xFFFFFFFFFull);
                if (block < bl.size() && bl[block].kind == 0x90779A14u && place + 72 <= bl[block].d.size() && u32(bl[block].d, place + 8) == name) { return true; }
            }
            return false;
            };
        for (const std::vector<uint8_t>& p : parts) {
            if (p.size() == 12 && std::memcmp(p.data(), "SAME", 4) == 0) {      // a bike that is to handle just like its donor: the donor's row under its own name
                size_t b = 0, o = 0;
                if (!rowOf(u32(p, 8), b, o)) { return no("it has no such vehicle as the donor"); }
                std::vector<uint8_t> row(bl[b].d.begin() + o, bl[b].d.begin() + o + 72);
                std::memcpy(row.data() + 8, p.data() + 4, 4);
                rows.push_back(static_cast<uint64_t>(bl[b].d.size()) << 20 | (b + 1));
                bl[b].d.insert(bl[b].d.end(), row.begin(), row.end());
                continue;
            }
            const uint32_t version = u32(p, 4), top = version == 2 ? 32 : 24;
            if (p.size() < 32 || std::memcmp(p.data(), "TDBH", 4) != 0 || version < 1 || version > 2) { return no("a handling.bin of ours is damaged"); }
            const uint32_t nb = u32(p, 8), row = u32(p, 12), rowAt = u32(p, 16), nr = u32(p, 20), ns = version == 2 ? u32(p, 28) : 0;
            if (nb > 256 || nr > 65536 || ns > 256 || row >= nb) { return no("a handling.bin of ours is damaged"); }
            const size_t refs = top + 12ull * nb, theirs = refs + 8ull * nr;
            size_t from = theirs + 12ull * ns;
            std::vector<size_t> to(nb), start(nb), size(nb);
            for (uint32_t i = 0; i < nb; ++i) {
                const uint32_t kind = u32(p, top + 12 * i), one = u32(p, top + 4 + 12 * i), n = u32(p, top + 8 + 12 * i);
                size_t b = 0;
                while (b < bl.size() && bl[b].kind != kind) { ++b; }
                if (b == bl.size()) { return no("it has none of a kind of part our bikes have"); }
                std::vector<uint8_t>& d = bl[b].d;
                if (from + n > p.size()) { return no("a handling.bin of ours is cut short"); }
                if (one ? d.size() % one != 0 : false) { return no("a kind of part has another size in this build of the game"); }
                if (!one) { d.resize((d.size() + 15) & ~static_cast<size_t>(15)); }
                to[i] = b; start[i] = d.size(); size[i] = n;
                d.insert(d.end(), p.begin() + from, p.begin() + from + n);
                from += n;
            }
            for (uint32_t i = 0; i < nr; ++i) {
                const uint32_t b = u32(p, refs + 8 * i), place = u32(p, refs + 4 + 8 * i);
                if (b >= nb || place + 8ull > size[b]) { return no("a handling.bin of ours is damaged"); }
                const uint64_t v = u64(bl[to[b]].d, start[b] + place);
                const size_t t = static_cast<size_t>(v & 0xFFFFF) - 1;
                if (t >= nb || (v >> 20) >= size[t]) { return no("a handling.bin of ours is damaged"); }
                const uint64_t now = (start[t] + (v >> 20)) << 20 | (to[t] + 1);
                put(bl[to[b]].d, start[b] + place, &now, 8);
            }
            size_t db = 0, dp = 0;
            if (ns && !rowOf(u32(p, 24), db, dp)) { return no("it has no such vehicle as the donor"); }
            for (uint32_t i = 0; i < ns; ++i) {          // a part it has in common with its donor: that one, not a copy
                const uint32_t b = u32(p, theirs + 12 * i), place = u32(p, theirs + 4 + 12 * i), kind = u32(p, theirs + 8 + 12 * i);
                const uint64_t l = u64(bl[db].d, dp + 24);
                const uint32_t n = ValMin(u32(bl[db].d, dp + 16), 64u);
                const size_t pb = static_cast<size_t>(l & 0xFFFFF) - 1, po = static_cast<size_t>(l >> 20 & 0xFFFFFFFFFull);
                uint64_t same = 0;
                for (uint32_t q = 0; q < n && !same && pb < bl.size(); ++q) { const uint64_t r = u64(bl[pb].d, po + 8ull * q); const size_t rb2 = static_cast<size_t>(r & 0xFFFFF) - 1; if (rb2 < bl.size() && bl[rb2].kind == kind) { same = r; } }
                if (!same || b >= nb || place + 8ull > size[b]) { return no("the donor is built another way"); }
                put(bl[to[b]].d, start[b] + place, &same, 8);
            }
            rows.push_back(static_cast<uint64_t>(start[row] + rowAt) << 20 | (to[row] + 1));
        }
        std::vector<uint8_t>& l = bl[lb].d;
        const std::vector<uint8_t> old(l.begin() + lo, l.begin() + lo + 8ull * have);
        l.resize((l.size() + 15) & ~static_cast<size_t>(15));
        const uint64_t moved = static_cast<uint64_t>(l.size()) << 20 | (lb + 1);
        l.insert(l.end(), old.begin(), old.end());
        for (const uint64_t r : rows) { const uint8_t* const b = reinterpret_cast<const uint8_t*>(&r); l.insert(l.end(), b, b + 8); }
        const uint16_t all = static_cast<uint16_t>(have + rows.size());
        put(bl[rb].d, 0, &moved, 8); put(bl[rb].d, 8, &all, 2); put(bl[rb].d, 10, &all, 2);
        // and back into a file, as the game's are written
        std::vector<uint8_t> out(8 + 16 * bl.size(), 0xAA);
        std::memcpy(out.data(), "PSIN", 4);
        for (size_t i = 0; i < bl.size(); ++i) {
            const uint32_t n = static_cast<uint32_t>(bl[i].d.size());
            put(out, 8 + 16 * i, &bl[i].kind, 4); put(out, 12 + 16 * i, &n, 4);
            out.resize((out.size() + 15) & ~static_cast<size_t>(15), 0x70);
            out.insert(out.end(), bl[i].d.begin(), bl[i].d.end());
        }
        out.resize((out.size() + 15) & ~static_cast<size_t>(15), 0x70);
        putBig(out.data() + 4, static_cast<uint32_t>(out.size()));
        out.insert(out.end(), src.begin() + tail, src.end());
        uint8_t* const sum = out.data() + out.size() - 12;
        std::memset(sum, 0, 8);
        uint32_t h = 0x3FAC7125u;
        for (const uint8_t c : out) { h += static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(c))); h += h << 10; h ^= h >> 6; }
        h += h << 3; h ^= h >> 11; h += h << 15;
        putBig(sum, static_cast<uint32_t>(out.size()));
        putBig(sum + 4, h);
        return out;
    }
    std::vector<uint8_t> BkReadOpen(void* device, int64_t file) {
        std::vector<uint8_t> d;
        if (file == -1 || file == 0) { return d; }
        for (;;) {
            const size_t at = d.size();
            d.resize(at + 0x40000);
            const int got = BkCall<int>(device, 0x50 / 8, file, static_cast<void*>(d.data() + at), 0x40000);
            d.resize(at + (got > 0 ? static_cast<size_t>(got) : 0));
            if (got <= 0 || d.size() > 64u * 1024 * 1024) { break; }
        }
        BkCall<int>(device, 0x88 / 8, file);
        return d;
    }
    std::vector<uint8_t> BkReadGames(void* device, const char* path) { return BkReadOpen(device, BkCall<int64_t>(device, 0x20 / 8, path, true)); }

    // ---- The list of vehicles. The game only knows a vehicle that is in vehiclecontent, so our bikes go in at the end of its lists.
    // It is made from the game's own each time it starts: none of it comes with this mod.
    struct BkPsin {
        std::vector<BkBlock> bl;
        std::vector<uint8_t> tail;         // everything after the blocks, as it was
        uint64_t root = 0;
        std::map<uint32_t, std::map<uint32_t, std::pair<uint32_t, uint8_t>>> kinds;      // for each kind of thing: its parts, where they are and what they are
        static uint32_t big(const uint8_t* p) { return static_cast<uint32_t>(p[0]) << 24 | static_cast<uint32_t>(p[1]) << 16 | static_cast<uint32_t>(p[2]) << 8 | p[3]; }
        static void putBig(uint8_t* p, uint32_t v) { p[0] = static_cast<uint8_t>(v >> 24); p[1] = static_cast<uint8_t>(v >> 16); p[2] = static_cast<uint8_t>(v >> 8); p[3] = static_cast<uint8_t>(v); }
        template <class T> static T at(const std::vector<uint8_t>& d, size_t o) { T v{}; if (o <= d.size() && d.size() - o >= sizeof(T)) { std::memcpy(&v, d.data() + o, sizeof(T)); } return v; }
        bool read(const std::vector<uint8_t>& d) {
            size_t head = 0, res = 0, sch = 0, schEnd = 0;
            for (size_t o = 0; o < d.size();) {
                if (d.size() - o < 8) { return false; }
                const size_t n = big(d.data() + o + 4);
                if (n < 8 || n > d.size() - o) { return false; }
                if (o == 0) { if (std::memcmp(d.data(), "PSIN", 4) != 0) { return false; } head = n; }
                if (std::memcmp(d.data() + o, "LRSC", 4) == 0) { res = o + 8; }
                if (std::memcmp(d.data() + o, "LSCH", 4) == 0) { sch = o + 8; schEnd = o + n; }
                o += n;
            }
            if (!res || !sch || d.size() < head + 20 || std::memcmp(d.data() + d.size() - 20, "CHKS", 4) != 0) { return false; }
            root = at<uint64_t>(d, res + 0x10);
            const uint16_t ns = at<uint16_t>(d, res + 0x38), nb = at<uint16_t>(d, res + 0x3C);
            size_t o = 8 + 16ull * nb;
            for (size_t i = 0; i < nb; ++i) {
                const size_t n = at<uint32_t>(d, 12 + 16 * i);
                o = (o + 15) & ~static_cast<size_t>(15);
                if (o > head || n > head - o) { return false; }
                bl.push_back(BkBlock{ at<uint32_t>(d, 8 + 16 * i), std::vector<uint8_t>(d.begin() + o, d.begin() + o + n) });
                o += n;
            }
            size_t m = sch + 32ull * ns;
            for (size_t i = 0; i < ns; ++i) {
                const uint32_t name = at<uint32_t>(d, sch + 32 * i);
                const uint16_t n = at<uint16_t>(d, sch + 32 * i + 30);
                for (uint16_t k = 0; k < n; ++k, m += 16) { if (m + 16 > schEnd) { return false; } kinds[name][at<uint32_t>(d, m)] = { at<uint32_t>(d, m + 4), d[m + 8] }; }
            }
            tail.assign(d.begin() + head, d.end());
            return true;
        }
        std::vector<uint8_t> write() const {
            std::vector<uint8_t> out(8 + 16 * bl.size(), 0xAA);
            std::memcpy(out.data(), "PSIN", 4);
            for (size_t i = 0; i < bl.size(); ++i) {
                const uint32_t n = static_cast<uint32_t>(bl[i].d.size());
                std::memcpy(out.data() + 8 + 16 * i, &bl[i].kind, 4);
                std::memcpy(out.data() + 12 + 16 * i, &n, 4);
                out.resize((out.size() + 15) & ~static_cast<size_t>(15), 0x70);
                out.insert(out.end(), bl[i].d.begin(), bl[i].d.end());
            }
            out.resize((out.size() + 15) & ~static_cast<size_t>(15), 0x70);
            putBig(out.data() + 4, static_cast<uint32_t>(out.size()));
            out.insert(out.end(), tail.begin(), tail.end());
            uint8_t* const sum = out.data() + out.size() - 12;
            std::memset(sum, 0, 8);
            uint32_t h = 0x3FAC7125u;
            for (const uint8_t c : out) { h += static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(c))); h += h << 10; h ^= h >> 6; }
            h += h << 3; h ^= h >> 11; h += h << 15;
            putBig(sum, static_cast<uint32_t>(out.size()));
            putBig(sum + 4, h);
            return out;
        }
        // A reference: which block, and where in it
        bool to(uint64_t v, size_t& b, size_t& o) const { b = static_cast<size_t>(v & 0xFFFFF) - 1; o = static_cast<size_t>(v >> 20 & 0xFFFFFFFFFull); return b < bl.size() && o <= bl[b].d.size(); }
    };
    // SRC with BIKES at the end of its lists. Empty, and WHY, if it is not built as expected
    std::vector<uint8_t> BkContent(const std::vector<uint8_t>& src, const std::vector<std::string>& bikes, std::string& why) {
        BkPsin p;
        const auto no = [&](const char* s) { why = s; return std::vector<uint8_t>(); };
        size_t rb = 0, ro = 0, text = 0;
        if (!p.read(src)) { return no("it is another kind of file"); }
        while (text < p.bl.size() && p.bl[text].kind != 0x10) { ++text; }
        if (text == p.bl.size() || !p.to(p.root, rb, ro)) { return no("it has no names in it"); }
        const auto name = [&](const std::string& s) {               // a short one is in its place, a longer one with the others
            std::vector<uint8_t> v(16, 0);
            if (s.size() <= 14) { std::memcpy(v.data(), s.data(), s.size()); v[15] = static_cast<uint8_t>(0x80 | s.size()); return v; }
            std::vector<uint8_t>& t = p.bl[text].d;
            const uint64_t at = static_cast<uint64_t>(t.size()) << 20 | (text + 1);
            const uint16_t n = static_cast<uint16_t>(s.size()), room = static_cast<uint16_t>(n + 1);
            const uint32_t one = 1;
            t.insert(t.end(), s.begin(), s.end());
            t.push_back(0);
            std::memcpy(v.data(), &at, 8); std::memcpy(v.data() + 8, &n, 2); std::memcpy(v.data() + 10, &room, 2); std::memcpy(v.data() + 12, &one, 4);
            return v;
            };
        const auto grow = [&](size_t b, size_t o, const std::vector<std::vector<uint8_t>>& add, size_t one) {      // the list at O of block B
            size_t q = 0, r = 0;
            const uint32_t n = BkPsin::at<uint32_t>(p.bl[b].d, o);
            if (o + 16 > p.bl[b].d.size() || !n || !p.to(BkPsin::at<uint64_t>(p.bl[b].d, o + 8), q, r) || n > (p.bl[q].d.size() - r) / one) { return false; }
            std::vector<uint8_t> all(p.bl[q].d.begin() + r, p.bl[q].d.begin() + r + n * one);
            for (const auto& x : add) { all.insert(all.end(), x.begin(), x.end()); }
            std::vector<uint8_t>& d = p.bl[q].d;
            d.resize((d.size() + 15) & ~static_cast<size_t>(15));
            const uint64_t at = static_cast<uint64_t>(d.size()) << 20 | (q + 1);
            const uint32_t now = static_cast<uint32_t>(n + add.size());
            d.insert(d.end(), all.begin(), all.end());
            std::memcpy(p.bl[b].d.data() + o, &now, 4); std::memcpy(p.bl[b].d.data() + o + 4, &now, 4); std::memcpy(p.bl[b].d.data() + o + 8, &at, 8);
            return true;
            };
        const auto part = [&](uint32_t kind, uint32_t what, size_t& o) {
            const auto k = p.kinds.find(kind);
            if (k == p.kinds.end()) { return false; }
            const auto m = k->second.find(what);
            if (m == k->second.end() || m->second.second != 92) { return false; }
            o = m->second.first;
            return true;
            };
        const uint32_t top = p.bl[rb].kind;
        for (const auto& [what, after] : std::array<std::pair<uint32_t, const char*>, 3>{ std::pair<uint32_t, const char*>(0x8FAF0800u, ""), std::pair<uint32_t, const char*>(0x7DF6A53Cu, "/vehicleclass"), std::pair<uint32_t, const char*>(0xBDA5F9F5u, "/vehicleinfo") }) {
            size_t o = 0;
            std::vector<std::vector<uint8_t>> add;
            for (const std::string& b : bikes) { add.push_back(name(b + after)); }
            if (!part(top, what, o) || !grow(rb, ro + o, add, 16)) { return no("one of its lists is another way"); }
        }
        for (const auto& [what, inner] : std::array<std::pair<uint32_t, uint32_t>, 2>{ std::pair<uint32_t, uint32_t>(0x413E2BC6u, 0x478ACA9Au), std::pair<uint32_t, uint32_t>(0x38C23167u, 0x2FD9EC14u) }) {
            size_t o = 0, q = 0, r = 0, i = 0;
            std::vector<std::vector<uint8_t>> add;
            const bool names = what == 0x413E2BC6u;
            for (const std::string& b : bikes) { if (names) { add.push_back(name(b)); } else { const uint32_t h = BkJoaat(b.c_str()); const uint8_t* const x = reinterpret_cast<const uint8_t*>(&h); add.emplace_back(x, x + 4); } }
            if (!part(top, what, o) || BkPsin::at<uint32_t>(p.bl[rb].d, ro + o) != 1 || !p.to(BkPsin::at<uint64_t>(p.bl[rb].d, ro + o + 8), q, r) || !part(p.bl[q].kind, inner, i) || !grow(q, r + i, add, names ? 16 : 4)) { return no("one of its inner lists is another way"); }
        }
        return p.write();
    }
    using FnBkOpenEntry = int64_t(*)(void*, uint32_t);
    FnBkOpenEntry g_bkOpenEntry = nullptr;
    // The game's own list is coming by in PACK: read, with our bikes added, and handed to the reader of single files to take its place
    bool BkMakeContent(void* pack, uint32_t handle) {
        std::string why = "it could not be read";
        const std::vector<uint8_t> src = g_bkOpenEntry ? BkReadOpen(pack, g_bkOpenEntry(pack, handle & 0xFFFF)) : std::vector<uint8_t>();
        const std::vector<uint8_t> made = src.empty() ? src : BkContent(src, g_bkBikes, why);
        BkFile& f = g_bk->f[0];
        FILE* out = nullptr;
        CreateDirectoryA((g_bkDir + "\\Cache").c_str(), nullptr);
        bool good = !made.empty() && fopen_s(&out, f.path, "wb") == 0 && out;
        if (good) { good = std::fwrite(made.data(), 1, made.size(), out) == made.size(); good = std::fclose(out) == 0 && good; if (!good) { why = "it could not be written"; } }
        else if (!made.empty()) { why = "it could not be written"; }
        if (!good) { BkLog("PROBLEM: the game's list of vehicles (%zu bytes) can't take our bikes: %s", src.size(), why.c_str()); return false; }
        BkLog("the list of vehicles: made from the game's own, %zu bytes, now %zu", src.size(), made.size());
        return BkHand(f, *g_bkRaw);
    }
    // Our bikes' records into the game's file, once. True if there is a file to give
    bool BkMakeHandling(void* device, const char* path) {
        std::vector<std::vector<uint8_t>> parts;
        std::string names;
        for (const std::string& b : g_bkBikes) {
            std::vector<uint8_t> d = BkWhole(g_bkDir + "\\Bikes\\" + b + "\\handling.bin");
            if (!d.empty() && BkSays(b, "handling") == "donor") {        // handling=donor in its bike.txt
                const uint32_t name = BkJoaat(b.c_str()), donor = BkJoaat(BkSays(b, "donor").c_str());
                d.assign({ 'S', 'A', 'M', 'E' });
                for (const uint32_t v : { name, donor }) { const uint8_t* const x = reinterpret_cast<const uint8_t*>(&v); d.insert(d.end(), x, x + 4); }
            }
            if (!d.empty()) { parts.push_back(std::move(d)); names += " " + b; }
        }
        const std::vector<uint8_t> src = BkReadGames(device, path);
        std::string why;
        const std::vector<uint8_t> made = src.empty() ? src : BkMerge(src, parts, why);
        if (made.empty()) { BkLog("PROBLEM: handling: the game's file (%zu bytes) can't take our bikes: %s", src.size(), src.empty() ? "it could not be read" : why.c_str()); return false; }
        CreateDirectoryA((g_bkDir + "\\Cache").c_str(), nullptr);
        const std::string to = g_bkDir + "\\Cache\\vehiclehandling.zmt";
        FILE* f = nullptr;
        bool good = to.size() < 250 && fopen_s(&f, to.c_str(), "wb") == 0 && f;
        if (good) { good = std::fwrite(made.data(), 1, made.size(), f) == made.size(); good = std::fclose(f) == 0 && good; }
        BkLog(good ? "handling: in, of%s (%zu bytes, the game's %zu)" : "PROBLEM: handling of%s could not be written (%zu bytes, the game's %zu)", names.c_str(), made.size(), src.size());
        return good;
    }
    void* BkOnDevice(const char* path, bool readOnly) {
        constexpr char kFile[] = "/vehiclehandling.zmt";
        const size_t n = path ? strnlen(path, 256) : 0, k = sizeof(kFile) - 1;
        bool it = readOnly && g_bk && n > k && n < 256;
        for (size_t i = 0; it && i < k; ++i) { const char c = path[n - k + i]; it = (c == '\\' ? '/' : std::tolower(static_cast<unsigned char>(c))) == kFile[i]; }
        void* const theirs = g_bkDevice(path, readOnly);
        if (!it || !theirs || theirs == g_bkDisk) { return theirs; }
        std::lock_guard<std::recursive_mutex> hold(g_bkHandLock);
        if (g_bk->handling == 1) {
            g_bk->handling = 3;          // so that a read from in here gets the game's own
            BkLog("handling: the game asks for %s", path);
            if (BkMakeHandling(theirs, path)) {
                BkDevice& d = g_bk->device;
                std::memset(&d, 0, sizeof(d));
                d.table = g_bkRelative;
                d.below = g_bkDisk;
                strcpy_s(d.name, sizeof(d.name), (g_bkDir + "\\Cache\\").c_str());
                d.nameOffset = static_cast<int32_t>(n - k + 1);
                g_bk->handling = 2;
            }
        }
        return g_bk->handling == 2 && g_bk->device.nameOffset == static_cast<int32_t>(n - k + 1) ? static_cast<void*>(&g_bk->device) : theirs;
    }
    // ---- Another mod may have its jump on a function of the game before this one looks for it. Such a jump is one instruction, so another
    // one can go over it in one write, and what it led to is gone on to afterwards.
    uint64_t BkJumpAt(uint64_t at) {              // where the jump at AT leads to, 0 if there is none
        uint8_t b[6] = {};
        int32_t rel = 0;
        uint64_t to = 0;
        if (!SeatPeek(at, b, 6)) { return 0; }
        if (b[0] == 0xE9) { std::memcpy(&rel, b + 1, 4); return at + 5 + static_cast<int64_t>(rel); }
        if (b[0] == 0xFF && b[1] == 0x25) { std::memcpy(&rel, b + 2, 4); return SeatPeek(at + 6 + static_cast<int64_t>(rel), &to, 8) ? to : 0; }
        return 0;
    }
    std::string BkJumpOwner(uint64_t at) {        // the file whose code the jump at AT ends in
        for (int i = 0; i < 6; ++i) {
            const uint64_t to = BkJumpAt(at);
            if (!to) { break; }
            at = to;
        }
        HMODULE m = nullptr;
        char path[MAX_PATH] = {};
        if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(at), &m) || !m || !GetModuleFileNameA(m, path, MAX_PATH - 1)) { return "a mod that can't be told"; }
        const char* const name = std::strrchr(path, '\\');
        return name ? name + 1 : path;
    }
    uint8_t* BkRoomNear(uint64_t at) {            // a page a short jump from AT can reach
        for (uint64_t far_ = 0x10000; far_ < 0x70000000ull; far_ += 0x10000) {
            for (int side = 0; side < 2; ++side) {
                if (side && at < far_ + 0x10000) { continue; }
                const uint64_t want = (side ? at - far_ : at + far_) & ~0xFFFFull;
                MEMORY_BASIC_INFORMATION m{};
                if (VirtualQuery(reinterpret_cast<const void*>(want), &m, sizeof(m)) != sizeof(m) || m.State != MEM_FREE) { continue; }
                if (void* const got = VirtualAlloc(reinterpret_cast<void*>(want), 0x1000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) { return static_cast<uint8_t*>(got); }
            }
        }
        return nullptr;
    }
    // OURS goes before the jump of another mod at AT. WAS: what that one led to
    bool BkJumpOver(uint8_t* at, void* ours, void** was) {
        const uint64_t site = reinterpret_cast<uint64_t>(at);
        const uint64_t theirs = BkJumpAt(site);
        if (!theirs || (site & 7) > 3) { return false; }          // it has to be in one piece of eight bytes
        uint8_t* const room = BkRoomNear(site);
        if (!room) { return false; }
        const uint8_t go[6] = { 0xFF, 0x25, 0, 0, 0, 0 };
        std::memcpy(room, go, 6);
        std::memcpy(room + 6, &ours, 8);
        DWORD kept = 0;
        const int64_t away = static_cast<int64_t>(reinterpret_cast<uint64_t>(room)) - static_cast<int64_t>(site + 5);
        if (away > 0x7FFFFFFFll || away < -0x7FFFFFFFll || !VirtualProtect(room, 0x1000, PAGE_EXECUTE_READ, &kept)) { VirtualFree(room, 0, MEM_RELEASE); return false; }
        FlushInstructionCache(GetCurrentProcess(), room, 0x1000);
        HMODULE stays = nullptr;         // the jump leads here for as long as the game runs
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, reinterpret_cast<LPCWSTR>(ours), &stays);
        *was = reinterpret_cast<void*>(theirs);
        volatile LONG64* const word = reinterpret_cast<volatile LONG64*>(site & ~7ull);
        const int32_t rel = static_cast<int32_t>(away);
        bool done = false;
        if (VirtualProtect(const_cast<LONG64*>(word), 8, PAGE_EXECUTE_READWRITE, &kept)) {
            const LONG64 old = *word;
            LONG64 fresh = old;
            uint8_t* const b = reinterpret_cast<uint8_t*>(&fresh) + (site & 7);
            b[0] = 0xE9;
            std::memcpy(b + 1, &rel, 4);
            done = BkJumpAt(site) == theirs && InterlockedCompareExchange64(word, fresh, old) == old;
            VirtualProtect(const_cast<LONG64*>(word), 8, kept, &kept);
            FlushInstructionCache(GetCurrentProcess(), at, 8);
        }
        if (!done) { *was = nullptr; VirtualFree(room, 0, MEM_RELEASE); }
        return done;
    }
    // The game's function that says which device a file is on, with another mod's jump on its first bytes: told by what comes after them
    uint8_t* BkDeviceTaken(FnBkPattern find) {
        constexpr uint8_t kAfter[18] = { 0x8A, 0x0E, 0x48, 0x83, 0xF8, 0x0F, 0xBA, 0x0F, 0, 0, 0, 0x48, 0x0F, 0x42, 0xD0, 0x80, 0xF9, 0x3A };
        const auto right = [&](uint64_t at) { uint8_t x[18] = {}; return BkJumpAt(at) && SeatPeek(at + 17, x, 18) && std::memcmp(x, kAfter, 18) == 0; };
        int n = 0;
        const uint64_t after = reinterpret_cast<uint64_t>(find("8A 0E 48 83 F8 0F BA 0F 00 00 00 48 0F 42 D0 80 F9 3A", &n));
        if (after && n == 1 && right(after - 17)) { return reinterpret_cast<uint8_t*>(after - 17); }
        const auto baseOf = VhProc<uintptr_t(*)()>("getGameBase");
        const uint64_t base = baseOf ? static_cast<uint64_t>(baseOf()) : 0;
        if (base && right(base + 0x968490)) { return reinterpret_cast<uint8_t*>(base + 0x968490); }      // Xbox Series 1.0.2.1
        uint8_t b[16] = {};
        if (base && SeatPeek(base + 0x968490, b, 16)) {
            std::string t;
            for (const uint8_t v : b) { char h[4] = {}; sprintf_s(h, sizeof(h), " %02X", v); t += h; }
            BkLog("handling: at the known place, %d alike:%s", n, t.c_str());
        }
        return nullptr;
    }
    void BkHandlingStart() {
        bool any = false;
        for (const std::string& b : g_bkBikes) { any = any || GetFileAttributesA((g_bkDir + "\\Bikes\\" + b + "\\handling.bin").c_str()) != INVALID_FILE_ATTRIBUTES; }
        if (!any) { return; }
        if (g_bk->handling == 0) { g_bk->handling = 1; }
        const FnBkPattern find = reinterpret_cast<FnBkPattern>(PatternAny());
        const FnBkHook hook = VhProc<FnBkHook>("hookInstall");
        int a = 0, b = 0, c = 0;
        uint8_t* get = static_cast<uint8_t*>(find("56 57 53 48 83 EC 30 89 D3 48 89 CE E8 ? ? ? ? 8A 0E 48 83 F8 0F BA 0F 00 00 00 48 0F 42 D0 80 F9 3A", &a));
        if (!get) {
            get = BkDeviceTaken(find);
            if (get) { a = 1; BkLog("handling: %s has a hook on the game's file function already, so ours goes before it", BkJumpOwner(reinterpret_cast<uint64_t>(get)).c_str()); }
        }
        uint8_t* const fix = static_cast<uint8_t*>(find("41 56 56 57 53 48 83 EC 28 48 89 CB 4C 89 C1 4C 89 C7 48 89 D6 E8 ? ? ? ? 4C 8D 35 ? ? ? ? 84 C0 74 ? 48 85 FF", &b));
        for (int i = 0; get && a == 1 && i < 0x200 && !g_bkDisk; ++i) {
            const uint8_t* const p = get + i;
            if (p[0] == 0x48 && p[1] == 0x8D && p[2] == 0x05 && std::memcmp(p + 7, "\x48\x85\xC9\x0F\x85", 5) == 0) { g_bkDisk = BkTarget(get + i, 7); }
        }
        // the table of functions of a device that reads from a folder: one of a few made alike, told by its name function and by what it calls
        const auto right = [&](uint64_t table) {
            uint64_t name = 0, attrs = 0;
            uint8_t n[5] = {}, x[64] = {};
            if (!SeatPeek(table + 62 * 8, &name, 8) || !SeatPeek(table + 45 * 8, &attrs, 8) || !SeatPeek(name, n, 5) || std::memcmp(n, "\x48\x8D\x41\x10\xC3", 5) != 0 || !SeatPeek(attrs, x, 64)) { return false; }
            for (int i = 0; i < 59; ++i) { int32_t rel = 0; std::memcpy(&rel, x + i + 1, 4); if (x[i] == 0xE8 && attrs + i + 5 + static_cast<int64_t>(rel) == reinterpret_cast<uint64_t>(fix)) { return true; } }
            return false;
            };
        const auto baseOf = VhProc<uintptr_t(*)()>("getGameBase");
        const uint8_t* const base = baseOf ? reinterpret_cast<const uint8_t*>(baseOf()) : nullptr;
        if (base && fix && b == 1) {
            uint32_t nt = 0;
            std::memcpy(&nt, base + 0x3C, 4);
            uint16_t sections = 0, optional = 0;
            std::memcpy(&sections, base + nt + 6, 2);
            std::memcpy(&optional, base + nt + 20, 2);
            for (int s = 0; s < sections && !g_bkRelative; ++s) {
                uint32_t h[10] = {};
                std::memcpy(h, base + nt + 24 + optional + 40 * s, 40);
                if (!(h[9] & 0x20000000u) || h[2] < 64) { continue; }       // code only
                const uint8_t* p = base + h[3];
                const uint8_t* const end = p + h[2] - 48;
                while (p < end && !g_bkRelative) {
                    p = static_cast<const uint8_t*>(std::memchr(p, 0x56, end - p));
                    if (!p) { break; }
                    if (std::memcmp(p, "\x56\x48\x83\xEC\x20\x48\x89\xCE\xE8", 9) == 0 && std::memcmp(p + 13, "\x48\x8D\x05", 3) == 0
                        && std::memcmp(p + 20, "\x48\x89\x06\x48\xC7\x46\x08\x00\x00\x00\x00\x48\x89\xF0\x48\x83\xC4\x20\x5E\xC3", 20) == 0) {
                        ++c;
                        uint8_t* const table = BkTarget(const_cast<uint8_t*>(p) + 13, 7);
                        if (right(reinterpret_cast<uint64_t>(table))) { g_bkRelative = reinterpret_cast<void**>(table); }
                    }
                    ++p;
                }
            }
        }
        const bool found = get && a == 1 && g_bkDisk && g_bkRelative && hook;
        int on = found ? hook(g_hModule, get, reinterpret_cast<void*>(&BkOnDevice), reinterpret_cast<void**>(&g_bkDevice), nullptr, 0) : 0;
        if (found && !on) {           // one mod a function is all the launcher does
            on = BkJumpOver(get, reinterpret_cast<void*>(&BkOnDevice), reinterpret_cast<void**>(&g_bkDevice)) ? 1 : 0;
            BkLog(on ? "handling: shared with the other mod" : "PROBLEM: handling: the function could not be shared with the other mod");
        }
        if (!on) { BkLog("PROBLEM: handling: the game's file functions were not found (%d, %d, disk %d, %d alike, table %d), so the bikes stay locked", get ? a : 0, fix ? b : 0, g_bkDisk ? 1 : 0, c, g_bkRelative ? 1 : 0); }
        else { BkLog("handling: ready, waiting for the game to read its own"); }
    }
    // ---- The bikes' engines. Which vehicle has which engine sound is a list of names in one of the game's sound files,
    // config/game_common.dat581.rel. One that is not in it gets the same plain engine as any other. The file is read out of an archive,
    // so as the game does that, the names of our bikes are put over those of trailers, which have no engine, each with its donor's sound.
    struct BkSoundTable { uint32_t at; bool wide, byLow; };
    constexpr BkSoundTable kBkSoundTables[4] = { { 0xD39884, false, false },{ 0xD3A0B4, true, false },{ 0xD476F0, false, true },{ 0xE2866C, true, true } };
    constexpr const char* kBkNoEngine[] = { "trailerbaggage1", "trailerbaggage2", "trailerboats1", "trailerboats2", "trailerboats3", "trailerboats4", "trailerboats5", "trailerbox", "trailercar", "trailerfood", "trailerfuel",
        "trailerjetfuel", "trailersmall", "trailersmoker", "trailertip", "traileruld1", "traileruld2", "trailerwyman", "traileradvert", "graintrailer", "baletrailer", "quadtrailer", "freighttrailer" };
    // D with WANTED (bike, whose sound) in its four tables. False, and nothing changed, if any of it is not as expected
    bool BkSoundList(std::vector<uint8_t>& d, const std::vector<std::pair<std::string, std::string>>& wanted, std::string& why) {
        std::vector<uint8_t> out = d;
        for (const BkSoundTable& t : kBkSoundTables) {
            const size_t one = t.wide ? 12 : 8;
            uint32_t n = 0;
            if (t.at + 4ull > d.size()) { why = "it is too short"; return false; }
            std::memcpy(&n, d.data() + t.at, 4);
            if (!n || n > 1000000 || t.at + 4 + n * one > d.size()) { why = "its tables are elsewhere"; return false; }
            const auto key = [&](const std::string& s) { return t.wide ? ModelKeyFromName(s) : static_cast<uint64_t>(BkJoaat(s.c_str())); };
            const auto before = [&](const std::pair<uint64_t, uint32_t>& a, const std::pair<uint64_t, uint32_t>& b) { return t.byLow && (a.first & 255) != (b.first & 255) ? (a.first & 255) < (b.first & 255) : a.first < b.first; };
            std::vector<std::pair<uint64_t, uint32_t>> rows(n);
            for (uint32_t i = 0; i < n; ++i) { const uint8_t* const p = d.data() + t.at + 4 + i * one; std::memcpy(&rows[i].first, p, one - 4); std::memcpy(&rows[i].second, p + one - 4, 4); }
            for (uint32_t i = 1; i < n; ++i) { if (!before(rows[i - 1], rows[i])) { why = "its tables are ordered another way"; return false; } }
            const auto find = [&](uint64_t k) { const auto i = std::lower_bound(rows.begin(), rows.end(), std::pair<uint64_t, uint32_t>(k, 0), before); return i != rows.end() && i->first == k ? static_cast<size_t>(i - rows.begin()) : static_cast<size_t>(-1); };
            std::vector<std::pair<size_t, std::pair<uint64_t, uint32_t>>> change;
            size_t spare = 0;
            for (const auto& w : wanted) {
                if (find(key(w.first)) != static_cast<size_t>(-1)) { continue; }          // another mod has put it in already
                const size_t donor = find(key(w.second));
                size_t at = static_cast<size_t>(-1);
                while (at == static_cast<size_t>(-1) && spare < std::size(kBkNoEngine)) { at = find(key(kBkNoEngine[spare++])); }
                if (donor == static_cast<size_t>(-1) || at == static_cast<size_t>(-1)) { why = donor == static_cast<size_t>(-1) ? w.second + " is not in it" : "there is no room in it"; return false; }
                change.push_back({ at,{ key(w.first), rows[donor].second } });
            }
            for (const auto& c : change) { rows[c.first] = c.second; }
            std::sort(rows.begin(), rows.end(), before);
            for (uint32_t i = 0; i < n; ++i) { uint8_t* const p = out.data() + t.at + 4 + i * one; std::memcpy(p, &rows[i].first, one - 4); std::memcpy(p + one - 4, &rows[i].second, 4); }
        }
        d = std::move(out);
        return true;
    }
    // Sounds\bikes.txt: which recording each bike has. SoundWanted: whether it is to be heard on that one
    std::map<std::string, std::string> g_soundOf;
    constexpr char kBkSilent[] = "raiden";                  // the game's electric car
    void SoundsRead() {
        g_soundOf.clear();
        char path[MAX_PATH + 40] = {};
        if (!GetDataFile(path, sizeof(path), "Sounds\\bikes.txt", false)) { return; }
        const std::vector<uint8_t> d = BkWhole(path);
        const std::string text(d.begin(), d.end());
        const auto trim = [](const std::string& t) { const size_t a = t.find_first_not_of(" \t\r"), b = t.find_last_not_of(" \t\r"); return a == std::string::npos ? std::string() : t.substr(a, b - a + 1); };
        for (size_t at = 0; at < text.size();) {
            const size_t end = ValMin(text.find('\n', at), text.size());
            const std::string line = text.substr(at, end - at);
            at = end + 1;
            const size_t eq = line.find('=');
            if (line.empty() || line[0] == '#' || eq == std::string::npos) { continue; }
            const std::string bike = trim(line.substr(0, eq)), set = trim(line.substr(eq + 1));
            if (!bike.empty() && !set.empty()) { g_soundOf[bike] = set; }
        }
    }
    void SoundsWrite() {
        char path[MAX_PATH + 40] = {};
        FILE* f = nullptr;
        if (!GetDataFile(path, sizeof(path), "Sounds\\bikes.txt", true) || fopen_s(&f, path, "w") != 0 || !f) { return; }
        std::fprintf(f, "# bike = the folder of its sound. One that is not in here has the game's own engine\n");
        for (const auto& s : g_soundOf) { std::fprintf(f, "%s = %s\n", s.first.c_str(), s.second.c_str()); }
        std::fclose(f);
    }
    bool SoundWanted(const std::string& bike) {
        const auto it = g_soundOf.find(bike);
        char path[MAX_PATH + 40] = {};
        return g_realSounds && it != g_soundOf.end() && GetDataFile(path, sizeof(path), ("Sounds\\" + it->second + "\\engine.txt").c_str(), false) && GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
    }
    std::string BkEngineOf(const std::string& bike) { const std::string of = BkSays(bike, "sound"); return of.empty() ? BkSays(bike, "donor") : of; }      // the game's own engine for it
    int BkBikeAt(const std::string& bike) { for (size_t i = 0; i < g_bkBikes.size() && i < 32; ++i) { if (g_bkBikes[i] == bike) { return static_cast<int>(i); } } return -1; }
    bool BkMuted(const std::string& bike) { const int i = BkBikeAt(bike); return g_bk && i >= 0 && (g_bk->muted >> i & 1u) != 0; }
    using FnBkPackRead = int (*)(void*, int64_t, void*, int);
    FnBkPackOpen g_bkPackOpen = nullptr;
    FnBkPackRead g_bkPackRead = nullptr;
    std::mutex g_bkSoundLock;
    std::vector<uint8_t> g_bkSoundWas, g_bkSoundNow;
    std::atomic<int64_t> g_bkSoundFile{ -1 };
    size_t g_bkSoundAt = 0, g_bkBiggest[4] = {};
    struct BkPieceRead { size_t at, n; uint64_t to; };
    BkPieceRead g_bkPieces2[40] = {};
    int g_bkPieceN = 0;
    std::atomic<int> g_bkSoundState{ 0 };       // 0 not come by yet, 1 being read, 2 in, 3 could not be done
    int64_t BkOnPackOpen(void* pack, const char* path, bool readOnly) {
        const int64_t file = g_bkPackOpen(pack, path, readOnly);
        constexpr char kName[] = "game_common.dat581.rel";       // the main one. The packs have their own, dlcStory000_game_common.dat581.rel, with no bikes in them
        const size_t n = path ? strnlen(path, 256) : 0;
        if (file == -1 || n < sizeof(kName) - 1 || n >= 256 || _stricmp(path + n - (sizeof(kName) - 1), kName) != 0) { return file; }
        if (n >= sizeof(kName) && path[n - sizeof(kName)] != '/' && path[n - sizeof(kName)] != '\\') { return file; }
        std::lock_guard<std::mutex> hold(g_bkSoundLock);
        if (g_bkSoundState != 0) { return file; }           // done already
        BkLog("sounds: the game opens %s", path);
        std::vector<uint8_t> d;
        const int64_t mine = g_bkPackOpen(pack, path, true);
        for (; mine != -1;) {
            const size_t at = d.size();
            d.resize(at + 0x100000);
            const int got = g_bkPackRead(pack, mine, d.data() + at, 0x100000);
            d.resize(at + (got > 0 ? static_cast<size_t>(got) : 0));
            if (got <= 0 || d.size() > 256u * 1024 * 1024) { break; }
        }
        if (mine != -1) { BkCall<int>(pack, 0x88 / 8, mine); }
        std::vector<std::pair<std::string, std::string>> want;
        for (const std::string& b : g_bkBikes) { const std::string of = BkEngineOf(b); if (!of.empty()) { want.push_back({ b, of }); } }
        g_bkSoundWas = d;
        std::string why;
        // the ones with a recording on them are silent in the game. Settings are not read yet: this is before any of the mod runs
        SoundsRead();
        char path2[MAX_PATH + 40] = {};
        if (GetDataFile(path2, sizeof(path2), "settings.cfg", false)) {
            const std::vector<uint8_t> cfg = BkWhole(path2);
            if (std::string(cfg.begin(), cfg.end()).find("realsounds=0") != std::string::npos) { g_realSounds = false; }
        }
        std::vector<std::pair<std::string, std::string>> quiet = want;
        uint32_t muted = 0;
        for (auto& w : quiet) { const int i = BkBikeAt(w.first); if (i >= 0 && SoundWanted(w.first)) { w.second = kBkSilent; muted |= 1u << i; } }
        bool done = muted != 0 && BkSoundList(d, quiet, why);
        if (!done) { if (muted) { BkLog("PROBLEM: sounds: no bike can be made silent: %s", why.c_str()); } muted = 0; done = !want.empty() && BkSoundList(d, want, why); }
        g_bk->muted = done ? muted : 0;
        if (!done) { BkLog("PROBLEM: sounds: the game's list (%zu bytes) can't take our bikes: %s", d.size(), why.c_str()); g_bkSoundState = 3; return file; }
        g_bkSoundNow = std::move(d);
        g_bkSoundAt = 0;
        g_bkSoundState = 1;
        g_bkSoundFile = file;
        return file;
    }
    int BkOnPackRead(void* pack, int64_t file, void* to, int size) {
        const int got = g_bkPackRead(pack, file, to, size);
        if (got <= 0 || file == -1 || file != g_bkSoundFile.load(std::memory_order_acquire)) { return got; }
        std::lock_guard<std::mutex> hold(g_bkSoundLock);
        const size_t n = static_cast<size_t>(got);
        if (file != g_bkSoundFile || g_bkSoundAt + n > g_bkSoundWas.size() || std::memcmp(to, g_bkSoundWas.data() + g_bkSoundAt, n) != 0) {
            g_bkSoundFile = -1;
            if (g_bkSoundState == 1) { g_bkSoundState = 3; BkLog("PROBLEM: sounds: the game reads its list another way (%zu bytes at %zX)", n, g_bkSoundAt); }
            return got;
        }
        std::memcpy(to, g_bkSoundNow.data() + g_bkSoundAt, n);
        // Where each list ends up, to change it later. The game reads through a small buffer, but the bulk of a long list goes straight to its
        // place: the biggest piece of it says where that is. Whether it is so is looked at before anything is changed
        if (g_bkPieceN < 40) { g_bkPieces2[g_bkPieceN++] = BkPieceRead{ g_bkSoundAt, n, reinterpret_cast<uint64_t>(to) }; }
        for (int t = 0; t < 4; ++t) {
            const size_t rows = kBkSoundTables[t].at + 4ull;
            uint32_t count = 0;
            std::memcpy(&count, g_bkSoundNow.data() + kBkSoundTables[t].at, 4);
            const size_t end = rows + count * (kBkSoundTables[t].wide ? 12ull : 8ull), from = ValMax(rows, g_bkSoundAt), till = ValMin(end, g_bkSoundAt + n);
            if (from < till && till - from > g_bkBiggest[t]) { g_bkBiggest[t] = till - from; g_bk->soundRows[t] = reinterpret_cast<uint64_t>(to) + rows - g_bkSoundAt; g_bk->soundN[t] = count; }
        }
        g_bkSoundAt += n;
        // past the last list: done
        uint32_t last = 0;
        std::memcpy(&last, g_bkSoundNow.data() + kBkSoundTables[3].at, 4);
        if (g_bkSoundState == 1 && g_bkSoundAt >= kBkSoundTables[3].at + 4ull + last * 12ull) {
            g_bkSoundState = 2;
            g_bkSoundFile = -1;
            BkLog("sounds: in, each bike has the engine of its donor, %d of them silent for a recording", std::popcount(g_bk->muted));
        }
        return got;
    }
    void BkSoundTell() {                 // how the game read its list, once: to find another way by
        static bool s_told = false;
        if (s_told) { return; }
        s_told = true;
        for (int i = 0; i < g_bkPieceN; ++i) { BkLog("sounds: read of %zX at %zX to %llX", g_bkPieces2[i].n, g_bkPieces2[i].at, static_cast<unsigned long long>(g_bkPieces2[i].to)); }
    }
    // Which engine the game has for one of ours, changed in its lists while it runs. It counts for the next one that is made.
    // Every number is looked at before anything is written: if the lists are not there any more, nothing is touched
    bool BkMute(const std::string& bike, bool silent) {
        const int me = BkBikeAt(bike);
        if (me < 0) { return true; }
        if (BkMuted(bike) == silent) { return true; }
        uint64_t to[4] = {};
        uint32_t what[4] = {};
        const std::string of = silent ? kBkSilent : BkEngineOf(bike);
        for (int t = 0; t < 4; ++t) {
            const BkSoundTable& k = kBkSoundTables[t];
            const uint64_t rows = g_bk->soundRows[t], one = k.wide ? 12 : 8;
            if (!rows) { BkLog("PROBLEM: sounds: list %d was never seen", t); BkSoundTell(); return false; }
            const auto find = [&](const std::string& s) -> uint64_t {
                const uint64_t want = k.wide ? ModelKeyFromName(s) : BkJoaat(s.c_str());
                uint32_t lo = 0, hi = g_bk->soundN[t];
                while (lo < hi) {
                    const uint32_t mid = lo + (hi - lo) / 2;
                    uint64_t v = 0;
                    if (!SeatPeek(rows + mid * one, &v, one - 4)) { return 0; }
                    if (v == want) { return rows + mid * one + one - 4; }
                    const bool below = k.byLow && (v & 255) != (want & 255) ? (v & 255) < (want & 255) : v < want;
                    if (below) { lo = mid + 1; }
                    else { hi = mid; }
                }
                return 0;
                };
            const uint64_t from = find(of);
            to[t] = find(bike);
            if (!from || !to[t] || !SeatPeek(from, &what[t], 4)) { BkLog("PROBLEM: sounds: list %d is not at %llX (%s %d, %s %d)", t, static_cast<unsigned long long>(rows), of.c_str(), from ? 1 : 0, bike.c_str(), to[t] ? 1 : 0); BkSoundTell(); return false; }
        }
        for (int t = 0; t < 4; ++t) {
            SIZE_T put = 0;
            if (!WriteProcessMemory(GetCurrentProcess(), reinterpret_cast<void*>(to[t]), &what[t], 4, &put) || put != 4) { return false; }
        }
        g_bk->muted = silent ? g_bk->muted | 1u << me : g_bk->muted & ~(1u << me);
        return true;
    }
    void BkSoundsStart() {
        const FnBkPattern find = reinterpret_cast<FnBkPattern>(PatternAny());
        const FnBkHook hook = VhProc<FnBkHook>("hookInstall");
        int a = 0, b = 0;
        uint8_t* const open = static_cast<uint8_t*>(find("56 48 83 EC 20 48 C7 C0 FF FF FF FF 45 84 C0 74 1F 48 89 CE E8 ? ? ? ? 48 89 F1 89 C2 E8 ? ? ? ? 48 83 F8 01 48 89 C1 48 19 C0 48 09 C8", &a));
        uint8_t* const read = static_cast<uint8_t*>(find("41 56 56 57 55 53 48 83 EC 30 44 89 CE 4C 89 C7 48 89 D3 49 89 CE 4D 85 C0 75 01 CC 48 8B 93 08 00 01 00 48 8D 4C 24 2C E8", &b));
        if (open && a == 1) { g_bkOpenEntry = reinterpret_cast<FnBkOpenEntry>(BkTarget(open + 30, 5)); }       // it finds the file by its name and goes on to this
        const int x = open && read && a == 1 && b == 1 && hook ? hook(g_hModule, read, reinterpret_cast<void*>(&BkOnPackRead), reinterpret_cast<void**>(&g_bkPackRead), nullptr, 0) : 0;
        const int y = x ? hook(g_hModule, open, reinterpret_cast<void*>(&BkOnPackOpen), reinterpret_cast<void**>(&g_bkPackOpen), nullptr, 0) : 0;
        BkLog(y ? "sounds: ready, waiting for the game to read its own" : "PROBLEM: sounds: the game's archive functions were not found (%d, %d)", open ? a : 0, read ? b : 0);
    }

    // A bike whose handling the game does not have would crash it. The menu asks this before it brings one out
    bool BikeReady(uint64_t model) {
        if (!g_bk || g_bk->handling == 0 || g_bk->handling == 2) { return true; }
        for (const std::string& b : g_bkBikes) {
            if (ModelKeyFromName(b) != model || GetFileAttributesA((g_bkDir + "\\Bikes\\" + b + "\\handling.bin").c_str()) == INVALID_FILE_ATTRIBUTES) { continue; }
            BkLog("PROBLEM: %s was not spawned, as the game %s", b.c_str(), g_bk->handling == 1 ? "never came for its handling" : "has no handling for it");
            return false;
        }
        return true;
    }

    // TDBBikeLife kept tidy: what older builds put loose in it goes into folders, and their look files go
    void TidyFolder() {
        char path[MAX_PATH + 40] = {};
        if (!GetDataFile(path, sizeof(path), "", false)) { return; }
        const std::string dir = path;
        for (const char* f : { "bikes-look.txt", "bikes-look2.txt", "bikes-look3.txt", "handling-look.txt" }) { DeleteFileA((dir + f).c_str()); }
        const auto move = [&](const char* which, const char* folder) {
            std::vector<std::string> names;
            WIN32_FIND_DATAA fd{};
            const HANDLE h = FindFirstFileA((dir + which).c_str(), &fd);
            if (h == INVALID_HANDLE_VALUE) { return; }
            do { if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) { names.push_back(fd.cFileName); } } while (FindNextFileA(h, &fd));
            FindClose(h);
            if (names.empty()) { return; }
            CreateDirectoryA((dir + folder).c_str(), nullptr);
            for (const std::string& n : names) { MoveFileExA((dir + n).c_str(), (dir + folder + "\\" + n).c_str(), MOVEFILE_REPLACE_EXISTING); }
            };
        move("sit-*.bin", "Seat Saves");
        move("banner*.png", "Banners");
    }
    // As soon as ViceHook has loaded this mod: well before the game reads its vehicles
    void BikesStart() {
        char path[MAX_PATH + 40] = {};
        if (!g_hModule || GetModuleFileNameA(g_hModule, path, MAX_PATH) == 0) { return; }
        g_bkDir = path;
        const size_t cut = g_bkDir.find_last_of('\\');
        if (cut == std::string::npos) { return; }
        g_bkDir = g_bkDir.substr(0, cut) + "\\TDBBikeLife";
        constexpr uint64_t kMark = 0x36534B4942424454ull;
        char v[40] = {};
        if (GetEnvironmentVariableA("TDBBIKELIFE_BIKES", v, sizeof(v)) > 0) {      // the mod was loaded again in the same game
            const uint64_t at = std::strtoull(v, nullptr, 16);
            uint64_t mark = 0;
            if (at && SeatPeek(at, &mark, 8) && mark == kMark) {
                g_bk = reinterpret_cast<BkTable*>(at);
                g_bkQuiet = GetFileAttributesA((g_bkDir + "\\bikes.log").c_str()) == INVALID_FILE_ATTRIBUTES;
                BkLog("the mod was loaded again");
                for (uint32_t i = 0; i < g_bk->n; ++i) {
                    const std::string key = g_bk->f[i].key;
                    if (key.size() > 12 && key.compare(key.size() - 12, 12, "/vehicleinfo") == 0) { g_bkBikes.push_back(key.substr(0, key.size() - 12)); }
                }
                if (g_bk->n && BkFind()) { BkTexturesStart(); BkHandlingStart(); if (g_bk->prepared) { BkHookNames(); } }
            }
            return;
        }
        WIN32_FIND_DATAA fd{};
        const HANDLE any = FindFirstFileA((g_bkDir + "\\Bikes\\*").c_str(), &fd);
        if (any == INVALID_HANDLE_VALUE) { return; }       // no bikes folder: nothing of this runs, and the game is left alone
        FindClose(any);
        BkLog("TDB Bike Life, bikes of its own (build 38)");
        if (GetModuleHandleA("carloader.dll")) { BkLog("STOPPED: carloader.dll runs too. Two loaders can't both change the game's list of vehicles, so this one stays out"); return; }
        if (!BkRead()) { return; }
        g_bk = static_cast<BkTable*>(VirtualAlloc(nullptr, sizeof(BkTable), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
        if (!g_bk) { return; }
        g_bk->mark = kMark;
        BkFill();
        for (const std::string& b : g_bkBikes) { BkLog("bike: %s", b.c_str()); }
        if (!BkFind()) { g_bk->n = 0; g_bkBikes.clear(); }
        else { BkTexturesStart(); BkHandlingStart(); BkSoundsStart(); BkLog("ready, waiting for the game to read its files"); }
        sprintf_s(v, sizeof(v), "%llX", static_cast<unsigned long long>(reinterpret_cast<uint64_t>(g_bk)));
        SetEnvironmentVariableA("TDBBIKELIFE_BIKES", v);
    }

    // ViceHookOnLoad. Where hooks are shut for as long as that runs (VISE), the bikes go in on a thread of ours right beside it: the
    // game has not read its files by then, and if it is quicker, it waits (BkAwait)
    DWORD WINAPI BikesThread(void*) {
        const ULONGLONG from = GetTickCount64();
        BikesStart();
        BkLog("started beside VISE, in %llu ms", GetTickCount64() - from);
        g_bkStarter = 0;
        return 0;
    }
    void BikesBegin() {
        if (!OnVise()) { BikesStart(); return; }
        HMODULE kept = nullptr;          // this mod stays loaded from here on: the thread is in it, and the launcher may be led to it (BkLeadSlot)
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, reinterpret_cast<LPCWSTR>(&BikesThread), &kept);
        DWORD id = 0;
        const HANDLE h = CreateThread(nullptr, 0, &BikesThread, nullptr, CREATE_SUSPENDED, &id);
        if (!h) { return; }
        g_bkStarter = id;
        ResumeThread(h);
        CloseHandle(h);
    }

    // ---- The bikes' paint goes in where the game asks its storage for a piece of a picture. How the game asks, and how to find
    // the function it asks with, is from ViceHook's textures.cpp (MIT). ViceHook's own swap leaves out the reads that go
    // straight to the card's memory, so it is done here.
    struct BkRequest {
        uint64_t options;
        void* to;
        uint64_t pageOffset;
        uint32_t toSize;
        const void* source;        // the storage's file, or memory
        uint64_t offset;
        uint32_t size, between;
        uint64_t tag;
        const char* name;
    };
    constexpr uint64_t kBkToPages = 1ull << 21, kBkFromMemory = 1ull << 22;
    struct BkPiece { uint64_t offset; uint32_t stored, size; const uint8_t* bytes; void* file; uint64_t inFile; };
    using FnBkEnqueue = void (*)(void*, const BkRequest*);
    std::vector<BkPiece> g_bkPieces;                  // by offset, and never changed once the hook is on
    FnBkEnqueue g_bkEnqueue = nullptr;
    std::atomic<uint32_t> g_bkAsked{ 0 }, g_bkGave{ 0 }, g_bkSaid{ 0 }, g_bkNear{ 0 }, g_bkKind[4] = {};
    void* g_bkFactory = nullptr;
    void BkOpenPaint();
    std::wstring BkWide(const std::string& s) {
        std::wstring w(s.size() + 1, L'\0');
        const int n = MultiByteToWideChar(CP_ACP, 0, s.c_str(), -1, w.data(), static_cast<int>(w.size()));
        w.resize(n > 0 ? n - 1 : 0);
        return w;
    }
    void BkSay(const char* what, const BkRequest& r, const BkPiece& p) {
        if ((what[0] == 'G' ? g_bkSaid : g_bkNear).fetch_add(1) >= 24) { return; }
        BkLog("paint: %s: read of %X for %X at %llX, options %llX | our piece %llX, %X for %X", what, r.size, r.toSize, static_cast<unsigned long long>(r.offset),
            static_cast<unsigned long long>(r.options), static_cast<unsigned long long>(p.offset), p.stored, p.size);
    }
    std::atomic<const void*> g_bkRight[32];
    bool BkRightFile(const void* file, bool add) {         // whether one of our pieces was read from this file. ADD: one was
        for (std::atomic<const void*>& f : g_bkRight) {
            const void* was = f.load();
            if (was == file) { return true; }
            if (!was) { return add && (f.compare_exchange_strong(was, file) || was == file); }
        }
        return false;
    }
    void BkOnEnqueue(void* queue, const BkRequest* r) {
        ++g_bkAsked;
        if (r) { ++g_bkKind[r->options & kBkFromMemory ? 0 : r->options & kBkToPages ? 1 : r->options & 0x1F ? 2 : 3]; }
        if (!r || (r->options & kBkFromMemory) || g_bkPieces.empty()) { g_bkEnqueue(queue, r); return; }
        const auto p = std::lower_bound(g_bkPieces.begin(), g_bkPieces.end(), r->offset, [](const BkPiece& a, uint64_t at) { return a.offset < at; });
        if (p == g_bkPieces.end() || p->offset >= r->offset + ValMax<uint32_t>(r->size, 1)) { g_bkEnqueue(queue, r); return; }
        // the same place in another file is another thing: the sizes tell
        // The same place in another file is another thing (someone's clothes once got a bike's paint). Told apart by the packed size: the
        // game reads a piece without its padding, which is up to 4 KB. A file that one of our pieces was in is the right file for the others
        if (p->offset != r->offset || p->size != r->toSize) {
            if (p->offset == r->offset || r->size < 0x400000) { BkSay("near one of ours, left alone", *r, *p); }
            g_bkEnqueue(queue, r);
            return;
        }
        const uint32_t apart = p->stored > r->size ? p->stored - r->size : r->size - p->stored;
        const bool fits = apart < 0x1000;
        if (!fits && !BkRightFile(r->source, false)) {
            BkSay("NOT given, another file at the same place", *r, *p);
            g_bkEnqueue(queue, r);
            return;
        }
        if (fits) { BkRightFile(r->source, true); }
        BkRequest mine = *r;
        const bool pages = (r->options & kBkToPages) != 0;
        mine.between = 0;
        mine.size = p->size;
        if (pages && p->file) { mine.options = kBkToPages; mine.source = p->file; mine.offset = p->inFile; }
        else { mine.options = kBkFromMemory | (r->options & kBkToPages); mine.source = p->bytes; mine.offset = 0; }
        ++g_bkGave;
        BkSay(!pages ? "GIVEN from memory" : p->file ? "GIVEN from its file" : "GIVEN from memory, to pages", *r, *p);
        g_bkEnqueue(queue, &mine);
    }
    struct BkGuid { uint32_t a; uint16_t b, c; uint8_t d[8]; };
    constexpr BkGuid kBkStorage = { 0x62959d11, 0xd45f, 0x4884,{ 0xa0, 0xa3, 0xf7, 0x86, 0x2e, 0xa2, 0x43, 0xae } };
    // Where the game keeps the address of DStorageGetFactory, as game+this. It is the same under every launcher, as long as the
    // game is the same one, so it goes with that one's build. From the log of a launcher where the paint works ("paint: storage slot game+0x...")
    constexpr uint32_t kBkStorageSlot = 0x6793FB8, kBkStorageBuild = 1794606036;      // Xbox Series 1.0.2.1
    bool BkIsCode(uint64_t at) {
        MEMORY_BASIC_INFORMATION m{};
        return at > 0x10000 && VirtualQuery(reinterpret_cast<const void*>(at), &m, sizeof(m)) == sizeof(m) && m.State == MEM_COMMIT
            && (m.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) != 0 && (m.Protect & PAGE_GUARD) == 0;
    }
    // Goes over the game in memory. LOOK gets each piece of it, and says true to stop
    template <class F> void BkOverGame(uint64_t base, uint64_t size, F look) {
        constexpr size_t kPiece = 0x100000, kMore = 64;      // each piece runs a little into the next, so nothing is cut in two
        std::vector<uint8_t> b(kPiece + kMore);
        for (uint64_t at = 0; at < size; at += kPiece) {
            const size_t want = static_cast<size_t>(ValMin<uint64_t>(kPiece + kMore, size - at));
            if (SeatPeek(base + at, b.data(), want)) { if (look(at, b.data(), want)) { return; } continue; }
            for (size_t p = 0; p < want; p += 0x1000) {      // part of it can't be read: page by page, with what can't as zeros
                const size_t n = ValMin<size_t>(0x1000, want - p);
                if (!SeatPeek(base + at + p, b.data() + p, n)) { std::memset(b.data() + p, 0, n); }
            }
            if (look(at, b.data(), want)) { return; }
        }
    }
    // The game's DStorageGetFactory, from the place its import names. Some launchers (Bogdy 3.4.1) don't leave the start of the game
    // in memory as it was, so the list of imports can't be found from there: then it is looked for by what is in it
    void* BkStorageGetter() {
        const auto baseOf = VhProc<uintptr_t(*)()>("getGameBase");
        const uint64_t base = baseOf ? static_cast<uint64_t>(baseOf()) : 0;
        const auto u32 = [](uint64_t at) { uint32_t v = 0; SeatPeek(at, &v, 4); return v; };
        const auto text = [](uint64_t at, char* to, size_t n) { for (size_t i = 0; i + 1 < n; ++i) { if (!SeatPeek(at + i, to + i, 1) || !to[i]) { to[i] = 0; return; } } to[n - 1] = 0; };
        if (!base) { BkLog("paint: ViceHook does not say where the game is"); return nullptr; }
        const auto slot = [&](uint64_t rva, const char* how) -> void* {
            uint64_t to = 0;
            if (!SeatPeek(base + rva, &to, 8) || !BkIsCode(to)) { BkLog("paint: storage slot game+0x%llX (%s) holds %llX, which is no function", static_cast<unsigned long long>(rva), how, static_cast<unsigned long long>(to)); return nullptr; }
            char m[160] = {};
            sprintf_s(m, sizeof(m), "TDBBike paint: storage slot game+0x%llX (%s)", static_cast<unsigned long long>(rva), how);
            logLine(m);
            BkLog("%s", m + 8);
            return reinterpret_cast<void*>(to);
            };
        const uint32_t pe = u32(base + 0x3C);
        const uint64_t nt = base + pe;
        const bool head = pe > 0 && pe < 0x1000 && u32(nt) == 0x4550;
        const uint32_t dir = head ? u32(nt + 0x90) : 0;
        uint32_t size = head ? u32(nt + 0x50) : 0;
        if (size < 0x100000 || size > 0x20000000) { size = 0xB06D000; }
        // the runner may point past the entries once they are filled in: back to the first
        const auto dll = [&](uint64_t d, char* name) { const uint32_t n = u32(d + 12); if (!n || n >= size || !u32(d + 16)) { return false; } text(base + n, name, 64); const size_t l = std::strlen(name); return l > 4 && l < 63 && _stricmp(name + l - 4, ".dll") == 0; };
        char name[64] = {};
        int dlls = 0;
        if (dir && dir < size) {
            uint64_t d = base + dir;
            for (int back = 0; back < 4096 && dll(d - 20, name); ++back) { d -= 20; }
            for (int i = 0; i < 4096 && dll(d, name); ++i, d += 20) {
                ++dlls;
                if (_stricmp(name, "XCRDAPI.dll") != 0) { continue; }
                const uint32_t names = u32(d) ? u32(d) : u32(d + 16);
                for (int k = 0; k < 4096; ++k) {
                    uint64_t n = 0;
                    if (!SeatPeek(base + names + 8 * k, &n, 8) || !n) { break; }
                    if ((n >> 63) || n >= size) { continue; }
                    char fn[64] = {};
                    text(base + n + 2, fn, sizeof(fn));
                    if (std::strcmp(fn, "DStorageGetFactory") == 0) { if (void* const to = slot(u32(d + 16) + 8ull * k, "import list")) { return to; } }
                }
            }
        }
        char exe[MAX_PATH] = {};
        GetModuleFileNameA(nullptr, exe, MAX_PATH);
        const char* const cut = std::strrchr(exe, '\\');
        BkLog("paint: the import list did not have the storage (%s, header %s, list at %X, %d dlls). Looking another way", cut ? cut + 1 : exe, head ? "there" : "gone", dir, dlls);
        // the name itself, then the list of names it is in, then the entry that has that list
        static const char kName[] = "DStorageGetFactory";
        std::vector<uint64_t> named, listed;
        BkOverGame(base, size, [&](uint64_t at, const uint8_t* b, size_t n) {
            for (size_t i = 2; i + sizeof(kName) <= n; ++i) {
                const void* const p = std::memchr(b + i, 'D', n - sizeof(kName) + 1 - i);
                if (!p) { break; }
                i = static_cast<size_t>(static_cast<const uint8_t*>(p) - b);
                if (std::memcmp(p, kName, sizeof(kName)) == 0 && (named.empty() || named.back() != at + i - 2)) { named.push_back(at + i - 2); }
            }
            return named.size() > 8;
            });
        if (!named.empty()) {
            BkOverGame(base, size, [&](uint64_t at, const uint8_t* b, size_t n) {
                for (size_t i = 0; i + 8 <= n; i += 8) {
                    uint64_t v = 0;
                    std::memcpy(&v, b + i, 8);
                    if (v && v < size && std::find(named.begin(), named.end(), v) != named.end() && (listed.empty() || listed.back() < at + i)) { listed.push_back(at + i); }
                }
                return listed.size() > 32;
                });
        }
        struct List { uint64_t first; uint32_t k; };
        std::vector<List> lists;
        for (const uint64_t at : listed) {
            List l{ at, 0 };
            uint64_t v = 0;
            while (l.k < 4096 && l.first >= 8 && SeatPeek(base + l.first - 8, &v, 8) && v && ((v >> 63) || v < size)) { l.first -= 8; ++l.k; }
            lists.push_back(l);
        }
        void* found = nullptr;
        if (!lists.empty()) {
            BkOverGame(base, size, [&](uint64_t at, const uint8_t* b, size_t n) {
                for (size_t i = 0; i + 20 <= n && !found; i += 4) {
                    uint32_t e[5] = {};
                    std::memcpy(e, b + i, 4);
                    if (!e[0]) { continue; }
                    for (const List& l : lists) {
                        if (e[0] != l.first) { continue; }
                        std::memcpy(e, b + i, sizeof(e));
                        char of[64] = {};
                        if (e[4] && e[4] < size && (e[4] & 7) == 0 && dll(base + at + i, of)) { found = slot(e[4] + 8ull * l.k, "looked for"); }
                        if (found) { break; }
                    }
                }
                return found != nullptr;
                });
        }
        if (!found) {
            BkLog("paint: looked for it: %zu names, %zu lists, no entry that works", named.size(), lists.size());
            const auto version = VhProc<uint32_t(*)()>("getGameVersion");
            const uint32_t build = version ? version() : 0;
            if (build == kBkStorageBuild) { found = slot(kBkStorageSlot, "known place"); }
            else { BkLog("paint: the known place is of another build of the game than this one (%u)", build); }
        }
        return found;
    }
    // Launchers differ in how they take the question. Most give the storage whatever id is asked for, but a stricter one wants the
    // right one, or a queue of a proper size. So it is asked in each way there is, the way the game itself asks included
    int32_t BkAskFactory(void* get, const BkGuid* id, void** out) {
        __try { return reinterpret_cast<int32_t(*)(const BkGuid*, void**)>(get)(id, out); }
        __except (EXCEPTION_EXECUTE_HANDLER) { *out = nullptr; return static_cast<int32_t>(0xDEADDEAD); }
    }
    struct BkQueueWant { uint64_t source; uint16_t room; int8_t priority; const char* name; uint64_t none; };
    int32_t BkAskQueue(void* factory, const BkQueueWant* want, const BkGuid* id, void** out) {
        __try { return reinterpret_cast<int32_t(*)(void*, const BkQueueWant*, const BkGuid*, void**)>((*static_cast<void***>(factory))[10])(factory, want, id, out); }
        __except (EXCEPTION_EXECUTE_HANDLER) { *out = nullptr; return static_cast<int32_t>(0xDEADDEAD); }
    }
    std::vector<BkGuid> g_bkIds;
    void BkAddId(const BkGuid& id) {
        for (const BkGuid& g : g_bkIds) { if (std::memcmp(&g, &id, sizeof(id)) == 0) { return; } }
        g_bkIds.push_back(id);
    }
    std::string BkHex(uint64_t at, size_t n) {
        std::string t;
        for (size_t i = 0; i < n; ++i) { uint8_t c = 0; char h[4] = {}; if (!SeatPeek(at + i, &c, 1)) { break; } sprintf_s(h, sizeof(h), "%02X ", c); t += h; }
        return t;
    }
    std::string BkIdText(const BkGuid& g) {
        char t[64] = {};
        sprintf_s(t, sizeof(t), "%08X-%04X-%04X-%02X%02X%02X%02X%02X%02X%02X%02X", g.a, g.b, g.c, g.d[0], g.d[1], g.d[2], g.d[3], g.d[4], g.d[5], g.d[6], g.d[7]);
        return t;
    }
    bool BkIsObject(uint64_t at, int functions) {        // something with a table of that many functions
        uint64_t table = 0, f = 0;
        if (at < 0x10000 || (at & 7) || !SeatPeek(at, &table, 8) || table < 0x10000 || (table & 7)) { return false; }
        for (int i = 0; i < functions; ++i) { if (!SeatPeek(table + 8ull * i, &f, 8) || !BkIsCode(f)) { return false; } }
        return true;
    }
    // Where the game asks for its storage: the id it uses, and where it keeps what it got
    void BkHowTheGameAsks(uint64_t base, uint64_t slot, std::vector<uint64_t>& kept) {
        constexpr uint64_t kSize = 0xB06D000;
        std::vector<uint64_t> calls, jumps;
        BkOverGame(base, kSize, [&](uint64_t at, const uint8_t* b, size_t n) {
            for (size_t i = 0; i + 6 <= n; ++i) {
                if (b[i] != 0xFF || (b[i + 1] != 0x15 && b[i + 1] != 0x25)) { continue; }
                int32_t far32 = 0;
                std::memcpy(&far32, b + i + 2, 4);
                if (at + i + 6 + static_cast<int64_t>(far32) != slot) { continue; }
                std::vector<uint64_t>& to = b[i + 1] == 0x15 ? calls : jumps;
                if (to.empty() || to.back() < at + i) { to.push_back(at + i); }
            }
            return calls.size() > 8;
            });
        if (!jumps.empty()) {        // called by way of a jump
            BkOverGame(base, kSize, [&](uint64_t at, const uint8_t* b, size_t n) {
                for (size_t i = 0; i + 5 <= n; ++i) {
                    if (b[i] != 0xE8) { continue; }
                    int32_t far32 = 0;
                    std::memcpy(&far32, b + i + 1, 4);
                    const uint64_t to = at + i + 5 + static_cast<int64_t>(far32);
                    for (const uint64_t j : jumps) { if ((to == j || to + 1 == j) && std::find(calls.begin(), calls.end(), at + i) == calls.end()) { calls.push_back(at + i); } }
                }
                return calls.size() > 8;
                });
        }
        BkLog("paint: the game asks for its storage in %zu places, %zu by way of a jump", calls.size(), jumps.size());
        for (const uint64_t c : calls) {
            uint8_t b[64] = {};
            if (c < sizeof(b) || !SeatPeek(base + c - sizeof(b), b, sizeof(b))) { continue; }
            uint64_t id = 0, to = 0;
            for (size_t i = 0; i + 7 <= sizeof(b); ++i) {      // lea rcx / lea rdx, the last of each before the call
                if (b[i] != 0x48 || b[i + 1] != 0x8D || (b[i + 2] != 0x0D && b[i + 2] != 0x15)) { continue; }
                int32_t far32 = 0;
                std::memcpy(&far32, b + i + 3, 4);
                (b[i + 2] == 0x0D ? id : to) = c - sizeof(b) + i + 7 + static_cast<int64_t>(far32);
            }
            BkGuid g{};
            const bool has = id && id < kSize && SeatPeek(base + id, &g, sizeof(g)) && g.a != 0;
            if (has) { BkAddId(g); }
            uint64_t what = 0;
            if (to && to < kSize && SeatPeek(base + to, &what, 8) && what) { kept.push_back(what); }
            BkLog("paint: asked at game+%llX: id %s, kept at game+%llX (%llX)", static_cast<unsigned long long>(c), has ? BkIdText(g).c_str() : "not seen", static_cast<unsigned long long>(to), static_cast<unsigned long long>(what));
            BkLog("paint:   before: %s", BkHex(base + c - 48, 48).c_str());
            BkLog("paint:   from there: %s", BkHex(base + c, 80).c_str());
        }
    }
    // ---- Launchers with an engine of their own (VIctory Bogdy 3.4.1 and others like it) have no storage at all: DStorageGetFactory says
    // "not there" (80004001), and the game's own functions for reading lead to the launcher's. The game asks one of those for a part of a
    // file by its place in what is unpacked, and the same streams can also take bytes from memory. So where one of our pieces is asked
    // for, the part is split there, and the piece is put into the stream from our memory. How the launcher takes these calls is known
    // from its published source; the addresses are of the game's build 1.0.2.1.
    constexpr uint32_t kBkNativePart = 0x28C9730, kBkNativePiece = 0x28C9680;
    using FnBkNativePart = uint64_t(*)(uint64_t, uint8_t*, const uint8_t*, uint64_t, uint64_t, uint64_t, uint64_t);
    using FnBkNativePiece = uint64_t(*)(uint64_t, uint8_t*, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);
    FnBkNativePart g_bkNativePart = nullptr;
    FnBkNativePiece g_bkNativePiece = nullptr;
    struct BkPaintBlock { uint64_t first, size; const BkPiece* piece; };
    std::shared_mutex g_bkBlocksLock;
    std::map<const uint8_t*, std::vector<BkPaintBlock>> g_bkBlocks;       // of each file the game reads parts of: which are ours. Never changed once in
    std::atomic<uint32_t> g_bkStrange{ 0 };
    // A packed file's list: a word for each block and one for the end. Where it is in the file, how it is packed, where it is once unpacked
    std::vector<BkPaintBlock> BkFindBlocks(const uint8_t* file) {
        std::vector<BkPaintBlock> mine;
        const uint64_t at = reinterpret_cast<uint64_t>(file);
        uint64_t table = 0;
        uint32_t n = 0;
        if (!SeatPeek(at + 0x20, &table, 8) || !SeatPeek(at + 0x28, &n, 4) || !table || n < 2 || n > 0x400000) { return mine; }
        std::vector<uint64_t> words(n);
        if (!SeatPeek(table, words.data(), words.size() * 8)) { return mine; }
        const auto place = [](uint64_t w) { return (w & 0x3FFFFFF) * 256; };
        const auto first = [](uint64_t w) { return (w >> 30 & 0x3FFFFF) * 4096; };
        size_t fits = 0;
        for (uint32_t i = 0; i + 1 < n; ++i) {
            const uint64_t w = words[i], next = words[i + 1];
            if (first(next) <= first(w)) { continue; }
            const uint64_t offset = place(w), size = first(next) - first(w);
            for (auto p = std::lower_bound(g_bkPieces.begin(), g_bkPieces.end(), offset, [](const BkPiece& a, uint64_t o) { return a.offset < o; }); p != g_bkPieces.end() && p->offset == offset; ++p) {
                if (p->size != size || (size & 15) || size >= 0x10000000) { continue; }
                const uint64_t stored = place(next) > offset ? place(next) - offset : 0;
                fits += (stored > p->stored ? stored - p->stored : p->stored - stored) < 0x2000 ? 1 : 0;
                mine.push_back(BkPaintBlock{ first(w), size, &*p });
                break;
            }
        }
        // the same place and size in another file is another thing: there, the packed sizes would not be the same too
        if (fits == 0 || fits * 2 < mine.size()) { mine.clear(); }
        if (!mine.empty()) { BkLog("paint: a file of the game's with %u blocks has %zu of our pieces (%zu fit)", n - 1, mine.size(), fits); }
        return mine;
    }
    const std::vector<BkPaintBlock>& BkBlocksOf(const uint8_t* file) {
        {
            const std::shared_lock<std::shared_mutex> hold(g_bkBlocksLock);
            const auto it = g_bkBlocks.find(file);
            if (it != g_bkBlocks.end()) { return it->second; }
        }
        std::vector<BkPaintBlock> found = BkFindBlocks(file);
        const std::unique_lock<std::shared_mutex> hold(g_bkBlocksLock);
        return g_bkBlocks.emplace(file, std::move(found)).first->second;
    }
    uint64_t BkOnNativePart(uint64_t device, uint8_t* stream, const uint8_t* file, uint64_t at, uint64_t to, uint64_t further, uint64_t bytes) {
        ++g_bkAsked;
        if (!stream || !file || !bytes) { return g_bkNativePart(device, stream, file, at, to, further, bytes); }
        const std::vector<BkPaintBlock>& ours = BkBlocksOf(file);
        if (ours.empty()) { return g_bkNativePart(device, stream, file, at, to, further, bytes); }
        uint64_t tag = 0;
        int32_t memory = 0;
        std::memcpy(&tag, stream, 8);
        std::memcpy(&memory, stream + 0x0C, 4);
        if (tag != 0x6D736473 || memory != 0) { ++g_bkStrange; return g_bkNativePart(device, stream, file, at, to, further, bytes); }     // not the kind of stream this knows
        const uint64_t end = at + bytes;
        uint64_t done = at;
        for (auto b = std::lower_bound(ours.begin(), ours.end(), at, [](const BkPaintBlock& x, uint64_t v) { return x.first < v; }); b != ours.end() && b->first + b->size <= end; ++b) {
            if (b->first < done) { continue; }
            if (b->first > done) { g_bkNativePart(device, stream, file, done, to, further + (done - at), b->first - done); }
            // one piece, not packed, of a stream from memory. The word says how long it is: there, and once it is in its place
            const int32_t fromMemory = 1;
            std::memcpy(stream + 0x0C, &fromMemory, 4);
            g_bkNativePiece(device, stream, reinterpret_cast<uint64_t>(b->piece->bytes), 0, to, further + (b->first - at), b->size << 24 | b->size, 4);
            std::memcpy(stream + 0x0C, &memory, 4);
            done = b->first + b->size;
            if (g_bkGave.fetch_add(1) < 24) { BkLog("paint: GIVEN to the launcher: %llX bytes for the piece at %llX", static_cast<unsigned long long>(b->size), static_cast<unsigned long long>(b->piece->offset)); }
        }
        if (done == at) { return g_bkNativePart(device, stream, file, at, to, further, bytes); }
        if (done < end) { g_bkNativePart(device, stream, file, done, to, further + (done - at), end - done); }
        return 1;
    }
    bool BkNativeStart(const FnBkHook hook) {
        const auto baseOf = VhProc<uintptr_t(*)()>("getGameBase");
        const auto version = VhProc<uint32_t(*)()>("getGameVersion");
        const uint64_t base = baseOf ? static_cast<uint64_t>(baseOf()) : 0;
        if (!base || !version || version() != kBkStorageBuild) { BkLog("paint: this launcher has no storage, and the build of the game is not the one that is known"); return false; }
        for (const uint32_t rva : { kBkNativePart, kBkNativePiece }) {      // both have to lead to the launcher's own
            uint8_t b[2] = {};
            const bool there = SeatPeek(base + rva, b, 2) && (b[0] == 0xE9 || (b[0] == 0xFF && b[1] == 0x25) || (b[0] == 0x48 && b[1] == 0xB8));
            if (!there) { BkLog("paint: this launcher has no storage, and reads another way than those that are known (game+%X: %s)", rva, BkHex(base + rva, 16).c_str()); return false; }
        }
        std::sort(g_bkPieces.begin(), g_bkPieces.end(), [](const BkPiece& a, const BkPiece& b) { return a.offset < b.offset; });
        g_bkNativePiece = reinterpret_cast<FnBkNativePiece>(base + kBkNativePiece);
        if (!hook(g_hModule, reinterpret_cast<void*>(base + kBkNativePart), reinterpret_cast<void*>(&BkOnNativePart), reinterpret_cast<void**>(&g_bkNativePart), nullptr, 0)) { BkLog("PROBLEM: paint: the launcher's reading could not be hooked"); return false; }
        BkLog("paint: this launcher reads the game's files itself. Watching that, %zu pieces", g_bkPieces.size());
        char m[128] = {};
        sprintf_s(m, sizeof(m), "TDBBike paint: on, by the launcher's own reading, watching for %zu pieces", g_bkPieces.size());
        logLine(m);
        return true;
    }
    // Leads one place of a table of functions to ours
    bool BkLeadSlot(void** slot, void* ours, void** was) {
        DWORD kept = 0;
        if (!VirtualProtect(slot, sizeof(void*), PAGE_READWRITE, &kept)) { return false; }
        *was = *slot;
        const bool took = InterlockedCompareExchangePointer(slot, ours, *was) == *was;
        VirtualProtect(slot, sizeof(void*), kept, &kept);
        return took;
    }
    bool BkStorageStart() {
        const FnBkHook hook = VhProc<FnBkHook>("hookInstall");
        void* const get = BkStorageGetter();
        if (!get || !hook) {
            BkLog("PROBLEM: paint: the game's storage was not found, so the custom bikes will have the wrong paint");
            logLine("TDBBike paint: the game's storage was not found under this launcher, so the custom bikes will have the wrong paint");
            return false;
        }
        g_bkIds.clear();
        BkAddId(kBkStorage);
        int32_t answer = 0;
        const auto askAll = [&](size_t from) {
            for (size_t i = from; i < g_bkIds.size() && !g_bkFactory; ++i) {
                void* got = nullptr;
                const int32_t r = answer = BkAskFactory(get, &g_bkIds[i], &got);
                if (r >= 0 && got) { g_bkFactory = got; }
                if (!g_bkFactory || i > 0) { BkLog("paint: storage asked for as %s: %08X, %s", BkIdText(g_bkIds[i]).c_str(), static_cast<unsigned>(r), got ? "given" : "nothing"); }
            }
            };
        g_bkFactory = nullptr;
        askAll(0);
        if (!g_bkFactory && answer == static_cast<int32_t>(0x80004001) && BkNativeStart(hook)) { return true; }
        std::vector<uint64_t> kept;
        bool looked = false;
        const auto look = [&] {
            if (looked) { return; }
            looked = true;
            const auto baseOf = VhProc<uintptr_t(*)()>("getGameBase");
            const uint64_t base = baseOf ? static_cast<uint64_t>(baseOf()) : 0;
            if (base) { BkHowTheGameAsks(base, kBkStorageSlot, kept); }
            // the ids of the PC's own storage, its queue and its file, and the one that everything has
            BkAddId(BkGuid{ 0x6924ea0c, 0xc3cd, 0x4826,{ 0xb1, 0x0a, 0xf6, 0x4f, 0x4e, 0xd9, 0x27, 0xc1 } });
            BkAddId(BkGuid{ 0xcfdbd83f, 0x9e06, 0x4fda,{ 0x8e, 0xa5, 0x69, 0x04, 0x21, 0x37, 0xf4, 0x9b } });
            BkAddId(BkGuid{ 0x5de95e7b, 0x955a, 0x4868,{ 0xa7, 0x3c, 0x24, 0x3b, 0x29, 0xf4, 0xb8, 0xda } });
            BkAddId(BkGuid{ 0x00000000, 0x0000, 0x0000,{ 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } });
            };
        if (!g_bkFactory) {
            BkLog("paint: what answers starts with %s", BkHex(reinterpret_cast<uint64_t>(get), 64).c_str());
            look();
            askAll(1);
            for (const uint64_t k : kept) { if (!g_bkFactory && BkIsObject(k, 11)) { g_bkFactory = reinterpret_cast<void*>(k); BkLog("paint: using the storage that the game has already"); } }
        }
        if (!g_bkFactory) {
            BkLog("PROBLEM: paint: the storage gave nothing, whatever it was asked");
            logLine("TDBBike paint: this launcher does not give its storage, so the custom bikes will have the wrong paint. bikes.log says more");
            return false;
        }
        // a queue of ours, only to see the functions of one
        void* queue = nullptr;
        const auto makeQueue = [&](size_t from) {
            for (size_t i = from; i < g_bkIds.size() && !queue; ++i) {
                for (const uint16_t room : { static_cast<uint16_t>(16), static_cast<uint16_t>(128) }) {
                    const BkQueueWant want{ 0, room, 0, "tdb bike life", 0 };
                    void* got = nullptr;
                    const int32_t r = BkAskQueue(g_bkFactory, &want, &g_bkIds[i], &got);
                    if (r >= 0 && got && BkIsObject(reinterpret_cast<uint64_t>(got), 9)) { queue = got; }
                    if (!queue || i > 0 || room > 16) { BkLog("paint: queue of %u asked for as %s: %08X, %s", room, BkIdText(g_bkIds[i]).c_str(), static_cast<unsigned>(r), queue ? "given" : "nothing"); }
                    if (queue) { break; }
                }
            }
            };
        makeQueue(0);
        if (!queue && !looked) { const size_t had = g_bkIds.size(); look(); makeQueue(had); }
        if (!queue) {
            BkLog("PROBLEM: paint: the storage made no queue");
            logLine("TDBBike paint: this launcher's storage made no queue, so the custom bikes will have the wrong paint. bikes.log says more");
            return false;
        }
        BkOpenPaint();
        void** const slot = *static_cast<void***>(queue) + 3;       // all queues have the same table
        void* const enqueue = *slot;
        BkCall<void>(queue, 8);
        BkCall<uint32_t>(queue, 2);
        std::sort(g_bkPieces.begin(), g_bkPieces.end(), [](const BkPiece& a, const BkPiece& b) { return a.offset < b.offset; });
        if (!hook(g_hModule, enqueue, reinterpret_cast<void*>(&BkOnEnqueue), reinterpret_cast<void**>(&g_bkEnqueue), nullptr, 0)
            && !(OnVise() && BkLeadSlot(slot, reinterpret_cast<void*>(&BkOnEnqueue), reinterpret_cast<void**>(&g_bkEnqueue)))) {
            BkLog("PROBLEM: paint: the storage could not be hooked"); return false;
        }
        BkLog("paint: watching the game's storage, %zu pieces", g_bkPieces.size());
        char m[96] = {};
        sprintf_s(m, sizeof(m), "TDBBike paint: on, watching for %zu pieces", g_bkPieces.size());
        logLine(m);
        return true;
    }

    // The bikes' paint: each piece takes the place of a piece of one of the game's pictures as the game reads it
    struct BkPaintFile { std::string path; const uint8_t* at; size_t size; };
    std::vector<BkPaintFile> g_bkPainted;
    void BkOpenPaint() {       // the storage reads our files the way it reads the game's
        for (const BkPaintFile& f : g_bkPainted) {
            void* file = nullptr;
            const std::wstring wide = BkWide(f.path);
            int32_t r = -1;
            for (const BkGuid& id : g_bkIds) { file = nullptr; r = BkCall<int32_t>(g_bkFactory, 4, wide.c_str(), &id, &file); if (r >= 0 && file) { break; } }
            BkLog("paint: its file opened by the storage: %s (%08X)", r >= 0 && file ? "yes" : "no", static_cast<unsigned>(r));
            if (r < 0 || !file) { continue; }
            for (BkPiece& p : g_bkPieces) { if (p.bytes >= f.at && p.bytes < f.at + f.size) { p.file = file; } }
        }
    }
    void BkPaint(const std::string& bike) {
        FILE* f = nullptr;
        const std::string path = g_bkDir + "\\Bikes\\" + bike + "\\" + bike + ".ctex";
        if (fopen_s(&f, path.c_str(), "rb") != 0 || !f) { BkLog("paint: %s has no .ctex", bike.c_str()); return; }
        std::fseek(f, 0, SEEK_END);
        const long size = std::ftell(f);
        std::fseek(f, 0, SEEK_SET);
        // kept for good, also when the mod is loaded again: a read of the game's may still be on its way from here
        std::vector<uint8_t>& d = *new std::vector<uint8_t>(size > 0 && size < 256 * 1024 * 1024 ? static_cast<size_t>(size) : 0);
        const bool whole = !d.empty() && std::fread(d.data(), 1, d.size(), f) == d.size();
        std::fclose(f);
        const auto u = [&](size_t at) { uint32_t n = 0; if (at + 4 <= d.size()) { std::memcpy(&n, d.data() + at, 4); } return n; };
        if (!whole || d.size() < 12 || std::memcmp(d.data(), "CZTX", 4) != 0 || u(4) != 1 || u(8) > 64) { BkLog("paint: %s.ctex is damaged", bike.c_str()); return; }
        size_t at = 12;
        int made = 0, all = 0;
        for (uint32_t i = 0; i < u(8); ++i) {
            const size_t n = u(at + 8), len = u(at + 12), list = at + 16, data = list + n * 24;
            if (n > 32 || data + len > d.size()) { BkLog("paint: %s.ctex is cut short", bike.c_str()); break; }
            for (size_t k = 0; k < n; ++k) {
                const size_t p = list + k * 24;
                uint64_t offset = 0;
                std::memcpy(&offset, d.data() + p, 8);
                const size_t bytes = u(p + 12), from = u(p + 16);
                ++all;
                if (from + bytes > len) { continue; }
                g_bkPieces.push_back(BkPiece{ offset, u(p + 8), static_cast<uint32_t>(bytes), d.data() + data + from, nullptr, data + from });
                ++made;
            }
            at = data + len;
        }
        g_bkPainted.push_back(BkPaintFile{ path, d.data(), d.size() });
        BkLog("paint: %s, %d of %d pieces ready", bike.c_str(), made, all);
    }
    // On the game's thread, a bit each frame once it runs
    void BikesTick() {
        static size_t s_step = 0;
        static ULONGLONG s_next = 0, s_reads = 0;
        if (g_bkBikes.empty()) { return; }
        const ULONGLONG now = GetTickCount64();
        if (s_step < g_bkBikes.size()) { BkPaint(g_bkBikes[s_step++]); s_next = now + 5000; return; }
        if (s_step == g_bkBikes.size()) {
            ++s_step;
            if (!BkStorageStart()) {
                const FnBkSwap swap = VhProc<FnBkSwap>("textureSwapAdd");
                for (const BkPiece& p : g_bkPieces) { const int id = swap ? swap(nullptr, p.offset, p.stored, p.size, p.bytes) : 0; if (id) { g_bkSwaps.push_back(id); } }
                BkLog("paint: %zu pieces handed to ViceHook instead", g_bkSwaps.size());
            }
            return;
        }
        if (now < s_next) { return; }
        s_next = now + 5000;
        if (s_step == g_bkBikes.size() + 1) {
            ++s_step;
            for (const std::string& b : g_bkBikes) {
                const bool in = ModelValid(ModelKeyFromName(b));
                BkLog("%s: %s", b.c_str(), in ? "the game knows it, it can be spawned" : "the game did NOT take it in");
            }
        }
        const FnBkReads reads = VhProc<FnBkReads>("textureSwapReads");
        ULONGLONG n = 0;
        for (const int id : g_bkSwaps) { const int r = reads ? reads(id) : 0; n += r > 0 ? r : 0; }
        n += g_bkGave.load();
        if (n != s_reads) { if (s_reads == 0) { logLine("TDBBike paint: the game has taken the first of our pieces"); } s_reads = n; BkLog("paint: the game has read our pieces %llu times", n); }
        // a bike has been out for a while and all is well: the log has done its job
        static ULONGLONG s_out = 0;
        if (g_bkGave > 0 && s_out == 0) { s_out = now; }
        if (s_out && now - s_out > 60000 && !g_bkTrouble && !g_bkQuiet) { g_bkQuiet = true; DeleteFileA((g_bkDir + "\\bikes.log").c_str()); }
        // once a bike of ours has been out: what the game's reads look like, a few times
        static int s_look = 0;
        bool out = false;
        for (uint32_t i = 0; g_bk && i < g_bk->n && !out; ++i) { out = g_bkGiven[i].load(); }
        if (out && s_look < 4) {
            ++s_look;
            if (g_bkNativePart) { BkLog("paint: %u parts of files asked for so far, %u of our pieces given, %u streams of another kind", g_bkAsked.load(), g_bkGave.load(), g_bkStrange.load()); }
            else BkLog("paint: %u reads so far: %u from memory, %u to pages, %u packed, %u plain", g_bkAsked.load(), g_bkKind[0].load(), g_bkKind[1].load(), g_bkKind[2].load(), g_bkKind[3].load());
        }
    }

    // =========================================================================
    // Engine Sounds: real recordings on the custom bikes, played by our own XAudio2 player. A set is a folder in
    // TDBBikeLife\Sounds\<name>\ with an engine.txt that lists its recordings: on and off throttle loops with how fast each one
    // beats, and one-off sounds. Sounds\bikes.txt says which bike has which. The bike's own engine is made silent under it, by
    // giving it the sound of the game's electric Raiden in the list the loader above changes.
    // =========================================================================
    // A pitch set (engine.txt in the folder) lists "on" and "off" throttle recordings with how fast each one beats (hz)
    struct EngLayer { std::wstring path; bool on = true; float hz = 100.0f; };
    enum EngShotKind { kShotStart, kShotStop, kShotTurbo, kShotPop, kShotCrackle, kShotKinds };
    struct EngShot { std::wstring path; int kind = 0; float ms = 0.0f; };   // played once: start, stop, turbo, pop, crackle
    struct EngPreset {
        std::string name;
        std::vector<EngShot> shots;
        std::vector<EngLayer> layers;
    };
    std::vector<EngPreset> g_engPresets;
    int g_engScanGen = 0;
    const float kEngVolumes[4] = { 0.4f, 0.6f, 0.8f, 1.0f };
    const char* const kEngVolumeNames[4] = { "40%", "60%", "80%", "100%" };

    void EngScanPresets() {
        g_engPresets.clear();
        char pat[MAX_PATH + 40] = {};
        if (GetDataFile(pat, sizeof(pat), "Sounds\\*", false)) {
            WIN32_FIND_DATAA fd{};
            const HANDLE h = FindFirstFileA(pat, &fd);
            if (h != INVALID_HANDLE_VALUE) {
                do {
                    if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || fd.cFileName[0] == '.') { continue; }
                    EngPreset p;
                    p.name = fd.cFileName;
                    {
                        char mrel[MAX_PATH] = {};
                        sprintf_s(mrel, sizeof(mrel), "Sounds\\%s\\engine.txt", fd.cFileName);
                        char mfull[MAX_PATH + 80] = {};
                        if (GetDataFile(mfull, sizeof(mfull), mrel, false)) {
                            FILE* mf = nullptr;
                            if (fopen_s(&mf, mfull, "r") == 0 && mf) {
                                char line[256] = {};
                                while (fgets(line, sizeof(line), mf)) {
                                    char kind[16] = {}, file[128] = {};
                                    float hz = 0.0f;
                                    if (line[0] == '#' || sscanf_s(line, "%15s %127s %f", kind, 16, file, 128, &hz) != 3 || hz <= 1.0f) { continue; }
                                    char lrel[MAX_PATH] = {};
                                    sprintf_s(lrel, sizeof(lrel), "Sounds\\%s\\%s", fd.cFileName, file);
                                    char lfull[MAX_PATH + 80] = {};
                                    if (!GetDataFile(lfull, sizeof(lfull), lrel, false) || GetFileAttributesA(lfull) == INVALID_FILE_ATTRIBUTES) { continue; }
                                    wchar_t w[MAX_PATH + 80] = {};
                                    MultiByteToWideChar(CP_ACP, 0, lfull, -1, w, MAX_PATH + 80);
                                    static const char* const kShotNames[kShotKinds] = { "start", "stop", "turbo", "pop", "crackle" };
                                    int shot = -1;
                                    for (int k = 0; k < kShotKinds; ++k) { if (_stricmp(kind, kShotNames[k]) == 0) { shot = k; } }
                                    if (shot >= 0) {
                                        EngShot es;
                                        es.path = w;
                                        es.kind = shot;
                                        es.ms = hz;   // a start: when the idle takes over, in thousandths of a second
                                        p.shots.push_back(es);
                                        continue;
                                    }
                                    EngLayer L;
                                    L.path = w;
                                    L.on = (kind[1] == 'n' || kind[1] == 'N');
                                    L.hz = hz;
                                    p.layers.push_back(L);
                                }
                                fclose(mf);
                            }
                        }
                    }
                    if (!p.layers.empty()) { g_engPresets.push_back(p); }
                } while (FindNextFileA(h, &fd));
                FindClose(h);
            }
        }
        ++g_engScanGen;
    }

    int g_engCount = 0;
    int g_engPlayingPreset = -1;
    // ---- Our own pitch player (XAudio2). Every recording loops forever and is bent in pitch to the made-up revs. ----
    struct EngXLayer {
        IXAudio2SourceVoice* voice = nullptr;
        std::vector<BYTE> pcm;
        WAVEFORMATEX fmt{};
        bool on = true;
        float hz = 100.0f;
        float mix = 0.0f;          // 0 not heard, 1 the one that is heard
        float gain = 0.0f;
        float curVol = 0.0f;       // what the voice is set to right now (moved gently towards the target)
        float curRatio = 1.0f;
        float lastVol = -1.0f;
        float lastRatio = -1.0f;
    };
    IXAudio2* g_xa = nullptr;
    IXAudio2MasteringVoice* g_xmv = nullptr;
    bool g_xaTried = false;
    std::vector<EngXLayer> g_xLayers;
    bool EngXInit() {
        if (g_xa) { return true; }
        if (g_xaTried) { return false; }
        g_xaTried = true;
        CoInitializeEx(nullptr, COINIT_MULTITHREADED);   // fine if the thread already has COM
        if (FAILED(XAudio2Create(&g_xa, 0, XAUDIO2_DEFAULT_PROCESSOR))) { g_xa = nullptr; return false; }
        if (FAILED(g_xa->CreateMasteringVoice(&g_xmv))) { g_xa->Release(); g_xa = nullptr; return false; }
        return true;
    }
    // Reads a 16-bit PCM WAV: the format plus the raw samples
    bool EngReadWav(const std::wstring& path, std::vector<BYTE>& pcm, WAVEFORMATEX& fmt) {
        FILE* f = nullptr;
        if (_wfopen_s(&f, path.c_str(), L"rb") != 0 || !f) { return false; }
        std::vector<BYTE> d;
        BYTE buf[65536];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), f)) > 0) { d.insert(d.end(), buf, buf + n); }
        fclose(f);
        if (d.size() < 44 || memcmp(d.data(), "RIFF", 4) != 0 || memcmp(d.data() + 8, "WAVE", 4) != 0) { return false; }
        bool haveFmt = false;
        size_t pos = 12;
        while (pos + 8 <= d.size()) {
            const uint32_t sz = d[pos + 4] | (d[pos + 5] << 8) | (d[pos + 6] << 16) | (static_cast<uint32_t>(d[pos + 7]) << 24);
            const BYTE* body = d.data() + pos + 8;
            if (memcmp(d.data() + pos, "fmt ", 4) == 0 && sz >= 16 && pos + 8 + 16 <= d.size()) {
                fmt = WAVEFORMATEX{};
                fmt.wFormatTag = WAVE_FORMAT_PCM;
                fmt.nChannels = static_cast<WORD>(body[2] | (body[3] << 8));
                fmt.nSamplesPerSec = body[4] | (body[5] << 8) | (body[6] << 16) | (static_cast<DWORD>(body[7]) << 24);
                fmt.wBitsPerSample = static_cast<WORD>(body[14] | (body[15] << 8));
                fmt.nBlockAlign = static_cast<WORD>(fmt.nChannels * fmt.wBitsPerSample / 8);
                fmt.nAvgBytesPerSec = fmt.nSamplesPerSec * fmt.nBlockAlign;
                haveFmt = true;
            }
            else if (memcmp(d.data() + pos, "data", 4) == 0 && haveFmt) {
                const size_t avail = d.size() - (pos + 8);
                const size_t len = ValMin<size_t>(sz, avail);
                pcm.assign(body, body + len);
                return fmt.wBitsPerSample == 16 && fmt.nChannels >= 1 && fmt.nChannels <= 2 && !pcm.empty();
            }
            pos += 8 + static_cast<size_t>(sz) + (sz & 1u);
        }
        return false;
    }
    float g_xHzLow = 65.0f;
    float g_xHzHigh = 224.0f;
    float g_xRatioLow = 0.75f;     // how far a recording may be bent; wider for the car sets
    float g_xRatioHigh = 1.35f;
    float g_xVolSpeed = 14.0f;     // how quickly the volume follows; faster on the rev limiter
    extern int g_xPick[2];
    void EngXStop() {
        for (EngXLayer& L : g_xLayers) { if (L.voice) { L.voice->Stop(0); L.voice->DestroyVoice(); L.voice = nullptr; } }
        g_xLayers.clear();
        g_xPick[0] = g_xPick[1] = -1;
    }
    bool EngXStart(const EngPreset& p) {
        EngXStop();
        if (!EngXInit()) { return false; }
        g_xLayers.resize(p.layers.size());   // sized once: the voices keep pointers into the sample data
        float lo = 1e9f, hi = 0.0f;
        for (size_t i = 0; i < p.layers.size(); ++i) {
            EngXLayer& L = g_xLayers[i];
            L.on = p.layers[i].on;
            L.hz = p.layers[i].hz;
            if (L.on) { lo = ValMin(lo, L.hz); hi = ValMax(hi, L.hz); }
            if (!EngReadWav(p.layers[i].path, L.pcm, L.fmt)) { EngXStop(); logLine("TDBBike engine sound: could not read a WAV (must be 16-bit PCM)"); return false; }
            if (FAILED(g_xa->CreateSourceVoice(&L.voice, &L.fmt, 0, 4.0f)) || !L.voice) { L.voice = nullptr; EngXStop(); return false; }
            XAUDIO2_BUFFER b{};
            b.AudioBytes = static_cast<UINT32>(L.pcm.size());
            b.pAudioData = L.pcm.data();
            b.LoopCount = XAUDIO2_LOOP_INFINITE;
            L.voice->SetVolume(0.0f);
            L.voice->SubmitSourceBuffer(&b);
            L.voice->Start(0);
        }
        if (hi <= 0.0f) { lo = 65.0f; hi = 224.0f; }
        g_xHzLow = lo;
        g_xHzHigh = ValMax(hi, lo * 1.2f);
        return !g_xLayers.empty();
    }
    // One recording of a kind (on or off throttle) is heard at a time: the nearest in pitch, bent to the revs. Two at once are in tune
    // but never fire together, and a single-cylinder engine then sounds like two bikes. So the next one takes over in a quick fade,
    // and only once it is clearly nearer, or it would go back and forth between two
    int g_xPick[2] = { -1, -1 };
    void EngXMix(bool on, float F, float groupGain, float master, float dt) {
        int& pick = g_xPick[on ? 1 : 0];
        const int n = static_cast<int>(g_xLayers.size());
        const auto away = [&](int i) { return std::fabs(std::log(ValMax(1.0f, F) / g_xLayers[static_cast<size_t>(i)].hz)); };
        int best = -1;
        for (int i = 0; i < n; ++i) { if (g_xLayers[static_cast<size_t>(i)].on == on && (best < 0 || away(i) < away(best))) { best = i; } }
        if (best < 0) { return; }
        if (pick < 0 || pick >= n || g_xLayers[static_cast<size_t>(pick)].on != on || away(pick) - away(best) > 0.07f) { pick = best; }
        for (int i = 0; i < n; ++i) {
            EngXLayer& L = g_xLayers[static_cast<size_t>(i)];
            if (L.on != on || !L.voice) { continue; }
            const bool fresh = L.mix <= 0.0f;
            L.mix = ValMin(1.0f, ValMax(0.0f, L.mix + (i == pick ? dt : -dt) / 0.06f));
            // Volume and pitch are moved gently: set in one jump every frame they click
            L.gain += (groupGain * master * 0.62f - L.gain) * (fresh ? 1.0f : ValMin(1.0f, dt * g_xVolSpeed));
            L.curVol = L.gain * std::sin(L.mix * 1.5707963f);
            if (std::fabs(L.curVol - L.lastVol) > 0.0004f || (L.curVol == 0.0f && L.lastVol != 0.0f)) { L.voice->SetVolume(L.curVol); L.lastVol = L.curVol; }
            if (L.mix > 0.0f) {
                const float to = ValMin(g_xRatioHigh, ValMax(g_xRatioLow, F / L.hz));
                L.curRatio += (to - L.curRatio) * (fresh ? 1.0f : ValMin(1.0f, dt * (g_xRatioHigh > 1.5f ? 40.0f : 10.0f)));
                if (std::fabs(L.curRatio - L.lastRatio) > 0.0005f) { L.voice->SetFrequencyRatio(L.curRatio); L.lastRatio = L.curRatio; }
            }
        }
    }

    void EngStopAll() {
        EngXStop();
        g_engCount = 0;
        g_engPlayingPreset = -1;
    }
    bool EngStart(int preset) {
        EngStopAll();
        if (preset < 0 || preset >= static_cast<int>(g_engPresets.size())) { return false; }
        if (!EngXStart(g_engPresets[preset])) { return false; }
        g_engCount = static_cast<int>(g_xLayers.size());
        g_engPlayingPreset = preset;
        return true;
    }
    // Only when ViceHook can't read the real revs: made-up ones from speed and throttle: a five-speed box, about half of each gear overlapping the last
    float EngTargetRpm(float speed, float thr) {
        static const float top[5] = { 8.0f, 15.0f, 23.0f, 32.0f, 44.0f };
        int g = 0;
        while (g < 4 && speed > top[g] * 0.9f) { ++g; }
        const float lo = g == 0 ? 0.0f : top[g - 1] * 0.55f;
        float f = (speed - lo) / (top[g] - lo);
        f = f < 0.0f ? 0.0f : (f > 1.0f ? 1.0f : f);
        float rpm = g == 0 ? 0.22f + 0.78f * ValMin(1.0f, speed / top[0]) : 0.30f + 0.70f * f;
        if (speed < top[0] * 0.5f) { rpm = ValMax(rpm, 0.22f + 0.70f * thr); }   // revving on the spot
        if (thr < 0.05f && speed > 2.0f) { rpm *= 0.92f; }                           // off the throttle
        return rpm < 0.2f ? 0.2f : (rpm > 1.0f ? 1.0f : rpm);
    }

    bool g_carEngRunning = false;             // the loops playing now belong to a bike
    int EngPresetFor(Entity veh);
    bool g_engBroken = false;                 // the files could not be played: quiet until the next start
    // ---- One-off sounds
    struct CarShot { int kind = 0; float ms = 0.0f; std::vector<BYTE> pcm; };
    std::vector<CarShot> g_carShots;
    IXAudio2SourceVoice* g_carShotVoice[8] = {};
    int g_carShotNext = 0;
    int g_carShotPreset = -1;
    uint32_t g_carRand = 2463534242u;
    float CarRand() {   // 0..1
        g_carRand ^= g_carRand << 13; g_carRand ^= g_carRand >> 17; g_carRand ^= g_carRand << 5;
        return (g_carRand & 0xFFFFFF) / 16777216.0f;
    }
    void CarShotsFree() {
        for (IXAudio2SourceVoice*& v : g_carShotVoice) { if (v) { v->Stop(0); v->DestroyVoice(); v = nullptr; } }
        g_carShots.clear();
        g_carShotPreset = -1;
    }
    void CarShotsLoad(int preset) {
        if (g_carShotPreset == preset) { return; }
        CarShotsFree();
        g_carShotPreset = preset;
        if (!EngXInit()) { return; }
        WAVEFORMATEX first{};
        for (const EngShot& s : g_engPresets[preset].shots) {
            CarShot c;
            WAVEFORMATEX fmt{};
            c.kind = s.kind;
            c.ms = s.ms;
            if (!EngReadWav(s.path, c.pcm, fmt)) { continue; }
            if (g_carShots.empty()) { first = fmt; }
            else if (fmt.nSamplesPerSec != first.nSamplesPerSec || fmt.nChannels != first.nChannels) { continue; }   // the voices share one format
            g_carShots.push_back(std::move(c));
        }
        if (g_carShots.empty()) { return; }
        for (IXAudio2SourceVoice*& v : g_carShotVoice) {
            if (FAILED(g_xa->CreateSourceVoice(&v, &first, 0, 2.0f))) { v = nullptr; }
        }
    }
    // Returns the number its line in engine.txt has (0 when the set has no such sound)
    float CarShotPlay(int kind, float volume) {
        int n = 0;
        for (const CarShot& s : g_carShots) { if (s.kind == kind) { ++n; } }
        if (n == 0) { return 0.0f; }
        int pick = ValMin(n - 1, static_cast<int>(CarRand() * n));
        for (const CarShot& s : g_carShots) {
            if (s.kind != kind || pick-- != 0) { continue; }
            IXAudio2SourceVoice* v = g_carShotVoice[g_carShotNext];
            g_carShotNext = (g_carShotNext + 1) % 8;
            if (!v) { return 0.0f; }
            v->Stop(0);
            v->FlushSourceBuffers();
            XAUDIO2_BUFFER b{};
            b.AudioBytes = static_cast<UINT32>(s.pcm.size());
            b.pAudioData = s.pcm.data();
            b.Flags = XAUDIO2_END_OF_STREAM;
            v->SetVolume(volume * kEngVolumes[g_engVolIdx]);
            v->SetFrequencyRatio((kind == kShotStart || kind == kShotStop) ? 1.0f : 0.93f + 0.14f * CarRand());
            v->SubmitSourceBuffer(&b);
            v->Start(0);
            return s.ms;
        }
        return 0.0f;
    }

    // ---- The pause menu holds every script, so nothing here would turn the sound down. ViceHook calls this for every
    // picture the game shows, paused or not: no news from the script for a moment, or the game out of view, is silence.
    std::atomic<ULONGLONG> g_engBeat{ 0 };
    int g_engGuard = 0;
    void EngGuardFrame(void*, void*) {
        static bool s_quiet = false;
        typedef BOOL(*FnInView)();
        static const FnInView s_inView = []() -> FnInView {
            const HMODULE vh = GetModuleHandleW(L"ViceHook.dll");
            return vh ? reinterpret_cast<FnInView>(GetProcAddress(vh, "gameInView")) : nullptr;
            }();
        if (!g_xmv) { return; }
        const ULONGLONG beat = g_engBeat.load(), now = GetTickCount64();
        const bool quiet = (now > beat && now - beat > 250) || (s_inView && !s_inView());
        if (quiet != s_quiet) { s_quiet = quiet; g_xmv->SetVolume(quiet ? 0.0f : 1.0f); }
    }
    void EngGuardStart() {
        typedef int (*FnReg)(void (*)(void*, void*), void*);
        const HMODULE vh = GetModuleHandleW(L"ViceHook.dll");
        const FnReg reg = vh ? reinterpret_cast<FnReg>(GetProcAddress(vh, "presentRegister")) : nullptr;
        if (reg && g_engGuard == 0) { g_engGuard = reg(EngGuardFrame, nullptr); }
        if (g_engGuard == 0) { logLine("TDBBike engine sound: no pause guard on this ViceHook"); }
    }
    void EngGuardStop() {
        typedef BOOL(*FnUnreg)(int);
        const HMODULE vh = GetModuleHandleW(L"ViceHook.dll");
        const FnUnreg un = vh ? reinterpret_cast<FnUnreg>(GetProcAddress(vh, "presentUnregister")) : nullptr;
        if (un && g_engGuard != 0) { un(g_engGuard); }
        g_engGuard = 0;
    }

    const float kHandToKey = 0.45f;   // measured in game: engine switched on, hand on the key
    const float kKeyDelay = 1.2f;     // sitting down to the starter turning: the door shuts at about 0.5

    // TRUE while a car's engine set is playing (or fading out)
    bool TickCarEngine(float dt) {
        static Entity s_veh{};
        static float s_F = 0.0f, s_x = 0.0f, s_thr = 0.0f, s_gate = 0.0f, s_leaving = 0.0f, s_loadTime = 0.0f, s_offTime = 0.0f;
        static int s_gear = 0, s_popsLeft = 0;
        static float s_popIn = 0.0f, s_turboWait = 0.0f, s_startWait = 0.0f;
        static bool s_wasOn = false;
        static float s_limHold = 0.0f, s_limClock = 0.0f, s_limDip = 0.0f, s_xSeen = 0.0f;
        const Entity veh = GetPlayerVehicleSafe(false);
        // Just got in (from outside, or straight from another car): that turns the key. Not when the menu picks another engine.
        static Entity s_seat{};
        static bool s_first = true, s_keyTurned = false;
        static float s_ignite = 0.0f;   // seconds until the car's own engine is switched on
        static int s_igniteTries = 0;
        static float s_keyIn = 0.0f;    // seconds until the starter is heard: the door shuts first
        static bool s_keyAsked = false; // the car's own engine has been asked to start
        const bool gotIn = !s_first && veh.valid() && veh != s_seat;
        s_seat = veh;
        s_first = false;
        int preset = -1;
        if (g_realSounds && !g_engBroken && veh.valid()) {
            if (g_engScanGen == 0) { EngScanPresets(); }
            preset = EngPresetFor(veh);
        }
        if (preset < 0) {
            if (!g_carEngRunning) { return false; }
            if (s_keyIn > 0.0f) { s_keyIn = 0.0f; s_wasOn = false; }   // out again before the key was turned
            // got out, or switched off: fade, with the engine's own shut-down
            if (s_leaving <= 0.0f && s_wasOn && g_realSounds) { CarShotPlay(kShotStop, 0.8f); }
            s_leaving += dt;
            if (s_leaving < 0.35f && !g_xLayers.empty()) {
                EngXMix(true, ValMax(1.0f, s_F), 0.0f, 0.0f, dt);
                EngXMix(false, ValMax(1.0f, s_F), 0.0f, 0.0f, dt);
                return true;
            }
            g_carEngRunning = false;
            g_xRatioLow = 0.75f; g_xRatioHigh = 1.35f; g_xVolSpeed = 14.0f;
            s_veh = Entity{};
            EngStopAll();
            return false;
        }

        const bool fresh = !g_carEngRunning || veh != s_veh || g_engPlayingPreset != preset;
        if (fresh || g_engPlayingPreset != preset || g_engCount == 0) {
            if (g_engPlayingPreset != preset || g_engCount == 0) {
                if (!EngStart(preset)) {
                    g_engBroken = true;
                    ShowNotification("Engine Sound: Could Not Play The Files", kAccentOff);
                    return false;
                }
            }
            CarShotsLoad(preset);
            g_carEngRunning = true;
            g_xRatioLow = 0.55f; g_xRatioHigh = 1.7f;
            s_veh = veh;
            s_F = g_xHzLow;
            s_x = s_thr = s_gate = s_loadTime = s_offTime = s_popIn = s_turboWait = s_startWait = 0.0f;
            s_gear = 0; s_popsLeft = 0;
            s_limHold = s_limClock = s_limDip = s_xSeen = 0.0f;
        }
        s_leaving = 0.0f;

        // the engine as the game has it (radians a second), else worked out from the speed
        typedef BOOL(*FnField)(Entity, const char*, double*);
        static const FnField s_get = []() -> FnField {
            const HMODULE vh = GetModuleHandleW(L"ViceHook.dll");
            return vh ? reinterpret_cast<FnField>(GetProcAddress(vh, "gameFieldGet")) : nullptr;
            }();
        VhPad pad{};
        const bool havePad = getPadState(&pad);
        float thr = havePad ? pad.rightTrigger / 255.0f : 0.0f;
        if (IsKeyDown('W') || IsKeyDown(VK_UP)) { thr = 1.0f; }
        double now = 0.0, idle = 0.0, red = 0.0, gearD = 0.0;
        const bool real = s_get && s_get(veh, "vehicle.engine.speed", &now) && s_get(veh, "vehicle.engine.idle_speed", &idle)
            && s_get(veh, "vehicle.engine.redline_speed", &red) && red > idle + 1.0 && idle > 1.0;
        int gear = 0;
        if (s_get && s_get(veh, "vehicle.gearbox.current_gear", &gearD)) { gear = static_cast<int>(gearD); }
        bool on = true;
        float x = 0.0f;
        if (real) {
            on = now > idle * 0.45;
            if (on) { s_keyTurned = false; }
            else if (s_keyTurned) { on = true; }   // ours has started: idle until the game's own is seen running
            x = static_cast<float>((now - idle) / (red - idle));
        }
        else { x = (EngTargetRpm(ENTITY::GET_ENTITY_SPEED(veh), thr) - 0.2f) / 0.8f; }
        x = ValMin(1.05f, ValMax(0.0f, x));
        if (fresh) {
            s_keyTurned = false;
            s_igniteTries = 0;
            s_keyIn = 0.0f;
            if (gotIn) {
                // The game's own engine is silent and often runs already, so ours is the start you hear. You count as in the
                // car with the door still open (it shuts about half a second later), so the key waits.
                s_keyIn = kKeyDelay;
                s_keyAsked = false;
                s_keyTurned = !on;
                on = true;
            }
            s_wasOn = on;
            s_x = x;
            char m[128] = {};
            sprintf_s(m, sizeof(m), "Engine: %.70s%s", g_engPresets[preset].name.c_str(), real ? "" : "  (Guessed Revs)");
            ShowNotification(m, kAccentOn);
            sprintf_s(m, sizeof(m), "TDBBike real engine: %.50s, idle %.0f redline %.0f rpm, gear %d", g_engPresets[preset].name.c_str(),
                idle * 9.5493, red * 9.5493, gear);
            logLine(m);
        }
        if (on && !s_wasOn) { s_startWait = CarShotPlay(kShotStart, 0.9f) / 1000.0f; }
        if (!on && s_wasOn) { CarShotPlay(kShotStop, 0.8f); }
        s_wasOn = on;

        // the revs are the game's own, so only the steps between two frames are smoothed
        s_x += (x - s_x) * ValMin(1.0f, dt * 28.0f);
        // The rev limiter. The game just holds the top note, so this cuts the engine in and out: flat out, revs high and not
        // climbing any more, standing or in the first two gears (so not at top speed, and a normal gear change never sets it off).
        const bool flat = g_carEngLimiter && real && on && thr > 0.85f
            && ((ENTITY::GET_ENTITY_SPEED(veh) < 4.0f && x > 0.9f) || (gear <= 2 && x > 0.96f));
        if (!flat) { s_limHold = 0.0f; s_limClock = 0.0f; }
        else if (s_limHold <= 0.0f) { s_xSeen = x; s_limHold = dt; }                                  // starts watching
        else if (s_limHold <= 0.18f && std::fabs(x - s_xSeen) > 0.012f) { s_xSeen = x; s_limHold = dt; }   // still climbing
        else { s_limHold += dt; }
        const bool limiting = s_limHold > 0.18f;
        bool cut = false;
        if (limiting) {
            const bool cutBefore = s_limClock > 0.0f && s_limClock < 0.06f;
            s_limClock += dt;
            if (s_limClock >= 0.125f) { s_limClock -= 0.125f; }          // eight times a second
            cut = s_limClock < 0.06f;
            if (cut && !cutBefore && g_carEngPops && CarRand() < 0.4f) { CarShotPlay(kShotPop, 0.3f + 0.2f * CarRand()); }
        }
        s_limDip += ((cut ? 0.085f : 0.0f) - s_limDip) * ValMin(1.0f, dt * (cut ? 30.0f : 22.0f));
        g_xVolSpeed = limiting ? 45.0f : 14.0f;
        s_F = g_xHzLow + (g_xHzHigh - g_xHzLow) * ValMax(0.0f, s_x - s_limDip);
        const float thrWas = s_thr;
        s_thr += (thr - s_thr) * ValMin(1.0f, dt * 14.0f);
        if (s_keyIn > 0.0f) {
            s_keyIn -= dt;
            if (thr > 0.3f || ENTITY::GET_ENTITY_SPEED(veh) > 2.5f) { s_keyIn = 0.0f; }   // in a hurry
            // The game leaves a car off until you touch the throttle. Switching it on is also what makes the driver turn the
            // key: the hand is on it kHandToKey later, with the first smoke. So the car goes first and the starter follows.
            if (s_keyTurned && !s_keyAsked && s_keyIn <= kHandToKey) {
                s_keyAsked = true;
                s_ignite = 0.0f;
                s_igniteTries = 4;
            }
            if (s_keyIn <= 0.0f) {
                s_keyIn = 0.0f;
                s_startWait = CarShotPlay(kShotStart, 0.9f) / 1000.0f;
            }
        }
        if (s_igniteTries > 0) {
            s_ignite -= dt;
            if (!s_keyTurned) { s_igniteTries = 0; }   // seen running
            else if (s_ignite <= 0.0f) {
                VEHICLE::SET_VEHICLE_ENGINE_ON(veh, TRUE, TRUE, FALSE);
                s_ignite = 1.5f;                         // asked again if it didn't take; not sooner, or the hand starts over
                if (--s_igniteTries == 0) { logLine("TDBBike real engine: the car's own ignition would not come on"); }
            }
        }
        s_startWait = ValMax(0.0f, s_startWait - dt);
        if (ENTITY::GET_ENTITY_SPEED(veh) > 2.5f) { s_startWait = 0.0f; }   // already driving off
        s_gate += ((on && s_startWait <= 0.0f && s_keyIn <= 0.0f ? 1.0f : 0.0f) - s_gate) * ValMin(1.0f, dt * 9.0f);

        const float master = kEngVolumes[g_engVolIdx] * s_gate * (0.72f + 0.28f * s_thr) * 1.5f;
        const float offFade = ValMin(1.0f, ValMax(0.0f, (s_x - 0.16f) / 0.22f));   // no off-throttle recording near idle
        const float pull = cut ? 0.12f : s_thr;                      // the limiter's cut sounds like lifting off
        const float loud = cut ? master * 0.6f : master;
        // on the throttle or off it, never the two on top of each other for long
        static bool s_pulling = true;
        static float s_side = 1.0f;
        if (fresh) { s_pulling = true; s_side = 1.0f; }
        if (pull > 0.38f || offFade < 0.25f) { s_pulling = true; }
        else if (pull < 0.22f && offFade > 0.45f) { s_pulling = false; }
        s_side = ValMin(1.0f, ValMax(0.0f, s_side + (s_pulling ? dt : -dt) / (cut || limiting ? 0.03f : 0.09f)));
        EngXMix(true, s_F, std::sin(s_side * 1.5707963f), loud, dt);
        EngXMix(false, s_F, std::cos(s_side * 1.5707963f) * (s_side < 1.0f ? 1.0f : 0.0f), loud, dt);

        // ---- turbo and pops
        s_turboWait = ValMax(0.0f, s_turboWait - dt);
        if (thr > 0.6f) { s_loadTime += dt; s_offTime = 0.0f; }
        else if (thr < 0.2f) { s_offTime += dt; }
        const bool shift = gear > s_gear && s_gear > 0 && gear > 1;
        s_gear = gear;
        if (g_carEngPops && on) {
            const bool lift = thrWas > 0.5f && s_thr <= 0.5f && s_loadTime > 0.6f;
            if (lift && s_x > 0.4f && s_turboWait <= 0.0f) {
                CarShotPlay(kShotTurbo, 0.35f + 0.45f * s_x);
                s_turboWait = 0.7f;
                if (s_x > 0.55f) {
                    s_popsLeft = 1 + static_cast<int>(CarRand() * 5.0f * s_x);
                    s_popIn = 0.12f + 0.15f * CarRand();
                }
            }
            if (shift && s_thr > 0.6f && s_x > 0.45f && s_turboWait <= 0.0f) {
                CarShotPlay(kShotTurbo, 0.3f);
                if (CarRand() < 0.7f) { CarShotPlay(kShotPop, 0.6f); }
                s_turboWait = 0.7f;
            }
            if (s_popsLeft > 0) {
                s_popIn -= dt;
                if (s_thr > 0.6f || s_x < 0.25f) { s_popsLeft = 0; }   // back on the power
                else if (s_popIn <= 0.0f) {
                    CarShotPlay(CarRand() < 0.35f ? kShotCrackle : kShotPop, 0.45f + 0.4f * CarRand());
                    --s_popsLeft;
                    s_popIn = 0.07f + 0.28f * CarRand();
                }
            }
        }
        if (s_offTime > 0.25f) { s_loadTime = 0.0f; }
        return true;
    }

    void TickEngineAudio() {
        static ULONGLONG s_last = 0;
        const ULONGLONG now = GetTickCount64();
        const float dt = s_last ? ValMin(0.1f, (now - s_last) / 1000.0f) : 0.016f;
        s_last = now;
        g_engBeat.store(now);
        TickCarEngine(dt);
    }


    std::vector<std::string> g_engShort;      // the sets' names, cut to what a row has room for
    std::vector<const char*> g_engNames;      // "Game's Own", then every set
    int g_engPick[64] = {};                   // for each custom bike: 0 the game's own, else a set
    ULONGLONG g_engApplyAt = 0;
    struct EngSeen { Entity v; bool quiet; };
    std::vector<EngSeen> g_engSeen;           // whether the game's own engine was silent when that one was made: it is settled then

    const AddOn* EngBike(uint64_t key) {
        for (const AddOn& a : CustomBikes()) { if (a.key == key) { return &a; } }
        return nullptr;
    }
    int EngSetOf(const std::string& bike) {
        const auto it = g_soundOf.find(bike);
        if (it == g_soundOf.end()) { return -1; }
        for (size_t i = 0; i < g_engPresets.size(); ++i) { if (_stricmp(g_engPresets[i].name.c_str(), it->second.c_str()) == 0) { return static_cast<int>(i); } }
        return -1;
    }
    bool EngQuiet(Entity veh, const std::string& bike) {
        for (const EngSeen& s : g_engSeen) { if (SameEnt(s.v, veh)) { return s.quiet; } }
        g_engSeen.erase(std::remove_if(g_engSeen.begin(), g_engSeen.end(), [](const EngSeen& s) { return !ENTITY::DOES_ENTITY_EXIST(s.v); }), g_engSeen.end());
        g_engSeen.push_back(EngSeen{ veh, BkMuted(bike) });
        return g_engSeen.back().quiet;
    }
    int EngPresetFor(Entity veh) {
        const AddOn* const a = EngBike(WModelKey(veh));
        if (!a) { return -1; }
        const int set = EngSetOf(a->name);
        return set >= 0 && EngQuiet(veh, a->name) ? set : -1;
    }
    bool SoundTakesOver(uint64_t key) {       // no 2-stroke part on a bike that has a recording on it
        if (!g_realSounds) { return false; }
        for (const AddOn& a : AddOns()) { if (a.key == key) { return SoundWanted(a.name) && BkMuted(a.name); } }
        return false;
    }
    // The same bike again, where it stands and with you on it: which engine the game gives it is settled as it is made
    bool EngRemake(Entity veh) {
        const Entity ped = PLAYER::PLAYER_PED_ID();
        const uint64_t key = WModelKey(veh);
        if (ENTITY::GET_ENTITY_SPEED(veh) > 2.0f || !LoadVehicleModel(key)) { return false; }
        Vector3 at = ENTITY::GET_ENTITY_COORDS(veh, TRUE);
        const float heading = ENTITY::GET_ENTITY_HEADING(veh);
        std::vector<uint32_t> parts = ReadCarParts(veh);
        parts.erase(std::remove(parts.begin(), parts.end(), 0x56776C55u), parts.end());
        EngStopAll();
        DeleteVehicleEntity(veh);
        WaitUntilGone(veh, 60);
        at.z += 0.15f;
        Entity made{};
        const bool ok = CreateVehicleAt(key, at, heading, made);
        ModelRelease(key);
        if (!ok || !ENTITY::DOES_ENTITY_EXIST(made)) { ShowNotification("Spawn It Again To Hear It", kAccentAction); return true; }
        PutCarParts(made, parts);
        MarkYours(made);
        if (ENTITY::GET_ENTITY_HEIGHT_ABOVE_GROUND(made, FALSE) > 0.8f) { ENTITY::PLACE_ENTITY_ON_GROUND_PROPERLY(made, TRUE); }
        PED::SET_PED_INTO_VEHICLE(ped, made, -1);
        if (SameEnt(g_lastSpawnedVehicle, veh)) { g_lastSpawnedVehicle = made; }
        for (GarageCar& c : g_garage) { if (SameEnt(c.out, veh)) { c.out = made; } }
        return true;
    }
    // What was picked, into the game's list, and onto the bike you are on
    void EngApply() {
        bool all = true;
        for (const AddOn& a : CustomBikes()) { all = BkMute(a.name, SoundWanted(a.name)) && all; }
        if (!all) { ShowNotification("Restart The Game To Hear It", kAccentAction); logLine("TDBBike engine sound: the game's list can't be changed now, only as it starts"); return; }
        const Entity veh = GetPlayerVehicleSafe(false);
        const AddOn* const a = veh.valid() ? EngBike(WModelKey(veh)) : nullptr;
        if (!a || EngQuiet(veh, a->name) == SoundWanted(a->name)) { return; }
        if (!EngRemake(veh)) { ShowNotification("Spawn It Again To Hear It", kAccentAction); }
    }
    void EngPicks() {                         // the menu's picks from what is saved
        g_engNames.assign(1, "Game's Own");
        g_engShort.clear();
        for (const EngPreset& p : g_engPresets) { g_engShort.push_back(p.name.size() > 18 ? p.name.substr(0, 16) + ".." : p.name); }
        for (const std::string& n : g_engShort) { g_engNames.push_back(n.c_str()); }
        const std::vector<AddOn>& all = CustomBikes();
        for (size_t i = 0; i < all.size() && i < 64; ++i) { g_engPick[i] = EngSetOf(all[i].name) + 1; }
    }
    void OnRealSounds() {
        g_realSounds = !g_realSounds;
        g_engBroken = false;
        SaveConfig();
        ShowNotification(g_realSounds ? "Real Engine Sounds: ON" : "Real Engine Sounds: OFF", g_realSounds ? kAccentOn : kAccentOff);
        g_engApplyAt = GetTickCount64() + 300;
    }
    void OnBikeSound() {
        const std::vector<AddOn>& all = CustomBikes();
        for (size_t i = 0; i < all.size() && i < 64; ++i) {
            const int k = g_engPick[i] - 1;
            if (k >= 0 && k < static_cast<int>(g_engPresets.size())) { g_soundOf[all[i].name] = g_engPresets[static_cast<size_t>(k)].name; }
            else if (EngSetOf(all[i].name) >= 0) { g_soundOf.erase(all[i].name); }       // a set that is only missing for now keeps its place
        }
        g_engBroken = false;
        SoundsWrite();
        g_engApplyAt = GetTickCount64() + 900;            // not at every step on the way to the one you want
    }
    void ToggleSoundPops() {
        g_carEngPops = !g_carEngPops;
        SaveConfig();
        ShowNotification(g_carEngPops ? "Pops & Crackles: ON" : "Pops & Crackles: OFF", g_carEngPops ? kAccentOn : kAccentOff);
    }
    void ToggleSoundLimiter() {
        g_carEngLimiter = !g_carEngLimiter;
        SaveConfig();
        ShowNotification(g_carEngLimiter ? "Rev Limiter: ON" : "Rev Limiter: OFF", g_carEngLimiter ? kAccentOn : kAccentOff);
    }
    void OnSoundRescan() {
        EngStopAll();
        CarShotsFree();                       // the sets may come back in another order
        SoundsRead();
        EngScanPresets();
        EngPicks();
        g_engBroken = false;
        g_engApplyAt = GetTickCount64() + 300;
        char m[64] = {};
        sprintf_s(m, sizeof(m), g_engPresets.size() == 1 ? "Found 1 Sound" : "Found %d Sounds", static_cast<int>(g_engPresets.size()));
        ShowNotification(m, kAccentAction);
    }
    const std::vector<MenuItem>& GetEngineSoundItems() {
        static std::vector<MenuItem> s_items;
        static int s_gen = -1;
        if (g_engScanGen == 0) { EngScanPresets(); }
        if (s_gen == g_engScanGen) { return s_items; }
        s_gen = g_engScanGen;
        EngPicks();
        s_items.clear();
        if (!g_engPresets.empty()) {
            s_items.push_back(MakeHeader("REAL ENGINE SOUNDS"));
            s_items.push_back(MakeToggle("Real Engine Sounds", "Real recordings on your custom bikes.", "Off: the game's own engines.", &g_realSounds, OnRealSounds));
            s_items.push_back(MakeCycle("Volume", "How loud the recordings are.", "", &g_engVolIdx, 0, 3, 1, kEngVolumeNames, SaveConfig));
            s_items.push_back(MakeToggle("Pops & Crackles", "From the exhaust when you shut off.", "Only with a sound that has them.", &g_carEngPops, ToggleSoundPops));
            s_items.push_back(MakeToggle("Rev Limiter", "Bounces off the limiter when you hold it", "flat out in a low gear or standing.", &g_carEngLimiter, ToggleSoundLimiter));
            s_items.push_back(MakeHeader("WHICH SOUND ON WHICH BIKE"));
            const std::vector<AddOn>& all = CustomBikes();
            for (size_t i = 0; i < all.size() && i < 64; ++i) {
                s_items.push_back(MakeCycle(all[i].shown.c_str(), "Pick a recording for it, or Game's Own.", "Works on the one you are on too.", &g_engPick[i], 0, static_cast<int>(g_engNames.size()) - 1, 1, g_engNames.data(), OnBikeSound));
            }
        }
        s_items.push_back(MakeHeader(g_engPresets.empty() ? "NO SOUNDS FOUND" : "SOUND FILES"));
        s_items.push_back(MakeAction("Look For New Sounds", "Each sound is a folder in TDBBikeLife\\Sounds.", "Press this after you put one in.", OnSoundRescan));
        return s_items;
    }
    void TickEngineSounds() {
        const ULONGLONG now = GetTickCount64();
        if (CustomBikes().empty()) { return; }
        if (g_engApplyAt && now >= g_engApplyAt) { g_engApplyAt = 0; EngApply(); }
        for (const Yours& y : g_yours) { if (y.looks == 0) { if (const AddOn* const a = EngBike(WModelKey(y.v))) { EngQuiet(y.v, a->name); } } }      // as it is made, not as you get on
        static ULONGLONG s_part = 0;
        if (g_carEngRunning && now >= s_part) {           // a 2-stroke part would be heard through it
            s_part = now + 500;
            const Entity veh = GetPlayerVehicleSafe(false);
            const AddOn* const a = veh.valid() ? EngBike(WModelKey(veh)) : nullptr;
            if (a) {
                if (HasVehiclePart(veh, 0x56776C55u)) { removeVehiclePart(veh, 0x56776C55u); }
                const uint32_t own = Joaat((a->name + "_56776c55").c_str());
                if (a->engine == "2stroke" && HasVehiclePart(veh, own)) { removeVehiclePart(veh, own); }
            }
        }
        TickEngineAudio();
    }

    void ScriptMain() {
        LoadConfig();
        logLine("TDBBike: build 38 (engine sounds, weather and time, bikes of its own 8, watch fix 5, handling 5)");
        while (g_bkStarter.load() != 0 && g_running.load(std::memory_order_acquire)) { WAIT(0); }
        SeatMoverStart();
        SoundsRead();
        EngGuardStart();
        static Guard s_part[8] = { { "menu input", 0, 0 },{ "menu keys", 0, 0 },{ "every frame", 0, 0 },{ "menu", 0, 0 },{ "messages", 0, 0 },{ "custom bikes", 0, 0 },{ "engine sounds", 0, 0 },{ "your bikes", 0, 0 } };
        bool off = false;
        while (g_running.load(std::memory_order_acquire)) {
            const bool hook = HookIsLoaded();
            if (hook && !off) {
                if (g_godMode) { g_godMode = false; ApplyGodMode(PLAYER::PLAYER_PED_ID(), false); }
                HandTakeOut();
                SeatOff();
                EngStopAll();
                g_menuOpen = false;
            }
            off = hook;
            AnnounceLoaded(hook);
            if (!hook) {
                Guarded(UpdateMenuInput, s_part[0]);
                Guarded(SuppressGameControls, s_part[1]);
                Guarded(MaintainActiveFeatures, s_part[2]);
                Guarded(RenderMenu, s_part[3]);
            }
            Guarded(RenderNotification, s_part[4]);
            Guarded(BikesTick, s_part[5]);
            if (!hook) { Guarded(TickEngineSounds, s_part[6]); }       // before the next: it wants to see a new one first
            Guarded(YoursTick, s_part[7]);
            WAIT(0);
        }
        HandTakeOut();
        SeatMoverStop();
        EngStopAll();
        CarShotsFree();
        EngGuardStop();
    }

} // namespace

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID ending) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        g_hModule = hModule;
        g_running.store(true, std::memory_order_release);
        scriptRegister(hModule, ScriptMain);
        keyboardHandlerRegister(KeyboardHook);
        break;

    case DLL_PROCESS_DETACH:
        g_running.store(false, std::memory_order_release);
        if (!ending) { HandTakeOut(); SeatMoverStop(); SeatHush(); EngGuardStop(); }           // with the whole game closing, its threads are gone already
        keyboardHandlerUnregister(KeyboardHook);
        scriptUnregister(hModule);
        break;

    default:
        break;
    }
    return TRUE;
}

// ViceHook calls this once the mod is loaded, long before the game is
extern "C" __declspec(dllexport) void ViceHookOnLoad() { TidyFolder(); BikesBegin(); }