#ifndef UNICODE
#define UNICODE
#endif

#ifndef _UNICODE
#define _UNICODE
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <uxtheme.h>
#include <shellapi.h>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "uxtheme.lib")

const int POWER_RESERVE = 100;

struct Component
{
    std::string name;
    std::string socket;
    int price = 0;
    std::string store;
    std::string memoryType;
    int power = 0;
    std::string formFactor;
    double rating = 0.0;
    std::string reviewUrl;
    int memoryGB = 0;
};

struct PCBuild
{
    Component cpu;
    Component gpu;
    Component motherboard;
    Component ram;
    Component storage;
    Component psu;
    Component pcCase;
};

struct SavedBuild
{
    std::string dateTime;
    PCBuild build;
};

extern std::vector<Component> cpus;
extern std::vector<Component> gpus;
extern std::vector<Component> motherboards;
extern std::vector<Component> rams;
extern std::vector<Component> storages;
extern std::vector<Component> psus;
extern std::vector<Component> cases;

struct CatalogInfo
{
    const char* key;
    const char* title;
    const char* shortTitle;
    std::vector<Component>* items;
};

const std::vector<CatalogInfo>& getCatalogs();
std::vector<Component> sortedByPrice(const std::vector<Component>& catalog);
void sortComponentsByPrice(std::vector<Component>& catalog);

std::string ratingText(double rating);
std::string formatRub(int price);
std::string getComponentSpecs(const Component& component, const std::string& category);
bool caseFits(const Component& pcCase, const Component& motherboard);

bool isComponentEmpty(const Component& component);
int getBuildTotal(const PCBuild& build);
int getRequiredPower(const PCBuild& build);
bool getCompatibilityReport(const PCBuild& build, std::vector<std::string>& lines);

std::string getCurrentDateTime();
std::string getSaveFilePath();
std::string saveBuild(const PCBuild& build);

struct SavedBuildsLoadResult
{
    std::vector<SavedBuild> builds;
    int skipped = 0;
    bool fileExists = false;
    bool openFailed = false;
};

SavedBuildsLoadResult loadSavedBuilds();
Component findComponentByName(const std::vector<Component>& catalog, const std::string& name);
std::vector<std::string> getShopNames();
bool openUrl(const std::string& url);

struct AutoBuildResult
{
    bool success = false;
    int goal = 1;
    int budget = 0;
    int minBudget = 0;
    int total = 0;
    int remaining = 0;
    PCBuild build;
    std::string error;
};

AutoBuildResult autoBuildByBudget(int goal, int budget);

std::wstring ToW(const std::string& text);
std::string ToU8(const std::wstring& text);

enum class Screen { Home, Catalog, Builder, Saved, SavedDetail, Shops, Auto };
enum class BtnStyle { Primary, Secondary, Soft, Danger };

struct AppState
{
    Screen screen = Screen::Home;

    int catalogCategory = 0;
    std::vector<std::vector<Component>> sortedCatalogs;

    PCBuild builderBuild;

    std::vector<std::string> shopNames;
    int shopIndex = 0;
    int shopCategory = 0;

    SavedBuildsLoadResult saved;
    bool savedLoaded = false;
    int savedDetailIndex = -1;

    int autoGoal = 1;
    std::string budgetBuf;
    bool autoHasResult = false;
    AutoBuildResult autoResult;
    std::string autoError;
    int autoMinBudget = -1;

    Component detail;
    std::string detailCategory;
    std::vector<std::string> compatLines;
    bool compatAll = true;

    int catalogSelected = -1;
    int savedSelected = -1;
    int shopSelected = -1;

    std::wstring toastTitle;
    std::wstring toastDetail;
    bool toastOk = true;
    ULONGLONG toastTick = 0;
};

extern AppState g_app;
extern HINSTANCE g_hInst;
extern HWND g_hMain;
extern HWND g_hSidebar;
extern HWND g_hContent;
extern HWND g_hModal;

extern int g_dpi;
int S(int v) { return MulDiv(v, g_dpi, 96); }

namespace Pal
{
    extern COLORREF Bg;
    extern COLORREF Sidebar;
    extern COLORREF Panel;
    extern COLORREF PanelHover;
    extern COLORREF Panel2;
    extern COLORREF Panel3;
    extern COLORREF Input;
    extern COLORREF Border;
    extern COLORREF BorderHi;
    extern COLORREF Text;
    extern COLORREF TextDim;
    extern COLORREF Muted;
    extern COLORREF Accent;
    extern COLORREF AccentHover;
    extern COLORREF AccentActive;
    extern COLORREF AccentLight;
    extern COLORREF AccentText;
    extern COLORREF AccentSoft;
    extern COLORREF Success;
    extern COLORREF SuccessSoft;
    extern COLORREF Warning;
    extern COLORREF WarningSoft;
    extern COLORREF WarningBorder;
    extern COLORREF Gold;
    extern COLORREF GoldSoft;
}

COLORREF MixColor(COLORREF a, COLORREF b, float t);

extern HFONT g_fSmall;
extern HFONT g_fSmallBold;
extern HFONT g_fBody;
extern HFONT g_fBold;
extern HFONT g_fH1;
extern HFONT g_fH2;
extern HFONT g_fPrice;

void InitFonts();
void FreeFonts();

enum CommandId : int
{
    ID_NAV_HOME = 1000,
    ID_NAV_CATALOG,
    ID_NAV_BUILDER,
    ID_NAV_SAVED,
    ID_NAV_SHOPS,
    ID_NAV_AUTO,
    ID_THEME_TOGGLE,

    ID_HOME_START = 1100,
    ID_HOME_AUTO,
    ID_HOME_FEAT_CATALOG,
    ID_HOME_FEAT_BUILDER,
    ID_HOME_FEAT_SAVED,
    ID_HOME_FEAT_AUTO,
    ID_HOME_COMPAT,
    ID_HOME_OPEN,

    ID_CAT_CAT_BASE = 1200,
    ID_CAT_LIST = 1208,
    ID_CAT_DETAILS = 1209,
    ID_CAT_BUY = 1210,

    ID_BLD_COMBO_BASE = 1300,
    ID_BLD_CLEAR_BASE = 1310,
    ID_BLD_SAVE = 1320,
    ID_BLD_CHECK,
    ID_BLD_CLEAR,

    ID_SAVED_REFRESH = 1400,
    ID_SAVED_OPEN,
    ID_SAVED_RETRY,
    ID_SAVED_EMPTY_BUILDER,
    ID_SAVED_EMPTY_AUTO,
    ID_SAVED_LIST = 1408,

    ID_SD_BACK = 1410,
    ID_SD_CHECK,
    ID_SD_TO_BUILDER,
    ID_SD_BUY_BASE = 1430,

    ID_SHOP_COMBO = 1500,
    ID_SHOP_PREV,
    ID_SHOP_NEXT,
    ID_SHOP_CAT_BASE = 1510,
    ID_SHOP_LIST = 1528,
    ID_SHOP_DETAILS = 1529,
    ID_SHOP_BUY = 1530,

    ID_AUTO_GOAL1 = 1600,
    ID_AUTO_GOAL2,
    ID_AUTO_EDIT,
    ID_AUTO_QUICK_BASE = 1610,
    ID_AUTO_RUN = 1620,
    ID_AUTO_MINBUDGET,
    ID_AUTO_LIST = 1628,
    ID_AUTO_COMPAT = 1629,
    ID_AUTO_TO_BUILDER,
    ID_AUTO_SAVE,

    ID_MODAL_BUY = 1700,

    WM_APP_REBUILD = WM_APP + 1
};

HWND UiButtonCreate(HWND parent, int id, const std::wstring& text, int x, int y, int w, int h,
                    BtnStyle style = BtnStyle::Secondary, bool disabled = false,
                    COLORREF parentBg = Pal::Panel);
HWND UiComboCreate(HWND parent, int id, int x, int y, int w, int dropHeight = 240);
void UiComboAdd(HWND combo, const std::wstring& text, LPARAM data);
HWND UiListCreate(HWND parent, int id, int x, int y, int w, int h);
void UiListAddColumn(HWND list, int index, const std::wstring& text, int width);
void UiListAddRow(HWND list, int row, const std::vector<std::wstring>& cols, LPARAM data);
HWND UiEditCreate(HWND parent, int id, const std::wstring& text, int x, int y, int w, int h);

void UiFillRoundRect(HDC dc, RECT r, int radius, COLORREF fill, COLORREF border);
void UiDrawCard(HDC dc, RECT r, COLORREF bg, COLORREF border, int radius = 16);
void UiText(HDC dc, const std::wstring& text, RECT r, COLORREF color, HFONT font,
            UINT flags = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
void UiDrawPill(HDC dc, int x, int y, const std::wstring& text, COLORREF fg, COLORREF bg,
                HFONT font = nullptr, int padX = 10, int h = 24);
int UiPillWidth(HDC dc, const std::wstring& text, HFONT font = nullptr, int padX = 10);
void UiListFrame(HDC dc, RECT r);
void UiDrawIcon(HDC dc, int icon, int cx, int cy, int half, COLORREF color, int penW = 2);
std::vector<std::wstring> UiWrapText(HDC dc, const std::wstring& text, HFONT font, int maxWidth);
int UiMeasureText(HDC dc, const std::wstring& text, HFONT font);
std::wstring UiEllipsize(HDC dc, const std::wstring& text, HFONT font, int maxWidth);
void UiPaintHeader(HDC dc, int x, int y, const std::wstring& title, const std::wstring& subtitle);
void UiDrawStatusCard(HDC dc, RECT r, COLORREF accent, COLORREF bg,
                      const std::wstring& title, const std::wstring& subtitle, int kind);
void UiPaintOwnerButton(const DRAWITEMSTRUCT* dis);

std::wstring Money(int price);
std::wstring RatingW(double rating);
std::wstring SpecsW(const Component& c, const std::string& category);

struct HotRegion
{
    RECT rc;
    int id;
};

void ClearHotRegions();
void AddHotRegion(int x, int y, int w, int h, int id);
int HitHotRegion(int x, int y);
bool IsHotHovered(int id);

extern int g_hotHover;

void ReloadSaved(AppState& app);
void ShowToast(AppState& app, bool ok, const std::wstring& title, const std::wstring& detail);
void OpenCompat(AppState& app, const PCBuild& build);
void SaveAndNotify(AppState& app, const PCBuild& build);
void RunAutoBuild(AppState& app);

void RequestRebuild();

void RegisterUiClasses(HINSTANCE hInst);
void PaintSidebar(HDC dc, int width, int height);
int SidebarHitTest(int x, int y, int height);

void OpenDetailsModal(AppState& app);
void OpenCompatModal(AppState& app);
void CloseModal();

const Component* GetBuildSlot(const PCBuild& b, int slot);
Component* GetBuildSlotMut(PCBuild& b, int slot);
int CountBuildParts(const PCBuild& b);
const char* SlotLabel(int slot);
bool SlotPrereqMet(const PCBuild& b, int slot);
bool SlotConstraintActive(const PCBuild& b, int slot);
bool SlotAccepts(const PCBuild& b, int slot, const Component& c);
std::string SlotConstraintHint(const PCBuild& b, int slot);
std::string SlotIncompatibleShort(const PCBuild& b, int slot, const Component& c);
bool IsSlotSelectionValid(const PCBuild& b, int slot);

void EnsureSortedCatalogs(AppState& app);
std::vector<const Component*> GetShopFilteredItems(const AppState& app);

void BuildHome(HWND host, AppState& app, int x, int y, int w, int h);
void PaintHome(HDC dc, AppState& app, int x, int y, int w, int h);

void BuildCatalog(HWND host, AppState& app, int x, int y, int w, int h);
void PaintCatalog(HDC dc, AppState& app, int x, int y, int w, int h);

void BuildBuilder(HWND host, AppState& app, int x, int y, int w, int h);
void PaintBuilder(HDC dc, AppState& app, int x, int y, int w, int h);

void BuildSaved(HWND host, AppState& app, int x, int y, int w, int h);
void PaintSaved(HDC dc, AppState& app, int x, int y, int w, int h);

void BuildSavedDetail(HWND host, AppState& app, int x, int y, int w, int h);
void PaintSavedDetail(HDC dc, AppState& app, int x, int y, int w, int h);

void BuildShops(HWND host, AppState& app, int x, int y, int w, int h);
void PaintShops(HDC dc, AppState& app, int x, int y, int w, int h);

void BuildAuto(HWND host, AppState& app, int x, int y, int w, int h);
void PaintAuto(HDC dc, AppState& app, int x, int y, int w, int h);

using namespace std;

vector<Component> cpus =
{
    { "AMD Ryzen 5 5500", "AM4", 10490, "DNS", "DDR4", 65, "", 9.2, "https://www.dns-shop.ru/search/?q=AMD+Ryzen+5+5500" },
    { "AMD Ryzen 5 5600", "AM4", 12990, "Ситилинк", "DDR4", 65, "", 9.5, "https://www.citilink.ru/search/?text=AMD+Ryzen+5+5600" },
    { "AMD Ryzen 7 5700X", "AM4", 17490, "DNS", "DDR4", 65, "", 9.3, "https://www.dns-shop.ru/search/?q=AMD+Ryzen+7+5700X" },
    { "AMD Ryzen 5 7600", "AM5", 22990, "Онлайн-Трейд", "DDR5", 65, "", 9.4, "https://www.onlinetrade.ru/search/?query=AMD+Ryzen+5+7600" },
    { "AMD Ryzen 7 7800X3D", "AM5", 39990, "Регард", "DDR5", 120, "", 9.7, "https://www.regard.ru/search/?query=AMD+Ryzen+7+7800X3D" },
    { "Intel Core i3-12100F", "LGA1700", 9490, "DNS", "DDR4", 58, "", 8.9, "https://www.dns-shop.ru/search/?q=Intel+Core+i3-12100F" },
    { "Intel Core i5-12400F", "LGA1700", 14490, "Ситилинк", "DDR4", 65, "", 9.4, "https://www.citilink.ru/search/?text=Intel+Core+i5-12400F" },
    { "Intel Core i5-13600KF", "LGA1700", 24990, "Онлайн-Трейд", "DDR5", 125, "", 9.1, "https://www.onlinetrade.ru/search/?query=Intel+Core+i5-13600KF" },
    { "Intel Core i7-12700F", "LGA1700", 27990, "Регард", "DDR4", 125, "", 9.0, "https://www.regard.ru/search/?query=Intel+Core+i7-12700F" }
};

vector<Component> gpus = {
    { "NVIDIA GeForce GTX 1650", "PCIe 3.0", 16990, "DNS", "GDDR6", 75, "", 8.2, "https://www.dns-shop.ru/search/?q=NVIDIA+GeForce+GTX+1650" },
    { "NVIDIA GeForce RTX 3050 8GB", "PCIe 4.0", 24990, "Ситилинк", "GDDR6", 130, "", 8.5, "https://www.citilink.ru/search/?text=NVIDIA+GeForce+RTX+3050+8GB" },
    { "NVIDIA GeForce RTX 4060", "PCIe 4.0", 35990, "DNS", "GDDR6", 115, "", 9.3, "https://www.dns-shop.ru/search/?q=NVIDIA+GeForce+RTX+4060" },
    { "NVIDIA GeForce RTX 4060 Ti 8GB", "PCIe 4.0", 46990, "Онлайн-Трейд", "GDDR6", 160, "", 9.0, "https://www.onlinetrade.ru/search/?query=NVIDIA+GeForce+RTX+4060+Ti+8GB" },
    { "NVIDIA GeForce RTX 4070", "PCIe 4.0", 65990, "Ситилинк", "GDDR6X", 200, "", 9.4, "https://www.citilink.ru/search/?text=NVIDIA+GeForce+RTX+4070" },
    { "NVIDIA GeForce RTX 4070 Super", "PCIe 4.0", 75990, "Регард", "GDDR6X", 220, "", 9.2, "https://www.regard.ru/search/?query=NVIDIA+GeForce+RTX+4070+Super" },
    { "AMD Radeon RX 7600", "PCIe 4.0", 32990, "DNS", "GDDR6", 165, "", 9.1, "https://www.dns-shop.ru/search/?q=AMD+Radeon+RX+7600" },
    { "AMD Radeon RX 7800 XT", "PCIe 4.0", 61990, "Регард", "GDDR6", 263, "", 9.3, "https://www.regard.ru/search/?query=AMD+Radeon+RX+7800+XT" },
    { "AMD Radeon RX 7900 GRE", "PCIe 4.0", 72990, "Онлайн-Трейд", "GDDR6", 260, "", 9.0, "https://www.onlinetrade.ru/search/?query=AMD+Radeon+RX+7900+GRE" }
};

vector<Component> motherboards =
{
    { "MSI B550M", "AM4", 10490, "DNS", "DDR4", 0, "mATX", 9.0, "https://www.dns-shop.ru/search/?q=MSI+B550M" },
    { "ASUS Prime B550M-K", "AM4", 11490, "Ситилинк", "DDR4", 0, "mATX", 8.8, "https://www.citilink.ru/search/?text=ASUS+Prime+B550M-K" },
    { "Gigabyte B550M DS3H", "AM4", 12490, "Онлайн-Трейд", "DDR4", 0, "mATX", 9.1, "https://www.onlinetrade.ru/search/?query=Gigabyte+B550M+DS3H" },
    { "ASUS B650", "AM5", 18990, "DNS", "DDR5", 0, "ATX", 9.0, "https://www.dns-shop.ru/search/?q=ASUS+B650" },
    { "MSI PRO B650M-A", "AM5", 19990, "Регард", "DDR5", 0, "mATX", 8.7, "https://www.regard.ru/search/?query=MSI+PRO+B650M-A" },
    { "Gigabyte B650 Gaming X", "AM5", 22990, "Онлайн-Трейд", "DDR5", 0, "ATX", 8.9, "https://www.onlinetrade.ru/search/?query=Gigabyte+B650+Gaming+X" },
    { "MSI B760M", "LGA1700", 15990, "Ситилинк", "DDR4", 0, "mATX", 8.8, "https://www.citilink.ru/search/?text=MSI+B760M" },
    { "MSI PRO B760M-A WIFI DDR5", "LGA1700", 17990, "DNS", "DDR5", 0, "mATX", 8.6, "https://www.dns-shop.ru/search/?q=MSI+PRO+B760M-A+WIFI+DDR5" },
    { "Gigabyte B760 Gaming X", "LGA1700", 21990, "Регард", "DDR5", 0, "ATX", 9.1, "https://www.regard.ru/search/?query=Gigabyte+B760+Gaming+X" }
};

vector<Component> rams = {
    { "Kingston Fury Beast 8GB DDR4", "DDR4", 3490, "DNS", "DDR4", 0, "", 9.3, "https://www.dns-shop.ru/search/?q=Kingston+Fury+Beast+8GB+DDR4", 8 },
    { "Kingston Fury 16GB DDR4", "DDR4", 6490, "Ситилинк", "DDR4", 0, "", 9.5, "https://www.citilink.ru/search/?text=Kingston+Fury+16GB+DDR4", 16 },
    { "Kingston Fury 32GB DDR4", "DDR4", 11990, "DNS", "DDR4", 0, "", 9.4, "https://www.dns-shop.ru/search/?q=Kingston+Fury+32GB+DDR4", 32 },
    { "Corsair Vengeance LPX 16GB DDR4", "DDR4", 6990, "Онлайн-Трейд", "DDR4", 0, "", 9.1, "https://www.onlinetrade.ru/search/?query=Corsair+Vengeance+LPX+16GB+DDR4", 16 },
    { "G.Skill Ripjaws V 32GB DDR4", "DDR4", 12490, "Регард", "DDR4", 0, "", 9.2, "https://www.regard.ru/search/?query=G.Skill+Ripjaws+V+32GB+DDR4", 32 },
    { "Kingston Fury 16GB DDR5", "DDR5", 8490, "DNS", "DDR5", 0, "", 9.2, "https://www.dns-shop.ru/search/?q=Kingston+Fury+16GB+DDR5", 16 },
    { "Kingston Fury 32GB DDR5", "DDR5", 15990, "Ситилинк", "DDR5", 0, "", 9.4, "https://www.citilink.ru/search/?text=Kingston+Fury+32GB+DDR5", 32 },
    { "Corsair Vengeance 32GB DDR5", "DDR5", 16490, "Онлайн-Трейд", "DDR5", 0, "", 9.0, "https://www.onlinetrade.ru/search/?query=Corsair+Vengeance+32GB+DDR5", 32 },
    { "G.Skill Trident Z5 32GB DDR5", "DDR5", 18990, "Регард", "DDR5", 0, "", 9.3, "https://www.regard.ru/search/?query=G.Skill+Trident+Z5+32GB+DDR5", 32 }
};

vector<Component> storages =
{
    { "Kingston SSD 500GB", "M.2", 4490, "DNS", "", 5, "M.2", 8.9, "https://www.dns-shop.ru/search/?q=Kingston+SSD+500GB" },
    { "Samsung SSD 1TB", "M.2", 8990, "Ситилинк", "", 5, "M.2", 9.4, "https://www.citilink.ru/search/?text=Samsung+SSD+1TB" },
    { "WD HDD 2TB", "SATA", 6490, "DNS", "", 8, "3.5\"", 8.5, "https://www.dns-shop.ru/search/?q=WD+HDD+2TB" },
    { "Crucial BX500 1TB", "SATA", 7490, "Онлайн-Трейд", "", 5, "2.5\"", 8.8, "https://www.onlinetrade.ru/search/?query=Crucial+BX500+1TB" },
    { "Kingston NV2 1TB", "M.2", 7990, "Регард", "", 5, "M.2", 8.7, "https://www.regard.ru/search/?query=Kingston+NV2+1TB" },
    { "Samsung 980 1TB", "M.2", 10490, "DNS", "", 5, "M.2", 9.2, "https://www.dns-shop.ru/search/?q=Samsung+980+1TB" },
    { "WD Blue SN580 1TB", "M.2", 9490, "Онлайн-Трейд", "", 5, "M.2", 9.1, "https://www.onlinetrade.ru/search/?query=WD+Blue+SN580+1TB" },
    { "Seagate Barracuda 2TB", "SATA", 6990, "Ситилинк", "", 8, "3.5\"", 8.4, "https://www.citilink.ru/search/?text=Seagate+Barracuda+2TB" },
    { "ADATA Legend 800 1TB", "M.2", 8490, "Регард", "", 5, "M.2", 8.8, "https://www.regard.ru/search/?query=ADATA+Legend+800+1TB" }
};

vector<Component> psus = {
    { "DeepCool PF450 450W", "ATX", 3990, "DNS", "", 450, "ATX", 8.6, "https://www.dns-shop.ru/search/?q=DeepCool+PF450+450W" },
    { "DeepCool PF500 500W", "ATX", 4490, "DNS", "", 500, "ATX", 8.8, "https://www.dns-shop.ru/search/?q=DeepCool+PF500+500W" },
    { "DeepCool 600W", "ATX", 6490, "Ситилинк", "", 600, "ATX", 9.0, "https://www.citilink.ru/search/?text=DeepCool+600W" },
    { "DeepCool 750W", "ATX", 9490, "DNS", "", 750, "ATX", 9.2, "https://www.dns-shop.ru/search/?q=DeepCool+750W" },
    { "Corsair CV650 650W", "ATX", 7990, "Онлайн-Трейд", "", 650, "ATX", 8.9, "https://www.onlinetrade.ru/search/?query=Corsair+CV650+650W" },
    { "Cougar VTE X2 600W", "ATX", 6190, "Регард", "", 600, "ATX", 8.5, "https://www.regard.ru/search/?query=Cougar+VTE+X2+600W" },
    { "Corsair 850W", "ATX", 13490, "Ситилинк", "", 850, "ATX", 9.1, "https://www.citilink.ru/search/?text=Corsair+850W" },
    { "be quiet! System Power 10 750W", "ATX", 11490, "Онлайн-Трейд", "", 750, "ATX", 9.3, "https://www.onlinetrade.ru/search/?query=be+quiet!+System+Power+10+750W" },
    { "MSI MAG A850GL 850W", "ATX", 12990, "Регард", "", 850, "ATX", 9.0, "https://www.regard.ru/search/?query=MSI+MAG+A850GL+850W" },
    { "DeepCool PX1000G 1000W", "ATX", 17490, "DNS", "", 1000, "ATX", 9.4, "https://www.dns-shop.ru/search/?q=DeepCool+PX1000G+1000W" }
};

vector<Component> cases = {
    { "AeroCool CS-106", "mATX", 2990, "Регард", "", 0, "mATX", 8.3, "https://www.regard.ru/search/?query=AeroCool+CS-106" },
    { "Ardor Gaming Rare M2", "mATX", 3490, "DNS", "", 0, "mATX", 8.6, "https://www.dns-shop.ru/search/?q=Ardor+Gaming+Rare+M2" },
    { "Zalman i3 Neo", "ATX", 3990, "DNS", "", 0, "ATX", 8.8, "https://www.dns-shop.ru/search/?q=Zalman+i3+Neo" },
    { "Thermaltake Versa H18", "mATX", 4190, "Онлайн-Трейд", "", 0, "mATX", 8.7, "https://www.onlinetrade.ru/search/?query=Thermaltake+Versa+H18" },
    { "Cougar MX330", "ATX", 4590, "Онлайн-Трейд", "", 0, "ATX", 8.9, "https://www.onlinetrade.ru/search/?query=Cougar+MX330" },
    { "DeepCool CH510", "ATX", 6290, "Ситилинк", "", 0, "ATX", 9.0, "https://www.citilink.ru/search/?text=DeepCool+CH510" },
    { "Cooler Master MasterBox MB511", "ATX", 6990, "Ситилинк", "", 0, "ATX", 9.2, "https://www.citilink.ru/search/?text=Cooler+Master+MasterBox+MB511" },
    { "be quiet! Pure Base 500", "ATX", 7990, "DNS", "", 0, "ATX", 9.1, "https://www.dns-shop.ru/search/?q=be+quiet!+Pure+Base+500" },
    { "Lian Li Lancool 216", "ATX", 9990, "Регард", "", 0, "ATX", 9.4, "https://www.regard.ru/search/?query=Lian+Li+Lancool+216" }
};

const std::vector<CatalogInfo>& getCatalogs()
{
    static const std::vector<CatalogInfo> catalogs = {
        { "cpu", "Процессоры", "Процессоры", &cpus },
        { "gpu", "Видеокарты", "Видеокарты", &gpus },
        { "motherboard", "Материнские платы", "Платы", &motherboards },
        { "ram", "Оперативная память", "ОЗУ", &rams },
        { "storage", "Накопители", "Накопители", &storages },
        { "psu", "Блоки питания", "БП", &psus },
        { "case", "Корпуса", "Корпуса", &cases },
    };

    return catalogs;
}

void sortComponentsByPrice(vector<Component>& catalog)
{
    int n = (int)catalog.size();

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (catalog[j].price > catalog[j + 1].price)
            {
                Component temp = catalog[j];
                catalog[j] = catalog[j + 1];
                catalog[j + 1] = temp;
            }
        }
    }
}

vector<Component> sortedByPrice(const vector<Component>& catalog)
{
    vector<Component> copy = catalog;
    sortComponentsByPrice(copy);
    return copy;
}

string ratingText(double rating)
{
    int roundedRating = (int)(rating * 10 + 0.5);
    return to_string(roundedRating / 10) + "." + to_string(roundedRating % 10) + "/10";
}

string formatRub(int price)
{
    if (price < 0)
    {
        return "цена неизвестна";
    }

    string digits = to_string(price);
    string result;

    for (int i = 0; i < (int)digits.size(); i++)
    {
        if (i > 0 && ((int)digits.size() - i) % 3 == 0)
        {
            result = result + " ";
        }

        result = result + digits[i];
    }

    return result + " руб.";
}

string getComponentSpecs(const Component& component, const string& category)
{
    if (category == "cpu")
    {
        return "Сокет: " + component.socket + " | TDP: " + to_string(component.power) + " Вт";
    }

    if (category == "gpu")
    {
        return "Интерфейс: " + component.socket + " | Потребление: " + to_string(component.power) + " Вт";
    }

    if (category == "motherboard")
    {
        return "Сокет: " + component.socket + " | Память: " + component.memoryType + " | Форм-фактор: " + component.formFactor;
    }

    if (category == "ram")
    {
        return "Тип: " + component.memoryType + " | Объём: " + to_string(component.memoryGB) + " ГБ";
    }

    if (category == "storage")
    {
        return "Интерфейс: " + component.socket + " | Форм-фактор: " + component.formFactor;
    }

    if (category == "psu")
    {
        return "Мощность: " + to_string(component.power) + " Вт | Форм-фактор: " + component.formFactor;
    }

    if (category == "case")
    {
        return "Форм-фактор: " + component.formFactor;
    }

    return "";
}

bool caseFits(const Component& pcCase, const Component& motherboard)
{
    if (motherboard.formFactor == "ATX")
    {
        return pcCase.formFactor == "ATX";
    }

    if (motherboard.formFactor == "mATX")
    {
        if (pcCase.formFactor == "ATX" || pcCase.formFactor == "mATX")
        {
            return true;
        }
    }

    return false;
}

bool isComponentEmpty(const Component& component)
{
    return component.name.empty();
}

int getRequiredPower(const PCBuild& build)
{
    return build.cpu.power + build.gpu.power + POWER_RESERVE;
}

int getBuildTotal(const PCBuild& build)
{
    int total = 0;
    const Component* parts[7] = { &build.cpu, &build.gpu, &build.motherboard, &build.ram, &build.storage, &build.psu, &build.pcCase };

    for (int i = 0; i < 7; i++)
    {
        if (!isComponentEmpty(*parts[i]))
        {
            total = total + parts[i]->price;
        }
    }

    return total;
}

