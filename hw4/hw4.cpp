/*
利用genetic algorithm 解決 0/1 snapsack problem
eval max:
    dt1:1000
    dt2:10000
    dt3:1000000/500000
*/
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <cmath>
#include <climits>
#include <numeric>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <utility>

using namespace std;

class genetic_algo{
    public:
        genetic_algo(){}
        genetic_algo(
            int evaluation_max,
            int capacity,
            int num_items,
            vector<int> profit,
            vector<int> weight,
            int num_runs,
            string infile_name,
            string outfile_name)
        :evaluation_max(evaluation_max),
        capacity(capacity),
        num_items(num_items),
        profit(profit),
        weight(weight),
        num_runs(num_runs),
        infile_name(infile_name),
        outfile_name(outfile_name)
        {
            srand(time(NULL));
        }
        
        void init();
        vector<int> evaluate(vector<vector<int>>& curr_pop);
        vector<vector<int>> select(const vector<vector<int>>& curr_pop,const vector<int>& curr_object_val,int num_players);
        vector<vector<int>> crossover(vector<vector<int>>& curr_pop,double cr);
        vector<vector<int>> mutate(vector<vector<int>>& curr_pop,double mr);
        void update_best_sol(const vector<vector<int>>& curr_pop,const vector<int>& curr_object_val);
        pair<int,double> run();

        vector<int> curr_object_value;
        vector<vector<int>> curr_population;
        int best_max_profit;
        vector<int> max_profit_sol;

    private:
        int population_size = 100;
        double crossover_rate = 0.6;
        double mutation_rate = 0.1;
        int evaluation_max;
        int capacity;
        vector<int> profit;
        vector<int> weight;
        int num_items;
        int num_players=21;
        int num_runs;
        string infile_name;
        string outfile_name;
};

int main(int argc,char** argv){
    if(argc != 4){  //需要輸入的檔案跟輸出的檔案
        cout<<"invalid"<<endl;
        return 1;
    }

    ifstream infile;    //輸入檔案
    //ofstream outfile;   //輸出檔案
    string infile_name = string(argv[1]);   //輸入檔案的名字
    string outfile_name = string(argv[2]);   //輸出檔案的名字
    //開啟檔案
    infile.open(infile_name);   
    //outfile.open(outfile_name);

    //輸入檔案第一行的物品數量跟最大容量
    int max_num,max_weight;
    infile>>max_num>>max_weight;
    //從input file 讀取重量跟價值
    vector<int> weight(max_num,0);
    vector<int> value(max_num,0);

    for(int i = 0; i < max_num ; i++){
        infile>>weight[i]>>value[i];
    }

    //關閉兩個檔案
    infile.close();
    //outfile.close();

    //讀取自訂的evaluation_max
    int eval_max = atoi(argv[3]);
    pair<int,double> best_and_avg_max_profit;   //讀取執行後的結果
    //執行genetic algorithm
    genetic_algo ga(eval_max,max_weight,max_num,value,weight,30,infile_name,outfile_name);
    best_and_avg_max_profit = ga.run();
    //輸出結果至output file
    //outfile<<"best: "<<fixed<<best_and_avg_max_profit.first<<endl;
    //outfile<<"average: "<<fixed<< setprecision(3) <<best_and_avg_max_profit.second<<endl;
    

    return 0;
}
/*
初始化genetic algorithm所需的population
隨機給0或1，代表第i個物品是否有被拿取
*/
void genetic_algo::init(){
    best_max_profit = 0;
    curr_population = vector<vector<int>>(population_size,vector<int>(num_items));
    
    for(int p = 0; p < population_size; p++){
        for(int i = 0; i < num_items; i++){
            curr_population[p][i] = rand() % 2;
        }
    }
}
/*
計算各個populatoin的總價值
如果計算後超過容量所能承受的最大重量
隨機將其中一個物品移走直到小於容量所能承受的最大重量
*/
vector<int> genetic_algo::evaluate(vector<vector<int>>& curr_pop){
    vector<int> obj_value(population_size,0);
    int cur_capacity;
    for(int p = 0; p < population_size; p++){
        cur_capacity = 0;
        for(int i = 0; i < num_items; i++){
            if(curr_pop[p][i] == 1){
                obj_value[p] += profit[i];
                cur_capacity += weight[i];
            }
        }
        while(cur_capacity > capacity){
            int n = rand() % num_items;
            if(curr_pop[p][n] == 1){
                curr_pop[p][n] = 0;
                cur_capacity -= weight[n];
                obj_value[p] -= profit[n];
            }
        }
    }

    return obj_value;
}
/*
隨機選取num_players的數量進行比較
總價值較大的取代較小的
並將population更新
*/
vector<vector<int>> genetic_algo::select(const vector<vector<int>>& curr_pop,const vector<int>& curr_object_val,int num_players){
    vector<vector<int>> temp_pop(curr_pop.size());
    for(size_t i = 0; i < curr_pop.size();i++){
        int k = rand() % curr_pop.size();
        int curr_max = curr_object_val[k];
        for(int j = 1; j < num_players; j++){
            int n = rand() % curr_pop.size();
            if(curr_object_val[n] > curr_max){
                k = n;
                curr_max = curr_object_val[k];
            }
        }
        temp_pop[i] = curr_pop[k];
    }
    return temp_pop;
}
//one-point crossover
vector<vector<int>> genetic_algo::crossover(vector<vector<int>>& curr_pop,double cr){
    int mid = curr_pop.size() / 2;
    for(int i = 0; i < mid ; i++){
        double r = static_cast<double>(rand()) / RAND_MAX;
        if(r < cr){
            int cut_point = rand() % curr_pop[0].size();
            for(int j = cut_point; j < curr_pop[0].size(); j++){
                swap(curr_pop[i][j], curr_pop[mid+i][j]);
            }
        }
    }
    return curr_pop;
}

