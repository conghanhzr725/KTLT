#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>

using namespace std;

struct Record { string id; double score, age; bool s_miss, a_miss; double zscore; };

void readData(vector<Record>& recs) {
    ifstream in("data/dataset_b10.csv"); if(!in.is_open()) return;
    string line; if(getline(in,line)){}
    while(getline(in,line)){
        if(line.empty()) continue;
        stringstream ss(line); string id, ss_score, ss_age;
        if(getline(ss,id,',') && getline(ss,ss_score,',') && getline(ss,ss_age)){
            Record r; r.id=id;
            try{ r.score=stod(ss_score); r.s_miss=false; }catch(...){ r.s_miss=true; r.score=0; }
            try{ r.age=stod(ss_age); r.a_miss=false; }catch(...){ r.a_miss=true; r.age=0; }
            recs.push_back(r);
        }
    }
    in.close();
}

void cleanData(vector<Record>& recs) {
    double s_sum=0, a_sum=0; int s_cnt=0, a_cnt=0;
    for(auto& r:recs){ if(!r.s_miss){ s_sum+=r.score; s_cnt++; } if(!r.a_miss){ a_sum+=r.age; a_cnt++; } }
    double sm = s_cnt>0?s_sum/s_cnt:0, am = a_cnt>0?a_sum/a_cnt:0;
    for(auto& r:recs){ if(r.s_miss) r.score=sm; if(r.a_miss) r.age=am; }
}

void calcZScore(vector<Record>& recs) {
    double sum=0, n=recs.size();
    for(auto& r:recs) sum+=r.score;
    double m=n>0?sum/n:0, sq=0;
    for(auto& r:recs) sq+=(r.score-m)*(r.score-m);
    double stddev=n>1?sqrt(sq/(n-1)):0;
    for(auto& r:recs) r.zscore=stddev>0?(r.score-m)/stddev:0;
}

void writeReport(const vector<Record>& recs) {
    ofstream out("output/report_b10.txt"); if(!out.is_open()) return;
    out<<"id,score,age,zscore\n"<<fixed<<setprecision(6);
    for(const auto& r:recs) out<<r.id<<","<<r.score<<","<<r.age<<","<<r.zscore<<"\n";
    out.close();
    
    ofstream hout("output/histogram_b10.txt"); if(!hout.is_open()) return;
    hout<<"ASCII Histogram of Scores:\n";
    for(const auto& r:recs) {
        hout<<setw(5)<<left<<r.id<<" | ";
        int stars = max(0, min(50, (int)(r.score/2.0)));
        hout<<string(stars, '*')<<"\n";
    }
    hout.close();
}

int main() {
    vector<Record> recs;
    readData(recs);
    cleanData(recs);
    calcZScore(recs);
    writeReport(recs);
    return 0;
}