bool getCompatibilityReport(const PCBuild& build, vector<string>& lines)
{
    bool allCompatible = true;
    bool hasCpu = !isComponentEmpty(build.cpu);
    bool hasGpu = !isComponentEmpty(build.gpu);
    bool hasMotherboard = !isComponentEmpty(build.motherboard);
    bool hasRam = !isComponentEmpty(build.ram);
    bool hasPsu = !isComponentEmpty(build.psu);
    bool hasCase = !isComponentEmpty(build.pcCase);

    if (hasCpu)
    {
        lines.push_back("Процессор: " + build.cpu.name + " (сокет " + build.cpu.socket + ", TDP " + to_string(build.cpu.power) + " Вт)");
    }
    else
    {
        lines.push_back("Процессор не выбран.");
        allCompatible = false;
    }

    if (hasMotherboard)
    {
        lines.push_back("Материнская плата: " + build.motherboard.name + " (сокет " + build.motherboard.socket + ", память " + build.motherboard.memoryType + ", форм-фактор " + build.motherboard.formFactor + ")");
    }
    else
    {
        lines.push_back("Материнская плата не выбрана.");
        allCompatible = false;
    }

    if (hasCpu && hasMotherboard)
    {
        if (build.cpu.socket == build.motherboard.socket)
        {
            lines.push_back("Процессор и материнская плата: совместимы (сокет " + build.cpu.socket + ").");
        }
        else
        {
            lines.push_back("Процессор и материнская плата: НЕ совместимы (у процессора " + build.cpu.socket + ", у платы " + build.motherboard.socket + ").");
            allCompatible = false;
        }
    }

    if (hasRam)
    {
        lines.push_back("Оперативная память: " + build.ram.name + " (тип " + build.ram.memoryType + ")");
    }
    else
    {
        lines.push_back("Оперативная память не выбрана.");
        allCompatible = false;
    }

    if (hasRam && hasMotherboard)
    {
        if (build.ram.memoryType == build.motherboard.memoryType)
        {
            lines.push_back("Оперативная память: совместима (тип памяти " + build.ram.memoryType + ").");
        }
        else
        {
            lines.push_back("Оперативная память: НЕ совместима (у памяти " + build.ram.memoryType + ", плата поддерживает " + build.motherboard.memoryType + ").");
            allCompatible = false;
        }
    }

    if (hasGpu)
    {
        lines.push_back("Видеокарта: " + build.gpu.name + " (интерфейс " + build.gpu.socket + ", энергопотребление ~" + to_string(build.gpu.power) + " Вт)");
    }
    else
    {
        lines.push_back("Видеокарта не выбрана.");
        allCompatible = false;
    }

    int requiredPower = getRequiredPower(build);

    if (hasCpu && hasGpu)
    {
        lines.push_back("Расчёт мощности: " + to_string(build.cpu.power) + " Вт (процессор) + " + to_string(build.gpu.power) + " Вт (видеокарта) + " + to_string(POWER_RESERVE) + " Вт = " + to_string(requiredPower) + " Вт.");

        if (hasPsu)
        {
            if (build.psu.power >= requiredPower)
            {
                int powerReserve = build.psu.power - requiredPower;
                lines.push_back("Блок питания: " + build.psu.name + " — " + to_string(build.psu.power) + " Вт (требуется " + to_string(requiredPower) + " Вт, запас " + to_string(powerReserve) + " Вт).");
            }
            else
            {
                int missingPower = requiredPower - build.psu.power;
                lines.push_back("Блок питания: " + build.psu.name + " — " + to_string(build.psu.power) + " Вт (требуется " + to_string(requiredPower) + " Вт, не хватает " + to_string(missingPower) + " Вт).");
                lines.push_back("ВНИМАНИЕ: мощности блока питания недостаточно!");
                allCompatible = false;
            }
        }
    }
    else if (hasPsu)
    {
        lines.push_back("Блок питания: " + build.psu.name + " — " + to_string(build.psu.power) + " Вт.");
    }

    if (!hasPsu)
    {
        lines.push_back("Блок питания не выбран (требуется не менее " + to_string(requiredPower) + " Вт).");
        allCompatible = false;
    }

    if (hasCase)
    {
        if (!hasMotherboard)
        {
            lines.push_back("Корпус: " + build.pcCase.name + " (форм-фактор " + build.pcCase.formFactor + "). Совместимость с платой не проверена — плата не выбрана.");
        }
        else if (caseFits(build.pcCase, build.motherboard))
        {
            lines.push_back("Корпус: " + build.pcCase.name + " (форм-фактор " + build.pcCase.formFactor + ") — подходит.");
        }
        else
        {
            lines.push_back("Корпус: " + build.pcCase.name + " (форм-фактор " + build.pcCase.formFactor + ") — НЕ подходит по форм-фактору.");
            allCompatible = false;
        }
    }
    else
    {
        lines.push_back("Корпус не выбран.");
        allCompatible = false;
    }

    if (hasMotherboard)
    {
        if (build.motherboard.formFactor == "ATX")
        {
            lines.push_back("Плата имеет форм-фактор ATX, для неё нужен корпус ATX.");
        }
        else
        {
            lines.push_back("Плата имеет форм-фактор " + build.motherboard.formFactor + ", для неё подойдёт корпус mATX или ATX.");
        }
    }

    int totalPrice = 0;
    double ratingSum = 0.0;
    int selectedParts = 0;
    int ratedParts = 0;
    bool unknownPrices = false;

    for (int slot = 0; slot < 7; slot++)
    {
        const Component* c = GetBuildSlot(build, slot);

        if (c == nullptr || isComponentEmpty(*c))
        {
            continue;
        }

        selectedParts++;

        if (c->price >= 0)
        {
            totalPrice = totalPrice + c->price;
        }
        else
        {
            unknownPrices = true;
        }

        if (c->rating > 0.0)
        {
            ratingSum = ratingSum + c->rating;
            ratedParts++;
        }
    }

    std::string totalLine = "Общая стоимость сборки: " + to_string(totalPrice) + " руб.";

    if (unknownPrices)
    {
        totalLine = totalLine + " (цена части деталей неизвестна)";
    }

    lines.push_back(totalLine);

    if (ratedParts > 0)
    {
        double averageRating = ratingSum / ratedParts;
        lines.push_back("Средняя оценка комплектующих: " + ratingText(averageRating) + ".");
    }
    else
    {
        lines.push_back("Средняя оценка комплектующих: нет данных.");
    }

    if (allCompatible && selectedParts == 7)
    {
        lines.push_back("Итог: сборка полностью совместима и сбалансирована.");
    }
    else if (selectedParts < 7)
    {
        lines.push_back("Итог: сборка неполная — выберите все 7 комплектующих и проверьте совместимость.");
    }
    else
    {
        lines.push_back("Итог: обнаружены проблемы совместимости, сборку нужно доработать.");
    }

    return allCompatible && selectedParts == 7;
}

string getCurrentDateTime()
{
    time_t now = time(0);

    if (now == -1)
    {
        return "01.01.1970 00:00";
    }

    tm localTime = {};

    if (localtime_s(&localTime, &now) != 0)
    {
        return "01.01.1970 00:00";
    }

    char buffer[32] = {};

    if (strftime(buffer, sizeof(buffer), "%d.%m.%Y %H:%M", &localTime) == 0)
    {
        return "01.01.1970 00:00";
    }

    return string(buffer);
}

static filesystem::path getSaveFilePathInternal()
{
    wchar_t path[MAX_PATH] = {};
    DWORD length = GetModuleFileNameW(nullptr, path, MAX_PATH);

    if (length == 0 || length >= MAX_PATH)
    {
        return filesystem::path(L"buildmate_save.txt");
    }

    filesystem::path exePath(wstring(path, length));
    return exePath.parent_path() / L"buildmate_save.txt";
}

static string wideToUtf8(const wstring& text)
{
    if (text.empty())
    {
        return "";
    }

    int size = WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(), nullptr, 0, nullptr, nullptr);

    if (size <= 0)
    {
        return "";
    }

    string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(), result.data(), size, nullptr, nullptr);
    return result;
}

string getSaveFilePath()
{
    return wideToUtf8(getSaveFilePathInternal().wstring());
}

string saveBuild(const PCBuild& build)
{
    SavedBuild saved;
    saved.dateTime = getCurrentDateTime();
    saved.build = build;

    filesystem::path savePath = getSaveFilePathInternal();
    bool needsLeadingBreak = false;

    {
        ifstream existing(savePath, ios::binary | ios::ate);

        if (existing.is_open() && existing.tellg() > 0)
        {
            existing.seekg(-1, ios::end);
            char last = 0;

            if (existing.get(last) && last != '\n')
            {
                needsLeadingBreak = true;
            }
        }
    }

    ofstream file(savePath, ios::app | ios::binary);

    if (!file.is_open())
    {
        return "Не удалось сохранить сборку.";
    }

    if (needsLeadingBreak)
    {
        file << "\r\n";
    }

    file << saved.dateTime << "|";
    file << saved.build.cpu.name << "|";
    file << saved.build.gpu.name << "|";
    file << saved.build.motherboard.name << "|";
    file << saved.build.ram.name << "|";
    file << saved.build.storage.name << "|";
    file << saved.build.psu.name << "|";

    if (saved.build.pcCase.name != "")
    {
        file << saved.build.pcCase.name << "|";
    }

    file << "\r\n";

    if (!file)
    {
        file.close();
        return "Ошибка записи в файл.";
    }

    file.close();

    if (!file)
    {
        return "Ошибка при закрытии файла.";
    }

    return "Сборка сохранена в " + getSaveFilePath();
}

Component findComponentByName(const vector<Component>& catalog, const string& name)
{
    for (int i = 0; i < (int)catalog.size(); i++)
    {
        if (catalog[i].name == name)
        {
            return catalog[i];
        }
    }

    Component unknown;
    unknown.name = name;
    unknown.price = -1;
    unknown.rating = 0.0;
    return unknown;
}

SavedBuildsLoadResult loadSavedBuilds()
{
    SavedBuildsLoadResult result;
    filesystem::path savePath = getSaveFilePathInternal();

    DWORD attributes = GetFileAttributesW(savePath.c_str());
    result.fileExists = (attributes != INVALID_FILE_ATTRIBUTES);

    ifstream file(savePath);

    if (!file.is_open())
    {
        result.openFailed = result.fileExists;
        return result;
    }

    vector<string> lines;
    string line;

    while (getline(file, line))
    {
        if (!line.empty() && line[line.size() - 1] == '\r')
        {
            line.erase(line.size() - 1);
        }

        lines.push_back(line);
    }

    file.close();

    vector<SavedBuild>& builds = result.builds;
    int index = 0;
    int skipped = 0;

    while (index < (int)lines.size())
    {
        SavedBuild saved = {};
        string currentLine = lines[index];
        int buildsBefore = (int)builds.size();

        if (lines[index].find("DATE: ") == 0)
        {
            string oldDate = lines[index].substr(6);

            if (oldDate.size() >= 16 && oldDate[4] == '-' && oldDate[7] == '-')
            {
                saved.dateTime = oldDate.substr(8, 2) + "." + oldDate.substr(5, 2) + "." + oldDate.substr(0, 4) + " " + oldDate.substr(11, 5);
            }
            else
            {
                saved.dateTime = oldDate;
            }

            index++;

            vector<string> names;

            while (index < (int)lines.size() && lines[index] != "---" && names.size() < 6)
            {
                if (lines[index] != "")
                {
                    names.push_back(lines[index]);
                }

                index++;
            }

            if (names.size() == 6 && saved.dateTime != "")
            {
                saved.build.cpu = findComponentByName(cpus, names[0]);
                saved.build.gpu = findComponentByName(gpus, names[1]);
                saved.build.motherboard = findComponentByName(motherboards, names[2]);
                saved.build.ram = findComponentByName(rams, names[3]);
                saved.build.storage = findComponentByName(storages, names[4]);
                saved.build.psu = findComponentByName(psus, names[5]);

                builds.push_back(saved);
            }
        }
        else if (lines[index].find('|') != string::npos)
        {
            vector<string> parts;
            string part;
            stringstream ss(lines[index]);

            while (getline(ss, part, '|'))
            {
                parts.push_back(part);
            }

            if (parts.size() >= 7 && parts[0].size() == 16 &&
                parts[0][2] == '.' && parts[0][5] == '.' &&
                parts[0][10] == ' ' && parts[0][13] == ':')
            {
                saved.dateTime = parts[0];
                saved.build.cpu = findComponentByName(cpus, parts[1]);
                saved.build.gpu = findComponentByName(gpus, parts[2]);
                saved.build.motherboard = findComponentByName(motherboards, parts[3]);
                saved.build.ram = findComponentByName(rams, parts[4]);
                saved.build.storage = findComponentByName(storages, parts[5]);
                saved.build.psu = findComponentByName(psus, parts[6]);

                if (parts.size() >= 8 && parts[7] != "")
                {
                    saved.build.pcCase = findComponentByName(cases, parts[7]);
                }

                builds.push_back(saved);
            }

            index++;
        }
        else
        {
            index++;
        }

        if ((int)builds.size() == buildsBefore && currentLine != "" && currentLine != "---")
        {
            skipped++;
        }
    }

    for (int i = 0; i < (int)builds.size() / 2; i++)
    {
        SavedBuild temp = builds[i];
        builds[i] = builds[builds.size() - 1 - i];
        builds[builds.size() - 1 - i] = temp;
    }

    result.skipped = skipped;
    return result;
}

vector<string> getShopNames()
{
    vector<string> shopNames;
    const vector<Component>* catalogs[7] = { &cpus, &gpus, &motherboards, &rams, &storages, &psus, &cases };

    for (int c = 0; c < 7; c++)
    {
        for (int i = 0; i < (int)catalogs[c]->size(); i++)
        {
            const string& store = (*catalogs[c])[i].store;
            bool exists = false;

            for (int j = 0; j < (int)shopNames.size(); j++)
            {
                if (shopNames[j] == store)
                {
                    exists = true;
                    break;
                }
            }

            if (!exists && !store.empty())
            {
                shopNames.push_back(store);
            }
        }
    }

    return shopNames;
}

bool openUrl(const string& url)
{
    if (url.empty())
    {
        return false;
    }

    HINSTANCE result = ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    return (INT_PTR)result > 32;
}

static Component makeSearchResult()
{
    Component result;
    result.price = -1;
    return result;
}

static Component cheapestPsuForPower(int requiredPower)
{
    Component result = makeSearchResult();

    for (int i = 0; i < (int)psus.size(); i++)
    {
        if (psus[i].power >= requiredPower)
        {
            if (result.price < 0 || psus[i].price < result.price)
            {
                result = psus[i];
            }
        }
    }

    return result;
}

static Component cheapestRamForType(const string& memoryType)
{
    Component result = makeSearchResult();

    for (int i = 0; i < (int)rams.size(); i++)
    {
        if (rams[i].memoryType == memoryType)
        {
            if (result.price < 0 || rams[i].price < result.price)
            {
                result = rams[i];
            }
        }
    }

    return result;
}

static Component cheapestRamForTypeAtLeast(const string& memoryType, int minGB)
{
    Component result = makeSearchResult();

    for (int i = 0; i < (int)rams.size(); i++)
    {
        if (rams[i].memoryType != memoryType || rams[i].memoryGB < minGB)
        {
            continue;
        }

        if (result.price < 0 || rams[i].price < result.price)
        {
            result = rams[i];
        }
    }

    if (result.price < 0)
    {
        result = cheapestRamForType(memoryType);
    }

    return result;
}

static Component cheapestStorage()
{
    Component result = makeSearchResult();

    for (int i = 0; i < (int)storages.size(); i++)
    {
        if (result.price < 0 || storages[i].price < result.price)
        {
            result = storages[i];
        }
    }

    return result;
}

static Component cheapestWorkStorage()
{
    Component result = makeSearchResult();

    for (int i = 0; i < (int)storages.size(); i++)
    {
        if (storages[i].socket != "M.2" || storages[i].price < 7000)
        {
            continue;
        }

        if (result.price < 0 || storages[i].price < result.price)
        {
            result = storages[i];
        }
    }

    if (result.price < 0)
    {
        result = cheapestStorage();
    }

    return result;
}

static Component cheapestCaseFor(const Component& motherboard)
{
    Component result = makeSearchResult();

    for (int i = 0; i < (int)cases.size(); i++)
    {
        if (caseFits(cases[i], motherboard))
        {
            if (result.price < 0 || cases[i].price < result.price)
            {
                result = cases[i];
            }
        }
    }

    return result;
}

static int findMinimumBudget(PCBuild& minBuild, Component& minCase)
{
    int minTotal = -1;

    for (int c = 0; c < (int)cpus.size(); c++)
    {
        for (int m = 0; m < (int)motherboards.size(); m++)
        {
            if (cpus[c].socket != motherboards[m].socket)
            {
                continue;
            }

            Component ram = cheapestRamForType(motherboards[m].memoryType);
            Component storage = cheapestStorage();
            Component pcCase = cheapestCaseFor(motherboards[m]);

            if (ram.price < 0 || storage.price < 0 || pcCase.price < 0)
            {
                continue;
            }

            for (int g = 0; g < (int)gpus.size(); g++)
            {
                int requiredPower = cpus[c].power + gpus[g].power + POWER_RESERVE;
                Component psu = cheapestPsuForPower(requiredPower);

                if (psu.price < 0)
                {
                    continue;
                }

                int total = cpus[c].price + gpus[g].price + motherboards[m].price
                    + ram.price + storage.price + psu.price + pcCase.price;

                if (minTotal < 0 || total < minTotal)
                {
                    minTotal = total;
                    minBuild.cpu = cpus[c];
                    minBuild.gpu = gpus[g];
                    minBuild.motherboard = motherboards[m];
                    minBuild.ram = ram;
                    minBuild.storage = storage;
                    minBuild.psu = psu;
                    minBuild.pcCase = pcCase;
                    minCase = pcCase;
                }
            }
        }
    }

    return minTotal;
}

static bool tryUpgradeGpu(PCBuild& build, int& remaining, int maxPrice)
{
    int bestIndex = -1;
    int bestExtra = 0;

    for (int i = 0; i < (int)gpus.size(); i++)
    {
        if (gpus[i].price <= build.gpu.price)
        {
            continue;
        }

        if (maxPrice > 0 && gpus[i].price > maxPrice)
        {
            continue;
        }

        int requiredPower = build.cpu.power + gpus[i].power + POWER_RESERVE;
        Component newPsu = cheapestPsuForPower(requiredPower);

        if (newPsu.price < 0)
        {
            continue;
        }

        int extra = gpus[i].price - build.gpu.price;

        if (newPsu.price > build.psu.price)
        {
            extra = extra + (newPsu.price - build.psu.price);
        }

        if (extra > remaining)
        {
            continue;
        }

        if (bestIndex < 0 || gpus[i].price > gpus[bestIndex].price)
        {
            bestIndex = i;
            bestExtra = extra;
        }
    }

    if (bestIndex < 0)
    {
        return false;
    }

    int requiredPower = build.cpu.power + gpus[bestIndex].power + POWER_RESERVE;

    if (requiredPower > build.psu.power)
    {
        build.psu = cheapestPsuForPower(requiredPower);
    }

    build.gpu = gpus[bestIndex];
    remaining = remaining - bestExtra;
    return true;
}

static bool tryUpgradeCpu(PCBuild& build, int& remaining, int maxPrice)
{
    int bestIndex = -1;
    int bestExtra = 0;

    for (int i = 0; i < (int)cpus.size(); i++)
    {
        if (cpus[i].socket != build.motherboard.socket)
        {
            continue;
        }

        if (cpus[i].price <= build.cpu.price)
        {
            continue;
        }

        if (maxPrice > 0 && cpus[i].price > maxPrice)
        {
            continue;
        }

        int requiredPower = cpus[i].power + build.gpu.power + POWER_RESERVE;
        Component newPsu = cheapestPsuForPower(requiredPower);

        if (newPsu.price < 0)
        {
            continue;
        }

        int extra = cpus[i].price - build.cpu.price;

        if (newPsu.price > build.psu.price)
        {
            extra = extra + (newPsu.price - build.psu.price);
        }

        if (extra > remaining)
        {
            continue;
        }

        if (bestIndex < 0 || cpus[i].price > cpus[bestIndex].price)
        {
            bestIndex = i;
            bestExtra = extra;
        }
    }

    if (bestIndex < 0)
    {
        return false;
    }

    int requiredPower = cpus[bestIndex].power + build.gpu.power + POWER_RESERVE;

    if (requiredPower > build.psu.power)
    {
        build.psu = cheapestPsuForPower(requiredPower);
    }

    build.cpu = cpus[bestIndex];
    remaining = remaining - bestExtra;
    return true;
}

static bool tryUpgradeRam(PCBuild& build, int& remaining, int maxPrice)
{
    int bestIndex = -1;
    int bestExtra = 0;

    for (int i = 0; i < (int)rams.size(); i++)
    {
        if (rams[i].memoryType != build.motherboard.memoryType)
        {
            continue;
        }

        if (rams[i].price <= build.ram.price)
        {
            continue;
        }

        if (maxPrice > 0 && rams[i].price > maxPrice)
        {
            continue;
        }

        int extra = rams[i].price - build.ram.price;

        if (extra > remaining)
        {
            continue;
        }

        bool better = false;

        if (bestIndex < 0)
        {
            better = true;
        }
        else if (rams[i].memoryGB > rams[bestIndex].memoryGB)
        {
            better = true;
        }
        else if (rams[i].memoryGB == rams[bestIndex].memoryGB && rams[i].rating > rams[bestIndex].rating)
        {
            better = true;
        }

        if (better)
        {
            bestIndex = i;
            bestExtra = extra;
        }
    }

    if (bestIndex < 0)
    {
        return false;
    }

    build.ram = rams[bestIndex];
    remaining = remaining - bestExtra;
    return true;
}

static bool tryUpgradeStorage(PCBuild& build, int& remaining, int maxPrice, bool preferM2)
{
    int bestIndex = -1;
    int bestExtra = 0;

    for (int pass = 0; pass < 2; pass++)
    {
        if (pass == 1 && !preferM2)
        {
            break;
        }

        for (int i = 0; i < (int)storages.size(); i++)
        {
            if (preferM2 && pass == 0 && storages[i].socket != "M.2")
            {
                continue;
            }

            if (storages[i].price <= build.storage.price)
            {
                continue;
            }

            if (maxPrice > 0 && storages[i].price > maxPrice)
            {
                continue;
            }

            int extra = storages[i].price - build.storage.price;

            if (extra > remaining)
            {
                continue;
            }

            if (bestIndex < 0 || storages[i].rating > storages[bestIndex].rating)
            {
                bestIndex = i;
                bestExtra = extra;
            }
        }

        if (bestIndex >= 0)
        {
            break;
        }
    }

    if (bestIndex < 0)
    {
        return false;
    }

    build.storage = storages[bestIndex];
    remaining = remaining - bestExtra;
    return true;
}

static bool tryUpgradeCase(PCBuild& build, int& remaining, int maxPrice)
{
    int bestIndex = -1;
    int bestExtra = 0;

    for (int i = 0; i < (int)cases.size(); i++)
    {
        if (!caseFits(cases[i], build.motherboard))
        {
            continue;
        }

        if (cases[i].price <= build.pcCase.price)
        {
            continue;
        }

        if (maxPrice > 0 && cases[i].price > maxPrice)
        {
            continue;
        }

        int extra = cases[i].price - build.pcCase.price;

        if (extra > remaining)
        {
            continue;
        }

        bool better = false;

        if (bestIndex < 0)
        {
            better = true;
        }
        else if (cases[i].rating > cases[bestIndex].rating)
        {
            better = true;
        }
        else if (cases[i].rating == cases[bestIndex].rating && cases[i].price > cases[bestIndex].price)
        {
            better = true;
        }

        if (better)
        {
            bestIndex = i;
            bestExtra = extra;
        }
    }

    if (bestIndex < 0)
    {
        return false;
    }

    build.pcCase = cases[bestIndex];
    remaining = remaining - bestExtra;
    return true;
}

AutoBuildResult autoBuildByBudget(int goal, int budget)
{
    AutoBuildResult result;
    result.goal = goal;
    result.budget = budget;

    if (goal != 1 && goal != 2)
    {
        result.error = "Цель сборки не выбрана.";
        return result;
    }

    bool forGames = (goal == 1);

    if (budget <= 0)
    {
        result.error = "Бюджет должен быть больше нуля.";
        return result;
    }

    if (cpus.size() == 0 || gpus.size() == 0 || storages.size() == 0)
    {
        result.error = "В каталоге не хватает деталей для подбора.";
        return result;
    }

    PCBuild minBuild = {};
    Component minCase = {};
    int minBudget = findMinimumBudget(minBuild, minCase);
    result.minBudget = minBudget;

    if (minBudget < 0)
    {
        result.error = "В каталоге нет полностью совместимой сборки.";
        return result;
    }

    if (budget < minBudget)
    {
        result.error = "Бюджета пока недостаточно. Минимальная возможная сборка стоит "
            + to_string(minBudget) + " руб. Попробуйте бюджет от " + to_string(minBudget) + " руб.";
        return result;
    }

    PCBuild build = minBuild;
    int bestScore = -1;
    int cpuCap = budget / 100 * 25;
    int gpuCap = budget / 100 * 50;

    if (!forGames)
    {
        cpuCap = budget / 100 * 30;
        gpuCap = budget / 100 * 20;
    }

    for (int pass = 0; pass < 3; pass++)
    {
        int minRam = 16;

        if (pass == 2)
        {
            minRam = 0;
        }

        for (int c = 0; c < (int)cpus.size(); c++)
        {
            if (pass == 0 && cpus[c].price > cpuCap)
            {
                continue;
            }

            for (int m = 0; m < (int)motherboards.size(); m++)
            {
                if (cpus[c].socket != motherboards[m].socket)
                {
                    continue;
                }

                Component ram = cheapestRamForTypeAtLeast(motherboards[m].memoryType, minRam);
                Component storage = cheapestStorage();

                if (!forGames)
                {
                    storage = cheapestWorkStorage();
                }

                Component pcCase = cheapestCaseFor(motherboards[m]);

                if (ram.price < 0 || storage.price < 0 || pcCase.price < 0)
                {
                    continue;
                }

                for (int g = 0; g < (int)gpus.size(); g++)
                {
                    if (pass == 0 && gpus[g].price > gpuCap)
                    {
                        continue;
                    }

                    int requiredPower = cpus[c].power + gpus[g].power + POWER_RESERVE;
                    Component psu = cheapestPsuForPower(requiredPower);

                    if (psu.price < 0)
                    {
                        continue;
                    }

                    int total = cpus[c].price + gpus[g].price + motherboards[m].price
                        + ram.price + storage.price + psu.price + pcCase.price;

                    if (total > budget)
                    {
                        continue;
                    }

                    int score = 0;

                    if (forGames)
                    {
                        score = gpus[g].price * 5 + cpus[c].price * 2;
                    }
                    else
                    {
                        score = cpus[c].price * 5 - gpus[g].price * 2;
                    }

                    score = score + (int)(gpus[g].rating * 100) + (int)(cpus[c].rating * 100)
                        + (int)(motherboards[m].rating * 50) + (int)(pcCase.rating * 50);

                    if (bestScore < 0 || score > bestScore)
                    {
                        bestScore = score;
                        build.cpu = cpus[c];
                        build.gpu = gpus[g];
                        build.motherboard = motherboards[m];
                        build.ram = ram;
                        build.storage = storage;
                        build.psu = psu;
                        build.pcCase = pcCase;
                    }
                }
            }
        }

        if (bestScore >= 0)
        {
            break;
        }
    }

    int total = getBuildTotal(build);
    int remaining = budget - total;

    if (forGames)
    {
        while (tryUpgradeGpu(build, remaining, budget / 100 * 50))
        {
        }

        while (tryUpgradeCpu(build, remaining, budget / 100 * 25))
        {
        }

        while (tryUpgradeRam(build, remaining, 0))
        {
        }

        while (tryUpgradeStorage(build, remaining, 0, false))
        {
        }

        while (tryUpgradeCase(build, remaining, 0))
        {
        }

        while (tryUpgradeGpu(build, remaining, 0))
        {
        }

        while (tryUpgradeCpu(build, remaining, 0))
        {
        }

        while (tryUpgradeRam(build, remaining, 0))
        {
        }

        while (tryUpgradeStorage(build, remaining, 0, false))
        {
        }
    }
    else
    {
        while (tryUpgradeCpu(build, remaining, budget / 100 * 30))
        {
        }

        while (tryUpgradeStorage(build, remaining, budget / 100 * 15, true))
        {
        }

        while (tryUpgradeRam(build, remaining, budget / 100 * 12))
        {
        }

        while (tryUpgradeCase(build, remaining, budget / 100 * 7))
        {
        }

        while (tryUpgradeCpu(build, remaining, 0))
        {
        }

        while (tryUpgradeStorage(build, remaining, 0, true))
        {
        }

        while (tryUpgradeRam(build, remaining, 0))
        {
        }

        while (tryUpgradeCase(build, remaining, 0))
        {
        }
    }

    total = getBuildTotal(build);

    result.success = true;
    result.build = build;
    result.total = total;
    result.remaining = budget - total;
    result.error.clear();
    return result;
}

AppState g_app;
HINSTANCE g_hInst = nullptr;
HWND g_hMain = nullptr;
HWND g_hSidebar = nullptr;
HWND g_hContent = nullptr;
HWND g_hModal = nullptr;

int g_dpi = 96;

namespace Pal
{
    COLORREF Bg = RGB(241, 245, 249);
    COLORREF Sidebar = RGB(255, 255, 255);
    COLORREF Panel = RGB(255, 255, 255);
    COLORREF PanelHover = RGB(248, 250, 252);
    COLORREF Panel2 = RGB(248, 250, 252);
    COLORREF Panel3 = RGB(241, 245, 249);
    COLORREF Input = RGB(255, 255, 255);
    COLORREF Border = RGB(226, 232, 240);
    COLORREF BorderHi = RGB(203, 213, 225);
    COLORREF Text = RGB(15, 23, 42);
    COLORREF TextDim = RGB(71, 85, 105);
    COLORREF Muted = RGB(100, 116, 139);
    COLORREF Accent = RGB(13, 148, 136);
    COLORREF AccentHover = RGB(15, 118, 110);
    COLORREF AccentActive = RGB(17, 94, 89);
    COLORREF AccentLight = RGB(15, 118, 110);
    COLORREF AccentText = RGB(255, 255, 255);
    COLORREF AccentSoft = RGB(204, 251, 241);
    COLORREF Success = RGB(21, 128, 61);
    COLORREF SuccessSoft = RGB(220, 252, 231);
    COLORREF Warning = RGB(185, 28, 28);
    COLORREF WarningSoft = RGB(254, 226, 226);
    COLORREF WarningBorder = RGB(252, 165, 165);
    COLORREF Gold = RGB(161, 98, 7);
    COLORREF GoldSoft = RGB(254, 243, 199);
}

