#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <shobjidl.h>
#include <string>
#include <vector>
#include <filesystem>
#include <cwctype>
#include <system_error>
#include <fstream>
#include <shlobj.h>

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "shell32.lib")

namespace {
constexpr wchar_t kClassName[] = L"NSXMainWindow";
constexpr int ID_FILE_ADD_FOLDER = 1001;
constexpr int ID_FILE_REFRESH = 1002;
constexpr int ID_FILE_EXIT = 1003;
constexpr int ID_EMU_START = 1101;
constexpr int ID_EMU_PAUSE = 1102;
constexpr int ID_EMU_STOP = 1103;
constexpr int ID_VIEW_STATUS = 1201;
constexpr int ID_VIEW_TOOLBAR = 1202;
constexpr int ID_OPTIONS_GENERAL = 1301;
constexpr int ID_OPTIONS_GRAPHICS = 1302;
constexpr int ID_OPTIONS_AUDIO = 1303;
constexpr int ID_OPTIONS_CONTROLS = 1304;
constexpr int ID_TOOLS_LOGS = 1401;
constexpr int ID_TOOLS_SAVES = 1402;
constexpr int ID_HELP_GUIDE = 1501;
constexpr int ID_HELP_ABOUT = 1502;
constexpr int IDC_LIBRARY = 2001;
constexpr int IDC_STATUS = 2002;\nconstexpr UINT ID_GAME_START = 3001;\nconstexpr UINT ID_GAME_FAVORITE = 3002;\nconstexpr UINT ID_GAME_OPEN_LOCATION = 3003;\nconstexpr UINT ID_GAME_PROPERTIES = 3004;

HWND g_mainWindow = nullptr;
HWND g_library = nullptr;
HWND g_status = nullptr;
HWND g_toolbar = nullptr;
bool g_showStatus = true;
bool g_showToolbar = true;
std::vector<std::wstring> g_gameFolders;
std::size_t g_detectedFiles = 0;\nstd::vector<std::wstring> g_favorites;

void SetStatus(const std::wstring& message);
void ScanFolder(const std::wstring& folder);

std::filesystem::path SettingsDirectory() {
    PWSTR appData = nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_RoamingAppData, KF_FLAG_CREATE, nullptr, &appData)) || !appData) return {};
    std::filesystem::path dir = std::filesystem::path(appData) / L"NSX";
    CoTaskMemFree(appData);
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    return ec ? std::filesystem::path{} : dir;
}

void SaveLibraryFolders() {
    const auto dir = SettingsDirectory();
    if (dir.empty()) return;
    std::wofstream file(dir / L"library_folders.txt", std::ios::trunc);
    if (!file) return;
    for (const auto& folder : g_gameFolders) file << folder << L'\n';
}

std::filesystem::path FavoritesConfigPath() {\n    const auto dir = SettingsDirectory();\n    return dir.empty() ? std::filesystem::path{} : dir / L"favorites.txt";\n}\n\nvoid SaveFavorites() {\n    const auto path = FavoritesConfigPath();\n    if (path.empty()) return;\n    std::wofstream file(path, std::ios::trunc);\n    if (!file) return;\n    for (const auto& item : g_favorites) file << item << L'\n';\n}\n\nvoid LoadFavorites() {\n    const auto path = FavoritesConfigPath();\n    if (path.empty()) return;\n    std::wifstream file(path);\n    std::wstring item;\n    while (std::getline(file, item)) if (!item.empty()) g_favorites.push_back(item);\n}\n\nbool IsFavorite(const std::wstring& path) {\n    for (const auto& item : g_favorites) if (_wcsicmp(item.c_str(), path.c_str()) == 0) return true;\n    return false;\n}\n\nvoid ToggleFavorite(const std::wstring& path) {\n    auto it = g_favorites.begin();\n    for (; it != g_favorites.end(); ++it) if (_wcsicmp(it->c_str(), path.c_str()) == 0) break;\n    if (it == g_favorites.end()) g_favorites.push_back(path); else g_favorites.erase(it);\n    SaveFavorites();\n    SetStatus(IsFavorite(path) ? L"Jogo adicionado aos favoritos." : L"Jogo removido dos favoritos.");\n}\n\nvoid LoadLibraryFolders() {
    const auto dir = SettingsDirectory();
    if (dir.empty()) return;
    std::wifstream file(dir / L"library_folders.txt");
    std::wstring folder;
    while (std::getline(file, folder)) {
        if (folder.empty()) continue;
        std::error_code ec;
        if (std::filesystem::is_directory(folder, ec) && !ec) {
            bool duplicate = false;
            for (const auto& current : g_gameFolders) if (_wcsicmp(current.c_str(), folder.c_str()) == 0) duplicate = true;
            if (!duplicate) g_gameFolders.push_back(folder);
        }
    }
}

