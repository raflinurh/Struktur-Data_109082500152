<div align="center">

# **Laporan Praktikum Modul 10 - Tree (Bagian Pertama)**

Rafli Nurhidayat - 109082500152

</div>

## Dasar Teori

### A. Rekursi

Rekursi adalah teknik pemrograman ketika sebuah fungsi memanggil dirinya
sendiri untuk menyelesaikan masalah yang lebih kecil dari masalah awal.
Fungsi rekursif memerlukan **base case** agar pemanggilan berhenti dan
**recursive case** untuk menguraikan masalah. Pada struktur tree, setiap
subtree memiliki bentuk yang sama dengan tree asal sehingga traversal,
pencarian, dan perhitungan karakteristik tree dapat dinyatakan secara
rekursif [1].

### B. Tree dan Binary Tree

Tree adalah struktur data hierarkis yang tersusun atas simpul (node) dan
hubungan antarsimpul. Simpul tanpa parent disebut **root**. Hubungan dari
node ke node di bawahnya disebut **child**, sedangkan node yang memiliki
parent sama disebut **sibling**. Node yang tidak memiliki child disebut
**leaf**. Setiap hubungan berurutan dari root ke suatu node disebut path.

Binary tree adalah tree yang setiap node-nya mempunyai paling banyak dua
child, yaitu child kiri dan child kanan. Representasi linked list menyimpan
nilai serta dua pointer pada setiap node. Pointer kiri dan kanan yang tidak
memiliki anak bernilai `nullptr`. Representasi ini dapat tumbuh dinamis
seiring alokasi node menggunakan `new`, dan node yang tidak lagi diperlukan
perlu dibebaskan menggunakan `delete`.

### C. Binary Search Tree

Binary Search Tree (BST) adalah binary tree yang menjaga urutan nilai:
nilai pada subtree kiri lebih kecil daripada nilai node, sedangkan nilai pada
subtree kanan lebih besar. Aturan ini berlaku pada setiap subtree, bukan
hanya pada root. Karena itu pencarian dapat menentukan satu cabang berikutnya
berdasarkan perbandingan nilai yang dicari dengan nilai node saat ini.

Penyisipan dimulai dari root. Jika tree kosong, node baru menjadi root.
Jika nilai baru lebih kecil, penyisipan diteruskan ke kiri; jika lebih besar,
penyisipan diteruskan ke kanan. Implementasi latihan ini mengabaikan nilai
duplikat, sehingga setiap nilai hanya memiliki satu node. Operasi pencarian
mengikuti keputusan cabang yang sama. Pada tree seimbang operasi pencarian
dan penyisipan umumnya berorde `O(log n)`, tetapi pada tree yang sangat
miring dapat memburuk menjadi `O(n)` [2].

### D. Depth dan Ukuran Tree

Jumlah node adalah banyaknya seluruh simpul dalam tree. Secara rekursif,
jumlah node sebuah tree adalah nol untuk tree kosong, dan selain itu sama
dengan satu ditambah jumlah node subtree kiri dan subtree kanan. Total info
adalah penjumlahan seluruh nilai yang disimpan di node.

Kedalaman maksimum pada laporan ini dinyatakan sebagai jumlah node pada
lintasan terpanjang dari root menuju leaf. Dengan definisi tersebut, tree
kosong memiliki kedalaman nol dan tree yang hanya berisi root memiliki
kedalaman satu. Definisi ini mengikuti uraian modul yang menyebut tinggi
sebagai jumlah maksimum node pada cabang tree [1].

### E. Tree Traversal

Traversal mengunjungi seluruh node dengan urutan tertentu. Tiga traversal
depth-first yang digunakan pada praktikum adalah:

1. **Preorder**: root, subtree kiri, subtree kanan.
2. **Inorder**: subtree kiri, root, subtree kanan.
3. **Postorder**: subtree kiri, subtree kanan, root.

Pada BST tanpa nilai duplikat, inorder menghasilkan nilai dari terkecil ke
terbesar. Preorder dapat digunakan untuk merekam urutan root sebelum anaknya,
sedangkan postorder mengunjungi anak sebelum root. Ketiga traversal dapat
diimplementasikan secara rekursif dengan menghentikan pemanggilan pada
pointer kosong [1][3].

