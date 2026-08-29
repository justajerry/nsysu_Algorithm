#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

// 定義全域變數
int populationSize = 100; // 種群大小
double crossoverRate = 0.6; // 交叉率
double mutationRate = 0.1; // 突變率
int numItems; // 物品總數
int capacity; // 背包容量
vector<int> weights; // 物品重量
vector<int> values; // 物品價值
int evaluationMax; // 評估次數上限
int numRuns; // 運行次數
vector<vector<int>> population; // 種群
int bestMaxProfit; // 最佳最大利潤
vector<int> bestSolution; // 最佳解決方案

void initializePopulation() {
    // 清空當前種群並重新設置種群大小，每個個體有numItems個基因
    population.clear();
    population.resize(populationSize, vector<int>(numItems));
    for (auto& individual : population) {
        // 給每個基因隨機賦值0或1，0表示不選擇該物品，1表示選擇該物品
        for (int i = 0; i < numItems; ++i) {
            individual[i] = rand() % 2;
        }
    }
}

vector<int> evaluatePopulation() {
    // 計算種群中每個個體的適應度
    vector<int> fitness(populationSize, 0);
    for (int i = 0; i < populationSize; ++i) {
        int totalWeight = 0; // 累計重量
        for (int j = 0; j < numItems; ++j) {
            if (population[i][j]) {
                // 如果選擇了該物品，增加對應的價值和重量
                fitness[i] += values[j];
                totalWeight += weights[j];
            }
        }
        // 如果超過背包容量，則隨機去除物品直到不超重
        while(totalWeight > capacity){
            int n = rand() % numItems;
            if(population[i][n] == 1){
                population[i][n] = 0;
                totalWeight -= weights[n];
                fitness[i] -= values[n];
            }
        }
    }
    return fitness;
}

void updateBestSolution(const vector<int>& fitness) {
    // 更新最佳解
    for (int i = 0; i < populationSize; ++i) {
        if (fitness[i] > bestMaxProfit) {
            // 如果發現更高的適應度，更新最佳利潤和對應解決方案
            bestMaxProfit = fitness[i];
            bestSolution = population[i];
        }
    }
}

void selection(const vector<int>& fitness) {
    // 選擇過程，從種群中選擇個體組成新的種群
    vector<vector<int>> newPopulation;
    while (newPopulation.size() < populationSize) {
        int idx1 = rand() % populationSize;
        // 比較20次，選擇更好的個體
        for(int i = 0; i < 20; i++){
            int rn = rand() % populationSize;
            if(fitness[idx1] < fitness[rn]){
                idx1 = rn;
            }
        }
        newPopulation.push_back(population[idx1]);
    }
    population = newPopulation;
}

void crossover() {
    // 交叉過程，對種群中的個體進行交叉操作
    for (int i = 0; i < populationSize; i += 2) {
        if ((rand() / (double)RAND_MAX) < crossoverRate) {
            int crossPoint = rand() % numItems;
            // 從交叉點開始交換兩個個體的基因
            for (int j = crossPoint; j < numItems; ++j) {
                swap(population[i][j], population[i + 1][j]);
            }
        }
    }
}

void mutate() {
    // 突變過程，對種群中的個體進行突變操作
    for (auto& individual : population) {
        for (int i = 0; i < numItems; ++i) {
            if ((rand() / (double)RAND_MAX) < mutationRate) {
                // 突變操作，改變基因的狀態
                individual[i] = !individual[i];
            }
        }
    }
}

void readData(const string& folderName) {
    // 從指定文件夾讀取數據
    ifstream file("dataset/" + folderName + "/item.txt");
    if (!file.is_open()) {
        cerr << "無法打開文件！" << endl;
        exit(1);
    }

    file >> numItems >> capacity; // 讀取物品數量和背包容量
    weights.resize(numItems);
    values.resize(numItems);

    for (int i = 0; i < numItems; ++i) {
        file >> weights[i] >> values[i]; // 讀取每個物品的重量和價值
    }

    file.close();
}

void runAlgorithm(const string& folderName) {
    // 運行算法
    ofstream outfile("ans_" + folderName + ".txt");

    double avgMaxProfit = 0.0;
    int bestMaxProfitInRuns = 0;

    for (int run = 0; run < numRuns; ++run) {
        initializePopulation();
        int evalCount = 0;
        bestMaxProfit = 0;
        bestSolution.clear();

        while (evalCount < evaluationMax) {
            vector<int> fitness = evaluatePopulation();
            updateBestSolution(fitness);

            selection(fitness);
            crossover();
            mutate();

            evalCount += populationSize;
        }

        avgMaxProfit += bestMaxProfit;
        bestMaxProfitInRuns = max(bestMaxProfitInRuns, bestMaxProfit);

        // 輸出到文件
        outfile << "Run " << run + 1 << ": Max Profit = " << bestMaxProfit << ", Selection: ";
        for (int sel : bestSolution) {
            outfile << sel << " ";
        }
        outfile << endl;
    }

    avgMaxProfit /= numRuns;
    outfile << "Best Max Profit in Runs: " << bestMaxProfitInRuns << endl;
    outfile << "Average Max Profit: " << fixed << setprecision(2) << avgMaxProfit << endl;

    outfile.close();
    cout << "結果已輸出到 ans_" << folderName << ".txt" << endl;
}

int main() {
    srand((unsigned)time(0));
    char con = 'y';
    
    while(con == 'y'){
         // 獲取資料夾名稱
        string folderName;
        cout << "請輸入資料夾名稱: ";
        cin >> folderName;

        readData(folderName);
    
        // 根據資料夾名稱設置評估次數上限
        if(folderName == "dt01"||folderName == "dt02"||folderName == "dt03"){
            if(folderName == "dt01") evaluationMax = 1000;
            else if(folderName == "dt02") evaluationMax = 10000;
            else{
                cout << "請問要進行加分作業嗎？";
                char yn;
                cin >> yn;
                if(yn=='y'){
                    evaluationMax = 500000;
                }
                else{
                    evaluationMax = 1000000;
                }
            }
            numRuns = 30;

            runAlgorithm(folderName);
        }
        else{
            cout << "並沒有這個檔案好嗎" << endl;
        }
        
        cout << "請問要繼續測試嗎？";
        cin >> con;
    }

    return 0;
}