// CTree.cpp
// CTree sınıfının implementasyonu (fonksiyon gövdeleri)

#include "CTree.h"
#include <iostream>
#include <sstream>
#include <cctype>
#include <cstdlib>
#include <cmath>

using namespace std;

//Serbest helper fonksiyonlar (sadece bu dosyada)

// unary? or binary? (birli mi ikili mi)function not use class data only works with the given input
static int operatornumber_of_operands(const string& op) {
    if (op == "sin" || op == "cos") return 1;
    return 2; // for + - * /
}

// satırı boşluklara göre token'lara böl 
static vector<string> tokenize(const string& line) {
    vector<string> tokens;
    stringstream ss(line);
    string tok;
    while (ss >> tok) {
        tokens.push_back(tok);
    }
    return tokens;
}

//CTree static helperları

// rakamlardan mı oluşuyor ona bakıyor (digit)
bool CTree::isNumberToken(const string& t) {
    if (t.empty()) return false;
    for (int i = 0; i < t.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(t[i])))
            return false; // Eğer t[i] bir rakam değilse, bu token sayı değildir -> false dön
    }
    return true;
}

// helpers parse işleminin kalbi
// hangi token’ın ne tür olduğunu anlamaya yarıyor
bool CTree::isOperatorToken(const string& t) {
    return t == "+"|| t == "-" || t == "*" || t == "/"
           || t == "sin" || t == "cos";
}

// ctor / dtor / assignment

CTree::CTree() : root(NULL) {}  // burda ilk önce boş bi nesne oluşturuyoruz root null demek boş demek

CTree::CTree(const CTree& other) {
    root = clone(other.root);
    varOrder = other.varOrder; // burda listeleri kopyalıyor (yan vektörleri)
}

CTree& CTree::operator=(const CTree& other) { // operatorün amacı özelleştirmek (privatise)
    if (this != &other) {
        clear();
        root = clone(other.root);
        varOrder = other.varOrder;
    }
    return *this;
}

CTree::~CTree() {
    clear();
    // When the CTree object reaches the end of its lifetime,
    // the tree should be removed from memory -> yeni işleme yer açılsın diye siliyoruz
}

//public metotlar

// yeni ifade al (enter komutu)
// bunu yapıyoruz çünkü string alıp, onu tokenlere ayırıp, sonrasında bir CTree haline getirmek.
// "CTree bu ifadeyi tutsun" diyor.
void CTree::fromString(const string& expr) {
    clear();
    vector<string> tokens = tokenize(expr);
    int pos = 0;
    root = parseNode(tokens, pos); // parseNode tokenlerdeki yapıyı ağaç haline getirir (safer, easy)

    if (!root) {
        cout << "Error: could not parse expression\n";
    } else if (pos != tokens.size()) {
        cout << "Warning: extra tokens at the end of expression are ignored.\n";
    }

    // değişken listesini güncelle
    varOrder.clear();
    set<string> seen;
    collectVars(root, seen); // ağaçtaki değişkenleri topla demek, root kök başlangıcı
} // seen: toplananların kümesi

// değişkenleri yaz (vars komutu) kullanıcıya bilgi verme amaçlı
void CTree::printVars() const { // printVars: collect'ten aldığımız bilgileri ekrana yazdır
    for (int i = 0; i < varOrder.size(); ++i) {
        cout << varOrder[i];
        if (i + 1 < varOrder.size()) cout << " ";
    }
    cout << "\n";
}

// ağacı prefix biçiminde yaz (print komutu)
// Ağaç yapısını doğrudan ve parantezsiz gösterebilmek
void CTree::printPrefix() const {
    printPrefixRec(root);
    cout << "\n";
}

// values, kullanıcıdan comp komutu ile girilen sayıları içerir.const değiştirmediğini garanti eder doubl da ondalıklı veya sin
//This function calculates the expression tree and returns a number using the values given by the user
double CTree::evaluate(const vector<int>& values) const { // values: dışardan girilen sayı listesi
    if (!root) { // eğer root yoksa
        cout << "Error: empty tree\n";
        return 0;
    }
    // kullanıcının comp ile verdiği sayı adedi (values.size),
    // ağaçtaki değişken sayısıyla (varOrder.size) aynı olmalı
    if (values.size() != varOrder.size()) {
        cout << "Error: wrong number of arguments\n";
        return 0;
    }

    map<string,int> valMap;
    for (int i = 0; i < varOrder.size(); ++i) {
        valMap[varOrder[i]] = values[i];
    }
    return evalNode(root, valMap);
}

// operator overloading: iki ağacı join ile birleştirir
CTree CTree::operator+(const CTree& other) const {
    CTree result(*this);        // this ağacını kopyala (copy constructor)
    result.joinWith(other);     // kopya üzerinde join yap
    return result;              // orijinal ağaçlar değişmesin
}

//private yardımcılar

void CTree::clear() {
    delete root;
    root = NULL; // tüm ağaç siliniyor; çocuklar da CNode destructor'unda siliniyor
    // clear: operator=, ~CTree, fromString gibi yerlerde çağırılıyor
}

CNode* CTree::clone(CNode* n) {
    if (!n) return NULL; // Eğer gelen pointer yoksa (NULL) -> kopyalanacak bir şey yok
    CNode* c = new CNode(); // yeni bir node oluşuyor ve bu n'nin kopyası olacak
    c->type = n->type;
    c->op = n->op;
    c->value = n->value;
    c->varName = n->varName;
    c->left = clone(n->left);
    c->right = clone(n->right); // bunlar sayesinde tüm ağaç kopyalanıyor
    return c; // tamamen bağımsız yeni bir ağaç döndürür
}

