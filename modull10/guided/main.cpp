#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;
    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            break;
        case 2:
            if (isEmpty(tree))
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                cout << (deleteNode(tree, angka) ? "Data berhasil dihapus!" : "Data tidak ditemukan!") << endl;
            }
            break;
        case 3:
            if (isEmpty(tree))
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            break;
        case 4:
            if (isEmpty(tree)) cout << "Tree kosong!" << endl;
            else { cout << "PreOrder : "; preOrder(tree); cout << endl; }
            break;
        case 5:
            if (isEmpty(tree)) cout << "Tree kosong!" << endl;
            else { cout << "InOrder : "; inOrder(tree); cout << endl; }
            break;
        case 6:
            if (isEmpty(tree)) cout << "Tree kosong!" << endl;
            else { cout << "PostOrder : "; postOrder(tree); cout << endl; }
            break;
        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            break;
        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            break;
        case 9:
            if (mostRight(tree) == nullptr) cout << "Tree kosong!" << endl;
            else cout << "Mostright : " << mostRight(tree)->angka << endl;
            break;
        case 10:
            if (mostLeft(tree) == nullptr) cout << "Tree kosong!" << endl;
            else cout << "Mostleft : " << mostLeft(tree)->angka << endl;
            break;
        case 11:
            deleteTree(tree);
            cout << "Seluruh tree berhasil dihapus!" << endl;
            break;
        case 0:
            cout << "Keluar dari program..." << endl;
            break;
        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }
        cout << endl;
    } while (pilih != 0);

    deleteTree(tree);
    return 0;
}
