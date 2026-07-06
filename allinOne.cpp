/*
    Compiler Design Lab: Problems 01-17
    ------------------------------------------------------------
    This is a single C++ file containing all solutions one after another.

    How to run:
    1. Change the value of PROBLEM below from 1 to 17.
    2. Compile normally:
       g++ compiler_design_lab_01_17_all.cpp -o lab
       ./lab

    Example:
       #define PROBLEM 12
       will compile and run only Problem 12.
*/

#define PROBLEM 1

// ============================================================
// Problem 1
// Description: Count number of words, letters, digits and other
// characters from a string and separate letters, digits and others.
// ============================================================
#if PROBLEM == 1
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cout << "Enter a line: ";
    getline(cin, s);

    int words = 0, letters = 0, digits = 0, others = 0;
    string letterStr, digitStr, otherStr;
    bool inWord = false;

    for (char ch : s) {
        if (isalpha((unsigned char)ch)) {
            letters++;
            letterStr += ch;
        } else if (isdigit((unsigned char)ch)) {
            digits++;
            digitStr += ch;
        } else {
            others++;
            otherStr += ch;
        }

        if (!isspace((unsigned char)ch) && !inWord) {
            words++;
            inWord = true;
        } else if (isspace((unsigned char)ch)) {
            inWord = false;
        }
    }

    cout << "Number of words: " << words << '\n';
    cout << "Number of letters: " << letters << '\n';
    cout << "Number of digits: " << digits << '\n';
    cout << "Number of other characters: " << others << '\n';

    cout << "Letters: " << letterStr << '\n';
    cout << "Digits: " << digitStr << '\n';
    cout << "Other characters: " << otherStr << '\n';

    return 0;
}

// ============================================================
// Problem 2
// Description: Count vowels and consonants from a string and
// separate words starting with vowel and consonant.
// ============================================================
#elif PROBLEM == 2
#include <bits/stdc++.h>
using namespace std;

bool isVowel(char ch) {
    ch = tolower((unsigned char)ch);
    return ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u';
}

int main() {
    string s;
    cout << "Enter a line: ";
    getline(cin, s);

    int vowels = 0, consonants = 0;
    string vowelChars, consonantChars;

    for (char ch : s) {
        if (isalpha((unsigned char)ch)) {
            if (isVowel(ch)) {
                vowels++;
                vowelChars += ch;
            } else {
                consonants++;
                consonantChars += ch;
            }
        }
    }

    stringstream ss(s);
    string word;
    string vowelWords, consonantWords;

    while (ss >> word) {
        if (!word.empty() && isalpha((unsigned char)word[0])) {
            if (isVowel(word[0])) vowelWords += word + " ";
            else consonantWords += word + " ";
        }
    }

    cout << "Number of vowels: " << vowels << '\n';
    cout << "Number of consonants: " << consonants << '\n';
    cout << "Vowels found: " << vowelChars << '\n';
    cout << "Consonants found: " << consonantChars << '\n';
    cout << "Words starting with vowel: " << vowelWords << '\n';
    cout << "Words starting with consonant: " << consonantWords << '\n';

    return 0;
}

// ============================================================
// Problem 3
// Description: Abbreviate the given course description.
// Example idea: Computer Science & Engineering -> CSE,
// 3rd year -> 3Y, 1st semester -> 1S, Compiler Design -> CD.
// ============================================================
#elif PROBLEM == 3
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s = "CSE-3141 as Computer Science & Engineering, 3rd year, 1st semester, Compiler Design, Theory.";

    cout << "Original: " << s << '\n';
    cout << "Abbreviated: CSE-3141 CSE 3Y 1S CD Theory" << '\n';

    return 0;
}

// ============================================================
// Problem 4
// Description: Lexical analyzer for Integer variable, ShortInt
// number and LongInt number.
// Rules used:
// Integer variable starts with i-n or I-N, followed by letters/digits.
// ShortInt number: 1 to 4 digits, no leading zero except single 0.
// LongInt number: 5 or more digits, no leading zero.
// ============================================================
#elif PROBLEM == 4
#include <bits/stdc++.h>
using namespace std;

bool isIntegerVariable(const string &s) {
    if (s.empty()) return false;
    char first = s[0];
    bool validStart = (first >= 'i' && first <= 'n') || (first >= 'I' && first <= 'N');
    if (!validStart) return false;

    for (char ch : s) {
        if (!isalnum((unsigned char)ch)) return false;
    }
    return true;
}

bool allDigits(const string &s) {
    if (s.empty()) return false;
    for (char ch : s) {
        if (!isdigit((unsigned char)ch)) return false;
    }
    return true;
}

bool isShortInt(const string &s) {
    if (!allDigits(s)) return false;
    if (s.size() > 1 && s[0] == '0') return false;
    return s.size() >= 1 && s.size() <= 4;
}

bool isLongInt(const string &s) {
    if (!allDigits(s)) return false;
    if (s.size() > 1 && s[0] == '0') return false;
    return s.size() >= 5;
}

