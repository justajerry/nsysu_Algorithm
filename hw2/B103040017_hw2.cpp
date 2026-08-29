//greedy
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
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

    //存放每個物品的weight跟value，以及接下來要計算的cp值
    vector<double> weight(max_num,0);
    vector<double> value(max_num,0);
    vector<vector<double>> cp(max_num,vector<double>(2,0));

    //將每個物品的weight跟value輸入，並算出他們的cp值(value/weight)
    for(int i = 0 ; i < max_num ; i++){
        infile>>weight[i]>>value[i];
        //cout<<weight[i] << " "<< value[i] <<endl;
        cp[i][0] = value[i]/weight[i];
        cp[i][1] = i;
        //cout<<cp[i]<<endl;
    }

    //將cp值從大排到小
    sort(cp.begin(),cp.end(),cmp);

    //最後得出的max profit跟哪件物品有被選擇
    int max_profit = 0;
    int cur_weight = 0;
    string sol(max_num,'0');

    //從cp值高的先取，如果重量超過，就找次高
    for(int i = 0 ; i < max_num;i++){
        int idx = int(cp[i][1]);
        if(cur_weight + weight[idx] <= max_weight){
            cur_weight += weight[idx];
            max_profit += value[idx];
            sol[idx] = '1';
        }
    }

    //輸出得出的max profit& solution
    outfile<<"max profit:"<<max_profit<<endl;
    outfile<<"solution:"+ sol<<endl;

    //關閉兩個檔案
    infile.close();
    outfile.close();

    return 0;
}