void RefreshLibrary() {
    if (!g_library) return;
    ListView_DeleteAllItems(g_library);
    g_detectedFiles = 0;
    for (const auto& folder : g_gameFolders) ScanFolder(folder);
    if (g_detectedFiles == 0) {
        LVITEMW empty{}; empty.mask = LVIF_TEXT; empty.iItem = 0;
        empty.pszText = const_cast<wchar_t*>(L"Nenhum arquivo de jogo reconhecido");
        const int row = ListView_InsertItem(g_library, &empty);
        if (row >= 0) {
            ListView_SetItemText(g_library, row, 1, const_cast<wchar_t*>(L"—"));
            ListView_SetItemText(g_library, row, 2, const_cast<wchar_t*>(L"Adicione uma pasta com arquivos NSP, XCI, NCA, NRO, NSZ ou XCZ"));
        }
    }
    SetStatus(L"Biblioteca atualizada: " + std::to_wstring(g_detectedFiles) + L" arquivo(s) reconhecido(s) em " + std::to_wstring(g_gameFolders.size()) + L" pasta(s). O carregador ainda não está implementado.");
}


std::wstring UpperExtension(const std::filesystem::path& path) {
    std::wstring ext = path.extension().wstring();
    for (auto& ch : ext) ch = static_cast<wchar_t>(towupper(ch));
    return ext;
}

bool IsRecognizedContent(const std::filesystem::path& path) {
    const auto ext = UpperExtension(path);
    return ext == L".NSP" || ext == L".XCI" || ext == L".NCA" || ext == L".NRO" || ext == L".NSZ" || ext == L".XCZ";
}

void AddGameFile(const std::filesystem::directory_entry& entry) {
    const auto path = entry.path();
    const std::wstring fullPath = path.wstring();
    const std::wstring filename = path.filename().wstring();
    const std::wstring extension = UpperExtension(path);
    LVITEMW item{};
    item.mask = LVIF_TEXT;
    item.iItem = ListView_GetItemCount(g_library);
    item.pszText = const_cast<wchar_t*>(filename.c_str());
    const int row = ListView_InsertItem(g_library, &item);
    if (row >= 0) {
        ListView_SetItemText(g_library, row, 1, const_cast<wchar_t*>(extension.c_str()));
        ListView_SetItemText(g_library, row, 2, const_cast<wchar_t*>(fullPath.c_str()));
        ++g_detectedFiles;
    }
}

void ScanFolder(const std::wstring& folder) {
    std::error_code ec;
    const std::filesystem::recursive_directory_iterator end;
    std::filesystem::recursive_directory_iterator it(
        std::filesystem::path(folder),
        std::filesystem::directory_options::skip_permission_denied, ec);
    while (!ec && it != end) {
        const auto entry = *it;
        std::error_code itemError;
        if (entry.is_regular_file(itemError) && !itemError && IsRecognizedContent(entry.path())) {
            AddGameFile(entry);
        }
        it.increment(ec);
    }
}

void SetStatus(const std::wstring& message) {
    if (g_status) SendMessageW(g_status, SB_SETTEXTW, 0, reinterpret_cast<LPARAM>(message.c_str()));
}

void AddFolderToLibrary(const std::wstring& folder) {
    if (!g_library) return;
    for (const auto& existing : g_gameFolders) {
        if (_wcsicmp(existing.c_str(), folder.c_str()) == 0) { SetStatus(L"Esta pasta já está na biblioteca."); return; }
    }
    g_gameFolders.push_back(folder);
    SaveLibraryFolders();
    RefreshLibrary();
}