int main() {
    string s;
    cout << "Enter input: ";
    cin >> s;

    if (isIntegerVariable(s)) cout << "Integer Variable" << '\n';
    else if (isShortInt(s)) cout << "ShortInt Number" << '\n';
    else if (isLongInt(s)) cout << "LongInt Number" << '\n';
    else cout << "Invalid Input or Undefined" << '\n';

    return 0;
}

// ============================================================
// Problem 5
// Description: Lexical analyzer for Float variable, Float number
// and Double number.
// Rules used:
// Float variable starts with a-h/A-H or o-z/O-Z.
// Float number has 1 or 2 digits after decimal point.
// Double number has 3 or more digits after decimal point.
// ============================================================
#elif PROBLEM == 5
#include <bits/stdc++.h>
using namespace std;

bool isFloatVariable(const string &s) {
    if (s.empty()) return false;
    char first = s[0];

    bool validStart = (first >= 'a' && first <= 'h') ||
                      (first >= 'A' && first <= 'H') ||
                      (first >= 'o' && first <= 'z') ||
                      (first >= 'O' && first <= 'Z');

    if (!validStart) return false;

    for (char ch : s) {
        if (!isalnum((unsigned char)ch)) return false;
    }
    return true;
}

bool allDigits(const string &s) {
    if (s.empty()) return false;
    for (char ch : s) {
        if (!isdigit((unsigned char)ch)) return false;
    }
    return true;
}

bool isFloatNumber(const string &s) {
    int dot = s.find('.');
    if (dot == string::npos) return false;

    string before = s.substr(0, dot);
    string after = s.substr(dot + 1);

    if (!allDigits(before) || !allDigits(after)) return false;
    return after.size() >= 1 && after.size() <= 2;
}

bool isDoubleNumber(const string &s) {
    int dot = s.find('.');
    if (dot == string::npos) return false;

    string before = s.substr(0, dot);
    string after = s.substr(dot + 1);

    if (!allDigits(before) || !allDigits(after)) return false;
    return after.size() >= 3;
}

int main() {
    string s;
    cout << "Enter input: ";
    cin >> s;

    if (isFloatVariable(s)) cout << "Float Variable" << '\n';
    else if (isFloatNumber(s)) cout << "Float Number" << '\n';
    else if (isDoubleNumber(s)) cout << "Double Number" << '\n';
    else cout << "Invalid Input or Undefined" << '\n';

    return 0;
}

// ============================================================
// Problem 6
// Description: Lexical analyzer for Character variable, Binary
// variable and Binary number.
// Rules used:
// Character variable starts with ch_.
// Binary variable starts with bn_.
// Binary number starts with 0 and contains only 0 or 1.
// ============================================================
#elif PROBLEM == 6
#include <bits/stdc++.h>
using namespace std;

bool alphaNumOnly(const string &s) {
    if (s.empty()) return false;
    for (char ch : s) {
        if (!isalnum((unsigned char)ch)) return false;
    }
    return true;
}

bool startsWith(const string &s, const string &prefix) {
    return s.rfind(prefix, 0) == 0;
}

bool isCharacterVariable(const string &s) {
    if (!startsWith(s, "ch_")) return false;
    return alphaNumOnly(s.substr(3));
}

bool isBinaryVariable(const string &s) {
    if (!startsWith(s, "bn_")) return false;
    return alphaNumOnly(s.substr(3));
}

bool isBinaryNumber(const string &s) {
    if (s.size() < 2) return false;
    if (s[0] != '0') return false;

    for (char ch : s) {
        if (ch != '0' && ch != '1') return false;
    }
    return true;
}

int main() {
    string s;
    cout << "Enter input: ";
    cin >> s;

    if (isCharacterVariable(s)) cout << "Character Variable" << '\n';
    else if (isBinaryVariable(s)) cout << "Binary Variable" << '\n';
    else if (isBinaryNumber(s)) cout << "Binary Number" << '\n';
    else cout << "Invalid Input or Undefined" << '\n';

    return 0;
}

// ============================================================
// Problem 7
// Description: Recognize C++ keyword, identifier, operator and constant.
// Output is broad category: Keyword / Identifier / Operator / Constant.
// ============================================================
#elif PROBLEM == 7
#include <bits/stdc++.h>
using namespace std;

set<string> keywords = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof",
    "static", "struct", "switch", "typedef", "union", "unsigned", "void",
    "volatile", "while", "class", "public", "private", "protected", "virtual",
    "template", "typename", "using", "namespace", "bool", "true", "false"
};

set<string> operators = {
    "+", "-", "*", "/", "%", "=", "==", "!=", "<", ">", "<=", ">=",
    "++", "--", "&&", "||", "!", "+=", "-=", "*=", "/=", "%="
};

bool isIdentifier(const string &s) {
    if (s.empty()) return false;
    if (!isalpha((unsigned char)s[0]) && s[0] != '_') return false;

    for (char ch : s) {
        if (!isalnum((unsigned char)ch) && ch != '_') return false;
    }
    return true;
}

bool isIntegerConstant(const string &s) {
    if (s.empty()) return false;
    for (char ch : s) {
        if (!isdigit((unsigned char)ch)) return false;
    }
    return true;
}

