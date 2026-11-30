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

int hitungJumlahNode(address root)
{
    if (root == Nil)
    {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    return start + root->info + hitungTotalInfo(root->left, 0) +
           hitungTotalInfo(root->right, 0);
}

int hitungKedalaman(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    int leftDepth = hitungKedalaman(root->left, start + 1);
    int rightDepth = hitungKedalaman(root->right, start + 1);
    return leftDepth > rightDepth ? leftDepth : rightDepth;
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
    delete root;
    root = Nil;
}