void ChooseGameFolder(HWND owner) {
    IFileDialog* dialog = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(&dialog));
    if (FAILED(hr) || !dialog) {
        MessageBoxW(owner, L"Não foi possível abrir o seletor de pastas.", L"NSX", MB_ICONERROR);
        return;
    }

    DWORD options = 0;
    dialog->GetOptions(&options);
    dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST);
    dialog->SetTitle(L"Selecione uma pasta que contém seus jogos");
    hr = dialog->Show(owner);
    if (SUCCEEDED(hr)) {
        IShellItem* item = nullptr;
        if (SUCCEEDED(dialog->GetResult(&item)) && item) {
            PWSTR path = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path) {
                AddFolderToLibrary(path);
                CoTaskMemFree(path);
            }
            item->Release();
        }
    }
    dialog->Release();
}

void AddMenuItem(HMENU menu, UINT id, const wchar_t* label) {
    AppendMenuW(menu, MF_STRING, id, label);
}

HMENU BuildMenu() {
    HMENU bar = CreateMenu();
    HMENU file = CreatePopupMenu();
    AddMenuItem(file, ID_FILE_ADD_FOLDER, L"Adicionar pasta de jogos...");
    AddMenuItem(file, ID_FILE_REFRESH, L"Atualizar biblioteca");
    AppendMenuW(file, MF_SEPARATOR, 0, nullptr);
    AddMenuItem(file, ID_FILE_EXIT, L"Sair");
    AppendMenuW(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(file), L"Arquivo");

    HMENU emulation = CreatePopupMenu();
    AddMenuItem(emulation, ID_EMU_START, L"Iniciar");
    AddMenuItem(emulation, ID_EMU_PAUSE, L"Pausar");
    AddMenuItem(emulation, ID_EMU_STOP, L"Parar");
    AppendMenuW(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(emulation), L"Emulação");

    HMENU view = CreatePopupMenu();
    AppendMenuW(view, MF_STRING | MF_CHECKED, ID_VIEW_TOOLBAR, L"Barra de ferramentas");
    AppendMenuW(view, MF_STRING | MF_CHECKED, ID_VIEW_STATUS, L"Barra de status");
    AppendMenuW(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(view), L"Exibir");

    HMENU options = CreatePopupMenu();
    AddMenuItem(options, ID_OPTIONS_GENERAL, L"Geral...");
    AddMenuItem(options, ID_OPTIONS_GRAPHICS, L"Gráficos...");
    AddMenuItem(options, ID_OPTIONS_AUDIO, L"Áudio...");
    AddMenuItem(options, ID_OPTIONS_CONTROLS, L"Controles...");
    AppendMenuW(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(options), L"Opções");

    HMENU tools = CreatePopupMenu();
    AddMenuItem(tools, ID_TOOLS_LOGS, L"Abrir logs");
    AddMenuItem(tools, ID_TOOLS_SAVES, L"Abrir pasta de saves");
    AppendMenuW(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(tools), L"Ferramentas");

    HMENU help = CreatePopupMenu();
    AddMenuItem(help, ID_HELP_GUIDE, L"Guia de configuração");
    AddMenuItem(help, ID_HELP_ABOUT, L"Sobre o NSX");
    AppendMenuW(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(help), L"Ajuda");
    return bar;
}

void ShowPlannedFeature(const wchar_t* feature) {
    std::wstring message = feature;
    message += L" ainda não está implementado. O item aparece no menu para definir a interface planejada.";
    MessageBoxW(g_mainWindow, message.c_str(), L"NSX — recurso planejado", MB_ICONINFORMATION);
}

