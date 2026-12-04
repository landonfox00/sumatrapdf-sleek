/* Copyright 2022 the SumatraPDF project authors (see AUTHORS file).
License: GPLv3 */

/* Adding themes instructions:
Add one to kThemeCount (Theme.h)
If kThemeCount > 20, you will have to update IDM_CHANGE_THEME_LAST (resource.h)
Copy one of the theme declarations below
Rename it to whatever and change all of the properties as desired
Add a pointer to your new struct to the g_themes array below

Try not to enter a color code twice. If you use it more than once in a theme,
reference it through the theme struct the second time. See g_themeDark.document for example.
You can also use methods like AdjustLightness2 to modify existing colors. If you use a
color in multiple themes, you may want to define it in the color definitions section.This
makes themes easier to modify and update.

Note: Colors are in format 0xBBGGRR, recommended to use RgbToCOLORREF
*/

#include "utils/BaseUtil.h"
#include "utils/WinUtil.h"
#include "utils/WinDynCalls.h"
#include "Settings.h"
#include "DisplayMode.h"
#include "Theme.h"
#include "GlobalPrefs.h"
#include "Translations.h"

constexpr COLORREF kColBlack = 0x000000;
constexpr COLORREF kColWhite = 0xFFFFFF;
// #define kColWhiteish 0xEBEBF9
// #define kColDarkGray 0x424242

// clang-format off
static Theme gThemeLight = {
    // Theme Name
    _TRN("Light"),
    // Window theme
    {
        // Main Background Color
        // Background color comparison:
        // Adobe Reader X   0x565656 without any frame border
        // Foxit Reader 5   0x9C9C9C with a pronounced frame shadow
        // PDF-XChange      0xACA899 with a 1px frame and a gradient shadow
        // Google Chrome    0xCCCCCC with a symmetric gradient shadow
        // Evince           0xD7D1CB with a pronounced frame shadow
        // SumatraPDF (old) 0xCCCCCC with a pronounced frame shadow

        // it's very light gray but not white so that there's contrast between
        // background and thumbnail, which often have white background because
        // most PDFs have white background.
        RgbToCOLORREF(0xF2F2F2),
        // Control background Color
        kColWhite,
        // Main Text Color
        kColBlack,
        // Main Link Color
        RgbToCOLORREF(0x0020A0)
    },
    // Notifications
    {
        // Background color
        kColWhite,
        // Text color
        gThemeLight.window.textColor,
        // Highlight color
        RgbToCOLORREF(0xFFEE70),
        // Highlight text color
        RgbToCOLORREF(0x8d0801),
        // Progress bar color
        gThemeLight.window.linkColor
    },
    // Colorize standard controls
    false
};

// sleek: graphite palette. Layers from darkest to lightest:
//   canvas around the pages < title bar / tab strip < toolbar, sidebar, active tab
//   < input boxes < pages, so the pages float and the active tab joins the toolbar.
constexpr COLORREF kSleekCanvas = RgbToCOLORREF(0x121318);
constexpr COLORREF kSleekCaption = RgbToCOLORREF(0x16171c);
constexpr COLORREF kSleekChrome = RgbToCOLORREF(0x1c1e24);
constexpr COLORREF kSleekInput = RgbToCOLORREF(0x262931);
constexpr COLORREF kSleekSeparator = RgbToCOLORREF(0x2a2d36);
constexpr COLORREF kSleekPage = RgbToCOLORREF(0x1f2128);
constexpr COLORREF kSleekPageText = RgbToCOLORREF(0xd5d8df);
constexpr COLORREF kSleekText = RgbToCOLORREF(0xc3c7d0);
constexpr COLORREF kSleekLink = RgbToCOLORREF(0x7aa2f7);

static Theme gThemeDark = {
    // Theme Name
    _TRN("Dark"),
    // Window theme
    {
        // Main Background Color (canvas around the pages, home page)
        kSleekCanvas,
        // Control background Color (toolbar, sidebar, menus, active tab)
        kSleekChrome,
        // Main Text Color
        kSleekText,
        // Main Link Color
        kSleekLink,
    },
    // Notifications
    {
        // Background color
        RgbToCOLORREF(0x24272e),
        // Text color
        kSleekText,
        // Highlight color
        RgbToCOLORREF(0x2c3a55),
        // Highlight text color
        RgbToCOLORREF(0xe8ebf2),
        // Progress bar color
        kSleekLink
    },
    // Colorize standard controls
    true,
    // captionBackgroundColor
    kSleekCaption,
    // documentBackgroundColor
    kSleekPage,
    // documentTextColor
    kSleekPageText,
    // inputBackgroundColor
    kSleekInput,
    // separatorColor
    kSleekSeparator,
};