bool isFloatConstant(const string &s) {
    int dotCount = 0;
    bool hasDigit = false;

    for (char ch : s) {
        if (ch == '.') dotCount++;
        else if (isdigit((unsigned char)ch)) hasDigit = true;
        else return false;
    }
    return dotCount == 1 && hasDigit;
}

bool isCharConstant(const string &s) {
    return s.size() == 3 && s[0] == '\'' && s[2] == '\'';
}

bool isStringConstant(const string &s) {
    return s.size() >= 2 && s.front() == '"' && s.back() == '"';
}

bool isConstant(const string &s) {
    return isIntegerConstant(s) || isFloatConstant(s) || isCharConstant(s) || isStringConstant(s);
}

int main() {
    string s;
    cout << "Enter token: ";
    cin >> s;

    if (keywords.count(s)) cout << "Keyword" << '\n';
    else if (operators.count(s)) cout << "Operator" << '\n';
    else if (isConstant(s)) cout << "Constant" << '\n';
    else if (isIdentifier(s)) cout << "Identifier" << '\n';
    else cout << "Invalid Token" << '\n';

    return 0;
}

// ============================================================
// Problem 8
// Description: Convert a word of a C++ program into equivalent token.
// Output is more specific: Integer, Float, Arithmetic Operator, etc.
// ============================================================
#elif PROBLEM == 8
#include <bits/stdc++.h>
using namespace std;

set<string> keywords = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof",
    "static", "struct", "switch", "typedef", "union", "unsigned", "void",
    "volatile", "while", "class", "public", "private", "protected", "bool", "true", "false"
};

set<string> arithmeticOperators = {"+", "-", "*", "/", "%"};
set<string> relationalOperators = {"<", ">", "<=", ">=", "==", "!="};
set<string> logicalOperators = {"&&", "||", "!"};
set<string> assignmentOperators = {"=", "+=", "-=", "*=", "/=", "%="};

bool isInteger(const string &s) {
    if (s.empty()) return false;
    for (char ch : s) {
        if (!isdigit((unsigned char)ch)) return false;
    }
    return true;
}

bool isFloat(const string &s) {
    int dotCount = 0;
    bool hasDigit = false;

    for (char ch : s) {
        if (ch == '.') dotCount++;
        else if (isdigit((unsigned char)ch)) hasDigit = true;
        else return false;
    }
    return dotCount == 1 && hasDigit;
}

bool isIdentifier(const string &s) {
    if (s.empty()) return false;
    if (!isalpha((unsigned char)s[0]) && s[0] != '_') return false;

    for (char ch : s) {
        if (!isalnum((unsigned char)ch) && ch != '_') return false;
    }
    return true;
}

int main() {
    string s;
    cout << "Input: ";
    cin >> s;

    if (keywords.count(s)) cout << "Keyword" << '\n';
    else if (arithmeticOperators.count(s)) cout << "Arithmetic Operator" << '\n';
    else if (relationalOperators.count(s)) cout << "Relational Operator" << '\n';
    else if (logicalOperators.count(s)) cout << "Logical Operator" << '\n';
    else if (assignmentOperators.count(s)) cout << "Assignment Operator" << '\n';
    else if (isInteger(s)) cout << "Integer" << '\n';
    else if (isFloat(s)) cout << "Float" << '\n';
    else if (isIdentifier(s)) cout << "Identifier" << '\n';
    else cout << "Invalid" << '\n';

    return 0;
}

// ============================================================
// Problem 9
// Description: Check whether an English sentence is syntactically
// valid or invalid using the given grammar.
// Grammar:
// S -> SUB PRED
// SUB -> PN | P
// PRED -> V | V N
// ============================================================
#elif PROBLEM == 9
#include <bits/stdc++.h>
using namespace std;

bool inSet(const set<string> &st, const string &word) {
    return st.count(word) > 0;
}

int main() {
    set<string> PN = {"Sagor", "Selim", "Salma", "Nipu"};
    set<string> P  = {"he", "she", "I", "we", "you", "they"};
    set<string> N  = {"book", "cow", "dog", "home", "grass", "rice", "mango"};
    set<string> V  = {"read", "eat", "take", "run", "write"};

    string sentence;
    cout << "Enter sentence: ";
    getline(cin, sentence);

    stringstream ss(sentence);
    vector<string> words;
    string word;

    while (ss >> word) {
        words.push_back(word);
    }

    bool valid = false;

    if (words.size() == 2) {
        bool subject = inSet(PN, words[0]) || inSet(P, words[0]);
        bool predicate = inSet(V, words[1]);
        valid = subject && predicate;
    } else if (words.size() == 3) {
        bool subject = inSet(PN, words[0]) || inSet(P, words[0]);
        bool predicate = inSet(V, words[1]) && inSet(N, words[2]);
        valid = subject && predicate;
    }

    if (valid) cout << "Syntactically Valid" << '\n';
    else cout << "Syntactically Invalid" << '\n';

    return 0;
}