static bool g_darkTheme = false;
static HBRUSH g_brushBg = nullptr;
static HBRUSH g_brushPanel = nullptr;
static HBRUSH g_brushInput = nullptr;
static HBRUSH g_brushPanel2 = nullptr;
static HBRUSH g_brushWarningSoft = nullptr;
static HWND g_hToast = nullptr;

static void ApplyPalette(bool dark)
{
    if (dark)
    {
        Pal::Bg = RGB(23, 27, 34);
        Pal::Sidebar = RGB(29, 34, 43);
        Pal::Panel = RGB(33, 39, 49);
        Pal::PanelHover = RGB(41, 49, 61);
        Pal::Panel2 = RGB(38, 45, 57);
        Pal::Panel3 = RGB(47, 55, 69);
        Pal::Input = RGB(26, 32, 41);
        Pal::Border = RGB(57, 67, 83);
        Pal::BorderHi = RGB(80, 93, 114);
        Pal::Text = RGB(228, 234, 242);
        Pal::TextDim = RGB(187, 197, 211);
        Pal::Muted = RGB(143, 155, 173);
        Pal::Accent = RGB(32, 142, 131);
        Pal::AccentHover = RGB(97, 216, 200);
        Pal::AccentActive = RGB(25, 116, 108);
        Pal::AccentLight = RGB(113, 222, 207);
        Pal::AccentText = RGB(248, 252, 252);
        Pal::AccentSoft = RGB(30, 64, 61);
        Pal::Success = RGB(86, 196, 128);
        Pal::SuccessSoft = RGB(28, 58, 44);
        Pal::Warning = RGB(255, 138, 138);
        Pal::WarningSoft = RGB(68, 36, 41);
        Pal::WarningBorder = RGB(152, 78, 86);
        Pal::Gold = RGB(230, 184, 94);
        Pal::GoldSoft = RGB(62, 52, 32);
        return;
    }

    Pal::Bg = RGB(241, 245, 249);
    Pal::Sidebar = RGB(255, 255, 255);
    Pal::Panel = RGB(255, 255, 255);
    Pal::PanelHover = RGB(248, 250, 252);
    Pal::Panel2 = RGB(248, 250, 252);
    Pal::Panel3 = RGB(241, 245, 249);
    Pal::Input = RGB(255, 255, 255);
    Pal::Border = RGB(226, 232, 240);
    Pal::BorderHi = RGB(203, 213, 225);
    Pal::Text = RGB(15, 23, 42);
    Pal::TextDim = RGB(71, 85, 105);
    Pal::Muted = RGB(100, 116, 139);
    Pal::Accent = RGB(13, 148, 136);
    Pal::AccentHover = RGB(15, 118, 110);
    Pal::AccentActive = RGB(17, 94, 89);
    Pal::AccentLight = RGB(15, 118, 110);
    Pal::AccentText = RGB(255, 255, 255);
    Pal::AccentSoft = RGB(204, 251, 241);
    Pal::Success = RGB(21, 128, 61);
    Pal::SuccessSoft = RGB(220, 252, 231);
    Pal::Warning = RGB(185, 28, 28);
    Pal::WarningSoft = RGB(254, 226, 226);
    Pal::WarningBorder = RGB(252, 165, 165);
    Pal::Gold = RGB(161, 98, 7);
    Pal::GoldSoft = RGB(254, 243, 199);
}

static void RefreshThemeBrushes()
{
    HBRUSH* brushes[5] = { &g_brushBg, &g_brushPanel, &g_brushInput, &g_brushPanel2, &g_brushWarningSoft };

    for (HBRUSH* brush : brushes)
    {
        if (*brush != nullptr)
        {
            DeleteObject(*brush);
            *brush = nullptr;
        }
    }

    g_brushBg = CreateSolidBrush(Pal::Bg);
    g_brushPanel = CreateSolidBrush(Pal::Panel);
    g_brushInput = CreateSolidBrush(Pal::Input);
    g_brushPanel2 = CreateSolidBrush(Pal::Panel2);
    g_brushWarningSoft = CreateSolidBrush(Pal::WarningSoft);
}

static void ApplyTitleBarTheme(HWND hwnd)
{
    if (hwnd == nullptr || !IsWindow(hwnd))
    {
        return;
    }

    BOOL dark = g_darkTheme ? TRUE : FALSE;

    if (FAILED(DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark))))
    {
        const DWORD legacyAttribute = 19;
        DwmSetWindowAttribute(hwnd, legacyAttribute, &dark, sizeof(dark));
    }
}

static void RefreshControlTheme(HWND control)
{
    if (control == nullptr || !IsWindow(control))
    {
        return;
    }

    wchar_t cls[64] = {};

    if (GetClassNameW(control, cls, 64) == 0)
    {
        return;
    }

    if (lstrcmpiW(cls, WC_LISTVIEWW) == 0)
    {
        ListView_SetBkColor(control, Pal::Panel);
        ListView_SetTextBkColor(control, Pal::Panel);
        ListView_SetTextColor(control, Pal::Text);
        SetWindowTheme(control, g_darkTheme ? L"DarkMode_Explorer" : nullptr, nullptr);

        HWND header = ListView_GetHeader(control);

        if (header != nullptr)
        {
            SetWindowTheme(header, g_darkTheme ? L"DarkMode_ItemsView" : nullptr, nullptr);
            InvalidateRect(header, nullptr, TRUE);
        }

        InvalidateRect(control, nullptr, TRUE);
    }
    else if (lstrcmpiW(cls, L"ComboBox") == 0)
    {
        SetWindowTheme(control, g_darkTheme ? L"DarkMode_CFD" : nullptr, nullptr);
        InvalidateRect(control, nullptr, TRUE);
    }
    else if (lstrcmpiW(cls, L"Edit") == 0)
    {
        SetWindowTheme(control, g_darkTheme ? L"DarkMode_Explorer" : nullptr, nullptr);
        InvalidateRect(control, nullptr, TRUE);
    }
    else if (lstrcmpiW(cls, L"Button") == 0)
    {
        InvalidateRect(control, nullptr, TRUE);
    }
}

static void RefreshChildControlThemes(HWND parent)
{
    if (parent == nullptr || !IsWindow(parent))
    {
        return;
    }

    HWND child = GetWindow(parent, GW_CHILD);

    while (child != nullptr)
    {
        RefreshControlTheme(child);
        child = GetWindow(child, GW_HWNDNEXT);
    }
}

static void ApplyTheme(bool dark)
{
    g_darkTheme = dark;
    ApplyPalette(dark);
    RefreshThemeBrushes();
    ApplyTitleBarTheme(g_hMain);
    ApplyTitleBarTheme(g_hModal);
    RefreshChildControlThemes(g_hContent);
    RefreshChildControlThemes(g_hModal);

    if (g_hToast != nullptr && IsWindow(g_hToast))
    {
        InvalidateRect(g_hToast, nullptr, FALSE);
    }

    if (g_hSidebar != nullptr)
    {
        RedrawWindow(g_hSidebar, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE);
    }

    if (g_hContent != nullptr)
    {
        RedrawWindow(g_hContent, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE | RDW_ALLCHILDREN);
    }

    if (g_hModal != nullptr && IsWindow(g_hModal))
    {
        RedrawWindow(g_hModal, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_NOERASE | RDW_ALLCHILDREN);
    }
}

COLORREF MixColor(COLORREF a, COLORREF b, float t)
{
    if (t <= 0.0f) return a;
    if (t >= 1.0f) return b;

    int ar = GetRValue(a), ag = GetGValue(a), ab = GetBValue(a);
    int br = GetRValue(b), bg = GetGValue(b), bb = GetBValue(b);
    return RGB((int)(ar + (br - ar) * t + 0.5f),
               (int)(ag + (bg - ag) * t + 0.5f),
               (int)(ab + (bb - ab) * t + 0.5f));
}

HFONT g_fSmall = nullptr;
HFONT g_fSmallBold = nullptr;
HFONT g_fBody = nullptr;
HFONT g_fBold = nullptr;
HFONT g_fH1 = nullptr;
HFONT g_fH2 = nullptr;
HFONT g_fPrice = nullptr;

static HFONT MakeFont(int px, int weight)
{
    return CreateFontW(-S(px), 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
}

void InitFonts()
{
    FreeFonts();
    g_fSmall = MakeFont(13, FW_NORMAL);
    g_fSmallBold = MakeFont(13, FW_SEMIBOLD);
    g_fBody = MakeFont(15, FW_NORMAL);
    g_fBold = MakeFont(15, FW_SEMIBOLD);
    g_fH1 = MakeFont(26, FW_SEMIBOLD);
    g_fH2 = MakeFont(20, FW_SEMIBOLD);
    g_fPrice = MakeFont(22, FW_SEMIBOLD);
}

void FreeFonts()
{
    HFONT* fonts[] = { &g_fSmall, &g_fSmallBold, &g_fBody, &g_fBold, &g_fH1, &g_fH2, &g_fPrice };

    for (HFONT* f : fonts)
    {
        if (*f != nullptr)
        {
            DeleteObject(*f);
            *f = nullptr;
        }
    }
}

std::wstring ToW(const std::string& text)
{
    if (text.empty())
    {
        return std::wstring();
    }

    int n = MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), nullptr, 0);

    if (n <= 0)
    {
        return std::wstring();
    }

    std::wstring result((size_t)n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), result.data(), n);
    return result;
}

std::string ToU8(const std::wstring& text)
{
    if (text.empty())
    {
        return std::string();
    }

    int n = WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(), nullptr, 0, nullptr, nullptr);

    if (n <= 0)
    {
        return std::string();
    }

    std::string result((size_t)n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(), result.data(), n, nullptr, nullptr);
    return result;
}

std::wstring Money(int price)
{
    return ToW(formatRub(price));
}

std::wstring RatingW(double rating)
{
    return ToW(ratingText(rating));
}

std::wstring SpecsW(const Component& c, const std::string& category)
{
    return ToW(getComponentSpecs(c, category));
}

void UiFillRoundRect(HDC dc, RECT r, int radius, COLORREF fill, COLORREF border)
{
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HGDIOBJ oldBrush = SelectObject(dc, brush);
    HGDIOBJ oldPen = SelectObject(dc, pen);

    if (radius > 0)
    {
        RoundRect(dc, r.left, r.top, r.right, r.bottom, radius * 2, radius * 2);
    }
    else
    {
        Rectangle(dc, r.left, r.top, r.right, r.bottom);
    }

    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(pen);
    DeleteObject(brush);
}

void UiDrawCard(HDC dc, RECT r, COLORREF bg, COLORREF border, int radius)
{
    UiFillRoundRect(dc, r, S(radius), bg, border);
}

void UiText(HDC dc, const std::wstring& text, RECT r, COLORREF color, HFONT font, UINT flags)
{
    HGDIOBJ oldFont = SelectObject(dc, font);
    int oldMode = SetBkMode(dc, TRANSPARENT);
    COLORREF oldColor = SetTextColor(dc, color);

    DrawTextW(dc, text.c_str(), (int)text.size(), &r, flags);

    SetTextColor(dc, oldColor);
    SetBkMode(dc, oldMode);
    SelectObject(dc, oldFont);
}

int UiMeasureText(HDC dc, const std::wstring& text, HFONT font)
{
    HGDIOBJ oldFont = SelectObject(dc, font);
    SIZE sz = {};
    GetTextExtentPoint32W(dc, text.c_str(), (int)text.size(), &sz);
    SelectObject(dc, oldFont);
    return sz.cx;
}

std::wstring UiEllipsize(HDC dc, const std::wstring& text, HFONT font, int maxWidth)
{
    if (maxWidth <= 0)
    {
        return std::wstring();
    }

    if (UiMeasureText(dc, text, font) <= maxWidth)
    {
        return text;
    }

    std::wstring cut = text;

    while (!cut.empty())
    {
        if (UiMeasureText(dc, cut + L"\u2026", font) <= maxWidth)
        {
            return cut + L"\u2026";
        }

        cut.pop_back();

        if (!cut.empty() && cut.back() >= 0xD800 && cut.back() <= 0xDBFF)
        {
            cut.pop_back();
        }
    }

    return std::wstring();
}

static std::vector<std::wstring> SplitLongWord(HDC dc, const std::wstring& word, HFONT font, int maxWidth)
{
    std::vector<std::wstring> parts;
    std::wstring current;
    size_t i = 0;

    while (i < word.size())
    {
        size_t next = i + 1;

        if (word[i] >= 0xD800 && word[i] <= 0xDBFF && next < word.size())
        {
            next++;
        }

        std::wstring piece = word.substr(i, next - i);

        if (!current.empty() && UiMeasureText(dc, current + piece, font) > maxWidth)
        {
            parts.push_back(current);
            current = piece;
        }
        else
        {
            current += piece;
        }

        i = next;
    }

    if (!current.empty())
    {
        parts.push_back(current);
    }

    return parts;
}

std::vector<std::wstring> UiWrapText(HDC dc, const std::wstring& text, HFONT font, int maxWidth)
{
    std::vector<std::wstring> lines;

    if (text.empty())
    {
        lines.push_back(L"");
        return lines;
    }

    if (maxWidth <= 0)
    {
        maxWidth = 1;
    }

    size_t start = 0;

    while (true)
    {
        size_t nl = text.find(L'\n', start);
        std::wstring paragraph = text.substr(start, nl == std::wstring::npos ? std::wstring::npos : nl - start);
        std::wstring current;
        size_t i = 0;

        while (i < paragraph.size())
        {
            size_t j = i;

            while (j < paragraph.size() && paragraph[j] != L' ')
            {
                j++;
            }

            std::wstring word = paragraph.substr(i, j - i);

            if (UiMeasureText(dc, word, font) > maxWidth)
            {
                if (!current.empty())
                {
                    lines.push_back(current);
                    current.clear();
                }

                std::vector<std::wstring> parts = SplitLongWord(dc, word, font, maxWidth);

                for (size_t k = 0; k + 1 < parts.size(); k++)
                {
                    lines.push_back(parts[k]);
                }

                current = parts.empty() ? std::wstring() : parts.back();
            }
            else
            {
                std::wstring candidate = current.empty() ? word : current + L" " + word;

                if (!current.empty() && UiMeasureText(dc, candidate, font) > maxWidth)
                {
                    lines.push_back(current);
                    current = word;
                }
                else
                {
                    current = candidate;
                }
            }

            i = j;

            while (i < paragraph.size() && paragraph[i] == L' ')
            {
                i++;
            }
        }

        lines.push_back(current);

        if (nl == std::wstring::npos)
        {
            break;
        }

        start = nl + 1;
    }

    return lines;
}

int UiPillWidth(HDC dc, const std::wstring& text, HFONT font, int padX)
{
    if (font == nullptr)
    {
        font = g_fSmallBold;
    }

    return UiMeasureText(dc, text, font) + S(padX) * 2;
}

void UiDrawPill(HDC dc, int x, int y, const std::wstring& text, COLORREF fg, COLORREF bg,
                HFONT font, int padX, int h)
{
    if (font == nullptr)
    {
        font = g_fSmallBold;
    }

    int width = UiMeasureText(dc, text, font) + S(padX) * 2;
    int height = S(h);
    RECT rc = { x, y, x + width, y + height };
    UiFillRoundRect(dc, rc, height / 2, bg, bg);
    UiText(dc, text, rc, fg, font, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
}

void UiListFrame(HDC dc, RECT r)
{
    RECT frame = { r.left - 1, r.top - 1, r.right + 1, r.bottom + 1 };
    HBRUSH brush = CreateSolidBrush(Pal::Border);
    FrameRect(dc, &frame, brush);
    DeleteObject(brush);
}

void UiPaintHeader(HDC dc, int x, int y, const std::wstring& title, const std::wstring& subtitle)
{
    RECT titleRect = { x, y, x + S(1200), y + S(36) };
    UiText(dc, title, titleRect, Pal::Text, g_fH1, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    RECT subRect = { x, y + S(38), x + S(1200), y + S(60) };
    UiText(dc, subtitle, subRect, Pal::Muted, g_fSmall, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
}

void UiDrawStatusCard(HDC dc, RECT r, COLORREF accent, COLORREF bg,
                      const std::wstring& title, const std::wstring& subtitle, int kind)
{
    UiFillRoundRect(dc, r, S(10), bg, MixColor(accent, bg, 0.65f));

    int cx = r.left + S(24);
    int cy = (r.top + r.bottom) / 2;
    int radius = S(11);

    HBRUSH circle = CreateSolidBrush(MixColor(accent, bg, 0.82f));
    HGDIOBJ oldBrush = SelectObject(dc, circle);
    HPEN pen = CreatePen(PS_SOLID, 1, MixColor(accent, bg, 0.55f));
    HGDIOBJ oldPen = SelectObject(dc, pen);
    Ellipse(dc, cx - radius, cy - radius, cx + radius, cy + radius);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(pen);
    DeleteObject(circle);

    if (kind == 1)
    {
        HPEN check = CreatePen(PS_SOLID, S(2), accent);
        HGDIOBJ old = SelectObject(dc, check);
        MoveToEx(dc, cx - S(5), cy, nullptr);
        LineTo(dc, cx - S(1), cy + S(4));
        LineTo(dc, cx + S(5), cy - S(4));
        SelectObject(dc, old);
        DeleteObject(check);
    }
    else if (kind == 2)
    {
        HPEN mark = CreatePen(PS_SOLID, S(2), accent);
        HGDIOBJ old = SelectObject(dc, mark);
        MoveToEx(dc, cx, cy - S(5), nullptr);
        LineTo(dc, cx, cy + S(1));
        SelectObject(dc, old);
        DeleteObject(mark);

        HBRUSH dot = CreateSolidBrush(accent);
        HGDIOBJ oldB = SelectObject(dc, dot);
        Ellipse(dc, cx - S(2), cy + S(4), cx + S(2), cy + S(8));
        SelectObject(dc, oldB);
        DeleteObject(dot);
    }
    else
    {
        HBRUSH dot = CreateSolidBrush(accent);
        HGDIOBJ oldB = SelectObject(dc, dot);
        Ellipse(dc, cx - S(3), cy - S(3), cx + S(3), cy + S(3));
        SelectObject(dc, oldB);
        DeleteObject(dot);
    }

    RECT titleRect = { r.left + S(44), r.top + S(5), r.right - S(10), r.top + S(27) };
    UiText(dc, title, titleRect, Pal::Text, g_fBold,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    RECT subRect = { r.left + S(44), r.top + S(25), r.right - S(10), r.top + S(47) };
    UiText(dc, subtitle, subRect, Pal::TextDim, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
}

void UiDrawIcon(HDC dc, int icon, int cx, int cy, int half, COLORREF color, int penW)
{
    if (half <= 0)
    {
        return;
    }

    HPEN pen = CreatePen(PS_SOLID, penW, color);
    HGDIOBJ oldPen = SelectObject(dc, pen);
    HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));

    auto px = [&](float v) { return cx + (int)(v * half); };
    auto py = [&](float v) { return cy + (int)(v * half); };

    switch (icon)
    {
    case 0:
        MoveToEx(dc, px(-0.9f), py(0.0f), nullptr);
        LineTo(dc, px(0.0f), py(-0.85f));
        LineTo(dc, px(0.9f), py(0.0f));
        MoveToEx(dc, px(-0.65f), py(-0.15f), nullptr);
        LineTo(dc, px(-0.65f), py(0.8f));
        LineTo(dc, px(0.65f), py(0.8f));
        LineTo(dc, px(0.65f), py(-0.15f));
        MoveToEx(dc, px(-0.22f), py(0.8f), nullptr);
        LineTo(dc, px(-0.22f), py(0.25f));
        LineTo(dc, px(0.22f), py(0.25f));
        LineTo(dc, px(0.22f), py(0.8f));
        break;

    case 1:
        for (int i = 0; i < 2; i++)
        {
            for (int j = 0; j < 2; j++)
            {
                int x0 = px(i == 0 ? -0.8f : 0.12f);
                int y0 = py(j == 0 ? -0.8f : 0.12f);
                RoundRect(dc, x0, y0, x0 + (int)(0.68f * half), y0 + (int)(0.68f * half),
                          (int)(0.2f * half), (int)(0.2f * half));
            }
        }
        break;

    case 2:
        RoundRect(dc, px(-0.46f), py(-0.46f), px(0.46f), py(0.46f),
                  (int)(0.14f * half), (int)(0.14f * half));
        Rectangle(dc, px(-0.18f), py(-0.18f), px(0.18f), py(0.18f));

        for (int i = -1; i <= 1; i++)
        {
            int o = (int)(i * 0.45f * half);
            MoveToEx(dc, px(-0.9f), cy + o, nullptr);
            LineTo(dc, px(-0.46f), cy + o);
            MoveToEx(dc, px(0.46f), cy + o, nullptr);
            LineTo(dc, px(0.9f), cy + o);
            MoveToEx(dc, cx + o, py(-0.9f), nullptr);
            LineTo(dc, cx + o, py(-0.46f));
            MoveToEx(dc, cx + o, py(0.46f), nullptr);
            LineTo(dc, cx + o, py(0.9f));
        }
        break;

    case 3:
    {
        POINT pts[5] = {
            { px(-0.55f), py(-0.85f) }, { px(0.55f), py(-0.85f) }, { px(0.55f), py(0.85f) },
            { px(0.0f), py(0.4f) }, { px(-0.55f), py(0.85f) }
        };
        Polygon(dc, pts, 5);
        break;
    }

    case 4:
        RoundRect(dc, px(-0.72f), py(-0.22f), px(0.72f), py(0.85f),
                  (int)(0.16f * half), (int)(0.16f * half));
        Arc(dc, px(-0.36f), py(-1.02f), px(0.36f), py(-0.22f),
            px(-0.36f), py(-0.62f), px(0.36f), py(-0.62f));
        break;

    case 5:
    {
        POINT pts[6] = {
            { px(0.18f), py(-0.92f) }, { px(-0.55f), py(0.08f) }, { px(-0.08f), py(0.08f) },
            { px(-0.2f), py(0.92f) }, { px(0.55f), py(-0.12f) }, { px(0.06f), py(-0.12f) }
        };
        Polygon(dc, pts, 6);
        break;
    }

    default:
        break;
    }

    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(pen);
}

HWND UiButtonCreate(HWND parent, int id, const std::wstring& text, int x, int y, int w, int h,
                    BtnStyle style, bool disabled, COLORREF parentBg)
{
    HWND button = CreateWindowExW(0, L"BUTTON", text.c_str(),
                                  WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                                  x, y, w, h, parent, (HMENU)(INT_PTR)id, g_hInst, nullptr);

    if (button == nullptr)
    {
        return nullptr;
    }

    SendMessageW(button, WM_SETFONT, (WPARAM)g_fBold, TRUE);
    SetWindowLongPtrW(button, GWLP_USERDATA, (LONG_PTR)style);
    int bgRole = 0;

    if (parentBg == Pal::Bg)
    {
        bgRole = 1;
    }
    else if (parentBg == Pal::Panel2)
    {
        bgRole = 2;
    }
    else if (parentBg == Pal::WarningSoft)
    {
        bgRole = 3;
    }

    SetPropW(button, L"BmBg", (HANDLE)(ULONG_PTR)bgRole);

    if (disabled)
    {
        EnableWindow(button, FALSE);
    }

    return button;
}

HWND UiComboCreate(HWND parent, int id, int x, int y, int w, int dropHeight)
{
    HWND combo = CreateWindowExW(0, L"COMBOBOX", L"",
                                 WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL,
                                 x, y, w, dropHeight, parent, (HMENU)(INT_PTR)id, g_hInst, nullptr);

    if (combo == nullptr)
    {
        return nullptr;
    }

    SendMessageW(combo, WM_SETFONT, (WPARAM)g_fBody, TRUE);
    SendMessageW(combo, CB_SETITEMHEIGHT, (WPARAM)-1, (LPARAM)S(26));
    SendMessageW(combo, CB_SETITEMHEIGHT, (WPARAM)0, (LPARAM)S(26));
    RefreshControlTheme(combo);
    return combo;
}

void UiComboAdd(HWND combo, const std::wstring& text, LPARAM data)
{
    int index = (int)SendMessageW(combo, CB_ADDSTRING, 0, (LPARAM)text.c_str());

    if (index != CB_ERR)
    {
        SendMessageW(combo, CB_SETITEMDATA, (WPARAM)index, data);
    }
}

static LRESULT HandleHeaderCustomDraw(NMLVCUSTOMDRAW* cd)
{
    if (cd == nullptr || !g_darkTheme)
    {
        return CDRF_DODEFAULT;
    }

    DWORD stage = cd->nmcd.dwDrawStage;

    if (stage == CDDS_PREPAINT)
    {
        return CDRF_NOTIFYITEMDRAW;
    }

    if (stage == CDDS_ITEMPREPAINT)
    {
        HDC dc = cd->nmcd.hdc;
        HWND header = cd->nmcd.hdr.hwndFrom;
        RECT rc = cd->nmcd.rc;
        COLORREF bg = MixColor(Pal::Panel, Pal::Bg, 0.35f);
        HBRUSH brush = CreateSolidBrush(bg);
        FillRect(dc, &rc, brush);
        DeleteObject(brush);

        int col = (int)cd->nmcd.dwItemSpec;
        wchar_t text[128] = {};
        HDITEMW item = {};
        item.mask = HDI_TEXT | HDI_FORMAT;
        item.pszText = text;
        item.cchTextMax = 128;

        if (SendMessageW(header, HDM_GETITEMW, (WPARAM)col, (LPARAM)&item))
        {
            HFONT font = (HFONT)SendMessageW(header, WM_GETFONT, 0, 0);

            if (font == nullptr)
            {
                font = g_fSmallBold;
            }

            HFONT oldFont = (HFONT)SelectObject(dc, font);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, Pal::TextDim);
            RECT tr = rc;
            tr.left += S(10);
            tr.right -= S(6);
            DrawTextW(dc, text, -1, &tr, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_END_ELLIPSIS | DT_NOPREFIX);

            if (oldFont != nullptr)
            {
                SelectObject(dc, oldFont);
            }
        }

        HPEN pen = CreatePen(PS_SOLID, 1, Pal::Border);
        HPEN oldPen = (HPEN)SelectObject(dc, pen);
        MoveToEx(dc, rc.right - 1, rc.top + S(5), nullptr);
        LineTo(dc, rc.right - 1, rc.bottom - S(5));
        SelectObject(dc, oldPen);
        DeleteObject(pen);
        return CDRF_SKIPDEFAULT;
    }

    return CDRF_DODEFAULT;
}

static WNDPROC g_listViewProc = nullptr;

static LRESULT CALLBACK ListViewProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_NOTIFY)
    {
        NMHDR* hdr = (NMHDR*)lParam;

        if (hdr != nullptr && hdr->code == NM_CUSTOMDRAW && hdr->hwndFrom != nullptr)
        {
            wchar_t cls[64] = {};

            if (GetClassNameW(hdr->hwndFrom, cls, 64) > 0 && lstrcmpiW(cls, WC_HEADERW) == 0)
            {
                return HandleHeaderCustomDraw((NMLVCUSTOMDRAW*)lParam);
            }
        }
    }
    else if (msg == WM_NCDESTROY)
    {
        if (g_listViewProc != nullptr)
        {
            SetWindowLongPtrW(hwnd, GWLP_WNDPROC, (LONG_PTR)g_listViewProc);
        }
    }

    return CallWindowProcW(g_listViewProc, hwnd, msg, wParam, lParam);
}

HWND UiListCreate(HWND parent, int id, int x, int y, int w, int h)
{
    HWND list = CreateWindowExW(0, WC_LISTVIEWW, L"",
                                WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL
                                    | LVS_SHOWSELALWAYS | LVS_NOSORTHEADER,
                                x, y, w, h, parent, (HMENU)(INT_PTR)id, g_hInst, nullptr);

    if (list == nullptr)
    {
        return nullptr;
    }

    ListView_SetExtendedListViewStyle(list, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | LVS_EX_LABELTIP);
    SendMessageW(list, WM_SETFONT, (WPARAM)g_fBody, TRUE);
    RefreshControlTheme(list);
    g_listViewProc = (WNDPROC)SetWindowLongPtrW(list, GWLP_WNDPROC, (LONG_PTR)ListViewProc);
    return list;
}

void UiListAddColumn(HWND list, int index, const std::wstring& text, int width)
{
    LVCOLUMNW column = {};
    column.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT;
    column.fmt = LVCFMT_LEFT;
    column.cx = width;
    column.pszText = (LPWSTR)text.c_str();
    ListView_InsertColumn(list, index, &column);
}

void UiListAddRow(HWND list, int row, const std::vector<std::wstring>& cols, LPARAM data)
{
    if (cols.empty())
    {
        return;
    }

    LVITEMW item = {};
    item.mask = LVIF_TEXT | LVIF_PARAM;
    item.iItem = row;
    item.iSubItem = 0;
    item.pszText = (LPWSTR)cols[0].c_str();
    item.lParam = data;
    ListView_InsertItem(list, &item);

    for (int i = 1; i < (int)cols.size(); i++)
    {
        ListView_SetItemText(list, row, i, (LPWSTR)cols[i].c_str());
    }
}

HWND UiEditCreate(HWND parent, int id, const std::wstring& text, int x, int y, int w, int h)
{
    HWND edit = CreateWindowExW(0, L"EDIT", text.c_str(),
                                WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
                                x, y, w, h, parent, (HMENU)(INT_PTR)id, g_hInst, nullptr);

    if (edit == nullptr)
    {
        return nullptr;
    }

    SendMessageW(edit, WM_SETFONT, (WPARAM)g_fBold, TRUE);
    SendMessageW(edit, EM_SETLIMITTEXT, 9, 0);
    SendMessageW(edit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(S(10), S(10)));
    RefreshControlTheme(edit);
    return edit;
}

