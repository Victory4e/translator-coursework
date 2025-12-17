#pragma once
#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>
#include <sstream>
#include <map>
#include <set>

using std::string;
using std::vector;
using std::size_t;
using std::runtime_error;
using std::to_string;

enum class Tok3 {
    KW_FOR, KW_DO,
    ID, NUM,
    ASSIGN,  
    LT, GT, EQ,
    INC, DEC, 
    LP, RP,  
    SC,  
    END
};

struct Token3 {
    Tok3   type;
    string lexeme;
    size_t pos;
};

inline string tokenClass3(const Token3& t) {
    switch (t.type) {
    case Tok3::KW_FOR: return "Ключевое слово for";
    case Tok3::KW_DO:  return "Ключевое слово do";
    case Tok3::ID:     return "Идентификатор";
    case Tok3::NUM:    return "Число";
    case Tok3::ASSIGN: return "Оператор присваивания";
    case Tok3::LT:
    case Tok3::GT:
    case Tok3::EQ:     return "Оператор сравнения";
    case Tok3::INC:    return "Оператор инкремента";
    case Tok3::DEC:    return "Оператор декремента";
    case Tok3::LP:
    case Tok3::RP:     return "Скобка";
    case Tok3::SC:     return "Разделитель ';'";
    case Tok3::END:    return "Конец ввода";
    }
    return "Неизвестно";
}

struct Lexer3 {
    string s;
    size_t i = 0, n = 0;

    explicit Lexer3(const string& src) : s(src), n(src.size()) {}

    static bool isIdentStart(char c) {
        return std::isalpha((unsigned char)c) || c == '_';
    }
    static bool isIdentChar(char c) {
        return std::isalnum((unsigned char)c) || c == '_';
    }

    void skipWS() {
        while (i < n && std::isspace((unsigned char)s[i])) i++;
    }

    Token3 next() {
        skipWS();
        size_t pos = i;
        if (i >= n) return { Tok3::END, "", pos };

        // :=, ++, --
        if (i + 1 < n) {
            if (s[i] == ':' && s[i + 1] == '=') {
                i += 2;
                return { Tok3::ASSIGN, ":=", pos };
            }
            if (s[i] == '+' && s[i + 1] == '+') {
                i += 2;
                return { Tok3::INC, "++", pos };
            }
            if (s[i] == '-' && s[i + 1] == '-') {
                i += 2;
                return { Tok3::DEC, "--", pos };
            }
        }

        char c = s[i];

        switch (c) {
        case '(': i++; return { Tok3::LP, "(", pos };
        case ')': i++; return { Tok3::RP, ")", pos };
        case ';': i++; return { Tok3::SC, ";", pos };
        case '<': i++; return { Tok3::LT, "<", pos };
        case '>': i++; return { Tok3::GT, ">", pos };
        case '=': i++; return { Tok3::EQ, "=", pos };
        }

        if (isIdentStart(c)) {
            i++;
            while (i < n && isIdentChar(s[i])) i++;
            string lex = s.substr(pos, i - pos);
            if (lex == "for" || lex == "FOR") return { Tok3::KW_FOR, lex, pos };
            if (lex == "do" || lex == "DO")  return { Tok3::KW_DO,  lex, pos };
            return { Tok3::ID, lex, pos };
        }

        if (std::isdigit((unsigned char)c) || c == '.') {
            size_t j = i;

            while (j < n && std::isdigit((unsigned char)s[j])) j++;

            if (j < n && s[j] == '.') {
                j++;
                while (j < n && std::isdigit((unsigned char)s[j])) j++;
            }

            string lex = s.substr(i, j - i);
            i = j;
            return { Tok3::NUM, lex, pos };
        }

        throw runtime_error(
            "Ошибка: недопустимый символ '" + string(1, c) +
            "' на позиции " + to_string(pos)
        );
    }

    vector<Token3> tokenize() {
        vector<Token3> v;
        while (true) {
            Token3 t = next();
            v.push_back(t);
            if (t.type == Tok3::END) break;
        }
        return v;
    }
};

