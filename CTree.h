// CTree.h
// İfadeyi (expression) ağaç olarak tutan sınıfın bildirimi.

#ifndef LAB03_CTREE_H
#define LAB03_CTREE_H

#include <string>
#include <vector>
#include <set>
#include <map>
#include "CNode.h"

class CTree {
    CNode* root;                          // root: ağacın kökü, tüm ifade buradan başlıyor
    std::vector<std::string> varOrder;    // değişkenlerin sırası (vars ve comp için)

    //private yardımcılar
    void clear();                         // tüm ağacı bellekten siler
    static CNode* clone(CNode* n);        // bir düğümü ve alt ağacını kopyalar (deep copy)
    static CNode* parseNode(const std::vector<std::string>& tokens, int& pos); // prefix parse
    void collectVars(CNode* n, std::set<std::string>& seen);   // ağaçtaki değişkenleri toplar
    void printPrefixRec(CNode* n) const;                       // prefix yazdırma için recursive
    double evalNode(CNode* n, const std::map<std::string,int>& valMap) const; // ağacı hesaplar
    void joinWith(const CTree& other);                         // join işlemini bu ağaç üzerinde yapar
    bool joinAtFirstLeaf(CNode*& n, CNode* otherRoot);         // ilk yaprakta join denemesi

public:
    CTree();                            // root'u NULL yapar
    CTree(const CTree& other);          // copy constructor (ağacı kopyalar)
    CTree& operator=(const CTree& other); // assignment operator
    ~CTree();                           // destructor (clear çağırır)

    // yeni ifade al (enter komutu):
    // string alıp, onu tokenlere ayırıp, sonrasında bir CTree haline getirmek.
    // "CTree bu ifadeyi tutsun" diyor.
    void fromString(const std::string& expr);

    // değişkenleri yaz (vars komutu) - kullanıcıya bilgi verme amaçlı
    void printVars() const;

    // ağacı prefix biçiminde yaz (print komutu) - Ağaç yapısını doğrudan ve parantezsiz gösterebilmek
    void printPrefix() const;

    // Ağacı verilen değişken değerleriyle birlikte değerlendirip (hesaplayıp) bir sayı döndürüyor (comp)
    double evaluate(const std::vector<int>& values) const;

    // iki ağacı join ile birleştirir: this + other
    CTree operator+(const CTree& other) const;   // operator overloading

    // helpers parse işleminin kalbi:
    // hangi token’ın ne tür olduğunu anlamaya yarıyor
    static bool isNumberToken(const std::string& t);    // rakamlardan mı oluşuyor ona bakıyor (digit)
    static bool isOperatorToken(const std::string& t);  // + - * / sin cos mu?
};

#endif //LAB03_CTREE_H
