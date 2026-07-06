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

int precedence(char op){
  if(op == '+' or op == '-')return 1;
  if(op == '*' or op == '/')return 2;
  return 0;
}
bool isOperator(char c){
  return c == '+' or c == '-' or c == '*' or c == '/';
}

string infToPost(string infix){
  stack<char> st;
  string post;
  for(auto i : infix){
    if(i == ' ')continue;
    if(isalnum(i)){
      post += i;
    }else if(i == '('){
      st.push(i);
    }else if(i == ')'){
      while(!st.empty() and st.top() != '('){
        post += st.top();
        st.pop();
      }
      if(!st.empty()){
        st.pop();
      }
    }else if(isOperator(i)){
      while(!st.empty() and st.top() != '(' and precedence(st.top()) >= precedence(i)){
        post += st.top();
        st.pop();
      }
      st.push((i));
    } 
  }
  while(!st.empty()){
    post += st.top();
    st.pop();
  }
  return post;
}

int32_t main(){
  string infix;
  getline(cin, infix);
  cout << infToPost(infix) << endl;
  
}