static Theme gThemeDarker = {
    // Theme Name
    _TRN("Darker"),
    // Window theme
    {
        // Main Background Color
        RgbToCOLORREF(0x2D2D30),
         // Control background Color
        RgbToCOLORREF(0x2D2D30),
        // Main Text Color
        AdjustLightness2(RgbToCOLORREF(0x2D2D30), 150),
        //kColWhite,
        // Main Link Color
        AdjustLightness2(RgbToCOLORREF(0x2D2D30), 110),
    },
    // Notifications
    {
        // Background color
        AdjustLightness2(gThemeDarker.window.backgroundColor, 10),
        // Text color
        gThemeDarker.window.textColor,
        // Highlight color
        AdjustLightness2(RgbToCOLORREF(0x3E3E42), 10),
        // Highlight text color
        gThemeDarker.window.textColor,
        // Progress bar color
        gThemeDarker.window.linkColor
    },
    // Colorize standard controls
    true
};
// clang-format on

static Theme* gThemes[kThemeCount] = {
    &gThemeLight,
    &gThemeDark,
    &gThemeDarker,
};

Theme* gCurrentTheme = &gThemeLight;
static int currentThemeIndex = 0;

int GetCurrentThemeIndex() {
    return currentThemeIndex;
}

extern void UpdateAfterThemeChange();

void SetThemeByIndex(int themeIdx) {
    CrashIf((themeIdx < 0) || (themeIdx >= kThemeCount));
    currentThemeIndex = themeIdx;
    gCurrentTheme = gThemes[currentThemeIndex];
    str::ReplaceWithCopy(&gGlobalPrefs->theme, gCurrentTheme->name);
    UpdateAfterThemeChange();
};

void SelectNextTheme() {
    int newIdx = (currentThemeIndex + 1) % kThemeCount;
    SetThemeByIndex(newIdx);
}

// not case sensitive
static Theme* GetThemeByName(const char* name, int& idx) {
    for (int i = 0; i < kThemeCount; i++) {
        if (str::EqI(gThemes[i]->name, name)) {
            idx = i;
            return gThemes[i];
        }
    }
    return nullptr;
}

// call after loading settings
void SetCurrentThemeFromSettings() {
    const char* name = gGlobalPrefs->theme;
    int idx = 0;
    auto theme = GetThemeByName(name, idx);
    if (!theme) {
        // invalid name, reset to light theme
        str::ReplaceWithCopy(&gGlobalPrefs->theme, gThemeLight.name);
        return;
    }
    SetThemeByIndex(idx);
}

void GetDocumentColors(COLORREF& text, COLORREF& bg) {
    text = kColBlack;
    bg = kColWhite;

    if (currentThemeIndex == 0) {
        // for backwards compat light theme respects the old customization colors
        ParsedColor* parsedCol;
        if (gGlobalPrefs->fixedPageUI.invertColors) {
            parsedCol = GetPrefsColor(gGlobalPrefs->fixedPageUI.textColor);
        } else {
            parsedCol = GetPrefsColor(gGlobalPrefs->fixedPageUI.backgroundColor);
        }
        bg = parsedCol->col;
        if (gGlobalPrefs->fixedPageUI.invertColors) {
            parsedCol = GetPrefsColor(gGlobalPrefs->fixedPageUI.backgroundColor);
        } else {
            parsedCol = GetPrefsColor(gGlobalPrefs->fixedPageUI.textColor);
        }
        text = parsedCol->col;
        return;
    }

    if (gGlobalPrefs->fixedPageUI.invertColors) {
        // if we're inverting in non-default themes, the colors
        // should match the colors of the window
        // TODO: this probably only makes sense for dark themes
        text = gCurrentTheme->window.textColor;
        bg = gCurrentTheme->window.backgroundColor;
        if (IsLightColor(bg)) {
            bg = AdjustLightness2(bg, -8);
        } else {
            bg = AdjustLightness2(bg, 8);
        }
        // sleek: explicit page colors win over the derived ones
        if (gCurrentTheme->documentTextColor != kThemeColorUnset) {
            text = gCurrentTheme->documentTextColor;
        }
        if (gCurrentTheme->documentBackgroundColor != kThemeColorUnset) {
            bg = gCurrentTheme->documentBackgroundColor;
        }
    }
}

// sleek: helpers for the dark chrome

bool IsCurrentThemeDark() {
    return gCurrentTheme->colorizeControls && !IsLightColor(gCurrentTheme->window.controlBackgroundColor);
}

COLORREF GetCaptionBackgroundColor() {
    if (gCurrentTheme->captionBackgroundColor != kThemeColorUnset) {
        return gCurrentTheme->captionBackgroundColor;
    }
    return gCurrentTheme->window.controlBackgroundColor;
}

COLORREF GetInputBackgroundColor() {
    if (gCurrentTheme->inputBackgroundColor != kThemeColorUnset) {
        return gCurrentTheme->inputBackgroundColor;
    }
    return gCurrentTheme->window.controlBackgroundColor;
}

