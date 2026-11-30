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
void dealokasi(address &P);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void deleteTree(address &root);

#endif