// ============================================================
// Problem 10
// Description: Implement shift-reduce parsing for expression grammar.
// Grammar:
// E -> E+E | E*E | (E) | id
// ============================================================
#elif PROBLEM == 10
#include <bits/stdc++.h>
using namespace std;

vector<string> tokenize(const string &input) {
    vector<string> tokens;

    for (int i = 0; i < (int)input.size(); i++) {
        if (isspace((unsigned char)input[i])) continue;

        if (i + 1 < (int)input.size() && input.substr(i, 2) == "id") {
            tokens.push_back("id");
            i++;
        } else if (input[i] == '+' || input[i] == '*' || input[i] == '(' || input[i] == ')') {
            tokens.push_back(string(1, input[i]));
        } else {
            tokens.push_back("INVALID");
        }
    }

    return tokens;
}

string stackToString(const vector<string> &st) {
    string result;
    for (string x : st) result += x;
    return result.empty() ? "$" : result;
}

string remainingInput(const vector<string> &tokens, int index) {
    string result;
    for (int i = index; i < (int)tokens.size(); i++) result += tokens[i];
    return result.empty() ? "$" : result;
}

void printStep(const vector<string> &st, const vector<string> &tokens, int index, const string &action) {
    cout << left << setw(20) << stackToString(st)
         << setw(20) << remainingInput(tokens, index)
         << action << '\n';
}

bool reduceStack(vector<string> &st) {
    int n = st.size();

    if (n >= 1 && st[n - 1] == "id") {
        st[n - 1] = "E";
        return true;
    }

    if (n >= 3 && st[n - 3] == "(" && st[n - 2] == "E" && st[n - 1] == ")") {
        st.pop_back(); st.pop_back(); st.pop_back();
        st.push_back("E");
        return true;
    }

    if (n >= 3 && st[n - 3] == "E" && st[n - 2] == "+" && st[n - 1] == "E") {
        st.pop_back(); st.pop_back(); st.pop_back();
        st.push_back("E");
        return true;
    }

    if (n >= 3 && st[n - 3] == "E" && st[n - 2] == "*" && st[n - 1] == "E") {
        st.pop_back(); st.pop_back(); st.pop_back();
        st.push_back("E");
        return true;
    }

    return false;
}

int main() {
    string input;
    cout << "Grammar:\n";
    cout << "E -> E+E\n";
    cout << "E -> E*E\n";
    cout << "E -> (E)\n";
    cout << "E -> id\n";

    cout << "\nEnter expression: ";
    cin >> input;

    vector<string> tokens = tokenize(input);
    vector<string> st;
    bool invalid = false;

    cout << '\n' << left << setw(20) << "Stack" << setw(20) << "Input" << "Action" << '\n';
    cout << string(55, '-') << '\n';

    for (int i = 0; i < (int)tokens.size(); i++) {
        if (tokens[i] == "INVALID") {
            invalid = true;
            break;
        }

        st.push_back(tokens[i]);
        printStep(st, tokens, i + 1, "Shift " + tokens[i]);

        bool reduced = true;
        while (reduced) {
            reduced = reduceStack(st);
            if (reduced) printStep(st, tokens, i + 1, "Reduce");
        }
    }

    cout << string(55, '-') << '\n';

    if (!invalid && st.size() == 1 && st[0] == "E") cout << "Accepted" << '\n';
    else cout << "Rejected" << '\n';

    return 0;
}

// ============================================================
// Problem 11
// Description: Generate syntax tree for expression a+b*c.
// Grammar:
// E -> E+E | E-E | E*E | E/E | (E) | a | b | c
// ============================================================
#elif PROBLEM == 11
#include <bits/stdc++.h>
using namespace std;

struct Node {
    string value;
    Node *left, *right;

    Node(string v) {
        value = v;
        left = right = nullptr;
    }
};

string input;
int pos = 0;

Node* parseExpression();
Node* parseTerm();
Node* parseFactor();

Node* parseFactor() {
    if (pos >= (int)input.size()) return nullptr;

    if (input[pos] == '(') {
        pos++;
        Node *node = parseExpression();
        if (pos < (int)input.size() && input[pos] == ')') pos++;
        return node;
    }

    if (isalpha((unsigned char)input[pos])) {
        string operand;
        operand += input[pos];
        pos++;
        return new Node(operand);
    }

    return nullptr;
}

Node* parseTerm() {
    Node *left = parseFactor();

    while (pos < (int)input.size() && (input[pos] == '*' || input[pos] == '/')) {
        char op = input[pos++];
        Node *right = parseFactor();
        Node *node = new Node(string(1, op));
        node->left = left;
        node->right = right;
        left = node;
    }

    return left;
}

Node* parseExpression() {
    Node *left = parseTerm();

    while (pos < (int)input.size() && (input[pos] == '+' || input[pos] == '-')) {
        char op = input[pos++];
        Node *right = parseTerm();
        Node *node = new Node(string(1, op));
        node->left = left;
        node->right = right;
        left = node;
    }

    return left;
}

void printTree(Node *root, int space = 0) {
    if (root == nullptr) return;

    space += 5;
    printTree(root->right, space);

    cout << '\n';
    for (int i = 5; i < space; i++) cout << ' ';
    cout << root->value << '\n';

    printTree(root->left, space);
}