struct Node {
    string          label;     
    vector<Node*>   children;  

    explicit Node(const string& l) : label(l) {}
};

inline void freeTree(Node* n) {
    if (!n) return;
    for (auto* ch : n->children)
        freeTree(ch);
    delete n;
}

struct TriadArg {
    bool   isRef = false; 
    int    refIndex = 0; 
    string value;     

    static TriadArg var(const string& v) {
        TriadArg a; a.value = v; return a;
    }
    static TriadArg ref(int idx) {
        TriadArg a; a.isRef = true; a.refIndex = idx; return a;
    }
};

struct Triad {
    string op;      
    TriadArg a1;
    TriadArg a2;
    bool    removed = false; 
};

inline string triadArgToStr(const TriadArg& a) {
    if (a.isRef) return "^" + to_string(a.refIndex);
    return a.value;
}

inline string triadToStr(int index, const Triad& t) {
    if (t.op == "nop")
        return to_string(index) + ": nop(0,0)";
    return to_string(index) + ": " + t.op +
        "(" + triadArgToStr(t.a1) + ", " + triadArgToStr(t.a2) + ")";
}

inline vector<string> formatTriadsNoGaps(const vector<Triad>& tris) {
    vector<string> lines;
    int idx = 1;

    for (const auto& t : tris) {
        if (t.removed) continue;
        if (t.op == "nop") continue;

        lines.push_back(
            to_string(idx) + ": " +
            t.op + "(" +
            triadArgToStr(t.a1) + ", " +
            triadArgToStr(t.a2) + ")"
        );
        idx++;
    }
    return lines;
}

inline Node* makeNode(const string& lbl, const vector<Node*>& kids = {}) {
    Node* n = new Node(lbl);
    n->children = kids;
    return n;
}

inline void printTreeRec(Node* node, int depth, std::ostringstream& oss) {
    for (int i = 0; i < depth; ++i) oss << "  ";
    oss << node->label << "\n";
    for (auto* ch : node->children) {
        printTreeRec(ch, depth + 1, oss);
    }
}

inline string treeToString(Node* root) {
    std::ostringstream oss;
    if (root) printTreeRec(root, 0, oss);
    return oss.str();
}

struct Parser3 {
    vector<Token3> ts;
    size_t p = 0;

    explicit Parser3(vector<Token3> t) : ts(std::move(t)) {}

    const Token3& cur() const { return ts[p]; }
    bool is(Tok3 t) const { return p < ts.size() && ts[p].type == t; }

    const Token3& eat(Tok3 t, const string& msg) {
        if (!is(t))
            throw runtime_error("Ошибка: ожидалось " + msg +
                ", позиция " + to_string(cur().pos));
        return ts[p++];
    }

    Node* parseA() {
        if (is(Tok3::ID)) {
            string lex = cur().lexeme;
            p++;
            return makeNode("Идентификатор: " + lex);
        }
        if (is(Tok3::NUM)) {
            string lex = cur().lexeme;
            p++;
            return makeNode("Число: " + lex);
        }
        throw runtime_error("Ошибка: ожидался идентификатор или число на позиции " +
            to_string(cur().pos));
    }

    Node* parseIdNode() {
        if (!is(Tok3::ID)) {
            throw runtime_error(
                "Ошибка: ожидался идентификатор на позиции " +
                to_string(cur().pos)
            );
        }
        string lex = cur().lexeme;
        p++;
        return makeNode("Идентификатор: " + lex);
    }


    Node* parseS() {
        Node* stmt = parseF();
        eat(Tok3::SC, "';'");

        return makeNode("Программа", { stmt });
    }

