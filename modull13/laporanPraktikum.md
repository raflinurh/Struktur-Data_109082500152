<div align="center">

# **Laporan Praktikum Modul 13 - Multi Linked List**

Rafli Nurhidayat - 109082500152

</div>

## Dasar Teori

### A. Linked List

Linked list merupakan struktur data linear yang menyimpan elemen dalam node-node
yang terhubung menggunakan pointer. Setiap node memuat informasi dan satu atau
lebih tautan ke node lain. Berbeda dari array, node linked list tidak harus
berada pada lokasi memori yang berurutan. Node dapat dialokasikan saat
diperlukan dan dilepaskan ketika sudah tidak digunakan [1].

Pada doubly linked list, setiap node memiliki pointer `next` dan `prev`.
Pointer `next` mengarah ke node berikutnya, sedangkan `prev` mengarah ke node
sebelumnya. List biasanya menyimpan pointer `first` dan `last` agar operasi
pada kedua ujung dapat dilakukan tanpa menelusuri seluruh node. Pada keadaan
kosong, keduanya bernilai null. Pada satu node, `first` dan `last` menunjuk
node yang sama.

### B. Multi Linked List

Multi Linked List (MLL) menghubungkan lebih dari satu list melalui hubungan
induk-anak. Setiap node induk dapat menyimpan list anak tersendiri. Contohnya,
sebuah kategori makanan sebagai parent memiliki beberapa data menu sebagai
child. MLL memudahkan pengelompokan data bertingkat karena setiap child
terhubung ke parent yang tepat, sementara parent dan child masing-masing dapat
ditelusuri sebagai list [1].

Ketika menambah child, program harus mengetahui list anak milik parent yang
dituju. Pencarian child pada seluruh struktur dilakukan dengan menelusuri
parent satu per satu, lalu menelusuri list anaknya. Penghapusan parent juga
perlu mempertimbangkan kepemilikan child agar node anak tidak tertinggal tanpa
parent dan memorinya dapat dibebaskan.

### C. Circular Singly Linked List

Circular singly linked list adalah list satu arah yang node terakhirnya
menunjuk kembali ke node pertama. Dengan demikian, tidak ada pointer akhir
yang bernilai null selama list tidak kosong. List pada latihan menyimpan
pointer `First`; node terakhir dapat ditemukan dengan menelusuri `next`
sampai tautannya kembali ke `First` [1].

Kondisi kosong direpresentasikan dengan `First == nullptr`. Jika hanya ada
satu node, pointer `next` node tersebut menunjuk dirinya sendiri. Pada
penelusuran, loop harus berhenti ketika pointer kembali ke `First`, bukan
ketika menemukan null. Aturan ini mencegah traversal berulang tanpa akhir.

### D. Operasi dan Pengelolaan Memori

Operasi insert menghubungkan node baru ke list dengan memperbarui pointer
tetangganya. Operasi delete melepaskan node dari rantai dan memperbaiki
hubungan node yang tersisa. Operasi pencarian menelusuri node dan
membandingkan kunci, sedangkan traversal menampilkan setiap node tepat satu
kali.

Alokasi node dilakukan menggunakan `new` dan memori dikembalikan menggunakan
`delete`. Untuk list yang saling memiliki hubungan, penghapusan harus
memperhatikan seluruh node yang menjadi tanggung jawab struktur. Sebagai
contoh, menghapus parent beserta seluruh child-nya perlu membebaskan setiap
node child sebelum menghapus node parent. Sebagian besar operasi insert,
delete, dan pencarian pada linked list memerlukan waktu `O(n)` pada kasus
umum karena node harus ditelusuri; insert di awal dengan pointer `First`
tersedia dapat dilakukan dalam `O(1)` [2].

## Guided

### Implementasi Multi Linked List Menu Restoran

**File: [mll.h](./guided/mll.h)**

