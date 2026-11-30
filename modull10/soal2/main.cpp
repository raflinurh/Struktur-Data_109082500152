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
    cout << "Jumlah node: " << hitungJumlahNode(root) << endl;
    cout << "Total info: " << hitungTotalInfo(root, 0) << endl;
    cout << "Kedalaman maksimum: " << hitungKedalaman(root, 0) << endl;

    deleteTree(root);
    return 0;
}