    Node* parseF() {
        
        if (is(Tok3::KW_FOR)) {
            eat(Tok3::KW_FOR, "'for'");
            Node* headerNode = parseT();                
            eat(Tok3::KW_DO, "'do'");
            Node* bodyStmt = parseStmtList();       

            Node* headWrap = makeNode("Заголовок цикла", { headerNode });
            Node* bodyWrap = makeNode("Тело цикла", { bodyStmt });

            return makeNode("Оператор FOR", { headWrap, bodyWrap });
        }

        if (is(Tok3::ID)) {
            
            Token3 idTok = cur();
            size_t saveP = p;
            p++;
            Tok3 nextType = ts[p].type;
          
            p = saveP;

            if (nextType == Tok3::ASSIGN) {
               
                Node* left = parseIdNode();
                eat(Tok3::ASSIGN, "':='");
                Node* right = parseA();

                Node* opNode = makeNode("Оператор: :=");
                return makeNode("Присваивание", { left, opNode, right });
            }
            else if (nextType == Tok3::INC) {
              
                Node* idNode = parseIdNode();
                eat(Tok3::INC, "'++'");
                return makeNode("Инкремент (постфикс)", { idNode });
            }
            else if (nextType == Tok3::DEC) {
            
                Node* idNode = parseIdNode();
                eat(Tok3::DEC, "'--'");
                return makeNode("Декремент (постфикс)", { idNode });
            }
            else {
                throw runtime_error(
                    "Ошибка: после идентификатора ожидались ':=', '++' или '--' (позиция " +
                    to_string(cur().pos) + ")"
                );
            }
        }
        else if (is(Tok3::INC)) {
         
            eat(Tok3::INC, "'++'");
            Node* idNode = parseIdNode();
            return makeNode("Инкремент (префикс)", { idNode });
        }
        else if (is(Tok3::DEC)) {
       
            eat(Tok3::DEC, "'--'");
            Node* idNode = parseIdNode();
            return makeNode("Декремент (префикс)", { idNode });
        }

        throw runtime_error(
            "Ошибка: ожидался оператор 'for', присваивание или инкремент/декремент на позиции " +
            to_string(cur().pos)
        );
    }

    Node* parseT() {
        eat(Tok3::LP, "'('");

        Node* init = nullptr;
        Node* step = nullptr;

        if (!is(Tok3::SC)) {
            init = parseF();
        }
        eat(Tok3::SC, "';'");

        Node* cond = parseE();  

        eat(Tok3::SC, "';'");

        if (!is(Tok3::RP)) {
            step = parseF();
        }
        eat(Tok3::RP, "')'");

        Node* initNode = nullptr;
        if (init)
            initNode = makeNode("Инициализация", { init });
        else
            initNode = makeNode("Инициализация (отсутствует)");

        Node* condNode = cond;

        Node* stepNode = nullptr;
        if (step)
            stepNode = makeNode("Шаг", { step });
        else
            stepNode = makeNode("Шаг (отсутствует)");

        return makeNode("Заголовок цикла (части)", { initNode, condNode, stepNode });
    }

    Node* parseE() {
        Node* left = parseA();

        Node* opNode = nullptr;
        if (is(Tok3::LT)) {
            eat(Tok3::LT, "'<'");
            opNode = makeNode("Оператор: <");
        }
        else if (is(Tok3::GT)) {
            eat(Tok3::GT, "'>'");
            opNode = makeNode("Оператор: >");
        }
        else if (is(Tok3::EQ)) {
            eat(Tok3::EQ, "'='");
            opNode = makeNode("Оператор: =");
        }
        else {
            throw runtime_error("Ошибка: ожидался оператор сравнения (<, >, =) на позиции " +
                to_string(cur().pos));
        }

        Node* right = parseA();

        return makeNode("Условие", { left, opNode, right });
    }

    Node* parseProgram() {
        Node* root = parseStmtList();     
        eat(Tok3::END, "конец ввода");
        return makeNode("Программа", { root });
    }


    Node* parseStmtList() {
        vector<Node*> kids;
        kids.push_back(parseF());     

        while (is(Tok3::SC)) {       
            eat(Tok3::SC, "';'");
            if (is(Tok3::END)) break;
            kids.push_back(makeNode(";"));
            kids.push_back(parseF());
        }
        return makeNode("B", kids);     
    }

};

