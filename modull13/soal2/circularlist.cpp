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