```cpp
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct kategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    kategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

bool isEmptyInduk(listInduk Linduk);
bool isEmptyAnak(listAnak Lanak);
void createListInduk(listInduk &Linduk);
void createListAnak(listAnak &Lanak);

NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

void insertFirstParent(listInduk &Linduk, NodeParent nodebaruParent);
void insertLastParent(listInduk &Linduk, NodeParent nodebaruParent);
void insertAfterParent(listInduk &Linduk, NodeParent nodebaruParent, NodeParent nodeInduk);
void deleteFirstParent(listInduk &Linduk);
void deleteLastParent(listInduk &Linduk);
void deleteAfterParent(listInduk &Linduk, NodeParent nodePrev);
void findParentByID(listInduk &Linduk, string IDcari);
void updateDataParentByID(listInduk &Linduk, string IDcari, string newNamaKategori);

void insertFirstChild(listAnak &Lanak, NodeChild nodebaruChild);
void insertLastChild(listAnak &Lanak, NodeChild nodebaruChild);
void insertAfterChild(listAnak &Lanak, NodeChild nodebaruChild, NodeChild nodeprevChild);
void deleteFirstChild(listAnak &Lanak);
void deleteLastChild(listAnak &Lanak);
void deleteAfterChild(listAnak &Lanak, NodeChild nodeprev);
void findChildByID(listInduk &Linduk, string IDcari);
void updateDataChildByID(listInduk &Linduk, string IDcari, string newNamaMakanan, float newHarga);

void printStrukturMLL(listInduk &Linduk);
void printListInduk(listInduk &Linduk);
void printListAnak(listInduk &Linduk, NodeParent nodeInduk);

void hapusListInduk(listInduk &Linduk);
void hapusListAnak(listAnak &Lanak);

#endif
```

**File: [mll.cpp](./guided/mll.cpp)**

```cpp
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

**File: [main.cpp](./guided/main.cpp)**

```cpp
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    hapusListInduk(L);
    return 0;
}
```

### Pembahasan Guided

Program Guided mengelola kategori sebagai parent dan menu sebagai child.
Setiap parent mempunyai list anak yang terpisah. Program menampilkan tiga
kategori beserta daftar menunya, lalu mencari parent berdasarkan ID kategori
dan child berdasarkan ID makanan. Pembaruan data terlihat pada nama kategori
dan menu, termasuk harga menu yang diperbarui. Penghapusan child dan parent
juga tercermin pada tampilan akhir; ketika parent terakhir dihapus, list anak
miliknya ikut dibersihkan.

Pemeriksaan kompilasi terhadap sumber `week13` tidak menemukan error, dan
program dapat dijalankan hingga selesai. File Guided di folder laporan
merupakan salinan dari kode pada `week13`.

## Unguided

### 1. Implementasi ADT Multi Linked List

**File: [multilist.h](./soal1/multilist.h)**

```cpp
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak
{
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak
{
    address_anak first;
    address_anak last;
};

struct elemen_list_induk
{
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk
{
    address first;
    address last;
};

bool ListEmpty(listinduk L);
bool ListEmptyAnak(listanak L);
void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk info);
address_anak alokasiAnak(infotypeanak info);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk info);
address_anak findElm(listanak L, infotypeanak info);
bool fFindElm(listinduk L, address P);
bool fFindElmanak(listanak L, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak L, infotypeanak info, address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk info);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak info);

void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak L);
int nbListAnak(listanak L);
void delAll(listinduk &L);

#endif
```

**File: [multilist.cpp](./soal1/multilist.cpp)**

```cpp
#include "multilist.h"

#include <iostream>

namespace
{
bool containsParent(listinduk L, address P)
{
    for (address current = L.first; current != nullptr; current = current->next)
    {
        if (current == P)
        {
            return true;
        }
    }
    return false;
}

bool containsChild(listanak L, address_anak P)
{
    for (address_anak current = L.first; current != nullptr; current = current->next)
    {
        if (current == P)
        {
            return true;
        }
    }
    return false;
}

void deleteChildren(listanak &L)
{
    address_anak current = L.first;
    while (current != nullptr)
    {
        address_anak next = current->next;
        dealokasiAnak(current);
        current = next;
    }
    CreateListAnak(L);
}
}

