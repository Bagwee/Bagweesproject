#include <bits/stdc++.h>
#include <fstream>
#include <string>
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shldisp.h>
#include <urlmon.h>
#include <ctime>
#include <cstdlib>
#include <objbase.h>
#pragma comment(lib, "urlmon.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "oleaut32.lib")

using namespace std;


// --- 1. 核心解压函数 (调用 Windows 原生 API) ---
// --- 1. 核心解压函数 (修复版：增加等待机制与错误捕获) ---
// --- 1. 核心解压函数 (Dev-C++ 终极修复版) ---
#include <windows.h>
#include <string>
#include <iostream>
using namespace std;

// --- 极简版解压：直接调用系统命令行 ---
bool ExtractZip(const string& zipFile, const string& dstDir) {
    cout << "正在调用系统命令解压，请稍候..." << endl;
    
    // 确保目标目录存在
    CreateDirectoryA(dstDir.c_str(), NULL);

    // 拼接 tar 命令：tar -xf "压缩包路径" -C "解压目标路径"
    string command = "tar -xf \"" + zipFile + "\" -C \"" + dstDir + "\"";
    
    // 隐藏黑框执行命令
    STARTUPINFOA si = { sizeof(si) };
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi;

    // 执行命令
    bool success = CreateProcessA(NULL, (LPSTR)command.c_str(), NULL, NULL, false, 0, NULL, NULL, &si, &pi);
    
    if (success) {
        // 等待命令执行完毕
        WaitForSingleObject(pi.hProcess, 10000); // 最多等10秒
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        cout << "[成功] 解压完成！" << endl;
        return true;
    } else {
        cout << "[失败] 无法执行系统解压命令。" << endl;
        return false;
    }
}
// --- 2. 辅助函数：在指定目录下创建文件 ---
void CreateFileInDir(const string& targetDir, const string& filename, const string& content) {
    string fullPath = targetDir + "\\" + filename;
    ifstream inFile(fullPath.c_str());
    if (!inFile) { 
        ofstream outFile(fullPath.c_str());
        if (outFile.is_open()) {
            outFile << content;
            outFile.close();
            cout << "[补全成功] 创建: " << fullPath << endl;
        }
    } else {
        inFile.close();
    }
}

// --- 3. 递归搜索、补全并启动 ---
void searchAndFix(const string& dirPath) {
    WIN32_FIND_DATA findData;
    char searchPath[MAX_PATH];
    char fullPath[MAX_PATH];

    sprintf(searchPath, "%s\\*", dirPath.c_str());
    HANDLE hFind = FindFirstFile(searchPath, &findData);
    if (hFind == INVALID_HANDLE_VALUE) return;

    do {
        if (strcmp(findData.cFileName, ".") == 0 || strcmp(findData.cFileName, "..") == 0) continue;
        sprintf(fullPath, "%s\\%s", dirPath.c_str(), findData.cFileName);

        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            searchAndFix(fullPath);
        } else {
            if (strcmp(findData.cFileName, "探险.exe") == 0) {
                cout << "\n发现游戏程序: " << fullPath << endl;
                string gameDir = dirPath;

                // 补全配置文件
                CreateFileInDir(gameDir, "Uif.bagwee", "123");
                string readmeContent = "以下是新手教程：\n1.按方向键控制移动\n2.按E键打开背包\n3.默认密码是123\n祝您游玩愉快";
                CreateFileInDir(gameDir, "README.txt", readmeContent);
                CreateFileInDir(gameDir, "BUG报告.txt", "");
                CreateFileInDir(gameDir, "Sleep.bagwee", "");

                // 生成随机玩家名
                string pname = "player";
                srand((unsigned)time(NULL));
                for (int i = 0; i < 5; i++) pname += char('0' + (1 + rand() % 9));
                CreateFileInDir(gameDir, "Unif.bagwee", pname);

                cout << "正在启动游戏..." << endl;
                ShellExecute(NULL, "open", fullPath, NULL, NULL, SW_SHOW);
                FindClose(hFind);
                exit(0); 
            }
        }
    } while (FindNextFile(hFind, &findData));
    FindClose(hFind);
}

int main() {
    SetConsoleOutputCP(936); 
    system("chcp 936 > nul");

    cout << "=== 游戏启动器：下载/解压/补全/启动 ===" << endl;

    char curDir[MAX_PATH];
    GetCurrentDirectory(MAX_PATH, curDir);
    string currentDir = string(curDir);

    string zipPath = currentDir + "\\UNTitle-main.zip";
    string downloadUrl = "https://codeload.github.com/Bagwee/UNTitle/zip/refs/heads/main";

    // 1. 先尝试在本地搜索
    searchAndFix(currentDir);

    // 2. 如果没找到，执行下载逻辑
    cout << "未找到游戏，准备从网络下载..." << endl;
    HRESULT hr = URLDownloadToFileA(NULL, downloadUrl.c_str(), zipPath.c_str(), 0, NULL);
    
    if (hr == S_OK) {
        cout << "[成功] 下载完成。" << endl;
        
        // 3. 解压文件
        if (ExtractZip(zipPath, currentDir)) {
            // 4. 解压后再次搜索并启动
            cout << "正在搜索解压后的游戏..." << endl;
            searchAndFix(currentDir);
        }
    } else {
        cout << "[失败] 下载失败，请检查网络连接。" << endl;
    }

    cout << "程序执行完毕。" << endl;
    system("pause");
    return 0;
}
