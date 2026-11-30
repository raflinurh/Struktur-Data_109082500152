#include "bstree.h"

#include <iostream>

using namespace std;

address alokasi(infotype x)
{
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void dealokasi(address &P)
{
    delete P;
    P = Nil;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    while (root != Nil && root->info != x)
    {
        root = x < root->info ? root->left : root->right;
    }
    return root;
}

void printInorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    printInorder(root->left);
    cout << root->info << " ";
    printInorder(root->right);
}

void deleteTree(address &root)
{
    if (root == Nil)
    {
        return;
    }
    deleteTree(root->left);
    deleteTree(root->right);
    dealokasi(root);
}
