#ifndef BSTREE_H
#define BSTREE_H

typedef int infotype;
struct Node;
typedef Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

const address Nil = nullptr;

address alokasi(infotype x);
void insertNode(address &root, infotype x);
void printPreorder(address root);
void printPostorder(address root);
void deleteTree(address &root);

#endif