COLORREF GetSeparatorColor() {
    if (gCurrentTheme->separatorColor != kThemeColorUnset) {
        return gCurrentTheme->separatorColor;
    }
    return GetSysColor(COLOR_BTNFACE);
}

// Undocumented uxtheme exports used by Explorer, Notepad++ and Windows Terminal
// to opt a Win32 app into dark scrollbars and dark common controls.
// Ordinal 135 is SetPreferredAppMode on 1903+ (AllowDarkModeForApp(bool) on 1809);
// passing 2 (ForceDark) or 0 (Default) works with both signatures.
using SetPreferredAppModeFn = int(WINAPI*)(int);
using AllowDarkModeForWindowFn = BOOL(WINAPI*)(HWND, BOOL);
using FlushMenuThemesFn = void(WINAPI*)();
using SetWindowThemeFn = HRESULT(WINAPI*)(HWND, LPCWSTR, LPCWSTR);

static SetPreferredAppModeFn gSetPreferredAppMode = nullptr;
static AllowDarkModeForWindowFn gAllowDarkModeForWindow = nullptr;
static FlushMenuThemesFn gFlushMenuThemes = nullptr;
static SetWindowThemeFn gSetWindowTheme = nullptr;
static int gAppliedAppMode = -1;

static void InitDarkModeApis() {
    static bool didInit = false;
    if (didInit) {
        return;
    }
    didInit = true;
    HMODULE ux = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!ux) {
        return;
    }
    // ordinals 133/135/136 exist only on Windows 10 1809 (build 17763) and later
    if (!IsWindows10OrGreater()) {
        return;
    }
    gSetPreferredAppMode = (SetPreferredAppModeFn)GetProcAddress(ux, MAKEINTRESOURCEA(135));
    gAllowDarkModeForWindow = (AllowDarkModeForWindowFn)GetProcAddress(ux, MAKEINTRESOURCEA(133));
    gFlushMenuThemes = (FlushMenuThemesFn)GetProcAddress(ux, MAKEINTRESOURCEA(136));
    gSetWindowTheme = (SetWindowThemeFn)GetProcAddress(ux, "SetWindowTheme");
}

static void ApplyAppMode() {
    InitDarkModeApis();
    int mode = IsCurrentThemeDark() ? 2 : 0;
    if (mode == gAppliedAppMode || !gSetPreferredAppMode) {
        return;
    }
    gAppliedAppMode = mode;
    gSetPreferredAppMode(mode);
    if (gFlushMenuThemes) {
        gFlushMenuThemes();
    }
}

void ApplyThemeToControl(HWND hwnd) {
    if (!hwnd) {
        return;
    }
    ApplyAppMode();
    bool dark = IsCurrentThemeDark();
    if (gAllowDarkModeForWindow) {
        gAllowDarkModeForWindow(hwnd, dark ? TRUE : FALSE);
    }
    if (gSetWindowTheme) {
        gSetWindowTheme(hwnd, dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
    }
    SendMessageW(hwnd, WM_THEMECHANGED, 0, 0);
}

void ApplyThemeToFrame(HWND hwnd) {
    if (!hwnd) {
        return;
    }
    ApplyAppMode();
    bool dark = IsCurrentThemeDark();
    if (gAllowDarkModeForWindow) {
        gAllowDarkModeForWindow(hwnd, dark ? TRUE : FALSE);
    }
    // DWMWA_USE_IMMERSIVE_DARK_MODE: 20 on 20H1+, 19 on 1809..1909
    BOOL useDark = dark ? TRUE : FALSE;
    if (FAILED(dwm::SetWindowAttribute(hwnd, 20, &useDark, sizeof(useDark)))) {
        dwm::SetWindowAttribute(hwnd, 19, &useDark, sizeof(useDark));
    }
    // DWMWA_BORDER_COLOR (Windows 11): a hairline matching the chrome instead of
    // the light system border; DWMWA_COLOR_DEFAULT restores the system border.
    COLORREF border = dark ? GetSeparatorColor() : 0xFFFFFFFF;
    dwm::SetWindowAttribute(hwnd, 34, &border, sizeof(border));
}

COLORREF GetMainWindowBackgroundColor() {
    COLORREF bgColor = gCurrentTheme->window.backgroundColor;
    // Special behavior for light theme.
    // TODO: migrate from prefs to theme.
    if (currentThemeIndex == 0) {
        // for backward compatibility use a value that older versions will render as yellow
        constexpr COLORREF kMainWinBgColDefault = (RGB(0xff, 0xf2, 0) - 0x80000000);

        ParsedColor* bgParsed = GetPrefsColor(gGlobalPrefs->mainWindowBackground);
        if (kMainWinBgColDefault != bgParsed->col) {
            bgColor = bgParsed->col;
        }
    }
    return bgColor;
}
