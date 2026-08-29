#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

// 使用動態規劃解決 0/1 背包問題的函數
int knapsackDP(const vector<int>& weights, const vector<int>& values, int n, int W, vector<int>& itemsIncluded) {
    // 創建一個二維向量來儲存每個子問題的最大價值
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    // 自底向上建立 dp 表格
    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= W; w++) {
            // 如果當前物品的重量小於或等於目前的背包容量，決定是否將物品加入背包
            if (weights[i - 1] <= w) {
                // 在包含該物品和不包含該物品之間取最大值
                dp[i][w] = max(dp[i - 1][w], values[i - 1] + dp[i - 1][w - weights[i - 1]]);
            } else {
                // 如果該物品無法被包含，則保持之前的最大值
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    // 反向追蹤找出哪些物品被包含在最優解中
    int w = W;
    for (int i = n; i > 0; i--) {
        // 如果該值來自於包含某物品，則將其設為已包含
        if (dp[i][w] != dp[i - 1][w]) {
            itemsIncluded[i - 1] = 1;
            w -= weights[i - 1]; // 減少剩餘重量
        }
    }

    // 矩陣的最後一格包含最大利潤
    return dp[n][W];
}

int main() {
    // 定義數據集目錄的路徑
    string datasetPath = "dataset/";
    string folderName;

    // 提示使用者輸入包含 item.txt 的資料夾名稱
    cout << "請輸入資料夾名稱: ";
    cin >> folderName;

    // 打開包含重量和價值的檔案
    ifstream file(datasetPath + folderName + "/item.txt");
    if (!file.is_open()) {
        cerr << "無法打開文件！" << endl;
        return 1; // 如果檔案無法打開則退出
    }

    // 從檔案讀取物品數量和背包容量
    int n, W;
    file >> n >> W;

    // 創建向量來儲存物品的重量和價值
    vector<int> weights(n), values(n);
    for (int i = 0; i < n; ++i) {
        file >> weights[i] >> values[i];
    }
    file.close(); // 讀取後關閉檔案

    // 創建向量以追蹤哪些物品被包含在解決方案中
    vector<int> itemsIncluded(n, 0);
    
    // 計算背包容量為 W 時可以攜帶的最大價值
    int maxValue = knapsackDP(weights, values, n, W, itemsIncluded);

    // 打開一個檔案來寫入解決方案
    ofstream outfile("ans_" + folderName + ".txt");
    outfile << "max profit:" << maxValue << endl; // 將最大利潤寫入檔案
    outfile << "solution:"; // 將解決方案（包含哪些物品）寫入檔案
    for (int i = 0; i < n; ++i) {
        outfile << itemsIncluded[i];
    }
    outfile << endl;
    outfile.close(); // 寫入後關閉檔案

    // 通知使用者結果已寫入檔案
    cout << "結果已輸出到 ans_" + folderName + ".txt" << endl;

    return 0;
}