## Guided

### Implementasi BST Interaktif

**`guided/bst.h`**

```cpp
#ifndef BST_H
#define BST_H

#include <iostream>

typedef struct BST *node;

struct BST {
    int angka;
    node left;
    node right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);
void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);
bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);

#endif
```

**`guided/bst.cpp`**

```cpp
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
```

**`guided/main.cpp`**

```cpp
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
```

## Unguided

### 1. ADT Binary Search Tree

**`soal1/bstree.h`**

```cpp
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
```

**`soal1/bstree.cpp`**

```cpp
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
```

**`soal1/main.cpp`**

```cpp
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
```

#### Output Unguided 1

![Screenshot Output Unguided 1](output/soal1.png)

Inorder mengunjungi subtree kiri sebelum node dan subtree kanan sesudahnya.
Akibatnya, nilai pada BST tampil menaik tanpa perlu mengurutkan array
terpisah. Program juga menguji pencarian nilai yang ada dan yang tidak ada
di dalam tree. Setelah hasil ditampilkan, seluruh node dibebaskan melalui
`deleteTree`.

### 2. Fungsi Rekursif untuk BST

**`soal2/bstree.h`**

```cpp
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
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);
void printInorder(address root);
void deleteTree(address &root);

#endif
```

**`soal2/bstree.cpp`**

```cpp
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
```

**`soal2/main.cpp`**

```cpp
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
```

#### Output Unguided 2

![Screenshot Output Unguided 2](output/soal2.png)

Jumlah node adalah tujuh karena duplikasi nilai `6` tidak membuat simpul baru.
Total info dihitung sebagai `1 + 2 + 3 + 4 + 5 + 6 + 7 = 28`. Karena data
dimasukkan dalam urutan yang membuat tree tidak seimbang, lintasan terpanjang
memiliki lima node. Fungsi kedalaman mengembalikan nol saat mencapai pointer
kosong dan menambahkan satu pada setiap langkah menuju child.

### 3. Traversal Preorder dan Postorder

**`soal3/bstree.h`**

```cpp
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
```

**`soal3/bstree.cpp`**

```cpp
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

void printPreorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    cout << root->info << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

void printPostorder(address root)
{
    if (root == Nil)
    {
        return;
    }
    printPostorder(root->left);
    printPostorder(root->right);
    cout << root->info << " ";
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
```

**`soal3/main.cpp`**

```cpp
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
```

#### Output Unguided 3

![Screenshot Output Unguided 3](output/soal3.png)

Preorder mencetak `6` terlebih dahulu, lalu menyelesaikan subtree kiri dan
subtree kanan. Postorder menunda pencetakan setiap root sampai kedua
subtree-nya selesai dikunjungi; karena itu root `6` tampil terakhir. Kedua
urutan tersebut sesuai dengan struktur tree pada ilustrasi soal.

## Kesimpulan

Praktikum Modul 10 menunjukkan hubungan erat antara rekursi dan struktur
tree. BST menggunakan aturan nilai kiri lebih kecil dan nilai kanan lebih
besar untuk mengarahkan penyisipan serta pencarian. Inorder menampilkan data
secara terurut, sementara preorder dan postorder menghasilkan urutan
kunjungan yang berbeda sesuai posisi pencetakan root. Rekursi juga dapat
digunakan untuk menghitung jumlah node, total nilai, dan kedalaman maksimum.
Pengelolaan node dinamis perlu disertai dealokasi agar memori dapat digunakan
kembali.

## Daftar Pustaka

[1] Telkom University. *Modul Praktikum Struktur Data: Modul 10 - Tree
(Bagian Pertama)*. Bandung: Laboratorium Struktur Data, 2025, hlm. 78–89.

[2] M. A. Weiss. *Data Structures and Algorithm Analysis in C++*. 4th ed.
Harlow: Pearson, 2014.

[3] M. T. Goodrich, R. Tamassia, dan D. M. Mount. *Data Structures and
Algorithms in C++*. 2nd ed. Hoboken: Wiley, 2011.

[4] B. Stroustrup. *The C++ Programming Language*. 4th ed. Upper Saddle
River: Addison-Wesley, 2013.