bool ListEmpty(listinduk L)
{
    return L.first == nullptr;
}

bool ListEmptyAnak(listanak L)
{
    return L.first == nullptr;
}

void CreateList(listinduk &L)
{
    L.first = nullptr;
    L.last = nullptr;
}

void CreateListAnak(listanak &L)
{
    L.first = nullptr;
    L.last = nullptr;
}

address alokasi(infotypeinduk info)
{
    address P = new elemen_list_induk;
    P->info = info;
    P->next = nullptr;
    P->prev = nullptr;
    CreateListAnak(P->lanak);
    return P;
}

address_anak alokasiAnak(infotypeanak info)
{
    address_anak P = new elemen_list_anak;
    P->info = info;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void dealokasi(address P)
{
    delete P;
}

void dealokasiAnak(address_anak P)
{
    delete P;
}

address findElm(listinduk L, infotypeinduk info)
{
    for (address P = L.first; P != nullptr; P = P->next)
    {
        if (P->info == info)
        {
            return P;
        }
    }
    return nullptr;
}

address_anak findElm(listanak L, infotypeanak info)
{
    for (address_anak P = L.first; P != nullptr; P = P->next)
    {
        if (P->info == info)
        {
            return P;
        }
    }
    return nullptr;
}

bool fFindElm(listinduk L, address P)
{
    return P != nullptr && containsParent(L, P);
}

bool fFindElmanak(listanak L, address_anak P)
{
    return P != nullptr && containsChild(L, P);
}

address findBefore(listinduk L, address P)
{
    if (!containsParent(L, P) || P == L.first)
    {
        return nullptr;
    }
    return P->prev;
}

address_anak findBeforeAnak(listanak L, infotypeanak info, address_anak P)
{
    if (!containsChild(L, P) || P == L.first || P->info != info)
    {
        return nullptr;
    }
    return P->prev;
}

void insertFirst(listinduk &L, address P)
{
    if (P == nullptr || containsParent(L, P))
    {
        return;
    }
    P->prev = nullptr;
    P->next = L.first;
    if (L.first != nullptr)
    {
        L.first->prev = P;
    }
    else
    {
        L.last = P;
    }
    L.first = P;
}

void insertAfter(listinduk &L, address P, address Prec)
{
    if (P == nullptr || containsParent(L, P) || !containsParent(L, Prec))
    {
        return;
    }
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next != nullptr)
    {
        Prec->next->prev = P;
    }
    else
    {
        L.last = P;
    }
    Prec->next = P;
}

void insertLast(listinduk &L, address P)
{
    if (P == nullptr || containsParent(L, P))
    {
        return;
    }
    P->next = nullptr;
    P->prev = L.last;
    if (L.last != nullptr)
    {
        L.last->next = P;
    }
    else
    {
        L.first = P;
    }
    L.last = P;
}

void insertFirstAnak(listanak &L, address_anak P)
{
    if (P == nullptr || containsChild(L, P))
    {
        return;
    }
    P->prev = nullptr;
    P->next = L.first;
    if (L.first != nullptr)
    {
        L.first->prev = P;
    }
    else
    {
        L.last = P;
    }
    L.first = P;
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec)
{
    if (P == nullptr || containsChild(L, P) || !containsChild(L, Prec))
    {
        return;
    }
    P->prev = Prec;
    P->next = Prec->next;
    if (Prec->next != nullptr)
    {
        Prec->next->prev = P;
    }
    else
    {
        L.last = P;
    }
    Prec->next = P;
}

