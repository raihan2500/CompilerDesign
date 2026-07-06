#include <bits/stdc++.h>
using namespace std;

set<string> keywords = {
  "auto", "break", "case", "char", "const", "continue", "default", "do",
  "double", "else", "enum", "extern", "float", "for", "goto", "if",
  "int", "long", "register", "return", "short", "signed", "sizeof",
  "static", "struct", "switch", "typedef", "union", "unsigned", "void",
  "volatile", "while", "class", "public", "private", "protected",
  "virtual", "template", "typename", "using", "namespace", "bool",
  "true", "false"
};

set<string> operators = {
  "+", "-", "*", "/", "%", "=", "==", "!=", "<", ">", "<=", ">=",
  "++", "--", "&&", "||", "!", "+=", "-=", "*=", "/="
};

bool isChar(string str){
  return str.size() == 3 and str[0] == '\'' and str[2] == '\'';
}

bool isString(string str){
  return str.size() >= 2 and str.front() == '"' and str.back() == '"';
}

bool isInteger(string str){
  if(str.empty())return false;
  for(auto &i : str){
    if(!isdigit(i))return false;
  }
  return true;
}

bool isFloat(string str){
  if(str.empty())return false;
  int dot = 0;
  for(auto &i : str){
    if(!isdigit(i)){
      if(i == '.')dot++;
      else return false;
    }
  }
  return dot == 1;
}

bool isConstant(string str){
  return isChar(str) | isString(str) | isInteger(str) | isFloat(str);
}

bool isIdentifier(string str){
  if(str.empty())return false;
  if(!isalpha(str[0]) and str[0] != '_')return false;
  for(auto &i : str){
    if(!isalnum(i) and i != '_')return false;
  }
  return true;
}


signed main(){
  string str; cin >> str;
  if(keywords.count(str)){
    cout << "Keyword\n";
  }else if(operators.count(str)){
    cout << "Operator\n";
  }else if(isConstant(str)){
    cout << "Constant\n";
  }else if(isIdentifier(str)){
    cout << "Identifier\n";
  }else{
    cout << "Invalid Token\n";
  }
}