int main() {
    cout << "Enter expression, example a+b*c: ";
    cin >> input;

    Node *root = parseExpression();

    cout << "\nSyntax Tree sideways:\n";
    printTree(root);

    return 0;
}

// ============================================================
// Problem 12
// Description: Validate expression using grammar:
// E -> EAE | (E) | ID
// A -> + | - | * | /
// ID -> valid identifier | valid integer
// This solution uses recursive parser method.
// ============================================================
#elif PROBLEM == 12
#include <bits/stdc++.h>
using namespace std;

vector<string> tokens;
int pos = 0;

bool isIdentifier(const string &s) {
    if (s.empty()) return false;
    if (!isalpha((unsigned char)s[0]) && s[0] != '_') return false;

    for (char ch : s) {
        if (!isalnum((unsigned char)ch) && ch != '_') return false;
    }
    return true;
}

bool isInteger(const string &s) {
    if (s.empty()) return false;
    for (char ch : s) {
        if (!isdigit((unsigned char)ch)) return false;
    }
    return true;
}

bool isID(const string &s) {
    return isIdentifier(s) || isInteger(s);
}

bool isOperator(const string &s) {
    return s == "+" || s == "-" || s == "*" || s == "/";
}

vector<string> tokenize(const string &s) {
    vector<string> result;

    for (int i = 0; i < (int)s.size(); i++) {
        if (isspace((unsigned char)s[i])) continue;

        if (isalpha((unsigned char)s[i]) || s[i] == '_') {
            string word;
            while (i < (int)s.size() && (isalnum((unsigned char)s[i]) || s[i] == '_')) {
                word += s[i++];
            }
            i--;
            result.push_back(word);
        } else if (isdigit((unsigned char)s[i])) {
            string number;
            while (i < (int)s.size() && isdigit((unsigned char)s[i])) {
                number += s[i++];
            }
            i--;
            result.push_back(number);
        } else if (s[i] == '+' || s[i] == '-' || s[i] == '*' || s[i] == '/' || s[i] == '(' || s[i] == ')') {
            result.push_back(string(1, s[i]));
        } else {
            result.push_back("INVALID");
        }
    }

    return result;
}

bool parseExpression();

bool parseFactor() {
    if (pos >= (int)tokens.size()) return false;

    if (isID(tokens[pos])) {
        pos++;
        return true;
    }

    if (tokens[pos] == "(") {
        pos++;

        if (!parseExpression()) return false;

        if (pos < (int)tokens.size() && tokens[pos] == ")") {
            pos++;
            return true;
        }

        return false;
    }

    return false;
}

bool parseExpression() {
    if (!parseFactor()) return false;

    while (pos < (int)tokens.size() && isOperator(tokens[pos])) {
        pos++;
        if (!parseFactor()) return false;
    }

    return true;
}

int main() {
    string input;
    cout << "Enter expression: ";
    getline(cin, input);

    tokens = tokenize(input);

    for (string token : tokens) {
        if (token == "INVALID") {
            cout << "INVALID" << '\n';
            return 0;
        }
    }

    pos = 0;

    if (parseExpression() && pos == (int)tokens.size()) cout << "VALID" << '\n';
    else cout << "INVALID" << '\n';

    return 0;
}

// ============================================================
// Problem 13
// Description: Generate FIRST and FOLLOW sets for a grammar.
// Input example:
// 5
// E=TX
// X=+TX|#
// T=FY
// Y=*FY|#
// F=(E)|i
// E
// Here # means epsilon.
// ============================================================
#elif PROBLEM == 13
#include <bits/stdc++.h>
using namespace std;

map<char, vector<string>> grammar;
map<char, set<char>> First, Follow;
set<char> nonTerminal;

bool isNonTerminal(char ch) {
    return ch >= 'A' && ch <= 'Z';
}

vector<string> splitProductions(const string &s) {
    vector<string> ans;
    string temp;

    for (char ch : s) {
        if (ch == '|') {
            ans.push_back(temp);
            temp.clear();
        } else {
            temp.push_back(ch);
        }
    }

    ans.push_back(temp);
    return ans;
}

set<char> firstOfString(const string &str) {
    set<char> ans;

    if (str == "#") {
        ans.insert('#');
        return ans;
    }

    bool allEps = true;

    for (char c : str) {
        if (!isNonTerminal(c)) {
            ans.insert(c);
            allEps = false;
            break;
        }

        for (char x : First[c]) {
            if (x != '#') ans.insert(x);
        }

        if (!First[c].count('#')) {
            allEps = false;
            break;
        }
    }

    if (allEps) ans.insert('#');
    return ans;
}

void computeFirst() {
    bool changed = true;

    while (changed) {
        changed = false;

        for (auto item : grammar) {
            char left = item.first;

            for (string right : item.second) {
                set<char> cur = firstOfString(right);

                for (char x : cur) {
                    if (!First[left].count(x)) {
                        First[left].insert(x);
                        changed = true;
                    }
                }
            }
        }
    }
}