void ShowGameContextMenu(HWND window, int x, int y) {\n    const int selected = ListView_GetNextItem(g_library, -1, LVNI_SELECTED);\n    if (selected < 0) return;\n    wchar_t path[MAX_PATH * 4] = {};\n    ListView_GetItemText(g_library, selected, 2, path, static_cast<int>(std::size(path)));\n    if (!path[0]) return;\n    const bool favorite = IsFavorite(path);\n    HMENU menu = CreatePopupMenu();\n    AppendMenuW(menu, MF_STRING, ID_GAME_START, L"Iniciar");\n    AppendMenuW(menu, MF_STRING, ID_GAME_FAVORITE, favorite ? L"Remover dos favoritos" : L"Adicionar aos favoritos");\n    AppendMenuW(menu, MF_STRING, ID_GAME_OPEN_LOCATION, L"Abrir localização do arquivo");\n    AppendMenuW(menu, MF_STRING, ID_GAME_PROPERTIES, L"Propriedades");\n    SetForegroundWindow(window);\n    const UINT command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, x, y, 0, window, nullptr);\n    DestroyMenu(menu);\n    if (command == ID_GAME_START) ShowPlannedFeature(L"Iniciar jogo");\n    else if (command == ID_GAME_FAVORITE) ToggleFavorite(path);\n    else if (command == ID_GAME_OPEN_LOCATION) {\n        std::wstring args = L"/select,\\\"" + std::wstring(path) + L"\\\"";\n        ShellExecuteW(window, L"open", L"explorer.exe", args.c_str(), nullptr, SW_SHOWNORMAL);\n    } else if (command == ID_GAME_PROPERTIES) {\n        std::wstring info = L"Arquivo: "; info += path;\n        info += IsFavorite(path) ? L"\\nFavorito: Sim" : L"\\nFavorito: Não";\n        info += L"\\n\\nO carregamento e a leitura de metadados ainda não estão implementados.";\n        MessageBoxW(window, info.c_str(), L"Propriedades do conteúdo", MB_OK | MB_ICONINFORMATION);\n    }\n}\n\nvoid CreateLibrary(HWND window) {
    g_library = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        0, 0, 0, 0, window, reinterpret_cast<HMENU>(IDC_LIBRARY),
        GetModuleHandleW(nullptr), nullptr);
    ListView_SetExtendedListViewStyle(g_library, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | LVS_EX_GRIDLINES);

    LVCOLUMNW column{};
    column.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    column.pszText = const_cast<wchar_t*>(L"Nome");
    column.cx = 330;
    ListView_InsertColumn(g_library, 0, &column);
    column.pszText = const_cast<wchar_t*>(L"Tipo");
    column.cx = 100;
    ListView_InsertColumn(g_library, 1, &column);
    column.pszText = const_cast<wchar_t*>(L"Localização");
    column.cx = 520;
    ListView_InsertColumn(g_library, 2, &column);

    LVITEMW item{};
    item.mask = LVIF_TEXT;
    item.iItem = 0;
    item.pszText = const_cast<wchar_t*>(L"Nenhuma pasta adicionada");
    ListView_InsertItem(g_library, &item);
    ListView_SetItemText(g_library, 0, 1, const_cast<wchar_t*>(L"—"));
    ListView_SetItemText(g_library, 0, 2, const_cast<wchar_t*>(L"Use Arquivo > Adicionar pasta de jogos"));
}

