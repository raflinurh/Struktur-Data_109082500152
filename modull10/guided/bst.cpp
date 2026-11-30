#include "bst.h"

#include <iostream>
#include <string>

using namespace std;

bool isEmpty(BinTree tree)
{
    return tree == nullptr;
}

void createTree(BinTree &tree)
{
    tree = nullptr;
}

node alokasi(int angka)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angka;
    nodeBaru->left = nullptr;
    nodeBaru->right = nullptr;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == nullptr)
    {
        tree = nodeBaru;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
    else
    {
        dealokasi(nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    node current = tree;
    node parent = nullptr;
    while (current != nullptr && current->angka != angkaCari)
    {
        parent = current;
        current = angkaCari < current->angka ? current->left : current->right;
    }

    if (current == nullptr)
    {
        cout << "Data tidak ditemukan" << endl;
        return;
    }

    cout << "Data ditemukan didalam tree!" << endl;
    cout << "Data Angka : " << current->angka << endl;
    cout << "Parent : " << (parent == nullptr ? string("- (node root)") : to_string(parent->angka)) << endl;

    node sibling = nullptr;
    if (parent != nullptr)
    {
        sibling = parent->left == current ? parent->right : parent->left;
    }
    cout << "Sibling : " << (sibling == nullptr ? "-" : to_string(sibling->angka)) << endl;
    cout << "Child kiri : " << (current->left == nullptr ? "-" : to_string(current->left->angka)) << endl;
    cout << "Child kanan : " << (current->right == nullptr ? "-" : to_string(current->right->angka)) << endl;
}

void preOrder(BinTree tree)
{
    if (tree == nullptr)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{
    if (tree == nullptr)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{
    if (tree == nullptr)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == nullptr)
    {
        return false;
    }
    if (angka < tree->angka)
    {
        return deleteNode(tree->left, angka);
    }
    if (angka > tree->angka)
    {
        return deleteNode(tree->right, angka);
    }

    node removed = tree;
    if (tree->left == nullptr)
    {
        tree = tree->right;
    }
    else if (tree->right == nullptr)
    {
        tree = tree->left;
    }
    else
    {
        node successor = mostLeft(tree->right);
        tree->angka = successor->angka;
        return deleteNode(tree->right, successor->angka);
    }
    dealokasi(removed);
    return true;
}

node mostRight(BinTree tree)
{
    if (tree == nullptr)
    {
        return nullptr;
    }
    while (tree->right != nullptr)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    if (tree == nullptr)
    {
        return nullptr;
    }
    while (tree->left != nullptr)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == nullptr)
    {
        return;
    }
    deleteTree(tree->left);
    deleteTree(tree->right);
    dealokasi(tree);
    tree = nullptr;
}

int size(BinTree tree)
{
    if (tree == nullptr)
    {
        return 0;
    }
    return 1 + size(tree->left) + size(tree->right);
}

int height(BinTree tree)
{
    if (tree == nullptr)
    {
        return -1;
    }
    int leftHeight = height(tree->left);
    int rightHeight = height(tree->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}
