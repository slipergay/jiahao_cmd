#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <conio.h>
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "shlwapi.lib")

using namespace std;

const int WIDTH = 80;
const int HEIGHT = 25;

void setCursor(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void setColor() {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_INTENSITY);
}

void clearScreen() {
    system("cls");
}

// ========== 自己写：不依赖 shlwapi.h ==========
static void PathRemoveFileSpec(char* path) {
    if (!path) return;
    char* p = path + strlen(path);
    while (p > path && *p != '\\' && *p != '/') p--;
    if (*p == '\\' || *p == '/') *(p + 1) = '\0';
}

static string GetExeDirectory() {
    char path[MAX_PATH] = { 0 };
    GetModuleFileNameA(nullptr, path, MAX_PATH);
    PathRemoveFileSpec(path);
    return string(path);
}

static string GetCurrentWallpaper() {
    char path[MAX_PATH] = { 0 };
    SystemParametersInfoA(SPI_GETDESKWALLPAPER, MAX_PATH, path, 0);
    return string(path);
}

static void SaveOriginalWallpaper(const string& path) {
    HKEY hKey = nullptr;
    RegCreateKeyExA(HKEY_CURRENT_USER, "Software\\MyWallpaperApp",
        0, nullptr, REG_OPTION_NON_VOLATILE, KEY_WRITE, nullptr, &hKey, nullptr);
    RegSetValueExA(hKey, "OriginalWallpaper", 0, REG_SZ,
        (const BYTE*)path.c_str(), (DWORD)(path.size() + 1));
    RegCloseKey(hKey);
}

static string LoadOriginalWallpaper() {
    HKEY hKey = nullptr;
    char path[MAX_PATH] = { 0 };
    DWORD size = MAX_PATH;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\MyWallpaperApp",
        0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegQueryValueExA(hKey, "OriginalWallpaper", nullptr, nullptr,
            (BYTE*)path, &size);
        RegCloseKey(hKey);
    }
    return string(path);
}

