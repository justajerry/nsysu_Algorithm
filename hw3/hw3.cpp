//greedy
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <cmath>
#include <climits>
using namespace std;
bool cmp(vector<double>& a,vector<double>& b){
    return a[0] > b[0];
}
int main(int argc,char** argv){
    if(argc != 3){  //需要輸入的檔案跟輸出的檔案
        cout<<"invalid"<<endl;
        return 1;
    }

    ifstream infile;    //輸入檔案
    ofstream outfile;   //輸出檔案
    string infile_name = string(argv[1]);   //輸入檔案的名字
    string outfile_name = string(argv[2]);   //輸出檔案的名字
    //開啟檔案
    infile.open(infile_name);   
    outfile.open(outfile_name);

    //輸入檔案第一行的物品數量跟最大容量
    int max_num,max_weight;
    infile>>max_num>>max_weight;

    //存放每個物品的weight跟value
    //dp[i] : 代表背包容量最大為i的時候所能拿到的最大價值
    vector<int> dp(max_weight+1 ,0);
    vector<int> weight(max_num,0);
    vector<int> value(max_num,0); 
    int min_weight = INT_MAX;
    string sol(max_num,'0');
    vector<string> dp_sol(max_weight+1, sol);

    for(int i = 0; i < max_num ; i++){
        infile>>weight[i]>>value[i];
        //if(weight[i] <= max_weight) dp[weight[i]] = value[i];
        min_weight = min(min_weight,weight[i]);
    }

    //先從第一個item開始看，持續更新dp陣列的max profit直到最後一個。
    for(int i = 0; i < max_num ; i++){
        vector<int> prev = dp;
        vector<string> prev_sol = dp_sol;
        for(int w = min_weight ; w <= max_weight ; w++){
            if(w - weight[i] >= 0){
                //dp[w] = max(prev[w], prev[w-weight[i]] + value[i]);
                if(prev[w-weight[i]] + value[i] > prev[w]){
                    dp[w] = prev[w-weight[i]] + value[i];
                    string str = prev_sol[w-weight[i]];
                    str[i] = '1';
                    dp_sol[w] = str;
                }
            }
        }
    }

    //cout<<dp[max_weight]<<endl;
    //cout<<dp_sol[max_weight]<<endl;

    //輸出得出的max profit& solution
    outfile<<"max profit:"<<dp[max_weight]<<endl;
    outfile<<"solution:"+ dp_sol[max_weight]<<endl;

    //關閉兩個檔案
    infile.close();
    outfile.close();

    return 0;
}