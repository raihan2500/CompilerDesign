#include<bits/stdc++.h>
using namespace std;

#define int long long
#ifdef DEBUG
#include<algo/debug.h>
#include<algo/resources.h>
#else
#   define clog if (0) cerr
#   define NB 420
#   define db(...) "" 
#endif

const int M = 1e9 + 7;
const int N = 2e5 + 10;

map<char, vector<string>> grammar;
map<char, set<char>> First, Follow;
set<char> nonTerminal;

bool isNonTerminal(char ch){
  return ch >= 'A' and ch <= 'Z';
}
vector<string> splitProductions(string &s){
  vector<string> ans;
  string temp;
  for(auto &i : s){
    if(i == '|'){
      ans.push_back(temp);
      temp = "";
    }else{
      temp.push_back(i);
    }
  }
  if(temp.size()){
    ans.push_back(temp);
  }
  return ans;
}

set<char> firstOfString(string str){
  set<char> ans;
  if(str == "#"){
    ans.insert('#');
    return ans;
  }
  bool allEps = true;
  for(auto c : str){
    if(!isNonTerminal(c)){
      ans.insert(c);
      allEps = false;
      break;
    }
    for(char x : First[c]){
      if(x != '#'){
        ans.insert(x);
      }
    }
    if(!First[c].count('#')){
      allEps = false;
      break;
    }
  }
  if(allEps)ans.insert('#');
  return ans;
}

void computeFirst(){
  bool changed = true;
  while(changed){
    changed = false;
    for(auto i : grammar){
      char lef = i.first;
      for(auto rig : i.second){
        auto cur = firstOfString(rig);
        for(auto x : cur){
          if(!First[lef].count(x)){
            First[lef].insert(x);
            changed = 1;
          }
        }
      }
    }
  }
}

void computeFollow(char start){
  Follow[start].insert('$');
  bool changed = 1;
  while(changed){
    changed = false;
    for(auto i : grammar){
      char lef = i.first;
      for(auto rig : i.second){

        for(int i = 0; i < rig.size(); i++){
          char cur = rig[i];
          if(!isNonTerminal(cur))continue;
          string beta = rig.substr(i+1);

          if(!beta.empty()){
            set<char> firstBeta = firstOfString(beta);
            for(auto x : firstBeta){
              if(x != '#' and !Follow[cur].count(x)){
                Follow[cur].insert(x);
                changed = true;
              }
            }

            if(firstBeta.count('#')){
              for(char x : Follow[lef]){
                if(!Follow[cur].count(x)){
                  Follow[cur].insert(x);
                  changed = true;
                }
              }
            }
          }else{
            for(char x : Follow[lef]){
              if(!Follow[cur].count(x)){
                Follow[cur].insert(x);
                changed = true;
              }
            }
          }
        }
      }
    }
  }

}

int32_t main(){
  int n; cin >> n; //number of production
  for(int i = 0; i < n; i++){
    string str;
    cin >> str;
    char lef = str[0];
    nonTerminal.insert(lef);
    int pos = str.find('=');
    string rig = str.substr(pos + 1);
    vector<string> productioins = splitProductions(rig);
    for(auto i : productioins){
      grammar[lef].push_back(i);
    }
  }

  char start; cin >> start;
  computeFirst();
  computeFollow(start);
  
}