struct AnalyzeResult3 {
    string status;             
    string treeText;            
    vector<Token3> tokens;     
    Node* root = nullptr;   
};

inline bool startsWith(const string& s, const string& pref) {
    return s.size() >= pref.size() && s.compare(0, pref.size(), pref) == 0;
}

Node* findChild(Node* n, const string& prefix) {
    for (auto* ch : n->children)
        if (startsWith(ch->label, prefix))
            return ch;
    return nullptr;
}

string extractValue(const string& lbl) {
    auto pos = lbl.find(':');
    if (pos == string::npos) return lbl;
    if (pos + 2 < lbl.size()) return lbl.substr(pos + 2);
    return lbl.substr(pos + 1);
}

inline void buildTriadsFromNode(Node* n, vector<Triad>& out);

inline void handleAssign(Node* n, vector<Triad>& out) {
    if (n->children.size() != 3) return;
    string left = extractValue(n->children[0]->label);
    string right = extractValue(n->children[2]->label);

    Triad t; t.op = ":=";
    t.a1 = TriadArg::var(left);
    t.a2 = TriadArg::var(right);
    out.push_back(t);
}

inline void handleIncDec(Node* n, vector<Triad>& out, const string& kind) {
    if (n->children.size() == 0) return;
    string v = extractValue(n->children[0]->label);

    Triad t; t.op = kind;
    t.a1 = TriadArg::var(v);
    t.a2 = TriadArg::var("1");
    out.push_back(t);
}

inline void handleCond(Node* n, vector<Triad>& out) {
    if (n->children.size() != 3) return;

    string left = extractValue(n->children[0]->label);
    string op = extractValue(n->children[1]->label);
    string right = extractValue(n->children[2]->label);

    Triad t;
    t.op = op;
    t.a1 = TriadArg::var(left);
    t.a2 = TriadArg::var(right);
    out.push_back(t);
}

inline void buildTriadsFromNode(Node* n, vector<Triad>& out) {
    if (!n) return;

    if (startsWith(n->label, "Присваивание"))
        handleAssign(n, out);
    else if (startsWith(n->label, "Инкремент"))
        handleIncDec(n, out, "inc");
    else if (startsWith(n->label, "Декремент"))
        handleIncDec(n, out, "dec");
    else if (n->label == "E" || startsWith(n->label, "Условие"))
        handleCond(n, out);

    for (auto* ch : n->children)
        buildTriadsFromNode(ch, out);
}

inline vector<Triad> buildTriads(Node* root) {
    vector<Triad> res;
    buildTriadsFromNode(root, res);
    if (res.empty()) {
        Triad t; t.op = "nop";
        t.a1 = TriadArg::var("0");
        t.a2 = TriadArg::var("0");
        res.push_back(t);
    }
    return res;
}

inline bool isNumber(const string& s) {
    if (s.empty()) return false;
    bool dot = false;
    for (char c : s) {
        if (c == '.') { if (dot) return false; dot = true; }
        else if (!isdigit((unsigned char)c)) return false;
    }
    return true;
}

inline string evalBinary(const string& op, const string& v1, const string& v2, bool& ok) {
    ok = false;
    if (!isNumber(v1) || !isNumber(v2)) return "";
    double a = stod(v1), b = stod(v2), r = 0;

    if (op == "<") r = (a < b);
    else if (op == ">") r = (a > b);
    else if (op == "=") r = (a == b);
    else return "";

    ok = true;
    return to_string((int)r);
}

