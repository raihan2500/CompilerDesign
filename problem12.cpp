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



bool isIdentifier(string &s){
  if(s.empty())return false;
  if(!isalpha(s[0]) and s[0] != '_')return false;
  for(auto &i : s){
    if(!isalnum(i) and i != '_')return false;
  }
  return true;
}
bool isInteger(string &s){
  if(s.empty())return false;
  for(auto &i : s){
    if(!isdigit(i))return false;
  }
  return true;
}

bool isId(string &s){
  return isIdentifier(s) | isInteger(s);
}

bool isOperator(string s){
  return s == "+" or s == "-" or s == "*" or s == "/";
}

vector<string> tokenize(string &s){
  int n = s.size();
  vector<string> ans;

  for(int i = 0; i < n; i++){
    if(s[i] == ' ')continue;
    if(s[i] == '(' or s[i] == ')' or isOperator(string(1, s[i]))){
      ans.push_back(string(1, s[i]));
    }else if(isdigit(s[i])){
      string str;
      while(i < n and isdigit(s[i])){
        str.push_back(s[i++]);
      }
      i--;
      ans.push_back(str);
    }else if(isalpha(s[i]) or s[i] == '_'){
      string str;
      while(i < n and (isalnum(s[i]) or s[i] == '_')){
        str.push_back(s[i++]);
      }
      i--;
      ans.push_back(str);
    }else{
      ans.push_back("Invalid");
    }
  }
  return ans;
}

int i = 0;
vector<string> tokens;

bool parseExpression();

bool parseFactor(){
  if(i >= tokens.size()){
    return false;
  }
  if(isId(tokens[i])){
    i++; return true;
  }
  if(tokens[i] == "("){
    i++;
    if(!parseExpression()){
      return false;
    }
    if(i < tokens.size() and tokens[i] == ")"){
      i++; 
      return true;
    }
    return false;
  }
  return true;
}

bool parseExpression(){
  if(!parseFactor()){
    return false;
  }
  while(i < tokens.size() and isOperator(tokens[i])){
    i++;
    if(!parseFactor()){
      return false;
    }
  }
  return true;
}


int32_t main(){
  string str;
  getline(cin, str);
  tokens = tokenize(str);
  clog << db(tokens);
  for(auto t : tokens){
    if(t == "Invalid"){
      cout << "Invalid\n";
      return 0;
    }
  }

  if(parseExpression() and i == tokens.size()){
    cout << "Valid\n";
  }else{
    cout << "Invalid\n";
  }
  
}