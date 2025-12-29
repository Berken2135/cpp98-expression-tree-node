// CNode.cpp

#include "CNode.h"

CNode::CNode()
    : type(NODE_NUMBER),
      op(""),
      value(0),
      varName(""),
      left(NULL),
      right(NULL)
{
    // İstersen debug için buraya cout koyabilirsin
    // std::cout << "CNode created\n";
}

CNode::~CNode() {
    // Bu düğümü silerken sol ve sağ alt ağaçları da siliyoruz.
    // Böylece bir root'u delete edince tüm ağaç silinmiş oluyor.
    delete left;
    delete right;
}
