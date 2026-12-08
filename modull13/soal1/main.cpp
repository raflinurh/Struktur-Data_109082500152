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
