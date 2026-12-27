#include <bits/stdc++.h>
#include <fstream>
#include <string>
#include <windows.h>
#include <shellapi.h>
#include <cstdio>

using namespace std;

// --- 1. 辅助函数：在指定目录下创建文件 ---
void CreateFileInDir(const string& targetDir, const string& filename, const string& content) {
    string fullPath = targetDir + "\\" + filename;
    
    ifstream inFile(fullPath.c_str());
    if (!inFile) { 
        ofstream outFile(fullPath.c_str());
        if (outFile.is_open()) {
            outFile << content;
            outFile.close();
            cout << "[补全成功] 创建: " << fullPath << endl;
        } else {
            cout << "[补全失败] 无法写入: " << fullPath << endl;
        }
    } else {
        inFile.close();
    }
}

// --- 2. 递归搜索、补全并启动 ---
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
                cout << "正在补全子目录 [" << gameDir << "] 中的配置文件..." << endl;

                CreateFileInDir(gameDir, "Uif.bagwee", "123");

                string readmeContent =
                    "以下是新手教程：\n"
                    "1.按方向键(就那些箭头)来控制移动\n"
                    "2.按E键打开背包或箱子\n"
                    "3.手持弓或弩并且背包里有箭时可以按左键发射箭\n"
                    "4.默认密码是123\n"
                    "5.有问题发邮件到Bagwee123@163.com\n"
                    "以下是注意事项：\n"
                    "再打开前记得在系统自带的杀毒软件中添加白名单...\n"
                    "祝您游玩愉快";
                CreateFileInDir(gameDir, "README.txt", readmeContent);
                CreateFileInDir(gameDir, "BUG报告.txt", "");
                CreateFileInDir(gameDir, "Sleep.bagwee", "");
				string pname="player";
				srand(time(NULL));
				for(int i=0;i<5;i++){
					int pbh;
					pbh=1+rand()%9;
					pname+=char('0'+pbh);
				}
				CreateFileInDir(gameDir, "Unif.bagwee", pname);
                cout << "正在启动游戏..." << endl;
                HINSTANCE result = ShellExecute(NULL, "open", fullPath, NULL, NULL, SW_SHOW);
                if ((INT_PTR)result <= 32) {
                    cerr << "启动失败！" << endl;
                }
                
                FindClose(hFind);
                exit(0); 
            }
        }
    } while (FindNextFile(hFind, &findData));

    FindClose(hFind);
}

int main() {
    // 【修改点】设置为 GBK 编码 (936)
    SetConsoleOutputCP(936); 
    system("chcp 936 > nul");

    cout << "=== 游戏启动器：深度搜索与自动补全 (GBK模式) ===" << endl;

    char curDir[MAX_PATH];
    GetCurrentDirectory(MAX_PATH, curDir);
    
    searchAndFix(string(curDir));

    cout << "未在子目录中找到 '探险.exe'。" << endl;
    system("pause");
    return 0;
}