void insertLastAnak(listanak &L, address_anak P)
{
    if (P == nullptr || containsChild(L, P))
    {
        return;
    }
    P->next = nullptr;
    P->prev = L.last;
    if (L.last != nullptr)
    {
        L.last->next = P;
    }
    else
    {
        L.first = P;
    }
    L.last = P;
}

void delFirst(listinduk &L, address &P)
{
    P = nullptr;
    if (L.first == nullptr)
    {
        return;
    }
    P = L.first;
    L.first = P->next;
    if (L.first != nullptr)
    {
        L.first->prev = nullptr;
    }
    else
    {
        L.last = nullptr;
    }
    P->next = nullptr;
    P->prev = nullptr;
}

void delLast(listinduk &L, address &P)
{
    P = nullptr;
    if (L.last == nullptr)
    {
        return;
    }
    P = L.last;
    L.last = P->prev;
    if (L.last != nullptr)
    {
        L.last->next = nullptr;
    }
    else
    {
        L.first = nullptr;
    }
    P->next = nullptr;
    P->prev = nullptr;
}

void delAfter(listinduk &L, address &P, address Prec)
{
    P = nullptr;
    if (!containsParent(L, Prec) || Prec->next == nullptr)
    {
        return;
    }
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != nullptr)
    {
        P->next->prev = Prec;
    }
    else
    {
        L.last = Prec;
    }
    P->next = nullptr;
    P->prev = nullptr;
}

void delP(listinduk &L, infotypeinduk info)
{
    address P = findElm(L, info);
    if (P == nullptr)
    {
        return;
    }
    if (P->prev != nullptr)
    {
        P->prev->next = P->next;
    }
    else
    {
        L.first = P->next;
    }
    if (P->next != nullptr)
    {
        P->next->prev = P->prev;
    }
    else
    {
        L.last = P->prev;
    }
    deleteChildren(P->lanak);
    dealokasi(P);
}

void delFirstAnak(listanak &L, address_anak &P)
{
    P = nullptr;
    if (L.first == nullptr)
    {
        return;
    }
    P = L.first;
    L.first = P->next;
    if (L.first != nullptr)
    {
        L.first->prev = nullptr;
    }
    else
    {
        L.last = nullptr;
    }
    P->next = nullptr;
    P->prev = nullptr;
}

void delLastAnak(listanak &L, address_anak &P)
{
    P = nullptr;
    if (L.last == nullptr)
    {
        return;
    }
    P = L.last;
    L.last = P->prev;
    if (L.last != nullptr)
    {
        L.last->next = nullptr;
    }
    else
    {
        L.first = nullptr;
    }
    P->next = nullptr;
    P->prev = nullptr;
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec)
{
    P = nullptr;
    if (!containsChild(L, Prec) || Prec->next == nullptr)
    {
        return;
    }
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != nullptr)
    {
        P->next->prev = Prec;
    }
    else
    {
        L.last = Prec;
    }
    P->next = nullptr;
    P->prev = nullptr;
}

void delPAnak(listanak &L, infotypeanak info)
{
    address_anak P = findElm(L, info);
    if (P == nullptr)
    {
        return;
    }
    if (P->prev != nullptr)
    {
        P->prev->next = P->next;
    }
    else
    {
        L.first = P->next;
    }
    if (P->next != nullptr)
    {
        P->next->prev = P->prev;
    }
    else
    {
        L.last = P->prev;
    }
    dealokasiAnak(P);
}

void printInfo(listinduk L)
{
    for (address P = L.first; P != nullptr; P = P->next)
    {
        std::cout << "Parent " << P->info << ": ";
        printInfoAnak(P->lanak);
    }
}

int nbList(listinduk L)
{
    int count = 0;
    for (address P = L.first; P != nullptr; P = P->next)
    {
        ++count;
    }
    return count;
}

void printInfoAnak(listanak L)
{
    for (address_anak P = L.first; P != nullptr; P = P->next)
    {
        std::cout << P->info << ' ';
    }
    std::cout << '\n';
}