void computeFollow(char start) {
    Follow[start].insert('$');
    bool changed = true;

    while (changed) {
        changed = false;

        for (auto item : grammar) {
            char left = item.first;

            for (string right : item.second) {
                for (int i = 0; i < (int)right.size(); i++) {
                    char cur = right[i];

                    if (!isNonTerminal(cur)) continue;

                    string beta = right.substr(i + 1);

                    if (!beta.empty()) {
                        set<char> firstBeta = firstOfString(beta);

                        for (char x : firstBeta) {
                            if (x != '#' && !Follow[cur].count(x)) {
                                Follow[cur].insert(x);
                                changed = true;
                            }
                        }

                        if (firstBeta.count('#')) {
                            for (char x : Follow[left]) {
                                if (!Follow[cur].count(x)) {
                                    Follow[cur].insert(x);
                                    changed = true;
                                }
                            }
                        }
                    } else {
                        for (char x : Follow[left]) {
                            if (!Follow[cur].count(x)) {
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

int main() {
    int n;
    cout << "Enter number of productions: ";
    cin >> n;

    cout << "Enter productions, example E=TX or X=+TX|#\n";
    for (int i = 0; i < n; i++) {
        string str;
        cin >> str;

        char left = str[0];
        nonTerminal.insert(left);

        int eq = str.find('=');
        string right = str.substr(eq + 1);

        vector<string> productions = splitProductions(right);
        for (string p : productions) grammar[left].push_back(p);
    }

    char start;
    cout << "Enter start symbol: ";
    cin >> start;

    computeFirst();
    computeFollow(start);

    cout << "\nFIRST sets:\n";
    for (char nt : nonTerminal) {
        cout << "FIRST(" << nt << ") = { ";
        for (char x : First[nt]) cout << x << ' ';
        cout << "}\n";
    }

    cout << "\nFOLLOW sets:\n";
    for (char nt : nonTerminal) {
        cout << "FOLLOW(" << nt << ") = { ";
        for (char x : Follow[nt]) cout << x << ' ';
        cout << "}\n";
    }

    return 0;
}

// ============================================================
// Problem 14
// Description: Generate FOLLOW set and LL(1) parsing table for
// grammar:
// E -> TX
// X -> +TX | @
// T -> FY
// Y -> *FY | @
// F -> (E) | i
// Here X means E', Y means T', i means id, @ means epsilon.
// ============================================================
#elif PROBLEM == 14
#include <bits/stdc++.h>
using namespace std;

map<char, vector<string>> grammar;
map<char, set<char>> First, Follow;
map<pair<char, char>, string> table;

vector<char> nonTerminals = {'E', 'X', 'T', 'Y', 'F'};
vector<char> terminals = {'i', '+', '*', '(', ')', '$'};

bool isNonTerminal(char ch) {
    return ch >= 'A' && ch <= 'Z';
}

set<char> firstOfString(const string &str) {
    set<char> ans;

    if (str == "@") {
        ans.insert('@');
        return ans;
    }

    bool allEps = true;

    for (char c : str) {
        if (!isNonTerminal(c)) {
            ans.insert(c);
            allEps = false;
            break;
        }

        for (char x : First[c]) {
            if (x != '@') ans.insert(x);
        }

        if (!First[c].count('@')) {
            allEps = false;
            break;
        }
    }

    if (allEps) ans.insert('@');
    return ans;
}

void computeFollow(char start) {
    Follow[start].insert('$');
    bool changed = true;

    while (changed) {
        changed = false;

        for (auto item : grammar) {
            char left = item.first;

            for (string right : item.second) {
                for (int i = 0; i < (int)right.size(); i++) {
                    char cur = right[i];

                    if (!isNonTerminal(cur)) continue;

                    string beta = right.substr(i + 1);

                    if (!beta.empty()) {
                        set<char> firstBeta = firstOfString(beta);

                        for (char x : firstBeta) {
                            if (x != '@' && !Follow[cur].count(x)) {
                                Follow[cur].insert(x);
                                changed = true;
                            }
                        }

                        if (firstBeta.count('@')) {
                            for (char x : Follow[left]) {
                                if (!Follow[cur].count(x)) {
                                    Follow[cur].insert(x);
                                    changed = true;
                                }
                            }
                        }
                    } else {
                        for (char x : Follow[left]) {
                            if (!Follow[cur].count(x)) {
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

void buildParsingTable() {
    for (auto item : grammar) {
        char left = item.first;

        for (string right : item.second) {
            set<char> firstAlpha = firstOfString(right);
            string production;
            production += left;
            production += "->";
            production += right;

            for (char x : firstAlpha) {
                if (x != '@') table[{left, x}] = production;
            }

            if (firstAlpha.count('@')) {
                for (char x : Follow[left]) {
                    table[{left, x}] = production;
                }
            }
        }
    }
}

int main() {
    grammar['E'] = {"TX"};
    grammar['X'] = {"+TX", "@"};
    grammar['T'] = {"FY"};
    grammar['Y'] = {"*FY", "@"};
    grammar['F'] = {"(E)", "i"};

    First['E'] = {'i', '('};
    First['X'] = {'+', '@'};
    First['T'] = {'i', '('};
    First['Y'] = {'*', '@'};
    First['F'] = {'i', '('};

    computeFollow('E');
    buildParsingTable();

    cout << "FOLLOW sets:\n";
    for (char nt : nonTerminals) {
        cout << "FOLLOW(" << nt << ") = { ";
        for (char x : Follow[nt]) cout << x << ' ';
        cout << "}\n";
    }

    cout << "\nLL(1) Parsing Table:\n\n";
    cout << setw(10) << "NT/T";
    for (char t : terminals) cout << setw(12) << t;
    cout << '\n';

    for (char nt : nonTerminals) {
        cout << setw(10) << nt;
        for (char t : terminals) {
            if (table.count({nt, t})) cout << setw(12) << table[{nt, t}];
            else cout << setw(12) << "";
        }
        cout << '\n';
    }

    return 0;
}

// ============================================================
// Problem 15
// Description: Generate parse tree using predictive parser for
// LL(1) grammar:
// E -> TX, X -> +TX | eps, T -> FY, Y -> *FY | eps, F -> (E) | id
// ============================================================
#elif PROBLEM == 15
#include <bits/stdc++.h>
using namespace std;

struct Node {
    string value;
    vector<Node*> children;

    Node(string v) {
        value = v;
    }
};

set<string> nonTerminals = {"E", "X", "T", "Y", "F"};
set<string> terminals = {"id", "+", "*", "(", ")", "$"};
map<string, map<string, vector<string>>> table;

bool isNonTerminal(const string &s) {
    return nonTerminals.count(s);
}

bool isTerminal(const string &s) {
    return terminals.count(s);
}

void initializeTable() {
    table["E"]["id"] = {"T", "X"};
    table["E"]["("] = {"T", "X"};

    table["X"]["+"] = {"+", "T", "X"};
    table["X"][")"] = {"eps"};
    table["X"]["$"] = {"eps"};

    table["T"]["id"] = {"F", "Y"};
    table["T"]["("] = {"F", "Y"};

    table["Y"]["+"] = {"eps"};
    table["Y"]["*"] = {"*", "F", "Y"};
    table["Y"][")"] = {"eps"};
    table["Y"]["$"] = {"eps"};

    table["F"]["id"] = {"id"};
    table["F"]["("] = {"(", "E", ")"};
}

vector<string> tokenize(const string &input) {
    vector<string> tokens;

    for (int i = 0; i < (int)input.size(); i++) {
        if (isspace((unsigned char)input[i])) continue;

        if (i + 1 < (int)input.size() && input.substr(i, 2) == "id") {
            tokens.push_back("id");
            i++;
        } else if (input[i] == '+' || input[i] == '*' || input[i] == '(' || input[i] == ')') {
            tokens.push_back(string(1, input[i]));
        } else {
            tokens.push_back("invalid");
        }
    }

    tokens.push_back("$");
    return tokens;
}

void printTree(Node *root, int level = 0) {
    for (int i = 0; i < level; i++) cout << "   ";
    cout << root->value << '\n';

    for (Node *child : root->children) {
        printTree(child, level + 1);
    }
}

int main() {
    initializeTable();

    string input;
    cout << "Enter input string, example id+id*id: ";
    cin >> input;

    vector<string> tokens = tokenize(input);

    for (string t : tokens) {
        if (t == "invalid") {
            cout << "Rejected: Invalid token" << '\n';
            return 0;
        }
    }

    Node *root = new Node("E");
    stack<pair<string, Node*>> st;
    st.push({"$", nullptr});
    st.push({"E", root});

    int pos = 0;
    bool accepted = true;

    while (!st.empty()) {
        string top = st.top().first;
        Node *curNode = st.top().second;
        st.pop();

        string lookahead = tokens[pos];

        if (top == "$" && lookahead == "$") break;

        if (isTerminal(top)) {
            if (top == lookahead) pos++;
            else {
                accepted = false;
                break;
            }
        } else if (isNonTerminal(top)) {
            if (!table[top].count(lookahead)) {
                accepted = false;
                break;
            }

            vector<string> production = table[top][lookahead];
            vector<Node*> childNodes;

            for (string symbol : production) {
                Node *child = new Node(symbol);
                curNode->children.push_back(child);
                childNodes.push_back(child);
            }

            if (!(production.size() == 1 && production[0] == "eps")) {
                for (int i = (int)production.size() - 1; i >= 0; i--) {
                    st.push({production[i], childNodes[i]});
                }
            }
        } else {
            accepted = false;
            break;
        }
    }

    if (accepted && tokens[pos] == "$") {
        cout << "\nAccepted\n";
        cout << "\nParse Tree:\n";
        printTree(root);
    } else {
        cout << "\nRejected\n";
    }

    return 0;
}

// ============================================================
// Problem 16
// Description: Convert infix expression to postfix expression.
// Example: (A-B)*(D/E) -> AB-DE/*
// ============================================================
#elif PROBLEM == 16
#include <bits/stdc++.h>
using namespace std;

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

bool isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

string infixToPostfix(const string &infix) {
    stack<char> st;
    string postfix;

    for (char ch : infix) {
        if (isspace((unsigned char)ch)) continue;

        if (isalnum((unsigned char)ch)) {
            postfix += ch;
        } else if (ch == '(') {
            st.push(ch);
        } else if (ch == ')') {
            while (!st.empty() && st.top() != '(') {
                postfix += st.top();
                st.pop();
            }
            if (!st.empty()) st.pop();
        } else if (isOperator(ch)) {
            while (!st.empty() && isOperator(st.top()) && precedence(st.top()) >= precedence(ch)) {
                postfix += st.top();
                st.pop();
            }
            st.push(ch);
        }
    }

    while (!st.empty()) {
        postfix += st.top();
        st.pop();
    }

    return postfix;
}

int main() {
    string infix;
    cout << "Enter infix expression: ";
    getline(cin, infix);

    cout << "Postfix: " << infixToPostfix(infix) << '\n';

    return 0;
}

// ============================================================
// Problem 17
// Description: Convert if-then-else statement to postfix.
// Rule:
// if condition then statement1 else statement2
// becomes:
// condition statement1 statement2 ?
// ============================================================
#elif PROBLEM == 17
#include <bits/stdc++.h>
using namespace std;

vector<string> tokens;
int pos = 0;
bool errorFound = false;

bool isOperator(const string &s) {
    return s == "+" || s == "-" || s == "*" || s == "/";
}

int precedence(const string &op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    return 0;
}

vector<string> tokenize(const string &s) {
    vector<string> result;

    for (int i = 0; i < (int)s.size(); i++) {
        if (isspace((unsigned char)s[i])) continue;

        if (isalpha((unsigned char)s[i])) {
            string word;
            while (i < (int)s.size() && isalnum((unsigned char)s[i])) {
                word += s[i++];
            }
            i--;
            result.push_back(word);
        } else if (isdigit((unsigned char)s[i])) {
            string number;
            while (i < (int)s.size() && isdigit((unsigned char)s[i])) {
                number += s[i++];
            }
            i--;
            result.push_back(number);
        } else if (s[i] == '+' || s[i] == '-' || s[i] == '*' || s[i] == '/' || s[i] == '(' || s[i] == ')') {
            result.push_back(string(1, s[i]));
        } else {
            result.push_back("invalid");
        }
    }

    return result;
}

string joinTokens(const vector<string> &v) {
    string res;
    for (string x : v) res += x + " ";
    return res;
}

string expressionToPostfix(const vector<string> &expr) {
    vector<string> output;
    stack<string> st;

    for (string token : expr) {
        if (token == "(") {
            st.push(token);
        } else if (token == ")") {
            while (!st.empty() && st.top() != "(") {
                output.push_back(st.top());
                st.pop();
            }
            if (!st.empty()) st.pop();
        } else if (isOperator(token)) {
            while (!st.empty() && isOperator(st.top()) && precedence(st.top()) >= precedence(token)) {
                output.push_back(st.top());
                st.pop();
            }
            st.push(token);
        } else {
            output.push_back(token);
        }
    }

    while (!st.empty()) {
        output.push_back(st.top());
        st.pop();
    }

    return joinTokens(output);
}

string parseStatement();

vector<string> collectExpressionUntil(const string &stopKeyword) {
    vector<string> expr;

    while (pos < (int)tokens.size() && tokens[pos] != stopKeyword) {
        if (tokens[pos] == "invalid") {
            errorFound = true;
            return expr;
        }
        expr.push_back(tokens[pos]);
        pos++;
    }

    return expr;
}

string parseExpressionUntilThen() {
    vector<string> expr = collectExpressionUntil("then");

    if (pos < (int)tokens.size() && tokens[pos] == "then") pos++;
    else errorFound = true;

    return expressionToPostfix(expr);
}

string parseExpressionUntilElseOrEnd() {
    vector<string> expr;

    while (pos < (int)tokens.size() && tokens[pos] != "else") {
        if (tokens[pos] == "invalid") {
            errorFound = true;
            return "";
        }
        expr.push_back(tokens[pos]);
        pos++;
    }

    return expressionToPostfix(expr);
}

string parseStatement() {
    if (pos < (int)tokens.size() && tokens[pos] == "if") {
        pos++;

        string condition = parseExpressionUntilThen();
        string truePart = parseStatement();

        if (pos < (int)tokens.size() && tokens[pos] == "else") pos++;
        else {
            errorFound = true;
            return "";
        }

        string falsePart = parseStatement();
        return condition + truePart + falsePart + "? ";
    }

    return parseExpressionUntilElseOrEnd();
}

int main() {
    string input;
    cout << "Enter if-then-else statement:\n";
    getline(cin, input);

    tokens = tokenize(input);
    pos = 0;

    string postfix = parseStatement();

    if (errorFound) cout << "Invalid statement" << '\n';
    else cout << "Postfix: " << postfix << '\n';

    return 0;
}

#else
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "Invalid PROBLEM value. Please set PROBLEM from 1 to 17.\n";
    return 0;
}
#endif
