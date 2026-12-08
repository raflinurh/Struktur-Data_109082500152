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