int nbListAnak(listanak L)
{
    int count = 0;
    for (address_anak P = L.first; P != nullptr; P = P->next)
    {
        ++count;
    }
    return count;
}

void delAll(listinduk &L)
{
    address P = nullptr;
    while (L.first != nullptr)
    {
        delFirst(L, P);
        deleteChildren(P->lanak);
        dealokasi(P);
    }
}
```

**File: [main.cpp](./soal1/main.cpp)**

```cpp
#include "multilist.h"

#include <iostream>

int main()
{
    listinduk daftar;
    CreateList(daftar);
    std::cout << "1. Membuat list induk dan menguji kondisi kosong\n";
    std::cout << "List induk kosong: " << (ListEmpty(daftar) ? "ya" : "tidak") << "\n\n";

    address induk10 = alokasi(10);
    address induk20 = alokasi(20);
    address induk30 = alokasi(30);
    address induk40 = alokasi(40);
    address induk50 = alokasi(50);

    insertFirst(daftar, induk10);
    insertAfter(daftar, induk20, induk10);
    insertLast(daftar, induk30);
    insertAfter(daftar, induk40, induk30);
    insertLast(daftar, induk50);
    std::cout << "List anak induk 10 masih kosong: "
              << (ListEmptyAnak(induk10->lanak) ? "ya" : "tidak") << '\n';

    std::cout << "2. Hasil insert first, after, dan last pada list induk\n";
    printInfo(daftar);
    std::cout << "Jumlah induk: " << nbList(daftar) << "\n\n";

    address indukDicari = findElm(daftar, 20);
    address indukSebelumnya = findBefore(daftar, indukDicari);
    std::cout << "3. Pencarian induk dan elemen sebelumnya\n";
    std::cout << "Induk 20 ditemukan: " << (fFindElm(daftar, indukDicari) ? "ya" : "tidak") << '\n';
    std::cout << "Induk sebelum 20: " << (indukSebelumnya != nullptr ? indukSebelumnya->info : -1) << '\n';
    std::cout << "Induk 99 ditemukan: " << (findElm(daftar, 99) != nullptr ? "ya" : "tidak") << "\n\n";

    insertFirstAnak(induk10->lanak, alokasiAnak(101));
    address_anak anak101 = findElm(induk10->lanak, 101);
    insertAfterAnak(induk10->lanak, alokasiAnak(102), anak101);
    insertLastAnak(induk10->lanak, alokasiAnak(103));

    insertFirstAnak(induk20->lanak, alokasiAnak(201));
    address_anak anak201 = findElm(induk20->lanak, 201);
    insertAfterAnak(induk20->lanak, alokasiAnak(202), anak201);
    insertLastAnak(induk20->lanak, alokasiAnak(203));

    std::cout << "4. Hasil insert dan pencarian elemen anak\n";
    printInfo(daftar);
    address_anak anakDicari = findElm(induk10->lanak, 102);
    address_anak anakSebelumnya = findBeforeAnak(induk10->lanak, 102, anakDicari);
    std::cout << "Anak 102 ditemukan: "
              << (fFindElmanak(induk10->lanak, anakDicari) ? "ya" : "tidak") << '\n';
    std::cout << "Anak 999 ditemukan: "
              << (findElm(induk10->lanak, 999) != nullptr ? "ya" : "tidak") << '\n';
    std::cout << "Anak sebelum 102: "
              << (anakSebelumnya != nullptr ? anakSebelumnya->info : -1) << '\n';
    std::cout << "Jumlah anak pada induk 10: " << nbListAnak(induk10->lanak) << '\n';
    std::cout << "Jumlah anak pada induk 20: " << nbListAnak(induk20->lanak) << "\n\n";

    address_anak anakDihapus = nullptr;
    delAfterAnak(induk10->lanak, anakDihapus, anak101);
    dealokasiAnak(anakDihapus);
    delFirstAnak(induk10->lanak, anakDihapus);
    dealokasiAnak(anakDihapus);
    delLastAnak(induk10->lanak, anakDihapus);
    dealokasiAnak(anakDihapus);
    delPAnak(induk20->lanak, 202);

    std::cout << "5. Setelah menguji delete after, first, last, dan berdasarkan nilai pada list anak\n";
    printInfo(daftar);
    std::cout << "Jumlah anak pada induk 10: " << nbListAnak(induk10->lanak) << '\n';
    std::cout << "Jumlah anak pada induk 20: " << nbListAnak(induk20->lanak) << "\n\n";

    delP(daftar, 20);
    std::cout << "6. Setelah menghapus induk 20 beserta semua anaknya\n";
    printInfo(daftar);
    std::cout << "Jumlah induk: " << nbList(daftar) << "\n\n";

    address indukDihapus = nullptr;
    delFirst(daftar, indukDihapus);
    dealokasi(indukDihapus);
    delAfter(daftar, indukDihapus, findElm(daftar, 30));
    dealokasi(indukDihapus);
    delLast(daftar, indukDihapus);
    dealokasi(indukDihapus);

    std::cout << "7. Setelah menguji delete first, after, dan last pada list induk\n";
    printInfo(daftar);
    delFirst(daftar, indukDihapus);
    dealokasi(indukDihapus);
    std::cout << "List induk kosong: " << (ListEmpty(daftar) ? "ya" : "tidak") << "\n\n";

    address induk60 = alokasi(60);
    insertFirst(daftar, induk60);
    insertFirstAnak(induk60->lanak, alokasiAnak(601));
    std::cout << "8. List sebelum delAll\n";
    printInfo(daftar);
    delAll(daftar);
    std::cout << "Setelah delAll, list induk kosong: "
              << (ListEmpty(daftar) ? "ya" : "tidak") << '\n';
    return 0;
}
```

### Output Unguided 1

![Screenshot Output Unguided 1](output/soal1.png)

### Pembahasan Unguided 1

ADT MLL menyimpan node parent dan node child sebagai dua doubly linked list.
Operasi penambahan dan penghapusan memperbarui pointer `first`, `last`,
`next`, serta `prev`, termasuk untuk kondisi list kosong atau hanya memiliki
satu elemen. Fungsi `findElm` dan `fFindElm` menyediakan pencarian berdasarkan
nilai maupun alamat, sedangkan `findBefore` mengembalikan node pendahulu jika
node target bukan elemen pertama.

Program menguji penyisipan di awal, di akhir, dan setelah node tertentu pada
kedua list. Pencarian induk dan anak, pemeriksaan alamat, pencarian elemen
sebelumnya, serta perhitungan jumlah elemen juga ditampilkan. Skenario
penghapusan mencakup node pertama, terakhir, setelah node tertentu, dan
berdasarkan nilai untuk parent maupun child. `delP` memperlihatkan bahwa
penghapusan parent sekaligus membersihkan anak-anaknya, sedangkan `delAll`
mengosongkan keseluruhan list. Node yang dikeluarkan oleh fungsi delete
didealokasi oleh pemanggil.

### 2. Implementasi ADT Circular Linked List Mahasiswa

**File: [circularlist.h](./soal2/circularlist.h)**

```cpp
#ifndef CIRCULARLIST_H
#define CIRCULARLIST_H