// prefix parse: tokens[pos]'ten başlayarak ağaç düğümü oluştur
CNode* CTree::parseNode(const vector<string>& tokens, int& pos) {
    if (pos >= tokens.size()) return NULL;

    string tok = tokens[pos++];
    CNode* node = new CNode();

    if (isOperatorToken(tok)) { // + - * / sin cos gibi mi?
        node->type = NODE_OPERATOR;
        node->op = tok;
        int number_of_operands = operatornumber_of_operands(tok);

        // birinci operand
        node->left = parseNode(tokens, pos);
        if (!node->left) {
            cout << "Error: missing operand for operator '" << tok
                 << "', inserting 1.\n";
            CNode* c = new CNode();
            c->type = NODE_NUMBER;
            c->value = 1;
            c->left = c->right = NULL;
            node->left = c;
        }

        // ikili operatörse ikinci operand
        if (number_of_operands == 2) {
            node->right = parseNode(tokens, pos);
            if (!node->right) {
                cout << "Error: missing second operand for operator '" << tok
                     << "', inserting 1.\n";
                CNode* c = new CNode();
                c->type = NODE_NUMBER;
                c->value = 1;
                c->left = c->right = NULL;
                node->right = c;
            }
        }
    }
    else if (isNumberToken(tok)) { // sadece rakamlardan oluşuyorsa, bu bir sayı düğümü
        node->type = NODE_NUMBER;
        node->value = atoi(tok.c_str()); // atoi ile string -> int çevir
    } else {
        // operatör / sayı değilse, x,y,a gibi değişken kabul ediyoruz
        node->type = NODE_VARIABLE;
        node->varName = tok;
    }

    return node;
}

void CTree::collectVars(CNode* n, set<string>& seen) {
    // n: şu anki düğüm, seen: daha önce gördüğümüz değişken isim kümesi
    if (!n) return;
    if (n->type == NODE_VARIABLE) {
        if (seen.find(n->varName) == seen.end()) {
            seen.insert(n->varName);
            varOrder.push_back(n->varName);
        }
    }
    // bunları tarıyor (recursive), sonra varOrder'ın içine girerler
    collectVars(n->left, seen);
    collectVars(n->right, seen);
}

void CTree::printPrefixRec(CNode* n) const {
    // düğüm yoksa hiçbir şey yazma
    if (!n) return;
    if (n->type == NODE_OPERATOR) {
        cout << n->op << " ";
        printPrefixRec(n->left);
        if (n->right) printPrefixRec(n->right);
    } else if (n->type == NODE_NUMBER) {
        cout << n->value << " ";
    } else { // variable
        cout << n->varName << " ";
    }
}

double CTree::evalNode(CNode* n, const map<string,int>& valMap) const {
    if (!n) return 0;

    if (n->type == NODE_NUMBER) {
        return n->value;
    } else if (n->type == NODE_VARIABLE) {
        map<string,int>::const_iterator it = valMap.find(n->varName);
        if (it == valMap.end()) {
            cout << "Error: no value for variable " << n->varName << "\n";
            return 0;
        }
        return it->second;
    } else { // NODE_OPERATOR
        double leftVal = 0, rightVal = 0;
        if (n->left)  leftVal  = evalNode(n->left,  valMap);
        if (n->right) rightVal = evalNode(n->right, valMap); // operatör düğümü ise recursive olarak hesapla

        if (n->op == "+")  return leftVal + rightVal;
        if (n->op == "-")  return leftVal - rightVal;
        if (n->op == "*")  return leftVal * rightVal;
        if (n->op == "/")  return rightVal != 0 ? leftVal / rightVal : 0; // basit koruma
        if (n->op == "sin") return sin(leftVal);
        if (n->op == "cos") return cos(leftVal);
    }
    return 0;
}

void CTree::joinWith(const CTree& other) {
    if (!root) {
        // boşsa direkt diğerini kopyalayabilirsin
        root = clone(other.root);
        varOrder = other.varOrder;
        return;
    }
    // A ağacında ilk bulduğun yaprağı, B’nin kopyasıyla değiştir
    joinAtFirstLeaf(root, other.root);

    // varOrder’u tekrar hesaplamak istersen:
    varOrder.clear(); // eski varOrder'ı temizle, ağaçtan değişkenleri yeniden topla
    set<string> seen;
    collectVars(root, seen);
}
//çocuğu olmayan node a koyuyor diğer ağaçtan
bool CTree::joinAtFirstLeaf(CNode*& n, CNode* otherRoot) {
    if (!n) return false;

    // yaprak mı? (çocuğu olmayan sayı/değişken)
    if (!n->left && !n->right && n->type != NODE_OPERATOR) {
        // left/right yoksa ve node bir operatör değilse bu bir yaprak
        CNode* newSub = clone(otherRoot); // otherRoot kopyasını oluştur
        delete n;                         // eski yaprak düğümü sil
        n = newSub;                       // n artık yeni bir alt ağaç
        return true;                      // join işlemi yapıldı
    }
    // eğer kendisi yaprak değilse:
    // önce solda dene join'i
    if (n->left && joinAtFirstLeaf(n->left, otherRoot)) return true;
    // sonra sağda dene
    if (n->right && joinAtFirstLeaf(n->right, otherRoot)) return true;

    return false;
}
