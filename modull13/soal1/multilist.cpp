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