#include <string>

struct infotype
{
    std::string nama;
    std::string nim;
    char jenis_kelamin;
    float ipk;
};

typedef struct ElmList *address;

struct ElmList
{
    infotype info;
    address next;
};

struct List
{
    address First;
};

void CreateList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif
```

**File: [circularlist.cpp](./soal2/circularlist.cpp)**

```cpp
#include "circularlist.h"

#include <iostream>

namespace
{
address lastElement(List L)
{
    if (L.First == nullptr)
    {
        return nullptr;
    }
    address P = L.First;
    while (P->next != L.First)
    {
        P = P->next;
    }
    return P;
}

bool contains(List L, address target)
{
    if (L.First == nullptr || target == nullptr)
    {
        return false;
    }
    address P = L.First;
    do
    {
        if (P == target)
        {
            return true;
        }
        P = P->next;
    } while (P != L.First);
    return false;
}
}

void CreateList(List &L)
{
    L.First = nullptr;
}

address alokasi(infotype x)
{
    address P = new ElmList;
    P->info = x;
    P->next = nullptr;
    return P;
}

void dealokasi(address &P)
{
    delete P;
    P = nullptr;
}

void insertFirst(List &L, address P)
{
    if (P == nullptr || contains(L, P))
    {
        return;
    }
    if (L.First == nullptr)
    {
        P->next = P;
        L.First = P;
        return;
    }
    address last = lastElement(L);
    P->next = L.First;
    last->next = P;
    L.First = P;
}