vector<vector<int>> genetic_algo::mutate(vector<vector<int>>& curr_pop,double mr){
    for(int p = 0; p < curr_pop.size();p++){
        for(int i = 0; i < curr_pop[0].size();i++){
            double r = static_cast<double>(rand()) / RAND_MAX;
            if(r < mr)  curr_pop[p][i] = !curr_pop[p][i]; 
        }
    }
    return curr_pop;
}

void genetic_algo::update_best_sol(const vector<vector<int>>& curr_pop,const vector<int>& curr_object_val){
    for(int i = 0; i < curr_pop.size();i++){
        if(curr_object_val[i] > best_max_profit){
            best_max_profit = curr_object_val[i];
            max_profit_sol = curr_pop[i];
        }
    }
}

pair<int,double> genetic_algo::run(){
    double avg_max_profit = 0;
    int best_max_profit_in_runs = 0;
    vector<double> avg_obj_val_eval(evaluation_max,0);
    ofstream outfile;   //輸出檔案
    outfile.open(outfile_name);


    for(int r = 0; r < num_runs; r++){
        int eval_cnt = 0;
        double max_profit_so_far = 0;

        init();

        while(eval_cnt < evaluation_max){
            curr_object_value = evaluate(curr_population);
            update_best_sol(curr_population,curr_object_value);

            for(int i = 0; i < population_size; i++){
                if(max_profit_so_far < curr_object_value[i]){
                    max_profit_so_far = curr_object_value[i];
                }
                if(eval_cnt < evaluation_max)   eval_cnt++;
            }

            curr_population = select(curr_population,curr_object_value,num_players);
            curr_population = crossover(curr_population,crossover_rate);
            curr_population = mutate(curr_population, mutation_rate);

            //eval_cnt++;
        }
        avg_max_profit += best_max_profit;
        best_max_profit_in_runs = max(best_max_profit_in_runs,best_max_profit);
        outfile<< r+1 <<" round:"<<endl;
        outfile<<"\tmax profit:"<< best_max_profit <<"\n\tsolution:";
        for(int i = 0; i < num_items ;i++){
            outfile<<max_profit_sol[i];
        }
        outfile<<endl;
    }
    avg_max_profit /= num_runs;

    outfile<<"\nbest: "<<fixed<<best_max_profit_in_runs<<endl;
    outfile<<"average: "<<fixed<< setprecision(3) <<avg_max_profit<<endl;

    outfile.close();

    return make_pair(best_max_profit_in_runs,avg_max_profit);
}