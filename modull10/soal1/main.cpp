#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
    address root = Nil;
    const int values[] = {1, 2, 6, 4, 5, 3, 6, 7};
    for (int value : values)
    {
        insertNode(root, value);
    }

    cout << "Inorder: ";
    printInorder(root);
    cout << endl;

    cout << "Cari 5: " << (findNode(5, root) != Nil ? "ditemukan" : "tidak ditemukan") << endl;
    cout << "Cari 8: " << (findNode(8, root) != Nil ? "ditemukan" : "tidak ditemukan") << endl;
    deleteTree(root);
    return 0;
}