void UiPaintOwnerButton(const DRAWITEMSTRUCT* dis)
{
    if (dis == nullptr || dis->CtlType != ODT_BUTTON)
    {
        return;
    }

    HDC dc = dis->hDC;
    RECT rc = dis->rcItem;
    BtnStyle style = (BtnStyle)(INT_PTR)GetWindowLongPtrW(dis->hwndItem, GWLP_USERDATA);

    COLORREF parentBg = Pal::Panel;
    int bgRole = (int)(INT_PTR)GetPropW(dis->hwndItem, L"BmBg");

    if (bgRole == 1)
    {
        parentBg = Pal::Bg;
    }
    else if (bgRole == 2)
    {
        parentBg = Pal::Panel2;
    }
    else if (bgRole == 3)
    {
        parentBg = Pal::WarningSoft;
    }

    bool disabled = (dis->itemState & ODS_DISABLED) != 0;
    bool pressed = (dis->itemState & ODS_SELECTED) != 0;

    COLORREF fill = Pal::Panel;
    COLORREF border = Pal::BorderHi;
    COLORREF text = Pal::Text;

    switch (style)
    {
    case BtnStyle::Primary:
        fill = pressed ? Pal::AccentActive : Pal::Accent;
        border = fill;
        text = Pal::AccentText;
        break;

    case BtnStyle::Secondary:
        fill = pressed ? Pal::Panel2 : Pal::Panel;
        border = pressed ? Pal::Accent : Pal::BorderHi;
        text = Pal::Text;
        break;

    case BtnStyle::Soft:
        fill = pressed ? MixColor(Pal::AccentSoft, Pal::Accent, 0.3f) : Pal::AccentSoft;
        border = fill;
        text = Pal::AccentHover;
        break;

    case BtnStyle::Danger:
        fill = pressed ? MixColor(Pal::WarningSoft, Pal::Warning, 0.18f) : Pal::WarningSoft;
        border = pressed ? MixColor(Pal::WarningBorder, Pal::Warning, 0.25f) : Pal::WarningBorder;
        text = Pal::Warning;
        break;
    }

    if (disabled)
    {
        fill = Pal::Panel3;
        border = Pal::Border;
        text = Pal::Muted;
    }

    HBRUSH bgBrush = CreateSolidBrush(parentBg);
    FillRect(dc, &rc, bgBrush);
    DeleteObject(bgBrush);

    UiFillRoundRect(dc, rc, S(8), fill, border);

    int height = rc.bottom - rc.top;
    HFONT font = height <= S(34) ? g_fSmallBold : g_fBold;
    RECT textRect = rc;
    textRect.left += S(8);
    textRect.right -= S(8);

    if (pressed)
    {
        textRect.top += S(1);
    }

    wchar_t buffer[512] = {};
    GetWindowTextW(dis->hwndItem, buffer, 512);
    UiText(dc, buffer, textRect, text, font,
           DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
}

static std::vector<HotRegion> g_hotRegions;
int g_hotHover = 0;

void ClearHotRegions()
{
    g_hotRegions.clear();
    g_hotHover = 0;
}

void AddHotRegion(int x, int y, int w, int h, int id)
{
    HotRegion region = {};
    region.rc.left = x;
    region.rc.top = y;
    region.rc.right = x + w;
    region.rc.bottom = y + h;
    region.id = id;
    g_hotRegions.push_back(region);
}

int HitHotRegion(int x, int y)
{
    POINT p = { x, y };

    for (size_t i = g_hotRegions.size(); i > 0; i--)
    {
        if (PtInRect(&g_hotRegions[i - 1].rc, p))
        {
            return g_hotRegions[i - 1].id;
        }
    }

    return 0;
}

bool IsHotHovered(int id)
{
    return id != 0 && g_hotHover == id;
}

static const wchar_t* kSidebarClass = L"BuildMateSidebar";
static const wchar_t* kToastClass = L"BuildMateToast";
static const wchar_t* kModalClass = L"BuildMateModal";

static int g_sideHover = 0;
static bool g_sideTracking = false;
static const int kMiniHoverId = 1999;

static RECT SidebarNavRect(int index)
{
    RECT r = {};
    r.left = S(14);
    r.top = S(94) + index * (S(44) + S(6));
    r.right = r.left + S(198);
    r.bottom = r.top + S(44);
    return r;
}

static RECT SidebarMiniRect(int height)
{
    RECT r = {};
    r.left = S(14);
    r.top = height - S(44) - S(114);
    r.right = r.left + S(198);
    r.bottom = r.top + S(114);
    return r;
}

static RECT SidebarThemeRect(int height)
{
    RECT mini = SidebarMiniRect(height);
    RECT r = {};
    r.left = S(14);
    r.right = r.left + S(198);
    r.bottom = mini.top - S(12);
    r.top = r.bottom - S(38);
    return r;
}

int SidebarHitTest(int x, int y, int height)
{
    POINT p = { x, y };

    for (int i = 0; i < 6; i++)
    {
        RECT r = SidebarNavRect(i);

        if (PtInRect(&r, p))
        {
            return ID_NAV_HOME + i;
        }
    }

    RECT theme = SidebarThemeRect(height);

    if (PtInRect(&theme, p))
    {
        return ID_THEME_TOGGLE;
    }

    RECT mini = SidebarMiniRect(height);

    if (PtInRect(&mini, p))
    {
        return ID_NAV_BUILDER;
    }

    return 0;
}

static int SidebarHoverId(int x, int y, int height)
{
    POINT p = { x, y };

    for (int i = 0; i < 6; i++)
    {
        RECT r = SidebarNavRect(i);

        if (PtInRect(&r, p))
        {
            return ID_NAV_HOME + i;
        }
    }

    RECT theme = SidebarThemeRect(height);

    if (PtInRect(&theme, p))
    {
        return ID_THEME_TOGGLE;
    }

    RECT mini = SidebarMiniRect(height);

    if (PtInRect(&mini, p))
    {
        return kMiniHoverId;
    }

    return 0;
}

static void DrawThemeGlyph(HDC dc, int cx, int cy, int half, COLORREF color, COLORREF bg, bool sun)
{
    if (sun)
    {
        HPEN pen = CreatePen(PS_SOLID, S(2), color);
        HGDIOBJ oldPen = SelectObject(dc, pen);
        HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
        int r = half * 40 / 100;
        Ellipse(dc, cx - r, cy - r, cx + r, cy + r);
        static const int dirs[8][2] = {
            { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 },
            { 1, 1 }, { 1, -1 }, { -1, 1 }, { -1, -1 }
        };
        int inner = half * 62 / 100;

        for (int i = 0; i < 8; i++)
        {
            int dx = dirs[i][0];
            int dy = dirs[i][1];
            MoveToEx(dc, cx + dx * inner, cy + dy * inner, nullptr);
            LineTo(dc, cx + dx * half, cy + dy * half);
        }

        SelectObject(dc, oldBrush);
        SelectObject(dc, oldPen);
        DeleteObject(pen);
        return;
    }

    HBRUSH moonBrush = CreateSolidBrush(color);
    HGDIOBJ oldBrush = SelectObject(dc, moonBrush);
    Ellipse(dc, cx - half, cy - half, cx + half, cy + half);
    HBRUSH cutBrush = CreateSolidBrush(bg);
    SelectObject(dc, cutBrush);
    Ellipse(dc, cx - half * 35 / 100, cy - half * 135 / 100, cx + half * 135 / 100, cy + half * 35 / 100);
    SelectObject(dc, oldBrush);
    DeleteObject(cutBrush);
    DeleteObject(moonBrush);
}

void PaintSidebar(HDC dc, int width, int height)
{
    RECT full = { 0, 0, width, height };
    HBRUSH bg = CreateSolidBrush(Pal::Sidebar);
    FillRect(dc, &full, bg);
    DeleteObject(bg);

    RECT edge = { width - 1, 0, width, height };
    HBRUSH edgeBrush = CreateSolidBrush(Pal::Border);
    FillRect(dc, &edge, edgeBrush);
    DeleteObject(edgeBrush);

    RECT logo = { S(22), S(22), S(60), S(60) };
    UiFillRoundRect(dc, logo, S(10), Pal::Accent, Pal::Accent);
    UiDrawIcon(dc, 2, (logo.left + logo.right) / 2, (logo.top + logo.bottom) / 2, S(8), Pal::AccentText, S(2));

    RECT nameRect = { S(71), S(14), width - S(12), S(42) };
    UiText(dc, L"BuildMate", nameRect, Pal::Text, g_fH2, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT subRect = { S(71), S(41), width - S(12), S(59) };
    UiText(dc, L"подбор и сборка ПК", subRect, Pal::Muted, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT sep = { S(18), S(78), width - S(18), S(79) };
    HBRUSH sepBrush = CreateSolidBrush(Pal::Border);
    FillRect(dc, &sep, sepBrush);
    DeleteObject(sepBrush);

    static const wchar_t* labels[6] = {
        L"Главная", L"Каталог", L"Конфигуратор", L"Сохранённые", L"Магазины", L"Автоподбор"
    };

    int activeNav = -1;

    switch (g_app.screen)
    {
    case Screen::Home: activeNav = 0; break;
    case Screen::Catalog: activeNav = 1; break;
    case Screen::Builder: activeNav = 2; break;
    case Screen::Saved:
    case Screen::SavedDetail: activeNav = 3; break;
    case Screen::Shops: activeNav = 4; break;
    case Screen::Auto: activeNav = 5; break;
    }

    for (int i = 0; i < 6; i++)
    {
        RECT r = SidebarNavRect(i);
        int id = ID_NAV_HOME + i;
        bool isActive = (activeNav == i);
        bool hovered = (g_sideHover == id);

        if (isActive)
        {
            UiFillRoundRect(dc, r, S(10), Pal::AccentSoft, Pal::AccentSoft);
            RECT bar = { r.left, r.top + S(11), r.left + S(3), r.bottom - S(11) };
            HBRUSH barBrush = CreateSolidBrush(Pal::Accent);
            FillRect(dc, &bar, barBrush);
            DeleteObject(barBrush);
        }
        else if (hovered)
        {
            UiFillRoundRect(dc, r, S(10), Pal::Panel2, Pal::Panel2);
        }

        COLORREF iconColor = isActive ? Pal::AccentHover : (hovered ? Pal::TextDim : Pal::Muted);
        COLORREF textColor = isActive ? Pal::Text : (hovered ? Pal::Text : Pal::TextDim);
        int cy = (r.top + r.bottom) / 2;
        UiDrawIcon(dc, i, r.left + S(27), cy, S(8), iconColor, S(2));

        RECT labelRect = { r.left + S(50), r.top, r.right - S(8), r.bottom };
        UiText(dc, labels[i], labelRect, textColor, g_fBold,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    }

    RECT theme = SidebarThemeRect(height);
    bool themeHover = (g_sideHover == ID_THEME_TOGGLE);
    COLORREF themeBg = themeHover ? Pal::PanelHover : Pal::Panel2;
    UiFillRoundRect(dc, theme, S(10), themeBg, themeHover ? Pal::BorderHi : Pal::Border);
    int glyphCx = theme.left + S(27);
    int glyphCy = (theme.top + theme.bottom) / 2;
    DrawThemeGlyph(dc, glyphCx, glyphCy, S(8), themeHover ? Pal::Text : Pal::TextDim, themeBg, g_darkTheme);
    RECT themeLabel = { theme.left + S(50), theme.top, theme.right - S(8), theme.bottom };
    UiText(dc, g_darkTheme ? L"Светлая тема" : L"Тёмная тема", themeLabel,
           themeHover ? Pal::Text : Pal::TextDim, g_fSmallBold,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    RECT mini = SidebarMiniRect(height);
    bool miniHover = (g_sideHover == kMiniHoverId);
    UiFillRoundRect(dc, mini, S(12), miniHover ? Pal::PanelHover : Pal::Panel2,
                    miniHover ? Pal::BorderHi : Pal::Border);

    int parts = CountBuildParts(g_app.builderBuild);
    int x = mini.left + S(14);
    int y = mini.top + S(11);
    int innerW = (mini.right - mini.left) - S(28);

    RECT capRect = { x, y, mini.right - S(12), y + S(18) };
    UiText(dc, L"ТЕКУЩАЯ СБОРКА", capRect, Pal::TextDim, g_fSmallBold,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    y += S(22);
    RECT countRect = { x, y, x + innerW, y + S(22) };
    UiText(dc, std::to_wstring(parts) + L" из 7 деталей", countRect, Pal::Text, g_fBold,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    y += S(22);

    if (parts == 0)
    {
        RECT emptyRect = { x, y + S(1), x + innerW, y + S(21) };
        UiText(dc, L"Детали не выбраны", emptyRect, Pal::Muted, g_fSmall,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    }
    else
    {
        RECT totalRect = { x, y, x + innerW, y + S(22) };
        UiText(dc, Money(getBuildTotal(g_app.builderBuild)), totalRect, Pal::AccentHover, g_fBold,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    }

    RECT track = { x, mini.top + S(84), x + innerW, mini.top + S(89) };
    HBRUSH trackBrush = CreateSolidBrush(Pal::Panel3);
    FillRect(dc, &track, trackBrush);
    DeleteObject(trackBrush);

    if (parts > 0)
    {
        RECT fill = track;
        fill.right = track.left + (int)((track.right - track.left) * (parts / 7.0));
        HBRUSH fillBrush = CreateSolidBrush(Pal::Accent);
        FillRect(dc, &fill, fillBrush);
        DeleteObject(fillBrush);
    }

    RECT openRect = { x, mini.top + S(93), x + innerW, mini.top + S(109) };
    UiText(dc, L"Открыть конфигуратор \u2192", openRect, miniHover ? Pal::AccentHover : Pal::TextDim, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT versionRect = { 0, height - S(29), width, height - S(11) };
    UiText(dc, L"BuildMate 2.0 \u00b7 Windows", versionRect, Pal::Muted, g_fSmall,
           DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
}

static LRESULT CALLBACK SidebarProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);

        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = CreateCompatibleBitmap(dc, rc.right > 0 ? rc.right : 1, rc.bottom > 0 ? rc.bottom : 1);
        HGDIOBJ old = SelectObject(mem, bmp);

        PaintSidebar(mem, rc.right, rc.bottom);

        BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_MOUSEMOVE:
    {
        if (!g_sideTracking)
        {
            TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hwnd, 0 };
            TrackMouseEvent(&tme);
            g_sideTracking = true;
        }

        RECT rc;
        GetClientRect(hwnd, &rc);
        int hover = SidebarHoverId(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam), rc.bottom);

        if (hover != g_sideHover)
        {
            g_sideHover = hover;
            InvalidateRect(hwnd, nullptr, FALSE);
        }

        return 0;
    }

    case WM_MOUSELEAVE:
        g_sideTracking = false;
        g_sideHover = 0;
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;

    case WM_SETCURSOR:
    {
        RECT rc;
        GetClientRect(hwnd, &rc);
        POINT p;
        GetCursorPos(&p);
        ScreenToClient(hwnd, &p);

        if (SidebarHoverId(p.x, p.y, rc.bottom) != 0)
        {
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        }

        break;
    }

    case WM_LBUTTONUP:
    {
        RECT rc;
        GetClientRect(hwnd, &rc);
        int id = SidebarHitTest(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam), rc.bottom);

        if (id != 0 && g_hMain != nullptr)
        {
            PostMessageW(g_hMain, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), 0);
        }

        return 0;
    }
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static std::vector<std::wstring> g_toastLines;
static int g_toastHeight = 0;
static int g_toastTargetX = 0;
static int g_toastTargetY = 0;

static const ULONGLONG kToastDuration = 5000;

static void PaintToast(HDC dc, int w, int h)
{
    RECT full = { 0, 0, w, h };
    HBRUSH bg = CreateSolidBrush(Pal::Panel2);
    FillRect(dc, &full, bg);
    DeleteObject(bg);

    COLORREF accent = g_app.toastOk ? Pal::Success : Pal::Warning;
    UiFillRoundRect(dc, full, S(14), Pal::Panel2, accent);

    int cx = S(33);
    int cy = h / 2;
    int r = S(15);

    HBRUSH circle = CreateSolidBrush(g_app.toastOk ? Pal::SuccessSoft : Pal::WarningSoft);
    HGDIOBJ oldBrush = SelectObject(dc, circle);
    HPEN pen = CreatePen(PS_SOLID, S(2), accent);
    HGDIOBJ oldPen = SelectObject(dc, pen);
    Ellipse(dc, cx - r, cy - r, cx + r, cy + r);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(pen);
    DeleteObject(circle);

    if (g_app.toastOk)
    {
        HPEN check = CreatePen(PS_SOLID, S(2), accent);
        HGDIOBJ old = SelectObject(dc, check);
        MoveToEx(dc, cx - S(6), cy + S(1), nullptr);
        LineTo(dc, cx - S(1), cy + S(6));
        LineTo(dc, cx + S(7), cy - S(5));
        SelectObject(dc, old);
        DeleteObject(check);
    }
    else
    {
        HPEN mark = CreatePen(PS_SOLID, S(2), accent);
        HGDIOBJ old = SelectObject(dc, mark);
        MoveToEx(dc, cx, cy - S(6), nullptr);
        LineTo(dc, cx, cy + S(1));
        SelectObject(dc, old);
        DeleteObject(mark);

        HBRUSH dot = CreateSolidBrush(accent);
        HGDIOBJ oldB = SelectObject(dc, dot);
        Ellipse(dc, cx - S(2), cy + S(4), cx + S(2), cy + S(8));
        SelectObject(dc, oldB);
        DeleteObject(dot);
    }

    int textX = S(64);
    RECT titleRect = { textX, S(13), w - S(18), S(36) };
    UiText(dc, g_app.toastTitle, titleRect, Pal::Text, g_fBold,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    int ly = S(36);

    for (const std::wstring& line : g_toastLines)
    {
        RECT lineRect = { textX, ly, w - S(18), ly + S(18) };
        UiText(dc, line, lineRect, Pal::TextDim, g_fSmall,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        ly += S(18);
    }

    ULONGLONG elapsed = GetTickCount64() - g_app.toastTick;
    float progress = 1.0f - (float)elapsed / (float)kToastDuration;

    if (progress < 0.0f) progress = 0.0f;
    if (progress > 1.0f) progress = 1.0f;

    int barW = (int)((w - S(28)) * progress);

    if (barW > 0)
    {
        RECT bar = { S(14), h - S(5), S(14) + barW, h - S(3) };
        HBRUSH barBrush = CreateSolidBrush(accent);
        FillRect(dc, &bar, barBrush);
        DeleteObject(barBrush);
    }
}

static LRESULT CALLBACK ToastProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);

        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = CreateCompatibleBitmap(dc, rc.right > 0 ? rc.right : 1, rc.bottom > 0 ? rc.bottom : 1);
        HGDIOBJ old = SelectObject(mem, bmp);

        PaintToast(mem, rc.right, rc.bottom);

        BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_TIMER:
    {
        ULONGLONG elapsed = GetTickCount64() - g_app.toastTick;

        if (elapsed >= kToastDuration)
        {
            KillTimer(hwnd, 1);
            DestroyWindow(hwnd);
            return 0;
        }

        float tIn = (float)elapsed / 220.0f;
        if (tIn > 1.0f) tIn = 1.0f;

        float tOut = (float)(kToastDuration - elapsed) / 400.0f;
        if (tOut > 1.0f) tOut = 1.0f;
        if (tOut < 0.0f) tOut = 0.0f;

        float alpha = tIn < tOut ? tIn : tOut;
        float slide = (1.0f - tIn) * (1.0f - tIn) * S(30);

        SetLayeredWindowAttributes(hwnd, 0, (BYTE)(alpha * 255.0f), LWA_ALPHA);
        SetWindowPos(hwnd, HWND_TOPMOST, g_toastTargetX + (int)slide, g_toastTargetY, 0, 0,
                     SWP_NOSIZE | SWP_NOACTIVATE);
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    }

    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;

    case WM_DESTROY:
        KillTimer(hwnd, 1);

        if (g_hToast == hwnd)
        {
            g_hToast = nullptr;
        }

        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void ShowToastWindow()
{
    if (g_hToast != nullptr)
    {
        DestroyWindow(g_hToast);
        g_hToast = nullptr;
    }

    if (g_hMain == nullptr || g_app.toastTitle.empty())
    {
        return;
    }

    HDC dc = GetDC(nullptr);
    g_toastLines = UiWrapText(dc, g_app.toastDetail, g_fSmall, S(372) - S(64) - S(18));
    ReleaseDC(nullptr, dc);

    g_toastHeight = S(16) + S(23) + S(3) + (int)g_toastLines.size() * S(18) + S(16);

    if (g_toastHeight < S(74))
    {
        g_toastHeight = S(74);
    }

    RECT client;
    GetClientRect(g_hMain, &client);
    POINT bottomRight = { client.right, client.bottom };
    ClientToScreen(g_hMain, &bottomRight);

    int w = S(372);
    g_toastTargetX = bottomRight.x - S(26) - w;
    g_toastTargetY = bottomRight.y - S(22) - g_toastHeight;

    g_app.toastTick = GetTickCount64();

    g_hToast = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_LAYERED | WS_EX_TRANSPARENT,
                               kToastClass, L"", WS_POPUP,
                               g_toastTargetX + S(30), g_toastTargetY, w, g_toastHeight,
                               g_hMain, nullptr, g_hInst, nullptr);

    if (g_hToast == nullptr)
    {
        return;
    }

    HRGN region = CreateRoundRectRgn(0, 0, w + 1, g_toastHeight + 1, S(28), S(28));
    SetWindowRgn(g_hToast, region, TRUE);
    SetLayeredWindowAttributes(g_hToast, 0, 0, LWA_ALPHA);
    ShowWindow(g_hToast, SW_SHOWNOACTIVATE);
    SetTimer(g_hToast, 1, 50, nullptr);
}

void ShowToast(AppState& app, bool ok, const std::wstring& title, const std::wstring& detail)
{
    app.toastOk = ok;
    app.toastTitle = title;
    app.toastDetail = detail;
    app.toastTick = GetTickCount64();
    ShowToastWindow();
}

enum class ModalKind { None, Details, Compat };

static ModalKind g_modalKind = ModalKind::None;

static void PaintDetailsModal(HDC dc, int w, int h)
{
    const Component& c = g_app.detail;
    int pad = S(24);
    int contentW = w - pad * 2;
    int y = S(20);

    std::wstring catTitle = L"Комплектующие";

    for (const CatalogInfo& info : getCatalogs())
    {
        if (g_app.detailCategory == info.key)
        {
            catTitle = ToW(info.title);
            break;
        }
    }

    UiDrawPill(dc, pad, y, catTitle, Pal::AccentHover, Pal::AccentSoft, g_fSmallBold, 11, 24);
    y += S(38);

    std::vector<std::wstring> nameLines = UiWrapText(dc, ToW(c.name), g_fH2, contentW);

    for (size_t i = 0; i < nameLines.size() && i < 2; i++)
    {
        RECT lineRect = { pad, y, pad + contentW, y + S(28) };
        UiText(dc, nameLines[i], lineRect, Pal::Text, g_fH2,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        y += S(28);
    }

    y += S(4);

    std::wstring price = Money(c.price);
    int priceW = UiMeasureText(dc, price, g_fPrice);
    RECT priceRect = { pad, y, pad + contentW, y + S(34) };
    UiText(dc, price, priceRect, Pal::AccentHover, g_fPrice,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    UiDrawPill(dc, pad + priceW + S(14), y + S(8), L"\u2605 " + RatingW(c.rating),
               Pal::Gold, Pal::GoldSoft, g_fSmallBold, 10, 24);
    y += S(42);

    RECT line = { pad, y, pad + contentW, y + 1 };
    HBRUSH lineBrush = CreateSolidBrush(Pal::Border);
    FillRect(dc, &line, lineBrush);
    DeleteObject(lineBrush);
    y += S(14);

    RECT capRect = { pad, y, pad + contentW, y + S(20) };
    UiText(dc, L"ХАРАКТЕРИСТИКИ", capRect, Pal::Muted, g_fSmallBold,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    y += S(24);

    std::vector<std::pair<std::wstring, std::wstring>> rows;
    rows.push_back({ L"Магазин", c.store.empty() ? L"\u2014" : ToW(c.store) });

    if (g_app.detailCategory == "cpu")
    {
        rows.push_back({ L"Сокет", ToW(c.socket) });
        rows.push_back({ L"TDP", std::to_wstring(c.power) + L" Вт" });
    }
    else if (g_app.detailCategory == "gpu")
    {
        rows.push_back({ L"Интерфейс", ToW(c.socket) });
        rows.push_back({ L"Потребление", std::to_wstring(c.power) + L" Вт" });
    }
    else if (g_app.detailCategory == "motherboard")
    {
        rows.push_back({ L"Сокет", ToW(c.socket) });
        rows.push_back({ L"Тип памяти", ToW(c.memoryType) });
        rows.push_back({ L"Форм-фактор", ToW(c.formFactor) });
    }
    else if (g_app.detailCategory == "ram")
    {
        rows.push_back({ L"Тип памяти", ToW(c.memoryType) });
        rows.push_back({ L"Объём", std::to_wstring(c.memoryGB) + L" ГБ" });
    }
    else if (g_app.detailCategory == "storage")
    {
        rows.push_back({ L"Интерфейс", ToW(c.socket) });
        rows.push_back({ L"Форм-фактор", ToW(c.formFactor) });
    }
    else if (g_app.detailCategory == "psu")
    {
        rows.push_back({ L"Мощность", std::to_wstring(c.power) + L" Вт" });
        rows.push_back({ L"Форм-фактор", ToW(c.formFactor) });
    }
    else if (g_app.detailCategory == "case")
    {
        rows.push_back({ L"Форм-фактор", ToW(c.formFactor) });
    }

    rows.push_back({ L"Рейтинг", RatingW(c.rating) + L" из 10" });

    for (size_t i = 0; i < rows.size(); i++)
    {
        RECT labelRect = { pad, y + S(3), pad + S(170), y + S(25) };
        UiText(dc, rows[i].first, labelRect, Pal::Muted, g_fSmall,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

        RECT valueRect = { pad + S(180), y, pad + contentW, y + S(26) };
        UiText(dc, rows[i].second, valueRect, Pal::Text, g_fBold,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        y += S(28);

        if (i + 1 < rows.size())
        {
            RECT sep = { pad, y - S(3), pad + contentW, y - S(2) };
            HBRUSH sepBrush = CreateSolidBrush(Pal::Panel3);
            FillRect(dc, &sep, sepBrush);
            DeleteObject(sepBrush);
        }
    }

    y += S(10);
    RECT line2 = { pad, y, pad + contentW, y + 1 };
    HBRUSH lineBrush2 = CreateSolidBrush(Pal::Border);
    FillRect(dc, &line2, lineBrush2);
    DeleteObject(lineBrush2);
    y += S(14);

    RECT urlCap = { pad, y, pad + S(120), y + S(20) };
    UiText(dc, L"Ссылка на товар:", urlCap, Pal::Muted, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT urlRect = { pad + S(124), y, pad + contentW, y + S(20) };
    UiText(dc, c.reviewUrl.empty() ? L"\u2014" : ToW(c.reviewUrl), urlRect,
           c.reviewUrl.empty() ? Pal::Muted : Pal::AccentHover, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    (void)h;
}

static void PaintCompatModal(HDC dc, int w, int h)
{
    RECT titleRect = { S(24), S(18), w - S(24), S(48) };
    UiText(dc, L"Проверка совместимости", titleRect, Pal::Text, g_fH2,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    if (g_app.compatAll)
    {
        UiDrawPill(dc, S(24), S(56), L"Сборка полностью совместима", Pal::Success, Pal::SuccessSoft, g_fSmallBold, 12, 26);
    }
    else
    {
        UiDrawPill(dc, S(24), S(56), L"Обнаружены проблемы совместимости", Pal::Warning, Pal::WarningSoft, g_fSmallBold, 12, 26);
    }

    RECT editRect = { S(24), S(96), w - S(24), h - S(72) };
    UiListFrame(dc, editRect);
}

static void OpenModalWindow(const std::wstring& title, int clientW, int clientH)
{
    if (g_hModal != nullptr || g_hMain == nullptr)
    {
        return;
    }

    RECT rc = { 0, 0, clientW, clientH };
    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
    AdjustWindowRectEx(&rc, style, FALSE, WS_EX_DLGMODALFRAME);

    int winW = rc.right - rc.left;
    int winH = rc.bottom - rc.top;

    RECT owner;
    GetWindowRect(g_hMain, &owner);
    int x = owner.left + (owner.right - owner.left - winW) / 2;
    int y = owner.top + (owner.bottom - owner.top - winH) / 2;

    EnableWindow(g_hMain, FALSE);

    g_hModal = CreateWindowExW(WS_EX_DLGMODALFRAME, kModalClass, title.c_str(), style | WS_VISIBLE,
                               x, y, winW, winH, g_hMain, nullptr, g_hInst, nullptr);

    if (g_hModal == nullptr)
    {
        EnableWindow(g_hMain, TRUE);
        g_modalKind = ModalKind::None;
        return;
    }

    ShowWindow(g_hModal, SW_SHOW);
    UpdateWindow(g_hModal);
    SetForegroundWindow(g_hModal);
}

void OpenDetailsModal(AppState& app)
{
    (void)app;

    if (g_hModal != nullptr)
    {
        return;
    }

    g_modalKind = ModalKind::Details;
    OpenModalWindow(L"Подробнее о комплектующем", S(620), S(520));

    if (g_hModal != nullptr)
    {
        SetFocus(g_hModal);
    }
}

void OpenCompatModal(AppState& app)
{
    (void)app;

    if (g_hModal != nullptr)
    {
        return;
    }

    g_modalKind = ModalKind::Compat;
    OpenModalWindow(L"Совместимость сборки", S(760), S(560));

    if (g_hModal != nullptr)
    {
        SetFocus(g_hModal);
    }
}

void CloseModal()
{
    if (g_hModal == nullptr)
    {
        return;
    }

    HWND modal = g_hModal;
    g_hModal = nullptr;
    DestroyWindow(modal);
    g_modalKind = ModalKind::None;
    EnableWindow(g_hMain, TRUE);
    SetActiveWindow(g_hMain);
}

static void CreateModalControls(HWND hwnd)
{
    RECT rc;
    GetClientRect(hwnd, &rc);
    int w = rc.right;
    int h = rc.bottom;

    if (g_modalKind == ModalKind::Details)
    {
        int by = h - S(20) - S(40);
        UiButtonCreate(hwnd, ID_MODAL_BUY, L"Купить в магазине",
                       w - S(24) - S(120) - S(10) - S(196), by, S(196), S(40),
                       BtnStyle::Primary, g_app.detail.reviewUrl.empty());
        UiButtonCreate(hwnd, IDCANCEL, L"Закрыть", w - S(24) - S(120), by, S(120), S(40),
                       BtnStyle::Secondary);
    }
    else if (g_modalKind == ModalKind::Compat)
    {
        RECT editRect = { S(24), S(96), w - S(24), h - S(72) };

        HWND edit = CreateWindowExW(0, L"EDIT", L"",
                                    WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | ES_MULTILINE
                                        | ES_READONLY | ES_AUTOVSCROLL,
                                    editRect.left, editRect.top,
                                    editRect.right - editRect.left, editRect.bottom - editRect.top,
                                    hwnd, (HMENU)(INT_PTR)100, g_hInst, nullptr);

        if (edit != nullptr)
        {
            SendMessageW(edit, WM_SETFONT, (WPARAM)g_fSmall, TRUE);
            SendMessageW(edit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(S(10), S(10)));
            RefreshControlTheme(edit);

            std::wstring report;

            for (size_t i = 0; i < g_app.compatLines.size(); i++)
            {
                if (i > 0)
                {
                    report += L"\r\n";
                }

                report += ToW(g_app.compatLines[i]);
            }

            SetWindowTextW(edit, report.c_str());
        }

        UiButtonCreate(hwnd, IDCANCEL, L"Закрыть", w - S(24) - S(140), h - S(20) - S(40), S(140), S(40),
                       BtnStyle::Primary);
    }
}

static LRESULT CALLBACK ModalProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
        CreateModalControls(hwnd);
        ApplyTitleBarTheme(hwnd);
        RefreshChildControlThemes(hwnd);
        return 0;

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);

        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = CreateCompatibleBitmap(dc, rc.right > 0 ? rc.right : 1, rc.bottom > 0 ? rc.bottom : 1);
        HGDIOBJ old = SelectObject(mem, bmp);

        HBRUSH bg = CreateSolidBrush(Pal::Panel);
        FillRect(mem, &rc, bg);
        DeleteObject(bg);

        if (g_modalKind == ModalKind::Details)
        {
            PaintDetailsModal(mem, rc.right, rc.bottom);
        }
        else if (g_modalKind == ModalKind::Compat)
        {
            PaintCompatModal(mem, rc.right, rc.bottom);
        }

        BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
        SelectObject(mem, old);
        DeleteObject(bmp);
        DeleteDC(mem);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_COMMAND:
    {
        int id = LOWORD(wParam);

        if (id == IDCANCEL || id == IDOK)
        {
            CloseModal();
            return 0;
        }

        if (id == ID_MODAL_BUY)
        {
            if (openUrl(g_app.detail.reviewUrl))
            {
                CloseModal();
            }
            else
            {
                ShowToast(g_app, false, L"Не удалось открыть ссылку",
                          L"Проверьте ссылку на товар в карточке.");
            }

            return 0;
        }

        break;
    }

    case WM_DRAWITEM:
        UiPaintOwnerButton((const DRAWITEMSTRUCT*)lParam);
        return TRUE;

    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
    {
        HDC dc = (HDC)wParam;
        SetTextColor(dc, Pal::Text);
        SetBkColor(dc, Pal::Panel);
        return (LRESULT)g_brushPanel;
    }

    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE)
        {
            CloseModal();
            return 0;
        }

        break;

    case WM_CLOSE:
        CloseModal();
        return 0;

    case WM_DESTROY:
        if (g_hModal == hwnd)
        {
            g_hModal = nullptr;
            EnableWindow(g_hMain, TRUE);
        }

        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void RegisterUiClasses(HINSTANCE hInst)
{
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = SidebarProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kSidebarClass;
    RegisterClassExW(&wc);

    wc.lpfnWndProc = ToastProc;
    wc.lpszClassName = kToastClass;
    RegisterClassExW(&wc);

    wc.lpfnWndProc = ModalProc;
    wc.lpszClassName = kModalClass;
    RegisterClassExW(&wc);
}

void ReloadSaved(AppState& app)
{
    app.saved = loadSavedBuilds();
    app.savedLoaded = true;
}

void SaveAndNotify(AppState& app, const PCBuild& build)
{
    std::string message = saveBuild(build);

    if (message.rfind("Сборка сохранена", 0) == 0)
    {
        std::wstring detail = ToW(message);
        const std::wstring prefix = L"Сборка сохранена в ";

        if (detail.rfind(prefix, 0) == 0)
        {
            detail = L"Файл: " + detail.substr(prefix.size());
        }

        ShowToast(app, true, L"Сборка сохранена", detail);
        ReloadSaved(app);
    }
    else
    {
        ShowToast(app, false, L"Не удалось сохранить сборку", ToW(message));
    }
}

void OpenCompat(AppState& app, const PCBuild& build)
{
    app.compatLines.clear();
    app.compatAll = getCompatibilityReport(build, app.compatLines);
    OpenCompatModal(app);
}

void RequestRebuild()
{
    if (g_hMain != nullptr)
    {
        PostMessageW(g_hMain, WM_APP_REBUILD, 0, 0);
    }
}

static const char* kSlotLabels[7] = {
    "Процессор", "Видеокарта", "Материнская плата", "Оперативная память",
    "Накопитель", "Блок питания", "Корпус"
};

const Component* GetBuildSlot(const PCBuild& b, int slot)
{
    switch (slot)
    {
    case 0: return &b.cpu;
    case 1: return &b.gpu;
    case 2: return &b.motherboard;
    case 3: return &b.ram;
    case 4: return &b.storage;
    case 5: return &b.psu;
    case 6: return &b.pcCase;
    }

    return nullptr;
}

Component* GetBuildSlotMut(PCBuild& b, int slot)
{
    switch (slot)
    {
    case 0: return &b.cpu;
    case 1: return &b.gpu;
    case 2: return &b.motherboard;
    case 3: return &b.ram;
    case 4: return &b.storage;
    case 5: return &b.psu;
    case 6: return &b.pcCase;
    }

    return nullptr;
}

int CountBuildParts(const PCBuild& b)
{
    int count = 0;

    for (int i = 0; i < 7; i++)
    {
        const Component* c = GetBuildSlot(b, i);

        if (c != nullptr && !isComponentEmpty(*c))
        {
            count++;
        }
    }

    return count;
}

const char* SlotLabel(int slot)
{
    return (slot >= 0 && slot < 7) ? kSlotLabels[slot] : "";
}

bool SlotPrereqMet(const PCBuild& b, int slot)
{
    switch (slot)
    {
    case 2: return !isComponentEmpty(b.cpu);
    case 3: return !isComponentEmpty(b.motherboard);
    case 5: return !isComponentEmpty(b.cpu) && !isComponentEmpty(b.gpu);
    case 6: return !isComponentEmpty(b.motherboard);
    default: return true;
    }
}

bool SlotConstraintActive(const PCBuild& b, int slot)
{
    return (slot == 2 || slot == 3 || slot == 5 || slot == 6) && SlotPrereqMet(b, slot);
}

bool SlotAccepts(const PCBuild& b, int slot, const Component& c)
{
    switch (slot)
    {
    case 2: return !SlotPrereqMet(b, slot) || c.socket == b.cpu.socket;
    case 3: return !SlotPrereqMet(b, slot) || c.memoryType == b.motherboard.memoryType;
    case 5: return !SlotPrereqMet(b, slot) || c.power >= getRequiredPower(b);
    case 6: return !SlotPrereqMet(b, slot) || caseFits(c, b.motherboard);
    default: return true;
    }
}

std::string SlotConstraintHint(const PCBuild& b, int slot)
{
    if (!SlotConstraintActive(b, slot))
    {
        return "";
    }

    if (slot == 2)
    {
        return "Нужен сокет " + b.cpu.socket;
    }

    if (slot == 3)
    {
        return "Нужна память " + b.motherboard.memoryType;
    }

    if (slot == 5)
    {
        return "Нужно от " + std::to_string(getRequiredPower(b)) + " Вт";
    }

    if (slot == 6)
    {
        if (b.motherboard.formFactor == "ATX")
        {
            return "Нужен корпус ATX";
        }

        return "Подойдёт корпус mATX или ATX";
    }

    return "";
}

std::string SlotIncompatibleShort(const PCBuild& b, int slot, const Component& c)
{
    (void)c;

    if (slot == 2)
    {
        return "нужен сокет " + b.cpu.socket;
    }

    if (slot == 3)
    {
        return "нужна память " + b.motherboard.memoryType;
    }

    if (slot == 5)
    {
        return "нужно от " + std::to_string(getRequiredPower(b)) + " Вт";
    }

    if (slot == 6)
    {
        return "не подходит по форм-фактору";
    }

    return "несовместимо";
}

bool IsSlotSelectionValid(const PCBuild& b, int slot)
{
    const Component* c = GetBuildSlot(b, slot);

    if (c == nullptr || isComponentEmpty(*c) || !SlotConstraintActive(b, slot))
    {
        return true;
    }

    if (slot == 2 && !SlotAccepts(b, slot, b.motherboard))
    {
        return false;
    }

    if (slot == 3 && !SlotAccepts(b, slot, b.ram))
    {
        return false;
    }

    if (slot == 5 && !SlotAccepts(b, slot, b.psu))
    {
        return false;
    }

    if (slot == 6 && !SlotAccepts(b, slot, b.pcCase))
    {
        return false;
    }

    return true;
}

void EnsureSortedCatalogs(AppState& app)
{
    const std::vector<CatalogInfo>& cats = getCatalogs();

    if (app.sortedCatalogs.size() != cats.size())
    {
        app.sortedCatalogs.clear();

        for (size_t i = 0; i < cats.size(); i++)
        {
            app.sortedCatalogs.push_back(sortedByPrice(*cats[i].items));
        }
    }
}

std::vector<const Component*> GetShopFilteredItems(const AppState& app)
{
    std::vector<const Component*> result;

    if (app.shopNames.empty() || app.shopIndex < 0 || app.shopIndex >= (int)app.shopNames.size())
    {
        return result;
    }

    if (app.shopCategory < 0 || app.shopCategory >= (int)app.sortedCatalogs.size())
    {
        return result;
    }

    const std::string& shop = app.shopNames[app.shopIndex];

    for (const Component& c : app.sortedCatalogs[app.shopCategory])
    {
        if (c.store == shop)
        {
            result.push_back(&c);
        }
    }

    return result;
}

static const wchar_t* kFeatureTitles[4] = {
    L"Каталог", L"Конфигуратор", L"Сохранённые сборки", L"Автоподбор"
};

static const wchar_t* kFeatureDescs[4] = {
    L"64 комплектующих с ценами и рейтингом",
    L"7 слотов с проверкой совместимости",
    L"История ваших сборок в один клик",
    L"Готовая сборка под ваш бюджет"
};

static const int kFeatureIcons[4] = { 1, 2, 3, 5 };

static const wchar_t* kTileLabels[7] = {
    L"Процессор", L"Видеокарта", L"Плата", L"Память",
    L"Накопитель", L"Блок питания", L"Корпус"
};

static const wchar_t* PrereqHintText(int slot)
{
    switch (slot)
    {
    case 2: return L"Сначала выберите процессор";
    case 3: return L"Сначала выберите материнскую плату";
    case 5: return L"Сначала выберите процессор и видеокарту";
    case 6: return L"Сначала выберите материнскую плату";
    }

    return L"";
}

static RECT HomeHeroRect(int x, int y, int w)
{
    RECT r = { x, y, x + w, y + S(206) };
    return r;
}

static RECT HomeFeatureRect(int x, int y, int w, int index)
{
    int gap = S(14);
    int fw = (w - gap * 3) / 4;
    RECT r = {};
    r.left = x + (fw + gap) * index;
    r.top = y + S(220);
    r.right = r.left + fw;
    r.bottom = r.top + S(116);
    return r;
}

static RECT HomeBuildRect(int x, int y, int w)
{
    RECT r = { x, y + S(350), x + w, y + S(550) };
    return r;
}

void BuildHome(HWND host, AppState& app, int x, int y, int w, int h)
{
    (void)h;
    (void)w;

    UiButtonCreate(host, ID_HOME_START, L"Начать сборку", x + S(22), y + S(146), S(172), S(42),
                   BtnStyle::Primary);
    UiButtonCreate(host, ID_HOME_AUTO, L"Автоподбор под бюджет", x + S(194), y + S(146), S(232), S(42),
                   BtnStyle::Soft);

    for (int i = 0; i < 4; i++)
    {
        RECT r = HomeFeatureRect(x, y, w, i);
        AddHotRegion(r.left, r.top, r.right - r.left, r.bottom - r.top,
                     ID_HOME_FEAT_CATALOG + i);
    }

    RECT build = HomeBuildRect(x, y, w);
    int parts = CountBuildParts(app.builderBuild);
    bool any = parts > 0;

    UiButtonCreate(host, ID_HOME_COMPAT, L"Проверить совместимость",
                   build.right - S(22) - S(236) - S(10) - S(236), build.top + S(142),
                   S(236), S(42), BtnStyle::Secondary, !any);
    UiButtonCreate(host, ID_HOME_OPEN,
                   parts == 0 ? L"Перейти в конфигуратор" : L"Открыть конфигуратор",
                   build.right - S(22) - S(236), build.top + S(142),
                   S(236), S(42), BtnStyle::Primary);
}

void PaintHome(HDC dc, AppState& app, int x, int y, int w, int h)
{
    (void)h;

    UiPaintHeader(dc, x, y - S(70),
                  L"Добро пожаловать в BuildMate",
                  L"Подберите совместимые комплектующие, соберите ПК и сравните предложения магазинов.");

    RECT hero = HomeHeroRect(x, y, w);
    UiDrawCard(dc, hero, Pal::Panel, Pal::Border, 16);

    int saved = SaveDC(dc);
    IntersectClipRect(dc, hero.left, hero.top, hero.right, hero.bottom);

    int decoX = hero.right - S(128);
    int decoY = hero.top + S(62);

    HBRUSH decoFill = CreateSolidBrush(MixColor(Pal::Panel, Pal::AccentSoft, 0.35f));
    HPEN decoPen = CreatePen(PS_SOLID, 1, Pal::AccentSoft);
    HGDIOBJ oldBrush = SelectObject(dc, decoFill);
    HGDIOBJ oldPen = SelectObject(dc, decoPen);
    Ellipse(dc, decoX - S(150), decoY - S(150), decoX + S(150), decoY + S(150));
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(decoPen);
    DeleteObject(decoFill);

    decoPen = CreatePen(PS_SOLID, 1, Pal::AccentSoft);
    oldPen = SelectObject(dc, decoPen);
    oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
    Ellipse(dc, decoX - S(104), decoY - S(104), decoX + S(104), decoY + S(104));
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(decoPen);

    int chipX = hero.right - S(128);
    int chipY = hero.top + S(111);
    HBRUSH chipFill = CreateSolidBrush(Pal::Panel2);
    HPEN chipPen = CreatePen(PS_SOLID, S(2), Pal::BorderHi);
    oldBrush = SelectObject(dc, chipFill);
    oldPen = SelectObject(dc, chipPen);
    Ellipse(dc, chipX - S(62), chipY - S(62), chipX + S(62), chipY + S(62));
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(chipPen);
    DeleteObject(chipFill);

    UiDrawIcon(dc, 2, chipX, chipY, S(28), Pal::AccentHover, S(3));

    RestoreDC(dc, saved);

    UiDrawPill(dc, hero.left + S(22), hero.top + S(22), L"УМНАЯ СБОРКА ПК",
               Pal::AccentHover, Pal::AccentSoft, g_fSmallBold, 12, 24);

    RECT heroTitle = { hero.left + S(22), hero.top + S(52), hero.right - S(260), hero.top + S(90) };
    UiText(dc, L"Соберите идеальный компьютер", heroTitle, Pal::Text, g_fH1,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    std::vector<std::wstring> heroLines = UiWrapText(
        dc,
        L"BuildMate проверит совместимость процессора, платы, памяти, блока питания и корпуса, а также поможет уложиться в бюджет.",
        g_fSmall, S(520));

    int hy = hero.top + S(100);

    for (size_t i = 0; i < heroLines.size() && i < 2; i++)
    {
        RECT lineRect = { hero.left + S(22), hy, hero.right - S(260), hy + S(18) };
        UiText(dc, heroLines[i], lineRect, Pal::TextDim, g_fSmall,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        hy += S(18);
    }

    for (int i = 0; i < 4; i++)
    {
        RECT r = HomeFeatureRect(x, y, w, i);
        bool hover = IsHotHovered(ID_HOME_FEAT_CATALOG + i);

        UiDrawCard(dc, r, hover ? Pal::PanelHover : Pal::Panel,
                   hover ? Pal::Accent : Pal::Border, 14);

        int iconCx = r.left + S(34);
        int iconCy = r.top + S(32);

        HBRUSH iconBg = CreateSolidBrush(Pal::AccentSoft);
        HGDIOBJ oldB = SelectObject(dc, iconBg);
        HPEN iconPen = CreatePen(PS_SOLID, 1, Pal::AccentSoft);
        HGDIOBJ oldP = SelectObject(dc, iconPen);
        Ellipse(dc, iconCx - S(18), iconCy - S(18), iconCx + S(18), iconCy + S(18));
        SelectObject(dc, oldP);
        SelectObject(dc, oldB);
        DeleteObject(iconPen);
        DeleteObject(iconBg);

        UiDrawIcon(dc, kFeatureIcons[i], iconCx, iconCy, S(8), Pal::AccentHover, S(2));

        RECT titleRect = { r.left + S(16), r.top + S(53), r.right - S(12), r.top + S(75) };
        UiText(dc, kFeatureTitles[i], titleRect, Pal::Text, g_fBold,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

        std::vector<std::wstring> lines = UiWrapText(dc, kFeatureDescs[i], g_fSmall, (r.right - r.left) - S(32));
        int ly = r.top + S(76);

        for (size_t li = 0; li < lines.size() && li < 2; li++)
        {
            RECT lineRect = { r.left + S(16), ly, r.right - S(12), ly + S(17) };
            UiText(dc, lines[li], lineRect, Pal::TextDim, g_fSmall,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            ly += S(17);
        }
    }

    RECT build = HomeBuildRect(x, y, w);
    UiDrawCard(dc, build, Pal::Panel, Pal::Border, 16);

    int innerW = (build.right - build.left) - S(44);
    int titleY = build.top + S(16);

    RECT titleRect = { build.left + S(22), titleY, build.left + S(250), titleY + S(30) };
    UiText(dc, L"Текущая сборка", titleRect, Pal::Text, g_fH2,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    int parts = CountBuildParts(app.builderBuild);
    std::wstring partsStr = L"Выбрано: " + std::to_wstring(parts) + L" из 7";
    int titleW = UiMeasureText(dc, L"Текущая сборка", g_fH2);
    UiDrawPill(dc, build.left + S(22) + titleW + S(12), titleY + S(2), partsStr,
               parts == 7 ? Pal::Success : Pal::AccentHover,
               parts == 7 ? Pal::SuccessSoft : Pal::AccentSoft, g_fSmallBold, 10, 24);

    int tileGap = S(8);
    int tileW = (innerW - tileGap * 6) / 7;
    int tilesY = build.top + S(54);

    for (int i = 0; i < 7; i++)
    {
        const Component* c = GetBuildSlot(app.builderBuild, i);
        bool has = (c != nullptr && !isComponentEmpty(*c));
        bool ok = IsSlotSelectionValid(app.builderBuild, i);

        RECT tile = { build.left + S(22) + (tileW + tileGap) * i, tilesY,
                      build.left + S(22) + (tileW + tileGap) * i + tileW, tilesY + S(64) };

        UiFillRoundRect(dc, tile, S(10), has ? Pal::Panel2 : Pal::Panel3,
                        has ? (ok ? Pal::BorderHi : Pal::WarningBorder) : Pal::Border);

        RECT capRect = { tile.left + S(10), tile.top + S(6), tile.right - S(8), tile.top + S(22) };
        UiText(dc, kTileLabels[i], capRect, Pal::Muted, g_fSmall,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

        if (has)
        {
            RECT nameRect = { tile.left + S(10), tile.top + S(23), tile.right - S(8), tile.top + S(43) };
            UiText(dc, UiEllipsize(dc, ToW(c->name), g_fBold, tileW - S(20)), nameRect,
                   ok ? Pal::Text : Pal::Warning, g_fBold,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

            RECT priceRect = { tile.left + S(10), tile.top + S(43), tile.right - S(8), tile.top + S(59) };
            UiText(dc, Money(c->price), priceRect, ok ? Pal::AccentHover : Pal::Warning, g_fSmall,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        }
        else
        {
            RECT emptyRect = { tile.left + S(10), tile.top + S(27), tile.right - S(8), tile.top + S(47) };
            UiText(dc, L"не выбран", emptyRect, Pal::Muted, g_fSmall,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }
    }

    RECT totalRect = { build.left + S(22), build.top + S(132), build.left + S(300), build.top + S(166) };
    UiText(dc, Money(getBuildTotal(app.builderBuild)), totalRect,
           parts > 0 ? Pal::AccentHover : Pal::Muted, g_fPrice,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
}

static RECT CatalogLeftRect(int x, int y, int w, int h)
{
    (void)w;
    RECT r = { x, y, x + S(236), y + h };
    return r;
}

static RECT CatalogListRect(int x, int y, int w, int h)
{
    RECT r = { x + S(236) + S(14), y + S(40), x + w, y + h - S(44) };
    return r;
}

static std::wstring CategoryButtonLabel(int index)
{
    const std::vector<CatalogInfo>& cats = getCatalogs();
    int count = (int)g_app.sortedCatalogs[index].size();
    return ToW(cats[index].title) + L"  (" + std::to_wstring(count) + L")";
}

void BuildCatalog(HWND host, AppState& app, int x, int y, int w, int h)
{
    EnsureSortedCatalogs(app);
    const std::vector<CatalogInfo>& cats = getCatalogs();

    if (app.catalogCategory < 0 || app.catalogCategory >= (int)cats.size())
    {
        app.catalogCategory = 0;
    }

    app.catalogSelected = -1;

    for (int i = 0; i < 7; i++)
    {
        UiButtonCreate(host, ID_CAT_CAT_BASE + i, CategoryButtonLabel(i),
                       x + S(12), y + S(12) + i * S(48), S(212), S(40),
                       app.catalogCategory == i ? BtnStyle::Soft : BtnStyle::Secondary);
    }

    RECT listRect = CatalogListRect(x, y, w, h);
    int listW = listRect.right - listRect.left;
    int listH = listRect.bottom - listRect.top;

    HWND list = UiListCreate(host, ID_CAT_LIST, listRect.left, listRect.top, listW, listH);

    if (list != nullptr)
    {
        int nameW = listW * 31 / 100;
        int specW = listW * 30 / 100;
        int storeW = listW * 14 / 100;
        int ratingW = listW * 10 / 100;
        int priceW = listW - nameW - specW - storeW - ratingW - S(4);

        UiListAddColumn(list, 0, L"Комплектующее", nameW);
        UiListAddColumn(list, 1, L"Характеристики", specW);
        UiListAddColumn(list, 2, L"Магазин", storeW);
        UiListAddColumn(list, 3, L"Рейтинг", ratingW);
        UiListAddColumn(list, 4, L"Цена", priceW);

        const CatalogInfo& cat = cats[app.catalogCategory];
        const std::vector<Component>& items = app.sortedCatalogs[app.catalogCategory];

        for (int i = 0; i < (int)items.size(); i++)
        {
            const Component& c = items[i];
            std::vector<std::wstring> cols = {
                ToW(c.name),
                SpecsW(c, cat.key),
                ToW(c.store),
                RatingW(c.rating),
                Money(c.price)
            };
            UiListAddRow(list, i, cols, (LPARAM)i);
        }
    }

    UiButtonCreate(host, ID_CAT_DETAILS, L"Подробнее",
                   listRect.right - S(110) - S(10) - S(130), listRect.bottom + S(6),
                   S(130), S(36), BtnStyle::Secondary, true, Pal::Bg);
    UiButtonCreate(host, ID_CAT_BUY, L"Купить",
                   listRect.right - S(110), listRect.bottom + S(6),
                   S(110), S(36), BtnStyle::Soft, true, Pal::Bg);
}

void PaintCatalog(HDC dc, AppState& app, int x, int y, int w, int h)
{
    EnsureSortedCatalogs(app);
    const std::vector<CatalogInfo>& cats = getCatalogs();

    if (app.catalogCategory < 0 || app.catalogCategory >= (int)cats.size())
    {
        app.catalogCategory = 0;
    }

    UiPaintHeader(dc, x, y - S(70),
                  L"Каталог комплектующих",
                  L"Все комплектующие отсортированы по цене — изучайте характеристики и выбирайте подходящий вариант.");

    RECT left = CatalogLeftRect(x, y, w, h);
    UiDrawCard(dc, left, Pal::Panel, Pal::Border, 16);

    int totalItems = 0;

    for (int i = 0; i < 7; i++)
    {
        totalItems += (int)app.sortedCatalogs[i].size();
    }

    RECT footer = { left.left + S(18), left.bottom - S(32), left.right - S(12), left.bottom - S(12) };
    UiText(dc, L"Всего в каталоге: " + std::to_wstring(totalItems), footer, Pal::Muted, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT listRect = CatalogListRect(x, y, w, h);

    RECT headRect = { listRect.left, y, listRect.right - S(160), y + S(28) };
    UiText(dc, ToW(cats[app.catalogCategory].title), headRect, Pal::Text, g_fH2,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    RECT countRect = { listRect.right - S(200), y + S(4), listRect.right, y + S(26) };
    UiText(dc, L"Найдено: " + std::to_wstring(app.sortedCatalogs[app.catalogCategory].size()),
           countRect, Pal::Muted, g_fSmall,
           DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    UiListFrame(dc, listRect);

    RECT hintRect = { listRect.left, listRect.bottom + S(10), listRect.right - S(260), listRect.bottom + S(34) };
    UiText(dc, L"Выберите строку, чтобы посмотреть подробности.",
           hintRect, Pal::Muted, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
}

static RECT BuilderLeftRect(int x, int y, int w, int h)
{
    RECT r = { x, y, x + w - S(352) - S(14), y + h };
    return r;
}

static RECT BuilderRightRect(int x, int y, int w, int h)
{
    RECT r = { x + w - S(352), y, x + w, y + h };
    return r;
}

static RECT BuilderRowRect(RECT left, int index)
{
    int top = left.top + S(48) + index * (S(62) + S(4));
    RECT r = { left.left + S(14), top, left.right - S(14), top + S(62) };
    return r;
}

void BuildBuilder(HWND host, AppState& app, int x, int y, int w, int h)
{
    EnsureSortedCatalogs(app);
    PCBuild& build = app.builderBuild;
    RECT left = BuilderLeftRect(x, y, w, h);
    RECT right = BuilderRightRect(x, y, w, h);

    for (int slot = 0; slot < 7; slot++)
    {
        RECT row = BuilderRowRect(left, slot);
        const Component* current = GetBuildSlot(build, slot);
        bool hasCurrent = (current != nullptr && !isComponentEmpty(*current));

        int comboW = (row.right - row.left) - S(20) - S(36);
        HWND combo = UiComboCreate(host, ID_BLD_COMBO_BASE + slot,
                                   row.left + S(10), row.top + S(28), comboW, S(220));

        if (combo == nullptr)
        {
            continue;
        }

        SendMessageW(combo, CB_SETDROPPEDWIDTH, S(620), 0);
        UiComboAdd(combo, L"\u2014  Не выбран \u2014", 0);

        int selected = 0;
        const std::vector<Component>& items = app.sortedCatalogs[slot];

        for (int i = 0; i < (int)items.size(); i++)
        {
            const Component& c = items[i];
            std::wstring label = ToW(c.name) + L"  \u2014  " + Money(c.price);

            if (!SlotAccepts(build, slot, c))
            {
                label += L"   \u00b7   " + ToW(SlotIncompatibleShort(build, slot, c));
            }

            UiComboAdd(combo, label, (LPARAM)(i + 1));

            if (hasCurrent && current->name == c.name)
            {
                selected = i + 1;
            }
        }

        SendMessageW(combo, CB_SETCURSEL, (WPARAM)selected, 0);

        UiButtonCreate(host, ID_BLD_CLEAR_BASE + slot, L"\u2715",
                       row.right - S(10) - S(28), row.top + S(28), S(28), S(26),
                       BtnStyle::Secondary, !hasCurrent, Pal::Panel2);
    }

    int parts = CountBuildParts(build);
    int invalidSlots = 0;

    for (int slot = 0; slot < 7; slot++)
    {
        if (!IsSlotSelectionValid(build, slot))
        {
            invalidSlots++;
        }
    }

    std::vector<std::string> compatLines;
    bool compatAll = getCompatibilityReport(build, compatLines);
    bool canSave = (parts == 7) && compatAll && invalidSlots == 0;
    int innerW = (right.right - right.left) - S(40);

    UiButtonCreate(host, ID_BLD_SAVE, L"Сохранить сборку",
                   right.left + S(20), right.top + S(424), innerW, S(44),
                   BtnStyle::Primary, !canSave);
    UiButtonCreate(host, ID_BLD_CHECK, L"Проверить совместимость",
                   right.left + S(20), right.top + S(476), innerW, S(40),
                   BtnStyle::Secondary, parts == 0);
    UiButtonCreate(host, ID_BLD_CLEAR, L"Очистить сборку",
                   right.left + S(20), right.top + S(524), innerW, S(36),
                   BtnStyle::Danger, parts == 0);
}

void PaintBuilder(HDC dc, AppState& app, int x, int y, int w, int h)
{
    EnsureSortedCatalogs(app);
    const PCBuild& build = app.builderBuild;
    RECT left = BuilderLeftRect(x, y, w, h);
    RECT right = BuilderRightRect(x, y, w, h);

    UiPaintHeader(dc, x, y - S(70),
                  L"Конфигуратор сборки",
                  L"Выберите комплектующие по слотам — BuildMate сразу проверит совместимость и посчитает стоимость.");

    UiDrawCard(dc, left, Pal::Panel, Pal::Border, 16);

    int parts = CountBuildParts(build);

    RECT titleRect = { left.left + S(18), left.top + S(14), left.right - S(150), left.top + S(42) };
    UiText(dc, L"Комплектующие", titleRect, Pal::Text, g_fH2,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT pickedRect = { left.right - S(180), left.top + S(20), left.right - S(18), left.top + S(40) };
    UiText(dc, L"Выбрано: " + std::to_wstring(parts) + L" из 7", pickedRect, Pal::Muted, g_fSmall,
           DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    for (int slot = 0; slot < 7; slot++)
    {
        RECT row = BuilderRowRect(left, slot);
        const Component* current = GetBuildSlot(build, slot);
        bool hasCurrent = (current != nullptr && !isComponentEmpty(*current));
        bool valid = IsSlotSelectionValid(build, slot);
        bool prereq = SlotPrereqMet(build, slot);
        bool constrained = (slot == 2 || slot == 3 || slot == 5 || slot == 6);

        UiFillRoundRect(dc, row, S(10), Pal::Panel2,
                        valid ? Pal::Border : Pal::WarningBorder);

        RECT badge = { row.left + S(10), row.top + S(8), row.left + S(32), row.top + S(28) };
        UiFillRoundRect(dc, badge, S(6), hasCurrent ? Pal::AccentSoft : Pal::Panel3,
                        hasCurrent ? Pal::AccentSoft : Pal::Panel3);

        RECT numRect = badge;
        UiText(dc, std::to_wstring(slot + 1), numRect,
               hasCurrent ? Pal::AccentHover : Pal::Muted, g_fSmallBold,
               DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

        RECT labelRect = { row.left + S(40), row.top + S(4), row.right - S(200), row.top + S(26) };
        UiText(dc, ToW(SlotLabel(slot)), labelRect, Pal::Text, g_fBold,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

        std::wstring hint;
        COLORREF hintFg = Pal::AccentHover;
        COLORREF hintBg = Pal::AccentSoft;

        if (hasCurrent && !valid)
        {
            hint = L"несовместимо";
            hintFg = Pal::Warning;
            hintBg = Pal::WarningSoft;
        }
        else if (constrained)
        {
            if (prereq)
            {
                hint = ToW(SlotConstraintHint(build, slot));
            }
            else
            {
                hint = PrereqHintText(slot);
                hintFg = Pal::Muted;
                hintBg = Pal::Panel3;
            }
        }

        if (!hint.empty())
        {
            int pillW = UiPillWidth(dc, hint, g_fSmallBold, 9);
            UiDrawPill(dc, row.right - S(10) - pillW, row.top + S(7), hint,
                       hintFg, hintBg, g_fSmallBold, 9, 21);
        }
    }

    UiDrawCard(dc, right, Pal::Panel, Pal::Border, 16);

    int px = right.left + S(20);
    int innerW = (right.right - right.left) - S(40);
    int sy = right.top + S(18);

    RECT sumTitle = { px, sy, px + innerW - S(80), sy + S(28) };
    UiText(dc, L"Ваша сборка", sumTitle, Pal::Text, g_fH2,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    std::wstring partsStr = std::to_wstring(parts) + L" из 7";
    int pillW = UiPillWidth(dc, partsStr, g_fSmallBold, 9);
    UiDrawPill(dc, px + innerW - pillW, sy + S(2), partsStr,
               parts == 7 ? Pal::Success : Pal::TextDim,
               parts == 7 ? Pal::SuccessSoft : Pal::Panel3, g_fSmallBold, 9, 22);

    int total = 0;
    int invalidSlots = 0;
    int ry = sy + S(42);
    const int rowH = S(33);

    for (int slot = 0; slot < 7; slot++)
    {
        const Component* c = GetBuildSlot(build, slot);
        bool has = (c != nullptr && !isComponentEmpty(*c));
        bool valid = IsSlotSelectionValid(build, slot);

        if (has)
        {
            total += c->price;
        }

        if (!valid)
        {
            invalidSlots++;
        }

        RECT labelRect = { px, ry, px + innerW, ry + S(15) };
        UiText(dc, ToW(SlotLabel(slot)), labelRect, Pal::Muted, g_fSmall,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

        if (has)
        {
            std::wstring priceStr = Money(c->price);
            int priceW = UiMeasureText(dc, priceStr, g_fSmall);
            RECT nameRect = { px, ry + S(15), px + innerW - priceW - S(8), ry + rowH - S(1) };
            UiText(dc, UiEllipsize(dc, ToW(c->name), g_fBody, innerW - priceW - S(8)), nameRect,
                   valid ? Pal::Text : Pal::Warning, g_fBody,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

            RECT priceRect = { px + innerW - priceW, ry + S(15), px + innerW, ry + rowH - S(1) };
            UiText(dc, priceStr, priceRect, valid ? Pal::TextDim : Pal::Warning, g_fSmall,
                   DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }
        else
        {
            RECT emptyRect = { px, ry + S(15), px + innerW, ry + rowH - S(1) };
            UiText(dc, L"не выбран", emptyRect, Pal::Muted, g_fBody,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }

        if (slot < 6)
        {
            RECT sep = { px, ry + rowH - S(1), px + innerW, ry + rowH };
            HBRUSH sepBrush = CreateSolidBrush(Pal::Panel3);
            FillRect(dc, &sep, sepBrush);
            DeleteObject(sepBrush);
        }

        ry += rowH;
    }

    RECT divider = { px, ry + S(4), px + innerW, ry + S(5) };
    HBRUSH divBrush = CreateSolidBrush(Pal::Border);
    FillRect(dc, &divider, divBrush);
    DeleteObject(divBrush);

    RECT totalCap = { px, ry + S(12), px + innerW, ry + S(28) };
    UiText(dc, L"Сумма комплектующих", totalCap, Pal::Muted, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT totalRect = { px, ry + S(28), px + innerW, ry + S(58) };
    UiText(dc, Money(total), totalRect, total > 0 ? Pal::AccentHover : Pal::Muted, g_fPrice,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    std::vector<std::string> compatLines;
    bool compatAll = getCompatibilityReport(build, compatLines);
    bool canSave = (parts == 7) && compatAll && invalidSlots == 0;

    COLORREF accent = Pal::Accent;
    COLORREF bg = Pal::Panel2;
    std::wstring statusTitle = L"Сборка не завершена";
    std::wstring statusSub = L"Выбрано " + std::to_wstring(parts) + L" из 7 комплектующих";
    int kind = 0;

    if (parts == 7 && canSave)
    {
        accent = Pal::Success;
        bg = Pal::SuccessSoft;
        statusTitle = L"Сборка совместима";
        statusSub = L"Все 7 комплектующих на месте";
        kind = 1;
    }
    else if (invalidSlots > 0)
    {
        accent = Pal::Warning;
        bg = Pal::WarningSoft;
        statusTitle = L"Есть несовместимости";
        statusSub = L"Исправьте выделенные слоты";
        kind = 2;
    }

    RECT status = { px, right.top + S(356), px + innerW, right.top + S(410) };
    UiDrawStatusCard(dc, status, accent, bg, statusTitle, statusSub, kind);
}

static std::wstring BuildSummaryLine(const PCBuild& build, int parts)
{
    if (parts == 0)
    {
        return L"Пустая сборка";
    }

    std::vector<std::wstring> names;

    for (int slot = 0; slot < 7; slot++)
    {
        const Component* c = GetBuildSlot(build, slot);

        if (c != nullptr && !isComponentEmpty(*c))
        {
            names.push_back(ToW(c->name));
        }
    }

    std::wstring line;

    for (size_t i = 0; i < names.size() && i < 2; i++)
    {
        if (i > 0)
        {
            line += L" \u00b7 ";
        }

        line += names[i];
    }

    if (names.size() > 2)
    {
        line += L" \u00b7 и ещё " + std::to_wstring(names.size() - 2) + L" компл.";
    }

    return line;
}

static int ComputeBuildTotal(const PCBuild& build, int& knownCount, bool& allKnown)
{
    int total = 0;
    knownCount = 0;
    allKnown = true;

    for (int slot = 0; slot < 7; slot++)
    {
        const Component* c = GetBuildSlot(build, slot);

        if (c == nullptr || isComponentEmpty(*c))
        {
            continue;
        }

        if (c->price >= 0)
        {
            total += c->price;
            knownCount++;
        }
        else
        {
            allKnown = false;
        }
    }

    return total;
}

static std::wstring QuickBudgetLabel(int value)
{
    std::wstring label = Money(value);
    size_t pos = label.rfind(L" руб.");

    if (pos != std::wstring::npos)
    {
        label = label.substr(0, pos);
    }

    return label;
}

static void DrawIconCircle(HDC dc, int cx, int cy, int radius, int icon, int iconHalf)
{
    HBRUSH fill = CreateSolidBrush(Pal::AccentSoft);
    HGDIOBJ oldBrush = SelectObject(dc, fill);
    HPEN pen = CreatePen(PS_SOLID, S(1), MixColor(Pal::Accent, Pal::AccentSoft, 0.45f));
    HGDIOBJ oldPen = SelectObject(dc, pen);
    Ellipse(dc, cx - radius, cy - radius, cx + radius, cy + radius);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(pen);
    DeleteObject(fill);

    UiDrawIcon(dc, icon, cx, cy, iconHalf, Pal::AccentLight, S(2));
}

static void DrawHLine(HDC dc, int x1, int x2, int y, COLORREF color)
{
    RECT line = { x1, y, x2, y + 1 };
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(dc, &line, brush);
    DeleteObject(brush);
}

static RECT SavedListRect(int x, int y, int w, int h)
{
    RECT r = { x, y + S(40), x + w, y + h - S(56) };
    return r;
}

void BuildSaved(HWND host, AppState& app, int x, int y, int w, int h)
{
    if (!app.savedLoaded)
    {
        ReloadSaved(app);
    }

    UiButtonCreate(host, ID_SAVED_REFRESH, L"Обновить список",
                   x + w - S(176), y - S(68), S(176), S(36),
                   BtnStyle::Secondary, false, Pal::Bg);

    if (app.saved.openFailed)
    {
        UiButtonCreate(host, ID_SAVED_RETRY, L"Обновить список",
                       x + S(24), y + S(160), S(190), S(40), BtnStyle::Primary);
        return;
    }

    if (app.saved.builds.empty())
    {
        HDC dc = GetDC(host);
        std::wstring desc = app.saved.skipped > 0
            ? L"В файле сохранений не нашлось корректных сборок (пропущено строк: "
                + std::to_wstring(app.saved.skipped)
                + L"). Соберите конфигурацию в конфигураторе или воспользуйтесь автоподбором."
            : L"Соберите конфигурацию в конфигураторе или воспользуйтесь автоподбором под бюджет — готовую сборку можно сохранить одной кнопкой.";
        std::vector<std::wstring> lines = UiWrapText(dc, desc, g_fBody, S(560));
        ReleaseDC(host, dc);

        int cx = x + w / 2;
        int by = y + S(104) + S(102) + (int)lines.size() * S(22) + S(20);

        UiButtonCreate(host, ID_SAVED_EMPTY_BUILDER, L"Открыть конфигуратор",
                       cx - S(228), by, S(220), S(44), BtnStyle::Primary);
        UiButtonCreate(host, ID_SAVED_EMPTY_AUTO, L"Автоподбор под бюджет",
                       cx + S(8), by, S(220), S(44), BtnStyle::Soft);
        return;
    }

    int count = (int)app.saved.builds.size();

    if (app.savedSelected >= count)
    {
        app.savedSelected = -1;
    }

    RECT listRect = SavedListRect(x, y, w, h);
    int listW = listRect.right - listRect.left;
    int listH = listRect.bottom - listRect.top;

    HWND list = UiListCreate(host, ID_SAVED_LIST, listRect.left, listRect.top, listW, listH);

    if (list != nullptr)
    {
        int dateW = S(220);
        int partsW = S(84);
        int priceW = S(146);
        int summaryW = listW - dateW - partsW - priceW - S(4);

        UiListAddColumn(list, 0, L"Дата сохранения", dateW);
        UiListAddColumn(list, 1, L"Состав", summaryW);
        UiListAddColumn(list, 2, L"Деталей", partsW);
        UiListAddColumn(list, 3, L"Стоимость", priceW);

        for (int i = 0; i < count; i++)
        {
            const SavedBuild& sb = app.saved.builds[i];
            int parts = CountBuildParts(sb.build);
            int knownCount = 0;
            bool allKnown = true;
            int total = ComputeBuildTotal(sb.build, knownCount, allKnown);

            std::vector<std::wstring> cols = {
                ToW(sb.dateTime),
                BuildSummaryLine(sb.build, parts),
                std::to_wstring(parts) + L" из 7",
                allKnown ? Money(total) : L"цена неизвестна"
            };
            UiListAddRow(list, i, cols, (LPARAM)i);
        }

        if (app.savedSelected >= 0)
        {
            ListView_SetItemState(list, app.savedSelected,
                                  LVIS_SELECTED | LVIS_FOCUSED,
                                  LVIS_SELECTED | LVIS_FOCUSED);
            ListView_EnsureVisible(list, app.savedSelected, FALSE);
        }
    }

    UiButtonCreate(host, ID_SAVED_OPEN, L"Открыть сборку",
                   x + w - S(190), y + h - S(44), S(190), S(40),
                   BtnStyle::Primary, app.savedSelected < 0, Pal::Bg);
}

void PaintSaved(HDC dc, AppState& app, int x, int y, int w, int h)
{
    UiPaintHeader(dc, x, y - S(70),
                  L"Сохранённые сборки",
                  L"Здесь хранятся собранные вами конфигурации — откройте любую, чтобы посмотреть состав, цены и совместимость.");

    if (app.saved.openFailed)
    {
        RECT card = { x, y, x + w, y + S(220) };
        UiDrawCard(dc, card, Pal::Panel, Pal::WarningBorder, 16);

        int icx = x + S(46);
        int icy = y + S(46);
        int r = S(18);
        HBRUSH circle = CreateSolidBrush(Pal::WarningSoft);
        HGDIOBJ oldBrush = SelectObject(dc, circle);
        HPEN pen = CreatePen(PS_SOLID, S(1), Pal::WarningBorder);
        HGDIOBJ oldPen = SelectObject(dc, pen);
        Ellipse(dc, icx - r, icy - r, icx + r, icy + r);
        SelectObject(dc, oldPen);
        SelectObject(dc, oldBrush);
        DeleteObject(pen);
        DeleteObject(circle);

        HPEN mark = CreatePen(PS_SOLID, S(2), Pal::Warning);
        HGDIOBJ old = SelectObject(dc, mark);
        MoveToEx(dc, icx, icy - S(7), nullptr);
        LineTo(dc, icx, icy + S(2));
        SelectObject(dc, old);
        DeleteObject(mark);

        HBRUSH dot = CreateSolidBrush(Pal::Warning);
        oldBrush = SelectObject(dc, dot);
        Ellipse(dc, icx - S(2), icy + S(5), icx + S(2), icy + S(9));
        SelectObject(dc, oldBrush);
        DeleteObject(dot);

        RECT titleRect = { x + S(78), y + S(28), x + w - S(24), y + S(62) };
        UiText(dc, L"Не удалось открыть файл сохранений", titleRect, Pal::Text, g_fH2,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

        std::vector<std::wstring> lines = UiWrapText(
            dc,
            L"Файл buildmate_save.txt существует, но его не удалось прочитать. Проверьте права доступа к файлу и папке программы, затем нажмите «Обновить список».",
            g_fBody, w - S(48));

        int ly = y + S(78);

        for (size_t i = 0; i < lines.size() && i < 3; i++)
        {
            RECT lineRect = { x + S(24), ly, x + w - S(24), ly + S(22) };
            UiText(dc, lines[i], lineRect, Pal::TextDim, g_fBody,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            ly += S(22);
        }

        return;
    }

    if (app.saved.builds.empty())
    {
        RECT card = { x, y, x + w, y + h };
        UiDrawCard(dc, card, Pal::Panel, Pal::Border, 16);

        int cx = x + w / 2;
        int cy = y + S(104);
        DrawIconCircle(dc, cx, cy, S(44), 3, S(18));

        RECT titleRect = { x + S(24), cy + S(64), x + w - S(24), cy + S(96) };
        UiText(dc, L"Сохранённых сборок пока нет", titleRect, Pal::Text, g_fH2,
               DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

        std::wstring desc = app.saved.skipped > 0
            ? L"В файле сохранений не нашлось корректных сборок (пропущено строк: "
                + std::to_wstring(app.saved.skipped)
                + L"). Соберите конфигурацию в конфигураторе или воспользуйтесь автоподбором."
            : L"Соберите конфигурацию в конфигураторе или воспользуйтесь автоподбором под бюджет — готовую сборку можно сохранить одной кнопкой.";
        std::vector<std::wstring> lines = UiWrapText(dc, desc, g_fBody, S(560));

        int ly = cy + S(102);

        for (const std::wstring& line : lines)
        {
            RECT lineRect = { x + S(24), ly, x + w - S(24), ly + S(22) };
            UiText(dc, line, lineRect, Pal::TextDim, g_fBody,
                   DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            ly += S(22);
        }

        if (app.saved.skipped > 0)
        {
            RECT skippedRect = { x + S(24), y + h - S(46), x + w - S(24), y + h - S(24) };
            UiText(dc, L"Пропущено повреждённых строк: " + std::to_wstring(app.saved.skipped),
                   skippedRect, Pal::Warning, g_fSmall,
                   DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }

        return;
    }

    int count = (int)app.saved.builds.size();
    std::wstring countStr = L"Сохранено сборок: " + std::to_wstring(count);
    RECT countRect = { x, y, x + S(400), y + S(24) };
    UiText(dc, countStr, countRect, Pal::Text, g_fBold,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    int stripX = x + UiMeasureText(dc, countStr, g_fBold) + S(12);

    if (app.saved.skipped > 0)
    {
        UiDrawPill(dc, stripX, y + S(1),
                   L"Пропущено строк: " + std::to_wstring(app.saved.skipped),
                   Pal::Warning, Pal::WarningSoft, g_fSmallBold, 10, 23);
    }

    RECT listRect = SavedListRect(x, y, w, h);
    UiListFrame(dc, listRect);

    RECT pathRect = { x, y + h - S(40), x + w - S(210), y + h - S(18) };
    UiText(dc, ToW(getSaveFilePath()), pathRect, Pal::Muted, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
}

static RECT SavedDetailLeftRect(int x, int y, int w, int h)
{
    RECT r = { x, y, x + w - S(364), y + h };
    return r;
}

static RECT SavedDetailRightRect(int x, int y, int w, int h)
{
    RECT r = { x + w - S(350), y, x + w, y + h };
    return r;
}

static RECT SavedDetailRowRect(RECT left, int slot)
{
    int top = left.top + S(48) + slot * S(68);
    RECT r = { left.left + S(18), top, left.right - S(18), top + S(64) };
    return r;
}

void BuildSavedDetail(HWND host, AppState& app, int x, int y, int w, int h)
{
    if (app.savedDetailIndex < 0 || app.savedDetailIndex >= (int)app.saved.builds.size())
    {
        app.screen = Screen::Saved;
        RequestRebuild();
        return;
    }

    EnsureSortedCatalogs(app);
    const SavedBuild& sb = app.saved.builds[app.savedDetailIndex];
    const PCBuild& build = sb.build;

    UiButtonCreate(host, ID_SD_BACK, L"\u2190  К списку",
                   x + w - S(176), y - S(68), S(176), S(36),
                   BtnStyle::Secondary, false, Pal::Bg);

    RECT left = SavedDetailLeftRect(x, y, w, h);
    RECT right = SavedDetailRightRect(x, y, w, h);

    for (int slot = 0; slot < 7; slot++)
    {
        const Component* c = GetBuildSlot(build, slot);

        if (c == nullptr || isComponentEmpty(*c) || c->reviewUrl.empty())
        {
            continue;
        }

        RECT row = SavedDetailRowRect(left, slot);
        UiButtonCreate(host, ID_SD_BUY_BASE + slot, L"Купить",
                       row.right - S(12) - S(82), row.top + S(17), S(82), S(32),
                       BtnStyle::Soft, false, Pal::Panel2);
    }

    int parts = CountBuildParts(build);

    UiButtonCreate(host, ID_SD_CHECK, L"Проверить совместимость",
                   right.left + S(20), right.bottom - S(132), S(310), S(42),
                   BtnStyle::Primary, parts == 0);
    UiButtonCreate(host, ID_SD_TO_BUILDER, L"Открыть в конфигураторе",
                   right.left + S(20), right.bottom - S(80), S(310), S(40),
                   BtnStyle::Secondary);
}

void PaintSavedDetail(HDC dc, AppState& app, int x, int y, int w, int h)
{
    if (app.savedDetailIndex < 0 || app.savedDetailIndex >= (int)app.saved.builds.size())
    {
        return;
    }

    EnsureSortedCatalogs(app);
    const std::vector<CatalogInfo>& cats = getCatalogs();
    const SavedBuild& sb = app.saved.builds[app.savedDetailIndex];
    const PCBuild& build = sb.build;

    UiPaintHeader(dc, x, y - S(70),
                  L"Сборка от " + ToW(sb.dateTime),
                  L"Сохранённая конфигурация: состав, актуальные цены и проверка совместимости.");

    RECT left = SavedDetailLeftRect(x, y, w, h);
    RECT right = SavedDetailRightRect(x, y, w, h);

    int parts = CountBuildParts(build);
    int knownCount = 0;
    bool allKnown = true;
    int totalKnown = ComputeBuildTotal(build, knownCount, allKnown);

    UiDrawCard(dc, left, Pal::Panel, Pal::Border, 16);

    RECT titleRect = { left.left + S(18), left.top + S(14), left.right - S(150), left.top + S(42) };
    UiText(dc, L"Комплектующие", titleRect, Pal::Text, g_fH2,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT pickedRect = { left.right - S(180), left.top + S(20), left.right - S(18), left.top + S(40) };
    UiText(dc, L"Позиций: " + std::to_wstring(parts) + L" из 7", pickedRect, Pal::Muted, g_fSmall,
           DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    for (int slot = 0; slot < 7; slot++)
    {
        const Component* c = GetBuildSlot(build, slot);
        bool has = (c != nullptr && !isComponentEmpty(*c));
        bool known = has && c->price >= 0;

        RECT row = SavedDetailRowRect(left, slot);
        UiFillRoundRect(dc, row, S(10), Pal::Panel2, Pal::Panel2);

        RECT badge = { row.left + S(12), row.top + S(14), row.left + S(34), row.top + S(34) };
        UiFillRoundRect(dc, badge, S(6), has ? Pal::AccentSoft : Pal::Panel3,
                        has ? Pal::AccentSoft : Pal::Panel3);

        RECT numRect = badge;
        UiText(dc, std::to_wstring(slot + 1), numRect, has ? Pal::AccentHover : Pal::Muted,
               g_fSmallBold, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

        int tx = row.left + S(44);
        bool hasUrl = has && !c->reviewUrl.empty();
        int buyReserve = hasUrl ? S(96) : 0;
        int priceRight = row.right - S(12) - buyReserve;
        int textMax = priceRight - tx - S(8);

        RECT labelRect = { tx, row.top + S(6), priceRight - S(8), row.top + S(22) };
        UiText(dc, ToW(SlotLabel(slot)), labelRect, Pal::Muted, g_fSmall,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

        if (has)
        {
            RECT nameRect = { tx, row.top + S(22), priceRight - S(8), row.top + S(42) };
            UiText(dc, UiEllipsize(dc, ToW(c->name), g_fBold, textMax), nameRect,
                   known ? Pal::Text : Pal::Warning, g_fBold,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

            std::wstring sub = known
                ? SpecsW(*c, cats[slot].key)
                : L"Комплектующее отсутствует в текущем каталоге — цена неизвестна";

            RECT subRect = { tx, row.top + S(42), priceRight - S(8), row.top + S(60) };
            UiText(dc, UiEllipsize(dc, sub, g_fSmall, textMax), subRect,
                   known ? Pal::Muted : Pal::Warning, g_fSmall,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

            RECT priceRect = { priceRight - S(150), row.top + S(22), priceRight, row.top + S(42) };
            UiText(dc, known ? Money(c->price) : L"цена неизвестна", priceRect,
                   known ? Pal::AccentHover : Pal::Warning, known ? g_fBold : g_fSmallBold,
                   DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        }
        else
        {
            RECT emptyRect = { tx, row.top + S(24), priceRight - S(8), row.top + S(44) };
            UiText(dc, L"не выбран", emptyRect, Pal::Muted, g_fBody,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }
    }

    UiDrawCard(dc, right, Pal::Panel, Pal::Border, 16);

    int px = right.left + S(20);
    int iw = (right.right - right.left) - S(40);
    int sy = right.top + S(18);

    RECT sumTitle = { px, sy, px + iw - S(80), sy + S(28) };
    UiText(dc, L"Сводка", sumTitle, Pal::Text, g_fH2,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    std::wstring partsStr = std::to_wstring(parts) + L" из 7";
    int pillW = UiPillWidth(dc, partsStr, g_fSmallBold, 9);
    UiDrawPill(dc, px + iw - pillW, sy + S(2), partsStr,
               parts == 7 ? Pal::Success : Pal::TextDim,
               parts == 7 ? Pal::SuccessSoft : Pal::Panel3, g_fSmallBold, 9, 22);

    int ry = sy + S(36);

    RECT dateRect = { px, ry, px + iw, ry + S(20) };
    UiText(dc, L"Дата сохранения: " + ToW(sb.dateTime), dateRect, Pal::TextDim, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    ry += S(24);
    DrawHLine(dc, px, px + iw, ry, Pal::Border);
    ry += S(12);

    RECT capRect = { px, ry, px + iw, ry + S(16) };
    UiText(dc, L"Итоговая стоимость", capRect, Pal::Muted, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    ry += S(17);

    if (allKnown)
    {
        RECT totalRect = { px, ry, px + iw, ry + S(34) };
        UiText(dc, Money(totalKnown), totalRect, Pal::AccentHover, g_fPrice,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        ry += S(38);
    }
    else
    {
        RECT totalRect = { px, ry, px + iw, ry + S(34) };
        UiText(dc, L"неизвестна", totalRect, Pal::Warning, g_fPrice,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        ry += S(36);

        std::vector<std::wstring> noteLines = UiWrapText(
            dc, L"Часть деталей не найдена в текущем каталоге, поэтому полная стоимость неизвестна.",
            g_fSmall, iw);

        for (size_t i = 0; i < noteLines.size() && i < 2; i++)
        {
            RECT noteRect = { px, ry, px + iw, ry + S(17) };
            UiText(dc, noteLines[i], noteRect, Pal::Warning, g_fSmall,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            ry += S(17);
        }

        ry += S(6);
    }

    DrawHLine(dc, px, px + iw, ry, Pal::Border);
    ry += S(12);

    auto statRow = [&](const std::wstring& label, const std::wstring& value)
    {
        RECT labelRect = { px, ry + S(2), px + iw, ry + S(20) };
        UiText(dc, label, labelRect, Pal::Muted, g_fSmall,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

        RECT valueRect = { px, ry + S(1), px + iw, ry + S(21) };
        UiText(dc, value, valueRect, Pal::Text, g_fSmallBold,
               DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        ry += S(26);
    };

    statRow(L"Позиций в сборке", std::to_wstring(parts) + L" из 7");
    statRow(L"Цены найдены", std::to_wstring(knownCount) + L" из " + std::to_wstring(parts));

    std::vector<std::string> compatLines;
    bool compatAll = getCompatibilityReport(build, compatLines);
    bool complete = (parts == 7) && allKnown;

    COLORREF stAccent = Pal::Accent;
    COLORREF stBg = Pal::Panel2;
    std::wstring stTitle = L"Сборка не завершена";
    std::wstring stSub = L"Не все комплектующие выбраны";
    int kind = 0;

    if (complete && compatAll)
    {
        stAccent = Pal::Success;
        stBg = Pal::SuccessSoft;
        stTitle = L"Сборка совместима";
        stSub = L"Все комплектующие подходят друг к другу";
        kind = 1;
    }
    else if (!allKnown)
    {
        stAccent = Pal::Warning;
        stBg = Pal::WarningSoft;
        stTitle = L"Часть деталей не найдена";
        stSub = L"Проверьте состав сохранённой сборки";
        kind = 2;
    }
    else if (parts == 7 && !compatAll)
    {
        stAccent = Pal::Warning;
        stBg = Pal::WarningSoft;
        stTitle = L"Есть несовместимости";
        stSub = L"Нажмите «Проверить совместимость»";
        kind = 2;
    }

    RECT status = { px, right.bottom - S(200), px + iw, right.bottom - S(146) };
    UiDrawStatusCard(dc, status, stAccent, stBg, stTitle, stSub, kind);
}

static RECT ShopsListRect(int x, int y, int w, int h)
{
    RECT r = { x, y + S(130), x + w, y + h - S(44) };
    return r;
}

static void ComputeShopCounts(const AppState& app, int counts[7])
{
    for (int k = 0; k < 7; k++)
    {
        counts[k] = 0;

        for (const Component& c : app.sortedCatalogs[k])
        {
            if (c.store == app.shopNames[app.shopIndex])
            {
                counts[k]++;
            }
        }
    }
}

static void LayoutShopTabs(HDC dc, const std::vector<CatalogInfo>& cats, const int counts[7],
                           int x, int y, int w, int h, RECT out[7], std::wstring labels[7])
{
    int gap = S(8);
    int totalW = w - gap * 6;
    int desired[7] = {};
    int sumDesired = 0;

    for (int i = 0; i < 7; i++)
    {
        labels[i] = ToW(cats[i].shortTitle) + L" (" + std::to_wstring(counts[i]) + L")";
        desired[i] = UiMeasureText(dc, labels[i], g_fSmallBold) + S(34);
        sumDesired += desired[i];
    }

    int extra = totalW - sumDesired;
    int cursor = x;

    for (int i = 0; i < 7; i++)
    {
        int tw = 0;

        if (extra >= 0)
        {
            tw = desired[i] + extra / 7 + (i < extra % 7 ? 1 : 0);
        }
        else if (sumDesired > 0)
        {
            tw = (int)((long long)desired[i] * totalW / sumDesired);
        }

        out[i].left = cursor;
        out[i].top = y;
        out[i].right = cursor + tw;
        out[i].bottom = y + h;
        cursor += tw + gap;
    }
}

void BuildShops(HWND host, AppState& app, int x, int y, int w, int h)
{
    EnsureSortedCatalogs(app);

    if (app.shopNames.empty())
    {
        app.shopNames = getShopNames();
    }

    if (app.shopNames.empty())
    {
        return;
    }

    if (app.shopIndex < 0 || app.shopIndex >= (int)app.shopNames.size())
    {
        app.shopIndex = 0;
    }

    if (app.shopCategory < 0 || app.shopCategory >= 7)
    {
        app.shopCategory = 0;
    }

    HWND combo = UiComboCreate(host, ID_SHOP_COMBO, x + S(88), y + S(16), S(280), S(220));

    if (combo != nullptr)
    {
        for (int i = 0; i < (int)app.shopNames.size(); i++)
        {
            UiComboAdd(combo, ToW(app.shopNames[i]), (LPARAM)i);
        }

        SendMessageW(combo, CB_SETCURSEL, (WPARAM)app.shopIndex, 0);
    }

    UiButtonCreate(host, ID_SHOP_PREV, L"\u2190", x + S(378), y + S(17), S(38), S(38));
    UiButtonCreate(host, ID_SHOP_NEXT, L"\u2192", x + S(422), y + S(17), S(38), S(38));

    int counts[7] = {};
    ComputeShopCounts(app, counts);

    const std::vector<CatalogInfo>& cats = getCatalogs();
    RECT tabRects[7] = {};
    std::wstring labels[7];
    HDC tabDc = GetDC(host);
    LayoutShopTabs(tabDc, cats, counts, x, y + S(84), w, S(34), tabRects, labels);
    ReleaseDC(host, tabDc);

    for (int i = 0; i < 7; i++)
    {
        UiButtonCreate(host, ID_SHOP_CAT_BASE + i, labels[i],
                       tabRects[i].left, tabRects[i].top,
                       tabRects[i].right - tabRects[i].left, tabRects[i].bottom - tabRects[i].top,
                       app.shopCategory == i ? BtnStyle::Soft : BtnStyle::Secondary,
                       false, Pal::Bg);
    }

    std::vector<const Component*> filtered = GetShopFilteredItems(app);

    if (app.shopSelected >= (int)filtered.size())
    {
        app.shopSelected = -1;
    }

    if (!filtered.empty())
    {
        RECT listRect = ShopsListRect(x, y, w, h);
        int listW = listRect.right - listRect.left;
        int listH = listRect.bottom - listRect.top;

        HWND list = UiListCreate(host, ID_SHOP_LIST, listRect.left, listRect.top, listW, listH);

        if (list != nullptr)
        {
            int nameW = listW * 42 / 100;
            int specW = listW * 30 / 100;
            int ratingW = listW * 11 / 100;
            int priceW = listW - nameW - specW - ratingW - S(4);

            UiListAddColumn(list, 0, L"Комплектующее", nameW);
            UiListAddColumn(list, 1, L"Характеристики", specW);
            UiListAddColumn(list, 2, L"Рейтинг", ratingW);
            UiListAddColumn(list, 3, L"Цена", priceW);

            for (int i = 0; i < (int)filtered.size(); i++)
            {
                const Component& c = *filtered[i];
                std::vector<std::wstring> cols = {
                    ToW(c.name),
                    SpecsW(c, cats[app.shopCategory].key),
                    RatingW(c.rating),
                    Money(c.price)
                };
                UiListAddRow(list, i, cols, (LPARAM)i);
            }

            if (app.shopSelected >= 0)
            {
                ListView_SetItemState(list, app.shopSelected,
                                      LVIS_SELECTED | LVIS_FOCUSED,
                                      LVIS_SELECTED | LVIS_FOCUSED);
                ListView_EnsureVisible(list, app.shopSelected, FALSE);
            }
        }
    }

    bool hasSelection = app.shopSelected >= 0 && app.shopSelected < (int)filtered.size();

    UiButtonCreate(host, ID_SHOP_DETAILS, L"Подробнее",
                   x + w - S(110) - S(10) - S(130), y + h - S(40),
                   S(130), S(36), BtnStyle::Secondary, !hasSelection, Pal::Bg);
    UiButtonCreate(host, ID_SHOP_BUY, L"Купить",
                   x + w - S(110), y + h - S(40),
                   S(110), S(36), BtnStyle::Soft, !hasSelection, Pal::Bg);
}

void PaintShops(HDC dc, AppState& app, int x, int y, int w, int h)
{
    UiPaintHeader(dc, x, y - S(70),
                  L"Магазины",
                  L"Выберите магазин и категорию — показаны все товары с ценами, рейтингом и ссылками на покупку.");

    if (app.shopNames.empty())
    {
        RECT card = { x, y, x + w, y + h };
        UiDrawCard(dc, card, Pal::Panel, Pal::Border, 16);
        RECT msg = { x + S(24), y + S(24), x + w - S(24), y + S(52) };
        UiText(dc, L"Список магазинов пуст.", msg, Pal::TextDim, g_fBody,
               DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        return;
    }

    EnsureSortedCatalogs(app);
    const std::vector<CatalogInfo>& cats = getCatalogs();

    RECT control = { x, y, x + w, y + S(72) };
    UiDrawCard(dc, control, Pal::Panel, Pal::Border, 14);

    RECT labelRect = { x + S(16), y + S(24), x + S(80), y + S(48) };
    UiText(dc, L"Магазин", labelRect, Pal::TextDim, g_fSmallBold,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT infoRect = { x + w - S(240), y + S(24), x + w - S(16), y + S(48) };
    UiText(dc, L"Магазинов: " + std::to_wstring(app.shopNames.size()),
           infoRect, Pal::Muted, g_fSmall,
           DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT listRect = ShopsListRect(x, y, w, h);
    std::vector<const Component*> filtered = GetShopFilteredItems(app);

    if (filtered.empty())
    {
        UiDrawCard(dc, listRect, Pal::Panel, Pal::Border, 12);

        int cx = (listRect.left + listRect.right) / 2;
        int cy = (listRect.top + listRect.bottom) / 2;
        DrawIconCircle(dc, cx, cy - S(34), S(30), 4, S(13));

        RECT titleRect = { listRect.left + S(24), cy + S(2), listRect.right - S(24), cy + S(34) };
        UiText(dc, L"В этом магазине нет товаров выбранной категории", titleRect,
               Pal::Text, g_fH2,
               DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

        std::wstring msg = L"Магазин «" + ToW(app.shopNames[app.shopIndex])
            + L"», категория «" + ToW(cats[app.shopCategory].title)
            + L"». Выберите другую категорию или другой магазин.";
        int msgW = (int)(listRect.right - listRect.left) - S(48);
        std::vector<std::wstring> lines = UiWrapText(dc, msg, g_fSmall, std::min(S(620), msgW));

        int ly = cy + S(38);

        for (size_t i = 0; i < lines.size() && i < 2; i++)
        {
            RECT lineRect = { listRect.left + S(24), ly, listRect.right - S(24), ly + S(18) };
            UiText(dc, lines[i], lineRect, Pal::Muted, g_fSmall,
                   DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            ly += S(18);
        }
    }
    else
    {
        UiListFrame(dc, listRect);

        RECT hintRect = { x, y + h - S(40), x + w - S(270), y + h - S(18) };
        UiText(dc, L"Товаров: " + std::to_wstring(filtered.size())
                   + L". Выберите строку, чтобы открыть подробности или купить товар.",
               hintRect, Pal::Muted, g_fSmall,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    }
}

static const int kAutoLeftW = 360;
static const int kAutoGap = 14;

static RECT AutoLeftRect(int x, int y, int w, int h)
{
    (void)w;
    RECT r = { x, y, x + S(kAutoLeftW), y + h };
    return r;
}

static RECT AutoRightRect(int x, int y, int w, int h)
{
    RECT r = { x + S(kAutoLeftW + kAutoGap), y, x + w, y + h };
    return r;
}

static RECT AutoGoalRect(RECT left, int index)
{
    RECT r = { left.left + S(20), left.top + S(44) + index * S(88),
               left.right - S(20), left.top + S(44) + index * S(88) + S(80) };
    return r;
}

static RECT AutoResultListRect(RECT right, int h)
{
    RECT r = { right.left + S(20), right.top + S(166), right.right - S(20), right.top + h - S(150) };
    return r;
}

void RunAutoBuild(AppState& app)
{
    std::string raw = app.budgetBuf;
    int budget = 0;
    long long parsed = 0;
    bool digitsValid = !raw.empty();

    for (size_t i = 0; i < raw.size(); i++)
    {
        char ch = raw[i];

        if (ch < '0' || ch > '9')
        {
            digitsValid = false;
            break;
        }

        parsed = parsed * 10 + (ch - '0');

        if (parsed > 999999999LL)
        {
            parsed = 999999999LL;
        }
    }

    AutoBuildResult res;
    res.goal = app.autoGoal;
    bool budgetParsed = false;

    if (raw.empty())
    {
        res.error = "Введите бюджет — поле не должно быть пустым.";
    }
    else if (!digitsValid)
    {
        res.error = "Бюджет должен состоять только из цифр.";
    }
    else
    {
        budget = (int)parsed;
        budgetParsed = true;
        res = autoBuildByBudget(app.autoGoal, budget);
    }

    app.autoMinBudget = (res.minBudget > 0 && budgetParsed && budget < res.minBudget) ? res.minBudget : -1;

    if (res.success)
    {
        app.autoHasResult = true;
        app.autoResult = res;
        app.autoError.clear();
    }
    else
    {
        app.autoHasResult = false;
        app.autoError = res.error;
        app.autoResult = AutoBuildResult{};
    }

    RequestRebuild();
}

void BuildAuto(HWND host, AppState& app, int x, int y, int w, int h)
{
    EnsureSortedCatalogs(app);

    RECT left = AutoLeftRect(x, y, w, h);
    RECT right = AutoRightRect(x, y, w, h);
    int iw = (left.right - left.left) - S(40);
    int px = left.left + S(20);

    RECT goal0 = AutoGoalRect(left, 0);
    RECT goal1 = AutoGoalRect(left, 1);
    AddHotRegion(goal0.left, goal0.top, goal0.right - goal0.left, goal0.bottom - goal0.top, ID_AUTO_GOAL1);
    AddHotRegion(goal1.left, goal1.top, goal1.right - goal1.left, goal1.bottom - goal1.top, ID_AUTO_GOAL2);

    HWND edit = UiEditCreate(host, ID_AUTO_EDIT, ToW(app.budgetBuf),
                             px, left.top + S(248), iw, S(42));

    if (edit != nullptr)
    {
        SendMessageW(edit, EM_SETLIMITTEXT, 9, 0);
    }

    static const int quickBudgets[4] = { 40000, 60000, 80000, 120000 };
    int chipGap = S(8);
    int chipW = (iw - chipGap * 3) / 4;
    int budgetValue = atoi(app.budgetBuf.c_str());
    bool hasBudget = !app.budgetBuf.empty();

    for (int q = 0; q < 4; q++)
    {
        bool selectedChip = hasBudget && budgetValue == quickBudgets[q];
        UiButtonCreate(host, ID_AUTO_QUICK_BASE + q, QuickBudgetLabel(quickBudgets[q]),
                       px + (chipW + chipGap) * q, left.top + S(318), chipW, S(32),
                       selectedChip ? BtnStyle::Soft : BtnStyle::Secondary);
    }

    if (!app.autoError.empty())
    {
        HDC dc = GetDC(host);
        std::vector<std::wstring> lines = UiWrapText(dc, ToW(app.autoError), g_fSmall, iw - S(28));
        ReleaseDC(host, dc);

        int lineCount = (int)std::min<size_t>(lines.size(), 4);

        if (app.autoMinBudget > 0)
        {
            int by = left.top + S(362) + S(10) + lineCount * S(17) + S(4);
            UiButtonCreate(host, ID_AUTO_MINBUDGET,
                           L"Подобрать от " + Money(app.autoMinBudget),
                           px + S(12), by, iw - S(24), S(34),
                           BtnStyle::Soft, false, Pal::WarningSoft);
        }
    }

    UiButtonCreate(host, ID_AUTO_RUN, L"Подобрать сборку",
                   px, left.top + h - S(86), iw, S(46), BtnStyle::Primary);

    if (!app.autoHasResult)
    {
        return;
    }

    const PCBuild& rb = app.autoResult.build;
    RECT listRect = AutoResultListRect(right, h);
    int listW = listRect.right - listRect.left;
    int listH = listRect.bottom - listRect.top;

    if (listW <= 0 || listH <= 0)
    {
        return;
    }

    HWND list = UiListCreate(host, ID_AUTO_LIST, listRect.left, listRect.top, listW, listH);

    if (list == nullptr)
    {
        return;
    }

    int slotW = S(172);
    int priceW = S(104);
    int nameW = listW - slotW - priceW - S(4);

    UiListAddColumn(list, 0, L"Слот", slotW);
    UiListAddColumn(list, 1, L"Комплектующее", nameW);
    UiListAddColumn(list, 2, L"Цена", priceW);

    int row = 0;

    for (int slot = 0; slot < 7; slot++)
    {
        const Component* c = GetBuildSlot(rb, slot);

        if (c == nullptr || isComponentEmpty(*c))
        {
            continue;
        }

        std::vector<std::wstring> cols = {
            ToW(SlotLabel(slot)),
            ToW(c->name),
            Money(c->price)
        };
        UiListAddRow(list, row, cols, (LPARAM)slot);
        row++;
    }

    int riw = (right.right - right.left) - S(40);
    int halfW = (riw - S(10)) / 2;

    UiButtonCreate(host, ID_AUTO_COMPAT, L"Проверить совместимость",
                   right.left + S(20), right.top + h - S(136), halfW, S(42),
                   BtnStyle::Secondary);
    UiButtonCreate(host, ID_AUTO_TO_BUILDER, L"Открыть в конфигураторе",
                   right.left + S(20) + halfW + S(10), right.top + h - S(136), halfW, S(42),
                   BtnStyle::Soft);
    UiButtonCreate(host, ID_AUTO_SAVE, L"Сохранить сборку",
                   right.left + S(20), right.top + h - S(84), riw, S(44),
                   BtnStyle::Primary);
}

void PaintAuto(HDC dc, AppState& app, int x, int y, int w, int h)
{
    EnsureSortedCatalogs(app);

    UiPaintHeader(dc, x, y - S(70),
                  L"Автоподбор сборки под бюджет",
                  L"Укажите цель и сумму — BuildMate подберёт совместимую конфигурацию и оставит запас бюджета.");

    RECT left = AutoLeftRect(x, y, w, h);
    RECT right = AutoRightRect(x, y, w, h);
    int iw = (left.right - left.left) - S(40);
    int px = left.left + S(20);

    UiDrawCard(dc, left, Pal::Panel, Pal::Border, 16);

    RECT goalCap = { px, left.top + S(20), px + iw, left.top + S(38) };
    UiText(dc, L"ЦЕЛЬ СБОРКИ", goalCap, Pal::Muted, g_fSmallBold,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    static const wchar_t* goalTitles[2] = { L"Для игр", L"Для учёбы и работы" };
    static const wchar_t* goalDescs[2] = {
        L"Акцент на видеокарту и высокий FPS в играх",
        L"Акцент на процессор, память и быстрый накопитель"
    };

    for (int g = 0; g < 2; g++)
    {
        RECT card = AutoGoalRect(left, g);
        bool selected = (app.autoGoal == g + 1);
        bool hovered = IsHotHovered(ID_AUTO_GOAL1 + g);

        UiFillRoundRect(dc, card, S(12),
                        selected ? Pal::AccentSoft : (hovered ? Pal::Panel3 : Pal::Panel2),
                        selected ? Pal::Accent : (hovered ? Pal::BorderHi : Pal::Border));

        int rcx = card.right - S(24);
        int rcy = card.top + S(24);
        int rr = S(9);

        HBRUSH inner = CreateSolidBrush(selected ? Pal::Accent : Pal::Panel);
        HGDIOBJ oldBrush = SelectObject(dc, inner);
        HPEN ring = CreatePen(PS_SOLID, S(2), selected ? Pal::Accent : Pal::BorderHi);
        HGDIOBJ oldPen = SelectObject(dc, ring);
        Ellipse(dc, rcx - rr, rcy - rr, rcx + rr, rcy + rr);

        if (selected)
        {
            HBRUSH dot = CreateSolidBrush(Pal::Accent);
            HGDIOBJ oldDot = SelectObject(dc, dot);
            Ellipse(dc, rcx - S(4), rcy - S(4), rcx + S(4), rcy + S(4));
            SelectObject(dc, oldDot);
            DeleteObject(dot);
        }

        SelectObject(dc, oldPen);
        SelectObject(dc, oldBrush);
        DeleteObject(ring);
        DeleteObject(inner);

        RECT titleRect = { card.left + S(14), card.top + S(11), card.right - S(46), card.top + S(33) };
        UiText(dc, goalTitles[g], titleRect, Pal::Text, g_fBold,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

        std::vector<std::wstring> lines = UiWrapText(dc, goalDescs[g], g_fSmall, iw - S(28));
        int ly = card.top + S(35);

        for (size_t li = 0; li < lines.size() && li < 2; li++)
        {
            RECT lineRect = { card.left + S(14), ly, card.right - S(14), ly + S(17) };
            UiText(dc, lines[li], lineRect, selected ? Pal::TextDim : Pal::Muted, g_fSmall,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            ly += S(17);
        }
    }

    RECT budgetCap = { px, left.top + S(224), px + iw, left.top + S(242) };
    UiText(dc, L"БЮДЖЕТ, РУБ.", budgetCap, Pal::Muted, g_fSmallBold,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT hintRect = { px, left.top + S(294), px + iw, left.top + S(312) };
    UiText(dc, L"Только цифры, не более 9 знаков. Например: 80000", hintRect, Pal::Muted, g_fSmall,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    if (!app.autoError.empty())
    {
        std::vector<std::wstring> lines = UiWrapText(dc, ToW(app.autoError), g_fSmall, iw - S(28));
        int lineCount = (int)std::min<size_t>(lines.size(), 4);
        int errH = S(10) + lineCount * S(17) + S(4) + (app.autoMinBudget > 0 ? S(38) : S(4));
        RECT err = { px, left.top + S(362), px + iw, left.top + S(362) + errH };
        UiFillRoundRect(dc, err, S(10), Pal::WarningSoft,
                        MixColor(Pal::Warning, Pal::WarningSoft, 0.6f));

        int ly = err.top + S(10);

        for (int i = 0; i < lineCount; i++)
        {
            RECT lineRect = { err.left + S(14), ly, err.right - S(14), ly + S(17) };
            UiText(dc, lines[i], lineRect, Pal::Warning, g_fSmall,
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            ly += S(17);
        }
    }

    if (!app.autoHasResult)
    {
        UiDrawCard(dc, right, Pal::Panel, Pal::Border, 16);

        int cx = (right.left + right.right) / 2;
        int cy = right.top + S(128);
        DrawIconCircle(dc, cx, cy, S(46), 5, S(20));

        RECT titleRect = { right.left + S(24), cy + S(68), right.right - S(24), cy + S(100) };
        UiText(dc, L"Здесь появится подобранная сборка", titleRect, Pal::Text, g_fH2,
               DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

        std::wstring desc = L"Выберите цель, укажите бюджет и нажмите «Подобрать сборку». BuildMate переберёт совместимые комбинации комплектующих, учтёт сокет процессора, тип памяти, форм-фактор корпуса и запас мощности блока питания, а затем предложит лучший вариант в рамках бюджета.";
        int maxDescW = (int)(right.right - right.left) - S(48);
        int descW = std::min(S(468), maxDescW);
        std::vector<std::wstring> lines = UiWrapText(dc, desc, g_fBody, descW);
        int ly = cy + S(108);

        for (const std::wstring& line : lines)
        {
            RECT lineRect = { right.left + S(24), ly, right.right - S(24), ly + S(22) };
            UiText(dc, line, lineRect, Pal::TextDim, g_fBody,
                   DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            ly += S(22);
        }

        static const wchar_t* hints[3] = {
            L"Только совместимые детали",
            L"Остаток бюджета виден сразу",
            L"Сборку можно сохранить и открыть в конфигураторе"
        };

        int innerW = (right.right - right.left) - S(40);
        int hintGap = S(8);
        int hintW = (innerW - hintGap * 2) / 3;
        int hintH = S(76);
        int hy = ly + S(24);

        for (int i = 0; i < 3; i++)
        {
            RECT hintBox = { right.left + S(20) + (hintW + hintGap) * i, hy,
                             right.left + S(20) + (hintW + hintGap) * i + hintW, hy + hintH };
            UiFillRoundRect(dc, hintBox, S(10), Pal::Panel2, Pal::Border);

            std::vector<std::wstring> hl = UiWrapText(dc, hints[i], g_fSmall, hintW - S(20));
            size_t lineCount = std::min<size_t>(hl.size(), 3);
            int lineH = S(17);
            int tly = hintBox.top + (hintH - (int)lineCount * lineH) / 2;

            for (size_t li = 0; li < lineCount; li++)
            {
                RECT lineRect = { hintBox.left + S(10), tly, hintBox.right - S(10), tly + lineH };
                UiText(dc, hl[li], lineRect, Pal::TextDim, g_fSmall,
                       DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
                tly += lineH;
            }
        }

        return;
    }

    const AutoBuildResult& res = app.autoResult;
    UiDrawCard(dc, right, Pal::Panel, Pal::Border, 16);

    int rx = right.left + S(20);
    int riw = (right.right - right.left) - S(40);
    int ry = right.top + S(20);

    UiDrawPill(dc, rx, ry, res.goal == 1 ? L"Для игр" : L"Для учёбы и работы",
               Pal::AccentLight, Pal::AccentSoft, g_fSmallBold, 11, 26);

    RECT budgetRect = { rx, ry + S(4), rx + riw, ry + S(26) };
    UiText(dc, L"Бюджет: " + Money(res.budget), budgetRect, Pal::Muted, g_fSmall,
           DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    ry += S(38);

    int boxW = (riw - S(10)) / 2;

    struct TotalBox
    {
        const wchar_t* label;
        std::wstring value;
        COLORREF color;
    };

    TotalBox boxes[2] = {
        { L"Стоимость сборки", Money(res.total), Pal::AccentHover },
        { L"Остаток бюджета", Money(res.remaining), Pal::Success }
    };

    for (int i = 0; i < 2; i++)
    {
        RECT box = { rx + (boxW + S(10)) * i, ry, rx + (boxW + S(10)) * i + boxW, ry + S(70) };
        UiFillRoundRect(dc, box, S(10), Pal::Input, Pal::Border);

        RECT labelRect = { box.left + S(14), box.top + S(10), box.right - S(14), box.top + S(28) };
        UiText(dc, boxes[i].label, labelRect, Pal::Muted, g_fSmall,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

        RECT valueRect = { box.left + S(14), box.top + S(31), box.right - S(14), box.top + S(60) };
        UiText(dc, boxes[i].value, valueRect, boxes[i].color, g_fPrice,
               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    }

    RECT partsCap = { rx, right.top + S(142), rx + riw, right.top + S(160) };
    UiText(dc, L"СОСТАВ СБОРКИ", partsCap, Pal::Muted, g_fSmallBold,
           DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    RECT listRect = AutoResultListRect(right, h);

    if (listRect.bottom > listRect.top)
    {
        UiListFrame(dc, listRect);
    }
}

static const int kSidebarW = 226;
static const UINT_PTR kResizeTimer = 1;
static const UINT_PTR kDeferredRebuildTimer = 2;

static WNDPROC g_budgetEditProc = nullptr;
static bool g_hotTracking = false;
static bool g_rebuildRunning = false;

LRESULT CALLBACK MainProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK ContentProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void RebuildContent();

static bool ComboDropdownOpen()
{
    if (g_hContent == nullptr)
    {
        return false;
    }

    HWND child = GetWindow(g_hContent, GW_CHILD);

    while (child != nullptr)
    {
        wchar_t cls[32] = {};

        if (GetClassNameW(child, cls, 32) > 0 && lstrcmpW(cls, L"ComboBox") == 0)
        {
            if (SendMessageW(child, CB_GETDROPPEDSTATE, 0, 0) != 0)
            {
                return true;
            }
        }

        child = GetWindow(child, GW_HWNDNEXT);
    }

    return false;
}

static void RequestDeferredRebuild()
{
    if (g_hMain != nullptr)
    {
        SetTimer(g_hMain, kDeferredRebuildTimer, 60, nullptr);
    }
}

static void SetButtonEnabled(int id, bool enabled)
{
    HWND button = GetDlgItem(g_hContent, id);

    if (button == nullptr)
    {
        return;
    }

    if ((IsWindowEnabled(button) != FALSE) != enabled)
    {
        EnableWindow(button, enabled ? TRUE : FALSE);
        InvalidateRect(button, nullptr, TRUE);
    }
}

static bool BuilderCanSave()
{
    const PCBuild& build = g_app.builderBuild;

    if (CountBuildParts(build) != 7)
    {
        return false;
    }

    for (int slot = 0; slot < 7; slot++)
    {
        if (!IsSlotSelectionValid(build, slot))
        {
            return false;
        }
    }

    std::vector<std::string> lines;
    return getCompatibilityReport(build, lines);
}

static void SyncBudgetFromEdit(HWND edit)
{
    if (edit == nullptr)
    {
        return;
    }

    wchar_t buffer[64] = {};
    GetWindowTextW(edit, buffer, 64);

    std::wstring digits;

    for (const wchar_t* p = buffer; *p != L'\0'; p++)
    {
        if (*p >= L'0' && *p <= L'9' && digits.size() < 9)
        {
            digits.push_back(*p);
        }
    }

    g_app.budgetBuf = ToU8(digits);
}

static void UpdateQuickChipStyles()
{
    static const int quickBudgets[4] = { 40000, 60000, 80000, 120000 };
    int value = atoi(g_app.budgetBuf.c_str());
    bool hasValue = !g_app.budgetBuf.empty();

    for (int q = 0; q < 4; q++)
    {
        HWND button = GetDlgItem(g_hContent, ID_AUTO_QUICK_BASE + q);

        if (button == nullptr)
        {
            continue;
        }

        BtnStyle style = (hasValue && value == quickBudgets[q]) ? BtnStyle::Soft : BtnStyle::Secondary;
        BtnStyle current = (BtnStyle)(INT_PTR)GetWindowLongPtrW(button, GWLP_USERDATA);

        if (current != style)
        {
            SetWindowLongPtrW(button, GWLP_USERDATA, (LONG_PTR)style);
            InvalidateRect(button, nullptr, TRUE);
        }
    }
}

static LRESULT CALLBACK BudgetEditProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_KEYDOWN && wParam == VK_RETURN)
    {
        SyncBudgetFromEdit(hwnd);
        PostMessageW(g_hMain, WM_COMMAND, MAKEWPARAM(ID_AUTO_RUN, BN_CLICKED), 0);
        return 0;
    }

    if (msg == WM_CHAR)
    {
        if (wParam == L'\r' || wParam == L'\n')
        {
            return 0;
        }

        if (wParam == L'\b')
        {
            return CallWindowProcW(g_budgetEditProc, hwnd, msg, wParam, lParam);
        }

        if (wParam < L'0' || wParam > L'9')
        {
            return 0;
        }

        if (GetWindowTextLengthW(hwnd) >= 9)
        {
            return 0;
        }
    }

    return CallWindowProcW(g_budgetEditProc, hwnd, msg, wParam, lParam);
}

static void OpenCatalogDetails()
{
    EnsureSortedCatalogs(g_app);
    const std::vector<CatalogInfo>& cats = getCatalogs();
    int ci = g_app.catalogCategory;
    int idx = g_app.catalogSelected;

    if (ci < 0 || ci >= (int)cats.size() || idx < 0 || idx >= (int)g_app.sortedCatalogs[ci].size())
    {
        return;
    }

    g_app.detail = g_app.sortedCatalogs[ci][idx];
    g_app.detailCategory = cats[ci].key;
    OpenDetailsModal(g_app);
}

static void BuyCatalogItem()
{
    EnsureSortedCatalogs(g_app);
    int ci = g_app.catalogCategory;
    int idx = g_app.catalogSelected;

    if (ci < 0 || ci >= (int)g_app.sortedCatalogs.size() || idx < 0 || idx >= (int)g_app.sortedCatalogs[ci].size())
    {
        return;
    }

    const Component& c = g_app.sortedCatalogs[ci][idx];

    if (!openUrl(c.reviewUrl))
    {
        ShowToast(g_app, false, L"Не удалось открыть ссылку", L"Проверьте ссылку на товар.");
    }
}

static void OpenShopDetails()
{
    EnsureSortedCatalogs(g_app);
    const std::vector<CatalogInfo>& cats = getCatalogs();
    std::vector<const Component*> filtered = GetShopFilteredItems(g_app);
    int idx = g_app.shopSelected;

    if (idx < 0 || idx >= (int)filtered.size())
    {
        return;
    }

    g_app.detail = *filtered[idx];
    g_app.detailCategory = cats[g_app.shopCategory].key;
    OpenDetailsModal(g_app);
}

static void BuyShopItem()
{
    EnsureSortedCatalogs(g_app);
    std::vector<const Component*> filtered = GetShopFilteredItems(g_app);
    int idx = g_app.shopSelected;

    if (idx < 0 || idx >= (int)filtered.size())
    {
        return;
    }

    if (!openUrl(filtered[idx]->reviewUrl))
    {
        ShowToast(g_app, false, L"Не удалось открыть ссылку", L"Проверьте ссылку на товар.");
    }
}

static void OpenSavedBuild(int index)
{
    if (index < 0 || index >= (int)g_app.saved.builds.size())
    {
        return;
    }

    g_app.savedDetailIndex = index;
    g_app.savedSelected = index;
    g_app.screen = Screen::SavedDetail;
    RequestRebuild();
}

static void OpenAutoSlotDetails(int slot)
{
    if (!g_app.autoHasResult || slot < 0 || slot >= 7)
    {
        return;
    }

    const Component* c = GetBuildSlot(g_app.autoResult.build, slot);

    if (c == nullptr || isComponentEmpty(*c))
    {
        return;
    }

    const std::vector<CatalogInfo>& cats = getCatalogs();
    g_app.detail = *c;
    g_app.detailCategory = cats[slot].key;
    OpenDetailsModal(g_app);
}

static void OpenAutoFocusedDetails()
{
    HWND list = GetDlgItem(g_hContent, ID_AUTO_LIST);

    if (list == nullptr)
    {
        return;
    }

    int item = (int)SendMessageW(list, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_FOCUSED);

    if (item < 0)
    {
        item = (int)SendMessageW(list, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    }

    if (item < 0)
    {
        return;
    }

    LVITEMW lvi = {};
    lvi.mask = LVIF_PARAM;
    lvi.iItem = item;

    if (ListView_GetItem(list, &lvi))
    {
        OpenAutoSlotDetails((int)lvi.lParam);
    }
}

static void EnableShopButtons()
{
    EnsureSortedCatalogs(g_app);
    std::vector<const Component*> filtered = GetShopFilteredItems(g_app);
    bool valid = g_app.shopSelected >= 0 && g_app.shopSelected < (int)filtered.size();
    SetButtonEnabled(ID_SHOP_DETAILS, valid);
    SetButtonEnabled(ID_SHOP_BUY, valid);
}

static void HandleCommand(HWND hwnd, int id, int code, HWND ctrl)
{
    (void)hwnd;
    (void)ctrl;

    if (id == ID_THEME_TOGGLE)
    {
        ApplyTheme(!g_darkTheme);
        return;
    }

    static const Screen navScreens[6] = {
        Screen::Home, Screen::Catalog, Screen::Builder, Screen::Saved, Screen::Shops, Screen::Auto
    };

    if (id >= ID_NAV_HOME && id <= ID_NAV_AUTO)
    {
        Screen target = navScreens[id - ID_NAV_HOME];

        if (g_app.screen != target)
        {
            g_app.screen = target;
            RequestRebuild();
        }

        return;
    }

    if (id == ID_HOME_START || id == ID_HOME_OPEN)
    {
        g_app.screen = Screen::Builder;
        RequestRebuild();
        return;
    }

    if (id == ID_HOME_AUTO || id == ID_HOME_FEAT_AUTO)
    {
        g_app.screen = Screen::Auto;
        RequestRebuild();
        return;
    }

    if (id == ID_HOME_FEAT_CATALOG)
    {
        g_app.screen = Screen::Catalog;
        RequestRebuild();
        return;
    }

    if (id == ID_HOME_FEAT_BUILDER)
    {
        g_app.screen = Screen::Builder;
        RequestRebuild();
        return;
    }

    if (id == ID_HOME_FEAT_SAVED)
    {
        g_app.screen = Screen::Saved;
        RequestRebuild();
        return;
    }

    if (id == ID_HOME_COMPAT)
    {
        if (CountBuildParts(g_app.builderBuild) > 0)
        {
            OpenCompat(g_app, g_app.builderBuild);
        }

        return;
    }

    if (id >= ID_CAT_CAT_BASE && id < ID_CAT_CAT_BASE + 7)
    {
        g_app.catalogCategory = id - ID_CAT_CAT_BASE;
        g_app.catalogSelected = -1;
        RequestRebuild();
        return;
    }

    if (id == ID_CAT_DETAILS)
    {
        OpenCatalogDetails();
        return;
    }

    if (id == ID_CAT_BUY)
    {
        BuyCatalogItem();
        return;
    }

    if (id >= ID_BLD_COMBO_BASE && id < ID_BLD_COMBO_BASE + 7 && code == CBN_SELCHANGE)
    {
        int slot = id - ID_BLD_COMBO_BASE;
        HWND combo = GetDlgItem(g_hContent, id);
        int sel = combo != nullptr ? (int)SendMessageW(combo, CB_GETCURSEL, 0, 0) : 0;
        Component* dst = GetBuildSlotMut(g_app.builderBuild, slot);

        if (dst != nullptr)
        {
            if (sel <= 0)
            {
                *dst = Component{};
            }
            else
            {
                EnsureSortedCatalogs(g_app);
                int idx = sel - 1;

                if (slot >= 0 && slot < (int)g_app.sortedCatalogs.size()
                    && idx >= 0 && idx < (int)g_app.sortedCatalogs[slot].size())
                {
                    *dst = g_app.sortedCatalogs[slot][idx];
                }
            }
        }

        RequestDeferredRebuild();
        return;
    }

    if (id >= ID_BLD_CLEAR_BASE && id < ID_BLD_CLEAR_BASE + 7)
    {
        int slot = id - ID_BLD_CLEAR_BASE;
        Component* dst = GetBuildSlotMut(g_app.builderBuild, slot);

        if (dst != nullptr)
        {
            *dst = Component{};
        }

        RequestRebuild();
        return;
    }

    if (id == ID_BLD_SAVE)
    {
        if (BuilderCanSave())
        {
            SaveAndNotify(g_app, g_app.builderBuild);
        }

        return;
    }

    if (id == ID_BLD_CHECK)
    {
        if (CountBuildParts(g_app.builderBuild) > 0)
        {
            OpenCompat(g_app, g_app.builderBuild);
        }

        return;
    }

    if (id == ID_BLD_CLEAR)
    {
        if (CountBuildParts(g_app.builderBuild) == 0)
        {
            return;
        }

        int answer = MessageBoxW(g_hMain,
                                 L"Очистить все выбранные комплектующие?",
                                 L"Очистка сборки",
                                 MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2);

        if (answer == IDYES)
        {
            g_app.builderBuild = PCBuild{};
            RequestRebuild();
        }

        return;
    }

    if (id == ID_SAVED_REFRESH || id == ID_SAVED_RETRY)
    {
        ReloadSaved(g_app);
        g_app.savedSelected = -1;
        g_app.savedDetailIndex = -1;
        RequestRebuild();
        return;
    }

    if (id == ID_SAVED_OPEN)
    {
        OpenSavedBuild(g_app.savedSelected);
        return;
    }

    if (id == ID_SAVED_EMPTY_BUILDER)
    {
        g_app.screen = Screen::Builder;
        RequestRebuild();
        return;
    }

    if (id == ID_SAVED_EMPTY_AUTO)
    {
        g_app.screen = Screen::Auto;
        RequestRebuild();
        return;
    }

    if (id == ID_SD_BACK)
    {
        g_app.screen = Screen::Saved;
        RequestRebuild();
        return;
    }

    if (id == ID_SD_CHECK)
    {
        int idx = g_app.savedDetailIndex;

        if (idx >= 0 && idx < (int)g_app.saved.builds.size()
            && CountBuildParts(g_app.saved.builds[idx].build) > 0)
        {
            OpenCompat(g_app, g_app.saved.builds[idx].build);
        }

        return;
    }

    if (id == ID_SD_TO_BUILDER)
    {
        int idx = g_app.savedDetailIndex;

        if (idx >= 0 && idx < (int)g_app.saved.builds.size())
        {
            g_app.builderBuild = g_app.saved.builds[idx].build;
            g_app.screen = Screen::Builder;
            ShowToast(g_app, true, L"Сборка открыта в конфигураторе",
                      L"Вы можете изменить любую деталь и сохранить сборку.");
            RequestRebuild();
        }

        return;
    }

    if (id == ID_SHOP_COMBO && code == CBN_SELCHANGE)
    {
        HWND combo = GetDlgItem(g_hContent, id);
        int sel = combo != nullptr ? (int)SendMessageW(combo, CB_GETCURSEL, 0, 0) : -1;

        if (sel >= 0 && sel < (int)g_app.shopNames.size())
        {
            g_app.shopIndex = sel;
            g_app.shopSelected = -1;
            RequestDeferredRebuild();
        }

        return;
    }

    if (id == ID_SHOP_PREV || id == ID_SHOP_NEXT)
    {
        int count = (int)g_app.shopNames.size();

        if (count > 0)
        {
            int delta = (id == ID_SHOP_PREV) ? -1 : 1;
            g_app.shopIndex = (g_app.shopIndex + delta + count) % count;
            g_app.shopSelected = -1;
            RequestRebuild();
        }

        return;
    }

    if (id >= ID_SHOP_CAT_BASE && id < ID_SHOP_CAT_BASE + 7)
    {
        g_app.shopCategory = id - ID_SHOP_CAT_BASE;
        g_app.shopSelected = -1;
        RequestRebuild();
        return;
    }

    if (id == ID_SHOP_DETAILS)
    {
        OpenShopDetails();
        return;
    }

    if (id == ID_SHOP_BUY)
    {
        BuyShopItem();
        return;
    }

    if (id == ID_AUTO_GOAL1 || id == ID_AUTO_GOAL2)
    {
        int goal = (id == ID_AUTO_GOAL1) ? 1 : 2;

        if (g_app.autoGoal != goal)
        {
            g_app.autoGoal = goal;
            RequestRebuild();
        }

        return;
    }

    if (id == ID_AUTO_EDIT && code == EN_CHANGE)
    {
        HWND edit = GetDlgItem(g_hContent, ID_AUTO_EDIT);

        if (edit != nullptr)
        {
            wchar_t buffer[64] = {};
            GetWindowTextW(edit, buffer, 64);
            std::wstring digits;

            for (const wchar_t* p = buffer; *p != L'\0'; p++)
            {
                if (*p >= L'0' && *p <= L'9' && digits.size() < 9)
                {
                    digits.push_back(*p);
                }
            }

            std::string newBudget = ToU8(digits);

            if (newBudget == g_app.budgetBuf)
            {
                UpdateQuickChipStyles();
                return;
            }
        }

        SyncBudgetFromEdit(edit);
        UpdateQuickChipStyles();

        if (!g_app.autoError.empty() || g_app.autoMinBudget > 0)
        {
            HWND minBudgetButton = GetDlgItem(g_hContent, ID_AUTO_MINBUDGET);

            if (minBudgetButton != nullptr)
            {
                DestroyWindow(minBudgetButton);
            }

            g_app.autoError.clear();
            g_app.autoMinBudget = -1;
            InvalidateRect(g_hContent, nullptr, FALSE);
        }

        return;
    }

    if (id >= ID_AUTO_QUICK_BASE && id < ID_AUTO_QUICK_BASE + 4)
    {
        static const int quickBudgets[4] = { 40000, 60000, 80000, 120000 };
        int value = quickBudgets[id - ID_AUTO_QUICK_BASE];
        g_app.budgetBuf = std::to_string(value);
        g_app.autoError.clear();
        g_app.autoMinBudget = -1;
        RequestRebuild();
        return;
    }

    if (id == ID_AUTO_RUN)
    {
        HWND edit = GetDlgItem(g_hContent, ID_AUTO_EDIT);

        if (edit != nullptr)
        {
            SyncBudgetFromEdit(edit);
        }

        RunAutoBuild(g_app);
        return;
    }

    if (id == IDOK)
    {
        HWND focus = GetFocus();

        if (g_app.screen == Screen::Catalog && focus == GetDlgItem(g_hContent, ID_CAT_LIST)
            && g_app.catalogSelected >= 0)
        {
            OpenCatalogDetails();
            return;
        }

        if (g_app.screen == Screen::Saved && focus == GetDlgItem(g_hContent, ID_SAVED_LIST)
            && g_app.savedSelected >= 0)
        {
            OpenSavedBuild(g_app.savedSelected);
            return;
        }

        if (g_app.screen == Screen::Shops && focus == GetDlgItem(g_hContent, ID_SHOP_LIST)
            && g_app.shopSelected >= 0)
        {
            OpenShopDetails();
            return;
        }

        if (g_app.screen == Screen::Auto)
        {
            HWND edit = GetDlgItem(g_hContent, ID_AUTO_EDIT);

            if (edit != nullptr && focus == edit)
            {
                SyncBudgetFromEdit(edit);
                RunAutoBuild(g_app);
                return;
            }

            if (focus == GetDlgItem(g_hContent, ID_AUTO_LIST))
            {
                OpenAutoFocusedDetails();
                return;
            }
        }

        return;
    }

    if (id == ID_AUTO_MINBUDGET)
    {
        if (g_app.autoMinBudget > 0)
        {
            g_app.budgetBuf = std::to_string(g_app.autoMinBudget);
            RunAutoBuild(g_app);
        }

        return;
    }

    if (id == ID_AUTO_COMPAT)
    {
        if (g_app.autoHasResult)
        {
            OpenCompat(g_app, g_app.autoResult.build);
        }

        return;
    }

    if (id == ID_AUTO_TO_BUILDER)
    {
        if (g_app.autoHasResult)
        {
            g_app.builderBuild = g_app.autoResult.build;
            g_app.screen = Screen::Builder;
            ShowToast(g_app, true, L"Сборка открыта в конфигураторе",
                      L"Вы можете изменить любую деталь и сохранить сборку.");
            RequestRebuild();
        }

        return;
    }

    if (id == ID_AUTO_SAVE)
    {
        if (g_app.autoHasResult)
        {
            SaveAndNotify(g_app, g_app.autoResult.build);
        }

        return;
    }

    if (id >= ID_SD_BUY_BASE && id < ID_SD_BUY_BASE + 7)
    {
        int slot = id - ID_SD_BUY_BASE;
        int idx = g_app.savedDetailIndex;

        if (idx >= 0 && idx < (int)g_app.saved.builds.size())
        {
            const Component* c = GetBuildSlot(g_app.saved.builds[idx].build, slot);

            if (c != nullptr && !c->reviewUrl.empty())
            {
                if (!openUrl(c->reviewUrl))
                {
                    ShowToast(g_app, false, L"Не удалось открыть ссылку", L"Проверьте ссылку на товар.");
                }
            }
        }

        return;
    }
}

static bool SelectionChanged(const NMLISTVIEW* nmlv, int& target)
{
    if (nmlv == nullptr || (nmlv->uChanged & LVIF_STATE) == 0)
    {
        return false;
    }

    bool nowSelected = (nmlv->uNewState & LVIS_SELECTED) != 0;
    bool wasSelected = (nmlv->uOldState & LVIS_SELECTED) != 0;

    if (nowSelected == wasSelected)
    {
        return false;
    }

    if (nowSelected)
    {
        target = nmlv->iItem;
    }
    else if (target == nmlv->iItem)
    {
        target = -1;
    }

    return true;
}

static bool IsActivateKey(LPARAM lParam)
{
    const NMLVKEYDOWN* key = (const NMLVKEYDOWN*)lParam;
    return key != nullptr && key->wVKey == VK_RETURN;
}

static LRESULT HandleListCustomDraw(HWND list, NMLVCUSTOMDRAW* cd)
{
    if (cd == nullptr)
    {
        return CDRF_DODEFAULT;
    }

    DWORD stage = cd->nmcd.dwDrawStage;

    if (stage == CDDS_PREPAINT)
    {
        return g_darkTheme ? CDRF_NOTIFYITEMDRAW : CDRF_DODEFAULT;
    }

    if (stage == CDDS_ITEMPREPAINT && g_darkTheme && list != nullptr)
    {
        int row = (int)cd->nmcd.lItemlParam;
        RECT rowRc = {};

        if (row < 0 || !ListView_GetItemRect(list, row, &rowRc, LVIR_BOUNDS))
        {
            return CDRF_DODEFAULT;
        }

        bool selected = (ListView_GetItemState(list, row, LVIS_SELECTED) & LVIS_SELECTED) != 0;
        HDC dc = cd->nmcd.hdc;
        COLORREF bg = selected ? MixColor(Pal::Panel, Pal::Accent, 0.34f) : Pal::Panel;
        COLORREF fg = selected ? Pal::AccentText : Pal::Text;
        HBRUSH brush = CreateSolidBrush(bg);
        FillRect(dc, &rowRc, brush);
        DeleteObject(brush);

        int colCount = Header_GetItemCount(ListView_GetHeader(list));
        int cellLeft = rowRc.left;
        HFONT oldFont = (HFONT)SelectObject(dc, g_fBody);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, fg);

        for (int col = 0; col < colCount; col++)
        {
            int colW = ListView_GetColumnWidth(list, col);
            RECT tr = { cellLeft + S(8), rowRc.top, cellLeft + colW - S(6), rowRc.bottom };
            wchar_t text[1024] = {};
            ListView_GetItemText(list, row, col, text, 1024);

            if (tr.right > tr.left)
            {
                DrawTextW(dc, text, -1, &tr, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_END_ELLIPSIS | DT_NOPREFIX);
            }

            cellLeft += colW;
        }

        if (oldFont != nullptr)
        {
            SelectObject(dc, oldFont);
        }

        return CDRF_SKIPDEFAULT;
    }

    return CDRF_DODEFAULT;
}

static LRESULT HandleNotify(LPARAM lParam)
{
    NMHDR* hdr = (NMHDR*)lParam;

    if (hdr == nullptr)
    {
        return 0;
    }

    int id = (int)hdr->idFrom;
    UINT code = hdr->code;

    if (code == NM_CUSTOMDRAW && hdr->hwndFrom != nullptr)
    {
        wchar_t cls[64] = {};

        if (GetClassNameW(hdr->hwndFrom, cls, 64) > 0)
        {
            if (lstrcmpiW(cls, WC_LISTVIEWW) == 0)
            {
                return HandleListCustomDraw(hdr->hwndFrom, (NMLVCUSTOMDRAW*)lParam);
            }

            if (lstrcmpiW(cls, WC_HEADERW) == 0)
            {
                return HandleHeaderCustomDraw((NMLVCUSTOMDRAW*)lParam);
            }
        }
    }

    if (id == ID_CAT_LIST)
    {
        if (code == LVN_ITEMCHANGED)
        {
            if (SelectionChanged((const NMLISTVIEW*)lParam, g_app.catalogSelected))
            {
                bool valid = g_app.catalogSelected >= 0;
                SetButtonEnabled(ID_CAT_DETAILS, valid);
                SetButtonEnabled(ID_CAT_BUY, valid);
            }
        }
        else if (code == NM_DBLCLK || (code == LVN_KEYDOWN && IsActivateKey(lParam)))
        {
            const NMLISTVIEW* nmlv = (const NMLISTVIEW*)lParam;

            if (nmlv != nullptr && nmlv->iItem >= 0)
            {
                g_app.catalogSelected = nmlv->iItem;
            }

            OpenCatalogDetails();
        }
    }
    else if (id == ID_SAVED_LIST)
    {
        if (code == LVN_ITEMCHANGED)
        {
            if (SelectionChanged((const NMLISTVIEW*)lParam, g_app.savedSelected))
            {
                SetButtonEnabled(ID_SAVED_OPEN, g_app.savedSelected >= 0);
            }
        }
        else if (code == NM_DBLCLK || (code == LVN_KEYDOWN && IsActivateKey(lParam)))
        {
            const NMLISTVIEW* nmlv = (const NMLISTVIEW*)lParam;

            if (nmlv != nullptr && nmlv->iItem >= 0)
            {
                OpenSavedBuild(nmlv->iItem);
            }
        }
    }
    else if (id == ID_SHOP_LIST)
    {
        if (code == LVN_ITEMCHANGED)
        {
            if (SelectionChanged((const NMLISTVIEW*)lParam, g_app.shopSelected))
            {
                EnableShopButtons();
            }
        }
        else if (code == NM_DBLCLK || (code == LVN_KEYDOWN && IsActivateKey(lParam)))
        {
            const NMLISTVIEW* nmlv = (const NMLISTVIEW*)lParam;

            if (nmlv != nullptr && nmlv->iItem >= 0)
            {
                g_app.shopSelected = nmlv->iItem;
                OpenShopDetails();
            }
        }
    }
    else if (id == ID_AUTO_LIST)
    {
        if (code == NM_DBLCLK || (code == LVN_KEYDOWN && IsActivateKey(lParam)))
        {
            const NMLISTVIEW* nmlv = (const NMLISTVIEW*)lParam;
            HWND list = hdr->hwndFrom;

            if (nmlv != nullptr && nmlv->iItem >= 0 && list != nullptr)
            {
                LVITEMW item = {};
                item.mask = LVIF_PARAM;
                item.iItem = nmlv->iItem;

                if (ListView_GetItem(list, &item))
                {
                    OpenAutoSlotDetails((int)item.lParam);
                }
            }
        }
    }

    return 0;
}

static void PaintContent(HWND hwnd)
{
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(hwnd, &ps);
    RECT rc;
    GetClientRect(hwnd, &rc);

    int width = rc.right > 0 ? rc.right : 1;
    int height = rc.bottom > 0 ? rc.bottom : 1;

    HDC mem = CreateCompatibleDC(dc);
    HBITMAP bmp = CreateCompatibleBitmap(dc, width, height);
    HGDIOBJ old = SelectObject(mem, bmp);

    HBRUSH bg = CreateSolidBrush(Pal::Bg);
    FillRect(mem, &rc, bg);
    DeleteObject(bg);

    int x = S(26);
    int y = S(88);
    int w = rc.right - S(52);
    int h = rc.bottom - S(106);

    if (w > 0 && h > 0)
    {
        switch (g_app.screen)
        {
        case Screen::Home: PaintHome(mem, g_app, x, y, w, h); break;
        case Screen::Catalog: PaintCatalog(mem, g_app, x, y, w, h); break;
        case Screen::Builder: PaintBuilder(mem, g_app, x, y, w, h); break;
        case Screen::Saved: PaintSaved(mem, g_app, x, y, w, h); break;
        case Screen::SavedDetail: PaintSavedDetail(mem, g_app, x, y, w, h); break;
        case Screen::Shops: PaintShops(mem, g_app, x, y, w, h); break;
        case Screen::Auto: PaintAuto(mem, g_app, x, y, w, h); break;
        }
    }

    BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);

    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
    EndPaint(hwnd, &ps);
}

void RebuildContent()
{
    if (g_hContent == nullptr || g_rebuildRunning)
    {
        return;
    }

    if (ComboDropdownOpen())
    {
        RequestDeferredRebuild();
        return;
    }

    g_rebuildRunning = true;

    HWND focus = GetFocus();
    int focusId = 0;

    if (focus != nullptr && (focus == g_hContent || IsChild(g_hContent, focus)))
    {
        focusId = GetDlgCtrlID(focus);
    }

    HWND child = GetWindow(g_hContent, GW_CHILD);

    while (child != nullptr)
    {
        HWND next = GetWindow(child, GW_HWNDNEXT);
        DestroyWindow(child);
        child = next;
    }

    ClearHotRegions();

    RECT rc;
    GetClientRect(g_hContent, &rc);
    int x = S(26);
    int y = S(88);
    int w = rc.right - S(52);
    int h = rc.bottom - S(106);

    if (w > 0 && h > 0)
    {
        switch (g_app.screen)
        {
        case Screen::Home: BuildHome(g_hContent, g_app, x, y, w, h); break;
        case Screen::Catalog: BuildCatalog(g_hContent, g_app, x, y, w, h); break;
        case Screen::Builder: BuildBuilder(g_hContent, g_app, x, y, w, h); break;
        case Screen::Saved: BuildSaved(g_hContent, g_app, x, y, w, h); break;
        case Screen::SavedDetail: BuildSavedDetail(g_hContent, g_app, x, y, w, h); break;
        case Screen::Shops: BuildShops(g_hContent, g_app, x, y, w, h); break;
        case Screen::Auto: BuildAuto(g_hContent, g_app, x, y, w, h); break;
        }
    }

    if (g_app.screen == Screen::Auto)
    {
        HWND edit = GetDlgItem(g_hContent, ID_AUTO_EDIT);

        if (edit != nullptr)
        {
            g_budgetEditProc = (WNDPROC)SetWindowLongPtrW(edit, GWLP_WNDPROC, (LONG_PTR)BudgetEditProc);
        }
    }

    if (focusId != 0)
    {
        HWND target = GetDlgItem(g_hContent, focusId);

        if (target != nullptr && IsWindowEnabled(target))
        {
            SetFocus(target);

            if (focusId == ID_AUTO_EDIT)
            {
                int len = GetWindowTextLengthW(target);
                SendMessageW(target, EM_SETSEL, (WPARAM)len, (LPARAM)len);
            }
        }
        else
        {
            SetFocus(g_hContent);
        }
    }
    else if (focus != nullptr && (focus == g_hContent || focus == g_hSidebar || focus == g_hMain))
    {
        SetFocus(g_hContent);
    }

    InvalidateRect(g_hContent, nullptr, FALSE);
    InvalidateRect(g_hSidebar, nullptr, FALSE);

    g_rebuildRunning = false;
}

LRESULT CALLBACK ContentProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
        PaintContent(hwnd);
        return 0;

    case WM_MOUSEMOVE:
    {
        if (!g_hotTracking)
        {
            TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hwnd, 0 };
            TrackMouseEvent(&tme);
            g_hotTracking = true;
        }

        int hover = HitHotRegion(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));

        if (hover != g_hotHover)
        {
            g_hotHover = hover;
            InvalidateRect(hwnd, nullptr, FALSE);
        }

        return 0;
    }

    case WM_MOUSELEAVE:
        g_hotTracking = false;

        if (g_hotHover != 0)
        {
            g_hotHover = 0;
            InvalidateRect(hwnd, nullptr, FALSE);
        }

        return 0;

    case WM_SETCURSOR:
        if (LOWORD(lParam) == HTCLIENT)
        {
            POINT p;
            GetCursorPos(&p);
            ScreenToClient(hwnd, &p);

            if (HitHotRegion(p.x, p.y) != 0)
            {
                SetCursor(LoadCursorW(nullptr, IDC_HAND));
                return TRUE;
            }
        }

        break;

    case WM_LBUTTONDOWN:
    {
        SetFocus(hwnd);
        int id = HitHotRegion(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));

        if (id != 0)
        {
            PostMessageW(g_hMain, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), 0);
        }

        return 0;
    }

    case WM_DRAWITEM:
        UiPaintOwnerButton((const DRAWITEMSTRUCT*)lParam);
        return TRUE;

    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
    {
        HDC dc = (HDC)wParam;
        SetTextColor(dc, Pal::Text);
        SetBkColor(dc, Pal::Input);
        return (LRESULT)g_brushInput;
    }

    case WM_COMMAND:
        if (g_hMain != nullptr)
        {
            SendMessageW(g_hMain, WM_COMMAND, wParam, lParam);
        }

        return 0;

    case WM_NOTIFY:
        return HandleNotify(lParam);
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void LayoutChildren(HWND hwnd)
{
    RECT rc;
    GetClientRect(hwnd, &rc);
    int sideW = S(kSidebarW);

    if (g_hSidebar != nullptr)
    {
        MoveWindow(g_hSidebar, 0, 0, sideW, rc.bottom, TRUE);
    }

    if (g_hContent != nullptr)
    {
        int contentW = rc.right - sideW;

        if (contentW < 0)
        {
            contentW = 0;
        }

        MoveWindow(g_hContent, sideW, 0, contentW, rc.bottom, TRUE);
    }
}

LRESULT CALLBACK MainProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_ERASEBKGND:
    {
        HDC dc = (HDC)wParam;
        RECT rc;
        GetClientRect(hwnd, &rc);
        HBRUSH brush = CreateSolidBrush(Pal::Bg);
        FillRect(dc, &rc, brush);
        DeleteObject(brush);
        return 1;
    }

    case WM_SIZE:
        if (wParam == SIZE_MINIMIZED)
        {
            return 0;
        }

        LayoutChildren(hwnd);

        if (g_hContent != nullptr)
        {
            SetTimer(hwnd, kResizeTimer, 40, nullptr);
        }

        return 0;

    case WM_TIMER:
        if (wParam == kResizeTimer)
        {
            KillTimer(hwnd, kResizeTimer);
            RebuildContent();
            return 0;
        }

        if (wParam == kDeferredRebuildTimer)
        {
            if (ComboDropdownOpen())
            {
                return 0;
            }

            KillTimer(hwnd, kDeferredRebuildTimer);
            RebuildContent();
            return 0;
        }

        break;

    case WM_GETMINMAXINFO:
    {
        MINMAXINFO* mmi = (MINMAXINFO*)lParam;
        RECT rc = { 0, 0, S(1240), S(680) };
        DWORD style = (DWORD)GetWindowLongPtrW(hwnd, GWL_STYLE);
        DWORD exStyle = (DWORD)GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        AdjustWindowRectEx(&rc, style, FALSE, exStyle);
        mmi->ptMinTrackSize.x = rc.right - rc.left;
        mmi->ptMinTrackSize.y = rc.bottom - rc.top;
        return 0;
    }

    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU)
        {
            return 0;
        }

        break;

    case WM_COMMAND:
        HandleCommand(hwnd, LOWORD(wParam), HIWORD(wParam), (HWND)lParam);
        return 0;

    case WM_NOTIFY:
        return HandleNotify(lParam);

    case WM_DRAWITEM:
        UiPaintOwnerButton((const DRAWITEMSTRUCT*)lParam);
        return TRUE;

    case WM_APP_REBUILD:
        KillTimer(hwnd, kResizeTimer);
        RebuildContent();
        return 0;

    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        KillTimer(hwnd, kResizeTimer);
        KillTimer(hwnd, kDeferredRebuildTimer);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void InitializeAppState()
{
    ApplyTheme(false);
    EnsureSortedCatalogs(g_app);
    g_app.shopNames = getShopNames();
    g_app.autoGoal = 1;
    g_app.builderBuild = PCBuild{};
    g_app.savedLoaded = false;
}
