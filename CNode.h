// CNode.h
// Ağaçtaki tek bir düğümü (node) temsil eder.

#ifndef LAB03_CNODE_H
#define LAB03_CNODE_H

#include <string>

// İsimlendirilmiş sabit değerler kümesidir (düğüm tipi)
enum NodeType {
    NODE_NUMBER,
    NODE_VARIABLE,
    NODE_OPERATOR,
};

// tek parça halinde saklamak objeyi için,
// ağaç gibi yapılarda her bir düğüm için kullanıyoruz
class CNode {
public:
    NodeType type;
    std::string op;
    int value;
    std::string varName;

    CNode* left;
    CNode* right;

    // default constructor:
    // başlangıçta düğümü "sayı 0" ve çocukları boş (NULL) olarak kuruyoruz
    CNode();

    // destructor:
    // bu düğümü silerken çocuklarını da siliyoruz (tüm alt ağaç temizleniyor)
    ~CNode();
};

#endif //LAB03_CNODE_H