//exhausted
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
using namespace std;
/*
利用dfs暴力搜尋
*/
void dfs(int idx,int cur_profit,int cur_weight,string cur_sol,int& max_profit,int& max_num,int& max_weight,string& sol, vector<int>& weight,vector<int>& value){
    //如果重量或index超出max的話就跳出
    if(cur_weight > max_weight || idx > max_num) return;    

    /*如果現在的profit比已有的max_profit還大
    就更換成現在的profit跟solution
    */
    if(cur_profit > max_profit){
        max_profit = cur_profit;
        sol = cur_sol;
    }
    //boundary condition: 在做到最後一項才出現真正的max_profit&solution
    if(idx == max_num)     return;
    
    //pick this item
    cur_sol[idx] = '1'; 
    dfs(idx+1,cur_profit + value[idx], cur_weight + weight[idx], cur_sol, max_profit,max_num,max_weight,sol,weight,value);

    //not pick this item
    cur_sol[idx] = '0';
    dfs(idx+1,cur_profit, cur_weight, cur_sol, max_profit,max_num,max_weight,sol,weight,value);
    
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
    vector<int> weight(max_num,0);
    vector<int> value(max_num,0);

    //將每個物品的weight跟value輸入
    for(int i = 0 ; i < max_num ; i++){
        infile>>weight[i]>>value[i];
        //cout<<weight[i] << " "<< value[i] <<endl;
    }

    //最後得出的max profit跟哪件物品有被選擇
    int max_profit = 0;
    string cur_sol(max_num,'0'); 
    string sol(max_num,'0');

    //暴力搜尋
    dfs(0,0,0,cur_sol,max_profit,max_num,max_weight,sol,weight,value);

    //輸出得出的max profit& solution
    outfile<<"max profit:"<<max_profit<<endl;
    outfile<<"solution:"+ sol<<endl;

    //關閉兩個檔案
    infile.close();
    outfile.close();
    


    return 0;
}