void insertAfter(List &L, address Prec, address P)
{
    if (P == nullptr || !contains(L, Prec) || contains(L, P))
    {
        return;
    }
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P)
{
    if (P == nullptr || contains(L, P))
    {
        return;
    }
    if (L.First == nullptr)
    {
        P->next = P;
        L.First = P;
        return;
    }
    address last = lastElement(L);
    P->next = L.First;
    last->next = P;
}

void deleteFirst(List &L, address &P)
{
    P = nullptr;
    if (L.First == nullptr)
    {
        return;
    }
    P = L.First;
    if (P->next == P)
    {
        L.First = nullptr;
    }
    else
    {
        address last = lastElement(L);
        L.First = P->next;
        last->next = L.First;
    }
    P->next = nullptr;
}

void deleteAfter(List &L, address Prec, address &P)
{
    P = nullptr;
    if (!contains(L, Prec))
    {
        return;
    }
    P = Prec->next;
    if (P == Prec)
    {
        L.First = nullptr;
    }
    else
    {
        Prec->next = P->next;
        if (P == L.First)
        {
            L.First = P->next;
        }
    }
    P->next = nullptr;
}

void deleteLast(List &L, address &P)
{
    P = nullptr;
    if (L.First == nullptr)
    {
        return;
    }
    address last = lastElement(L);
    if (last == L.First)
    {
        P = last;
        L.First = nullptr;
        P->next = nullptr;
        return;
    }
    address previous = L.First;
    while (previous->next != last)
    {
        previous = previous->next;
    }
    previous->next = L.First;
    P = last;
    P->next = nullptr;
}

address findElm(List L, infotype x)
{
    if (L.First == nullptr)
    {
        return nullptr;
    }
    address P = L.First;
    do
    {
        if (P->info.nim == x.nim)
        {
            return P;
        }
        P = P->next;
    } while (P != L.First);
    return nullptr;
}

void printInfo(List L)
{
    if (L.First == nullptr)
    {
        std::cout << "List mahasiswa kosong.\n";
        return;
    }
    address P = L.First;
    do
    {
        std::cout << "Nama: " << P->info.nama
                  << ", NIM: " << P->info.nim
                  << ", Jenis kelamin: " << P->info.jenis_kelamin
                  << ", IPK: " << P->info.ipk << '\n';
        P = P->next;
    } while (P != L.First);
}
```

**File: [main.cpp](./soal2/main.cpp)**

```cpp
#include "circularlist.h"

#include <iostream>

address createData(const std::string &nama, const std::string &nim,
                   char jenis_kelamin, float ipk)
{
    infotype data;
    data.nama = nama;
    data.nim = nim;
    data.jenis_kelamin = jenis_kelamin;
    data.ipk = ipk;
    return alokasi(data);
}

