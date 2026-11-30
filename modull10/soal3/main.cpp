#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
    address root = Nil;
    const int values[] = {6, 4, 7, 2, 5, 1, 3};
    for (int value : values)
    {
        insertNode(root, value);
    }

    cout << "Preorder: ";
    printPreorder(root);
    cout << endl;
    cout << "Postorder: ";
    printPostorder(root);
    cout << endl;

    deleteTree(root);
    return 0;
}