inline vector<Triad> foldTriads(const vector<Triad>& src) {
    vector<Triad> res = src;
    std::map<string, string> constVal; 

    for (auto& t : res) {

        if (t.op == "<" || t.op == ">" || t.op == "=") {
            if (!t.a1.isRef && constVal.count(t.a1.value)) t.a1.value = constVal[t.a1.value];
            if (!t.a2.isRef && constVal.count(t.a2.value)) t.a2.value = constVal[t.a2.value];
        }
     
        else if (t.op == ":=") {
            if (!t.a2.isRef && constVal.count(t.a2.value)) t.a2.value = constVal[t.a2.value];
        }

        if (t.op == ":=" && !t.a1.isRef && !t.a2.isRef && t.a1.value == t.a2.value) {
            t.op = "nop";
            t.a1 = TriadArg::var("0");
            t.a2 = TriadArg::var("0");
            continue;
        }

        if (t.op == ":=" && !t.a1.isRef && !t.a2.isRef && isNumber(t.a2.value)) {
            constVal[t.a1.value] = t.a2.value;
            continue;
        }

        if ((t.op == "inc" || t.op == "dec") && !t.a1.isRef) {
            constVal.erase(t.a1.value);
        }

        if ((t.op == "<" || t.op == ">" || t.op == "=") && !t.a1.isRef && !t.a2.isRef) {
            bool ok = false;
            string val = evalBinary(t.op, t.a1.value, t.a2.value, ok);
            if (ok) {
                t.op = "const";
                t.a1 = TriadArg::var(val); 
                t.a2 = TriadArg::var("0");
            }
        }
    }
    return res;
}


inline vector<Triad> foldIncDecPairs(const vector<Triad>& src) {
    vector<Triad> res = src;
    for (int i = 0; i + 1 < (int)res.size(); ++i) {
        auto& a = res[i];
        auto& b = res[i + 1];
        if ((a.op == "inc" && b.op == "dec") || (a.op == "dec" && b.op == "inc")) {
            if (!a.a1.isRef && !b.a1.isRef && a.a1.value == b.a1.value) {
                a.op = "nop"; a.a1 = TriadArg::var("0"); a.a2 = TriadArg::var("0");
                b.op = "nop"; b.a1 = TriadArg::var("0"); b.a2 = TriadArg::var("0");
            }
        }
    }
    return res;
}

inline vector<Triad> removeRedundant(const vector<Triad>& src) {
    vector<Triad> res = src;
    std::map<std::string, int> first;

    for (int i = 0; i < res.size(); ++i) {
        Triad& t = res[i];
        if (t.op == "nop") continue;

        string key = t.op + "|" +
            (t.a1.isRef ? "^" + to_string(t.a1.refIndex) : t.a1.value) + "|" +
            (t.a2.isRef ? "^" + to_string(t.a2.refIndex) : t.a2.value);

        if (!first.count(key))
            first[key] = i + 1;
        else
            t.removed = true;
    }
    return res;
}

inline vector<Triad> propagateAssignments(const vector<Triad>& src) {
    vector<Triad> res = src;
    std::map<string, string> lastValue;
    std::set<string> usedLater;

    for (int i = (int)res.size() - 1; i >= 0; --i) {
        auto& t = res[i];
        if (!t.a1.isRef && t.op != ":=")
            usedLater.insert(t.a1.value);
        if (!t.a2.isRef)
            usedLater.insert(t.a2.value);
    }

    for (auto& t : res) {
        if (t.op == ":=" && !t.a1.isRef && !t.a2.isRef) {
           
            if (lastValue.count(t.a2.value))
                t.a2.value = lastValue[t.a2.value];

            if (!usedLater.count(t.a1.value)) {
                t.op = "nop";
                t.a1 = TriadArg::var("0");
                t.a2 = TriadArg::var("0");
                continue;
            }

            lastValue[t.a1.value] = t.a2.value;
        }

        if (t.op == "inc" || t.op == "dec") {
            lastValue.erase(t.a1.value);
        }
    }
    return res;
}

inline AnalyzeResult3 runAnalysis3(const string& src) {
    AnalyzeResult3 res;

    try {
        Lexer3 lx(src);
        res.tokens = lx.tokenize();

        Parser3 ps(res.tokens);
        res.root = ps.parseProgram();

        res.status = "OK";
        res.treeText = treeToString(res.root);
    }
    catch (const std::exception& e) {
        res.status = e.what();
        res.tokens.clear();     
        res.root = nullptr;     
        res.treeText.clear();
    }

    return res;
}


