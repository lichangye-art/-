#include "rlutil.h"
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// 強力清空緩衝區函式
void clearBuffer() {
    cin.clear();
    while (cin.get() != '\n' && cin.get() != EOF); 
}

void drawChart(const string& title, const vector<int>& data, const vector<string>& labels) {
    rlutil::cls();
    rlutil::hidecursor(); // 繪圖時隱藏

    int chartBaseY = 20;
    int chartStartX = 12;
    int maxBarHeight = 15;

    int maxValue = 0;
    for (int v : data) if (v > maxValue) maxValue = v;
    if (maxValue <= 0) maxValue = 1;

    rlutil::locate(chartStartX, 2);
    rlutil::setColor(rlutil::YELLOW);
    cout << "=== " << title << " ===" << endl;

    rlutil::setColor(rlutil::WHITE);
    for (int i = 0; i <= maxBarHeight; i++) {
        rlutil::locate(chartStartX - 1, chartBaseY - i);
        cout << "|";
    }

    for (int i = 0; i < (int)data.size(); i++) {
        int scaledHeight = (int)((float)data[i] / maxValue * maxBarHeight);
        int currentX = chartStartX + (i * 10) + 2;

        for (int h = 0; h <= scaledHeight; h++) {
            rlutil::locate(currentX, chartBaseY - h);
            rlutil::setColor(i + 9);
            cout << "####"; 
        }

        rlutil::locate(currentX, chartBaseY + 1);
        rlutil::setColor(rlutil::GREY);
        cout << labels[i];

        rlutil::locate(currentX, chartBaseY - scaledHeight);
        rlutil::setColor(rlutil::WHITE);
        cout << data[i];
    }
    
    rlutil::locate(1, 24);
    rlutil::setColor(rlutil::GREEN);
    cout << "生成完成！請按 Enter 鍵返回輸入...";
    
    // 不要用 rlutil::anykey()，因為它會弄亂 Windows 的輸入狀態
    getchar(); 
}

int main() {
    // 解決中文亂碼問題
    #ifdef _WIN32
    system("chcp 65001 > nul");
    #endif

    while (true) {
        rlutil::showcursor(); // 確保輸入時游標在那裡
        rlutil::cls();
        rlutil::setColor(rlutil::WHITE);

        cout << "--- 終端機圖表生成器 ---" << endl;
        cout << "請輸入主題 (輸入 quit 離開): ";
        
        string title;
        if (!getline(cin, title) || title == "quit") break;
        if (title.empty()) continue; // 防止空主題

        cout << "要輸入幾筆數據? (1-6): ";
        int count;
        if (!(cin >> count)) {
            clearBuffer();
            continue;
        }
        cin.get(); // 吃掉數字後的 Enter

        vector<int> data;
        vector<string> labels;

        for (int i = 0; i < count; i++) {
            string l;
            int v;
            cout << "第 " << i + 1 << " 筆名稱: ";
            getline(cin, l);
            
            cout << "第 " << i + 1 << " 筆數值: ";
            if (!(cin >> v)) {
                v = 0;
                clearBuffer();
            } else {
                cin.get(); // 再次吃掉 Enter
            }
            
            data.push_back(v);
            labels.push_back(l);
        }

        // 執行畫圖
        drawChart(title, data, labels);
    }

    rlutil::showcursor();
    return 0;
}