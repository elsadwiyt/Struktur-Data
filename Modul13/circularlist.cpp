#include "circularlist.h"

void createList(List &L) { L.First = Nil; }
address alokasi(infotype x) {
    address P = new ElmList;
    if (P != Nil) { P->info = x; P->next = Nil; }
    return P;
}
void dealokasi(address &P) { if (P != Nil) { delete P; P = Nil; } }
void insertFirst(List &L, address P) {
    if (P == Nil) return;
    if (L.First == Nil) { L.First = P; P->next = P; }
    else {
        address Last = L.First;
        while (Last->next != L.First) Last = Last->next;
        P->next = L.First; Last->next = P; L.First = P;
    }
}
void insertAfter(List &L, address Prec, address P) {
    if (L.First == Nil || Prec == Nil || P == Nil) return;
    address Q = L.First;
    bool found = false;
    do { if (Q == Prec) { found = true; break; } Q = Q->next; } while (Q != L.First);
    if (!found) return;
    P->next = Prec->next; Prec->next = P;
}
void insertLast(List &L, address P) {
    if (P == Nil) return;
    if (L.First == Nil) { L.First = P; P->next = P; }
    else {
        address Last = L.First;
        while (Last->next != L.First) Last = Last->next;
        Last->next = P; P->next = L.First;
    }
}
void deleteFirst(List &L, address &P) {
    P = Nil;
    if (L.First == Nil) return;
    P = L.First;
    if (P->next == P) L.First = Nil;
    else {
        address Last = L.First;
        while (Last->next != L.First) Last = Last->next;
        L.First = P->next; Last->next = L.First;
    }
    P->next = Nil;
}
void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;
    if (L.First == Nil || Prec == Nil) return;
    address Q = L.First;
    bool found = false;
    do { if (Q == Prec) { found = true; break; } Q = Q->next; } while (Q != L.First);
    if (!found) return;
    P = Prec->next;
    if (P == Prec) L.First = Nil;
    else { Prec->next = P->next; if (P == L.First) L.First = P->next; }
    P->next = Nil;
}
void deleteLast(List &L, address &P) {
    P = Nil;
    if (L.First == Nil) return;
    if (L.First->next == L.First) { P = L.First; L.First = Nil; P->next = Nil; return; }
    address Prec = L.First;
    while (Prec->next->next != L.First) Prec = Prec->next;
    P = Prec->next; Prec->next = L.First; P->next = Nil;
}
address findElm(List L, infotype x) {
    if (L.First == Nil) return Nil;
    address P = L.First;
    do { if (P->info.nim == x.nim) return P; P = P->next; } while (P != L.First);
    return Nil;
}
void printInfo(List L) {
    if (L.First == Nil) { cout << "List kosong.\n"; return; }
    address P = L.First;
    do {
        cout << "Nama : " << P->info.nama << '\n';
        cout << "NIM  : " << P->info.nim << '\n';
        cout << "JK   : " << P->info.jenis_kelamin << '\n';
        cout << "IPK  : " << P->info.ipk << "\n\n";
        P = P->next;
    } while (P != L.First);
}
address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    infotype x;
    x.nama = nama; x.nim = nim; x.jenis_kelamin = jenis_kelamin; x.ipk = ipk;
    return alokasi(x);
}