void Layout(HWND window) {
    RECT client{};
    GetClientRect(window, &client);
    int top = 0;
    if (g_toolbar && g_showToolbar) {
        SendMessageW(g_toolbar, TB_AUTOSIZE, 0, 0);
        RECT r{};
        GetWindowRect(g_toolbar, &r);
        top = r.bottom - r.top;
    }
    int bottom = 0;
    if (g_status && g_showStatus) {
        SendMessageW(g_status, WM_SIZE, 0, 0);
        RECT r{};
        GetWindowRect(g_status, &r);
        bottom = r.bottom - r.top;
    }
    if (g_library) MoveWindow(g_library, 0, top, client.right, client.bottom - top - bottom, TRUE);
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE: {
        g_mainWindow = window;
        INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_LISTVIEW_CLASSES | ICC_BAR_CLASSES | ICC_STANDARD_CLASSES};
        InitCommonControlsEx(&controls);
        CreateLibrary(window);
        g_status = CreateWindowExW(0, STATUSCLASSNAMEW, L"Pronto — NSX v0.1b | Núcleo de emulação ainda não conectado",
            WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP, 0, 0, 0, 0, window,
            reinterpret_cast<HMENU>(IDC_STATUS), GetModuleHandleW(nullptr), nullptr);
        g_toolbar = CreateWindowExW(0, TOOLBARCLASSNAMEW, nullptr,
            WS_CHILD | WS_VISIBLE | TBSTYLE_FLAT | CCS_TOP | TBSTYLE_LIST,
            0, 0, 0, 0, window, nullptr, GetModuleHandleW(nullptr), nullptr);
        SendMessageW(g_toolbar, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);
        TBBUTTON buttons[2]{};
        buttons[0].iBitmap = I_IMAGENONE;
        buttons[0].idCommand = ID_FILE_ADD_FOLDER;
        buttons[0].fsState = TBSTATE_ENABLED;
        buttons[0].fsStyle = BTNS_BUTTON | BTNS_AUTOSIZE;
        buttons[0].iString = reinterpret_cast<INT_PTR>(L"Adicionar pasta");
        buttons[1].iBitmap = I_IMAGENONE;
        buttons[1].idCommand = ID_FILE_REFRESH;
        buttons[1].fsState = TBSTATE_ENABLED;
        buttons[1].fsStyle = BTNS_BUTTON | BTNS_AUTOSIZE;
        buttons[1].iString = reinterpret_cast<INT_PTR>(L"Atualizar");
        SendMessageW(g_toolbar, TB_ADDBUTTONS, 2, reinterpret_cast<LPARAM>(buttons));
        LoadLibraryFolders();
        RefreshLibrary();
        Layout(window);
        return 0;
    }
    case WM_SIZE:
        Layout(window);
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_FILE_ADD_FOLDER: ChooseGameFolder(window); return 0;
        case ID_FILE_REFRESH:
            RefreshLibrary();
            return 0;
        case ID_FILE_EXIT: DestroyWindow(window); return 0;
        case ID_EMU_START: ShowPlannedFeature(L"Iniciar jogo"); return 0;
        case ID_EMU_PAUSE: ShowPlannedFeature(L"Pausar emulação"); return 0;
        case ID_EMU_STOP: ShowPlannedFeature(L"Parar emulação"); return 0;
        case ID_VIEW_STATUS:
            g_showStatus = !g_showStatus;
            ShowWindow(g_status, g_showStatus ? SW_SHOW : SW_HIDE);
            CheckMenuItem(GetMenu(window), ID_VIEW_STATUS, MF_BYCOMMAND | (g_showStatus ? MF_CHECKED : MF_UNCHECKED));
            Layout(window); return 0;
        case ID_VIEW_TOOLBAR:
            g_showToolbar = !g_showToolbar;
            ShowWindow(g_toolbar, g_showToolbar ? SW_SHOW : SW_HIDE);
            CheckMenuItem(GetMenu(window), ID_VIEW_TOOLBAR, MF_BYCOMMAND | (g_showToolbar ? MF_CHECKED : MF_UNCHECKED));
            Layout(window); return 0;
        case ID_OPTIONS_GENERAL: ShowPlannedFeature(L"Opções gerais"); return 0;
        case ID_OPTIONS_GRAPHICS: ShowPlannedFeature(L"Configurações gráficas"); return 0;
        case ID_OPTIONS_AUDIO: ShowPlannedFeature(L"Configurações de áudio"); return 0;
        case ID_OPTIONS_CONTROLS: ShowPlannedFeature(L"Configurações de controles"); return 0;
        case ID_TOOLS_LOGS: ShowPlannedFeature(L"Visualizador de logs"); return 0;
        case ID_TOOLS_SAVES: ShowPlannedFeature(L"Gerenciador de saves"); return 0;
        case ID_HELP_GUIDE:
            MessageBoxW(window, L"Adicione uma pasta em Arquivo > Adicionar pasta de jogos. A leitura e execução de jogos ainda serão implementadas.", L"Guia do NSX", MB_ICONINFORMATION);
            return 0;
        case ID_HELP_ABOUT:
            MessageBoxW(window, L"NSX — Nintendo Switch Emulator\nVersão 0.1b\nInterface inicial Win32. Núcleo de emulação não implementado.", L"Sobre o NSX", MB_ICONINFORMATION);
            return 0;
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand) {
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = kClassName;
    if (!RegisterClassExW(&wc)) {
        if (SUCCEEDED(com)) CoUninitialize();
        return 1;
    }

    HWND window = CreateWindowExW(0, kClassName, L"NSX — Nintendo Switch Emulator",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1100, 700,
        nullptr, BuildMenu(), instance, nullptr);
    if (!window) {
        if (SUCCEEDED(com)) CoUninitialize();
        return 1;
    }
    ShowWindow(window, showCommand);
    UpdateWindow(window);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (SUCCEEDED(com)) CoUninitialize();
    return static_cast<int>(msg.wParam);
}
