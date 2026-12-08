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