int main()
{
    List L;
    CreateList(L);

    insertFirst(L, createData("Danu", "04", 'l', 4.0f));
    insertLast(L, createData("Fahmi", "06", 'l', 3.45f));
    insertFirst(L, createData("Bobi", "02", 'l', 3.71f));
    insertFirst(L, createData("Ali", "01", 'l', 3.3f));
    insertLast(L, createData("Gita", "07", 'p', 3.75f));

    infotype key = {};
    key.nim = "07";
    address position = findElm(L, key);
    if (position != nullptr)
    {
        insertAfter(L, position, createData("Cindi", "03", 'p', 3.5f));
    }

    key.nim = "02";
    position = findElm(L, key);
    if (position != nullptr)
    {
        insertAfter(L, position, createData("Hilmi", "08", 'p', 3.3f));
    }

    key.nim = "04";
    position = findElm(L, key);
    if (position != nullptr)
    {
        insertAfter(L, position, createData("Eli", "05", 'p', 3.4f));
    }

    std::cout << "Daftar mahasiswa setelah penyisipan:\n";
    printInfo(L);

    key.nim = "05";
    std::cout << "Pencarian NIM 05: "
              << (findElm(L, key) != nullptr ? "ditemukan" : "tidak ditemukan")
              << '\n';
    key.nim = "99";
    std::cout << "Pencarian NIM 99: "
              << (findElm(L, key) != nullptr ? "ditemukan" : "tidak ditemukan")
              << '\n';

    address removed = nullptr;
    deleteFirst(L, removed);
    std::cout << "Setelah menghapus elemen pertama:\n";
    printInfo(L);
    dealokasi(removed);

    while (L.First != nullptr)
    {
        deleteFirst(L, removed);
        dealokasi(removed);
    }
    std::cout << "List setelah semua elemen dihapus:\n";
    printInfo(L);
    return 0;
}
```

### Output Unguided 2

![Screenshot Output Unguided 2](output/soal2.png)

### Pembahasan Unguided 2

Circular list mahasiswa mempertahankan invariant bahwa node terakhir selalu
menunjuk kembali ke `First`. `insertFirst` memperbarui tautan node terakhir
sebelum mengubah `First`, sedangkan `insertLast` menyisipkan node sebelum
kembali ke awal. Fungsi `insertAfter` menyisipkan setelah node yang benar-benar
berada pada list. Operasi delete mengembalikan node yang sudah dilepas agar
memori dapat dibebaskan secara eksplisit.

Output menunjukkan bahwa urutan mahasiswa sesuai urutan operasi insert,
pencarian NIM 05 berhasil, dan pencarian NIM yang tidak tersedia menghasilkan
status tidak ditemukan. Program kemudian menghapus node awal dan membebaskan
seluruh node hingga list kosong. Pengujian tambahan mencakup kondisi kosong,
satu elemen, penghapusan elemen awal melalui node terakhir, serta penutupan
kembali rantai circular setelah operasi delete.

Pada PDF, bagian struktur data mendefinisikan `ElmList` dengan satu pointer
`next` dan `List` dengan `First`, tetapi uraian implementasi menyebut Doubly
Linked List. Implementasi ini mengikuti deklarasi struktur tersebut dan
operasi circular singly linked list yang diminta.

## Kesimpulan

Praktikum Modul 13 memperkenalkan struktur Multi Linked List yang
mengorganisasikan data dalam relasi parent-child serta circular singly linked
list yang menautkan kembali node terakhir ke node pertama. Implementasi
menunjukkan pentingnya menjaga invariant pointer pada operasi insert dan
delete, memeriksa keberadaan node sebelum mengubah list, serta mengelola
dealokasi seluruh node yang dimiliki. Program Guided dan kedua latihan
berhasil dikompilasi dan dijalankan; pengujian tambahan pada kondisi tepi
menunjukkan bahwa struktur tetap valid setelah operasi penghapusan.

## Daftar Pustaka

[1] Telkom University. *Modul Praktikum Struktur Data: Modul 13 - Multi
Linked List*. Bandung: Laboratorium Struktur Data, hlm. 96–101.

[2] M. A. Weiss. *Data Structures and Algorithm Analysis in C++*. 4th ed.
Harlow: Pearson, 2014.