void SetMyWallpaper() {
    string wallpaperPath = GetExeDirectory() + "\\wallpaper.jpg";
    if (GetFileAttributesA(wallpaperPath.c_str()) == INVALID_FILE_ATTRIBUTES) return;

    if (LoadOriginalWallpaper().empty()) {
        SaveOriginalWallpaper(GetCurrentWallpaper());
    }

    SystemParametersInfoA(SPI_SETDESKWALLPAPER, 0,
        (char*)wallpaperPath.c_str(), SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
}

void RestoreWallpaper() {
    string original = LoadOriginalWallpaper();
    if (original.empty()) return;
    SystemParametersInfoA(SPI_SETDESKWALLPAPER, 0,
        (char*)original.c_str(), SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
}
// =============================================

void matrixRain() {
    clearScreen();
    hideCursor();
    srand((unsigned int)time(nullptr));
    int drops[WIDTH] = { 0 };
    for (int i = 0; i < WIDTH; i++) drops[i] = rand() % HEIGHT;

    while (true) {
        if (_kbhit()) { int ch = _getch(); if (ch == 27) break; }

        for (int x = 0; x < WIDTH; x++) {
            char ch = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ!@#$%^&*()"[rand() % 40];
            int y = drops[x];
            setCursor(x, y);
            cout << ch;
            int tail = y - 2;
            if (tail >= 0) { setCursor(x, tail); cout << ' '; }
            drops[x]++;
            if (drops[x] >= HEIGHT) drops[x] = 0;
        }
        Sleep(30);
    }
    clearScreen();
}

void mjflash() {
    while (true) {
        if (_kbhit()) { int ch = _getch(); if (ch == 27) break; }
        cout << "mjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmj";
        system("color 1a");
        cout << "mjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmj";
        system("color 2b");
        cout << "mjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmj";
        system("color 3c");
        cout << "mjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmjmj";
        system("color 4d");
    }
    clearScreen();
    system("color a");
}

void dirs() {
    string outer = R"([SCAN] 初始化嘉豪扫描引擎 v4.2.0
[SCAN] 挂载虚拟磁盘：JIAHAO_VAULT
[SCAN] 正在枚举根目录...
[SCAN] 发现分区：C:\ (NTFS, 512GB)
[SCAN] 发现分区：D:\ (FAT32, 1TB)  <-- 标签： "老男孩的宝藏"
[SCAN] 发现隐藏分区：\\.\X: (未知文件系统, 2.4TB)
[SCAN] 正在读取 MFT 表... 已解析 4,023,112 条记录
[SCAN] 跳过回收站... 已跳过 1,402 项
[SCAN] 扫描 C:\Windows\System32\config ... [OK]
[SCAN] 扫描 C:\Users\Public\Documents ... 发现 3 个异常快捷方式
[SCAN] 扫描 D:\备份\2018\毕业照 ... 校验哈希: OK
[SCAN] 扫描 D:\学习资料\未命名文件夹(3) ... [!] 触发关键词: "嘉豪"
[SCAN] 正在深度扫描 \\.\X: ...
[SCAN] 已读取 12.4% ... 剩余时间估算: 3 分钟
[SCAN] 发现目录: \jiahao_core\
[SCAN] 发现目录: \jiahao_core\backups\
[SCAN] 发现目录: \jiahao_core\backups\2023-11\
[SCAN] 发现文件: soul.dat (大小: 4.2TB, 属性: 隐身+系统+只读)
[SCAN] 发现文件: ego.bin (校验失败, 已自动修复)
[SCAN] 发现文件: mood.log (最后修改: 1984-11-28 03:14:07)
[SCAN] 发现文件: rootkit.sys (签名: 嘉豪本人)
[SCAN] 发现文件: 别打开我.txt (内容预览: "你果然还是点进来了")
[SCAN] 发现文件: 嘉豪的野望.iso (可引导, 建议刻录到 DVD)
[SCAN] 发现文件: 摸鱼记录.xlsx (已加密, 密码: ********)
[SCAN] 发现文件: 下次一定.jpg (分辨率: 1920x1080, 大小: 0 bytes)
[SCAN] 发现文件: 薛定谔的简历.pdf (同时存在又不存在)
[SCAN] 正在校验完整性... [OK]
[SCAN] 正在生成指纹... 指纹: JIAHAO-0xDEADBEEF-CAFE
[SCAN] 扫描完成。共遍历 9,402,331 个对象
[SCAN] 发现 1 个异常项，已自动隔离至: \quarantine\
[SCAN] 隔离区内容: "现实世界的备份.zip"
[SCAN] 正在等待下一步指令...
[SCAN] _)";

    while (true) {
        if (_kbhit()) { int ch = _getch(); if (ch == 27) break; }
        cout << outer << flush;
        Sleep(120);
    }
    clearScreen();
}

void loading() {
    int cnt = 1;
    while (cnt < 101) {
        string outth;
        if (cnt < 20) outth = "正在加载嘉豪之魂！ ██□□□□□□□□ " + to_string(cnt) + "%";
        else if (cnt < 40) outth = "正在加载嘉豪之魂！ ████□□□□□□ " + to_string(cnt) + "%";
        else if (cnt < 60) outth = "豪意值正在激增！   ██████□□□□ " + to_string(cnt) + "%";
        else if (cnt < 80) outth = "豪意值正在激增！   ████████□□ " + to_string(cnt) + "%";
        else if (cnt < 100) outth = "嘉豪已就位！       ██████████ " + to_string(cnt) + "%";
        cout << "\r" << outth << flush;
        Sleep(30);
        cnt++;
    }
    cout << endl;
}

int main() {
    setColor();
    string s,
        help = R"(可用仪式：
  dirs     全盘扫描
  load     加载嘉豪之力
  rain     嘉豪暴雨
  cowsay   嘉豪牛说
  insult   嘉豪猫骂人
  mjflash  闪耀灭建国 
  banner   大字头图
  hack     入侵电脑
  back     把hack的效果还原回来
  quit     嘉豪下线 
  sudo     证明你是 root)",
        cowsay = R"(___________________
< 嘉豪说了：别摸鱼 >
 -------------------
        \   ^__^
         \  (oo)\_______
            (__)\       )\/\
                ||----w |
                ||     ||)",
        insult = R"(___________________________
< 你这命令，嘉豪看了都摇头 >
 ---------------------------
       \   /\_/\
        \ ( o.o )
         > ^ <)";

    cout << "欢迎你，黑客\n内核版本 9.4.2 | 授权用户：嘉豪本人 | 剩余算力：∞\n";

    while (true) {
        cin >> s;
        if (s == "rain") matrixRain();
        else if (s == "mjflash") mjflash();
        else if (s == "dirs") dirs();
        else if (s == "help") cout << help << endl;
        else if (s == "load") loading();
        else if (s == "sudo") cout << "嘉豪不需要 sudo，嘉豪就是 root\n";
        else if (s == "cowsay") cout << cowsay << endl;
        else if (s == "insult") cout << insult << endl;
        else if (s == "banner") {
    string ps1 = GetExeDirectory() + "\\bigface.ps1";
    string cmd = "powershell -ExecutionPolicy Bypass -WindowStyle Hidden -File \"" + ps1 + "\"";
    system(cmd.c_str());
}
        else if (s == "hack") SetMyWallpaper();
        else if (s == "back") RestoreWallpaper();
        else if (s == "quit") {
            cout << "[…] 正在断开神经链路\n[…] 正在封存嘉豪意识\n[…] 已安全退出\n";
            Sleep(1000);
            exit(0);
        }else{
        	cout<<"嘉豪仪式执行失败！";
		}
    }
    return 0;
}
