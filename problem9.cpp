#include<bits/stdc++.h>
using namespace std;

set<string> PN = {"Sagor", "Selim", "Salma", "Nipu"};
set<string> P = {"he", "she", "I", "we", "you", "they"};
set<string> N = {"book", "cow", "dog", "home", "grass", "rice", "mango"};
set<string> V = {"read", "eat", "take", "run", "write"};

string cleanWord(string str){
  while(str.size() and ispunct(str.back()))str.pop_back();
  while(str.size() and ispunct(str[0]))str.erase(str.begin());
  return str;
}

int32_t main(){
  string sentence;
  getline(cin, sentence);
  stringstream ss(sentence);

  string word;
  vector<string> words;
  while(ss >> word){
    word = cleanWord(word);
    words.push_back(word);
  }

  bool valid = 0;
  if(words.size() == 2){
    int subjectValid = PN.count(words[0]) | P.count(words[0]);
    int verbValid = V.count(words[1]);
    if(subjectValid and verbValid){
      valid = true;
    }
  }else if(words.size() == 3){
    int subjectValid = PN.count(words[0]) | P.count(words[0]);
    int verbValid = V.count(words[1]);
    int nounValid = N.count(words[2]);
    valid = subjectValid and verbValid and nounValid;
  }

  if(valid){
    cout << "Syntactically Valid\n";
  }else{
    cout << "Syntactically Invalid\n";
  }
  
  
}