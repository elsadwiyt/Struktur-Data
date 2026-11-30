#include "multilist.h"

bool ListEmpty(listinduk L) { return L.first == Nil; }
bool ListEmptyAnak(listanak L) { return L.first == Nil; }
void CreateList(listinduk &L) { L.first = Nil; L.last = Nil; }
void CreateListAnak(listanak &L) { L.first = Nil; L.last = Nil; }

address alokasi(infotypeinduk X) {
    address P = new elemen_list_induk;
    if (P != Nil) { P->info = X; CreateListAnak(P->lanak); P->next = Nil; P->prev = Nil; }
    return P;
}
address_anak alokasiAnak(infotypeanak X) {
    address_anak P = new elemen_list_anak;
    if (P != Nil) { P->info = X; P->next = Nil; P->prev = Nil; }
    return P;
}
void dealokasi(address &P) { if (P != Nil) { delete P; P = Nil; } }
void dealokasiAnak(address_anak &P) { if (P != Nil) { delete P; P = Nil; } }

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil && P->info != X) P = P->next;
    return P;
}
address_anak findElm(listanak L, infotypeanak X) {
    address_anak P = L.first;
    while (P != Nil && P->info != X) P = P->next;
    return P;
}
bool fFindElm(listinduk L, address P) {
    for (address Q = L.first; Q != Nil; Q = Q->next) if (Q == P) return true;
    return false;
}
bool fFindElmanak(listanak L, address_anak P) {
    for (address_anak Q = L.first; Q != Nil; Q = Q->next) if (Q == P) return true;
    return false;
}
address findBefore(listinduk L, address P) {
    if (P == Nil || P == L.first) return Nil;
    address Q = L.first;
    while (Q != Nil && Q->next != P) Q = Q->next;
    return Q;
}
address_anak findBeforeAnak(listanak L, address_anak P) {
    if (P == Nil || P == L.first) return Nil;
    address_anak Q = L.first;
    while (Q != Nil && Q->next != P) Q = Q->next;
    return Q;
}

void insertFirst(listinduk &L, address P) {
    if (P == Nil) return;
    P->prev = Nil; P->next = L.first;
    if (L.first != Nil) L.first->prev = P; else L.last = P;
    L.first = P;
}
void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || !fFindElm(L, Prec)) return;
    P->prev = Prec; P->next = Prec->next;
    if (Prec->next != Nil) Prec->next->prev = P; else L.last = P;
    Prec->next = P;
}
void insertLast(listinduk &L, address P) {
    if (P == Nil) return;
    if (ListEmpty(L)) insertFirst(L, P);
    else { P->prev = L.last; P->next = Nil; L.last->next = P; L.last = P; }
}
void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    P->prev = Nil; P->next = L.first;
    if (L.first != Nil) L.first->prev = P; else L.last = P;
    L.first = P;
}
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P == Nil || !fFindElmanak(L, Prec)) return;
    P->prev = Prec; P->next = Prec->next;
    if (Prec->next != Nil) Prec->next->prev = P; else L.last = P;
    Prec->next = P;
}
void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) return;
    if (ListEmptyAnak(L)) insertFirstAnak(L, P);
    else { P->prev = L.last; P->next = Nil; L.last->next = P; L.last = P; }
}

void delFirst(listinduk &L, address &P) {
    if (ListEmpty(L)) { P = Nil; return; }
    P = L.first; L.first = P->next;
    if (L.first != Nil) L.first->prev = Nil; else L.last = Nil;
    P->next = Nil; P->prev = Nil;
}
void delLast(listinduk &L, address &P) {
    if (ListEmpty(L)) { P = Nil; return; }
    P = L.last; L.last = P->prev;
    if (L.last != Nil) L.last->next = Nil; else L.first = Nil;
    P->next = Nil; P->prev = Nil;
}
void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;
    if (!fFindElm(L, Prec) || Prec->next == Nil) return;
    P = Prec->next; Prec->next = P->next;
    if (P->next != Nil) P->next->prev = Prec; else L.last = Prec;
    P->next = Nil; P->prev = Nil;
}
void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) return;
    if (P == L.first) delFirst(L, P);
    else if (P == L.last) delLast(L, P);
    else { address Prec = P->prev; delAfter(L, P, Prec); }
    while (!ListEmptyAnak(P->lanak)) { address_anak A; delFirstAnak(P->lanak, A); dealokasiAnak(A); }
    dealokasi(P);
}
void delFirstAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) { P = Nil; return; }
    P = L.first; L.first = P->next;
    if (L.first != Nil) L.first->prev = Nil; else L.last = Nil;
    P->next = Nil; P->prev = Nil;
}
void delLastAnak(listanak &L, address_anak &P) {
    if (ListEmptyAnak(L)) { P = Nil; return; }
    P = L.last; L.last = P->prev;
    if (L.last != Nil) L.last->next = Nil; else L.first = Nil;
    P->next = Nil; P->prev = Nil;
}
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    P = Nil;
    if (!fFindElmanak(L, Prec) || Prec->next == Nil) return;
    P = Prec->next; Prec->next = P->next;
    if (P->next != Nil) P->next->prev = Prec; else L.last = Prec;
    P->next = Nil; P->prev = Nil;
}
void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P == Nil) return;
    if (P == L.first) delFirstAnak(L, P);
    else if (P == L.last) delLastAnak(L, P);
    else delAfterAnak(L, P, P->prev);
    dealokasiAnak(P);
}
void printInfoAnak(listanak L) {
    address_anak P = L.first;
    if (P == Nil) { cout << "    (belum ada anak)\n"; return; }
    while (P != Nil) { cout << "    - " << P->info << '\n'; P = P->next; }
}
void printInfo(listinduk L) {
    address P = L.first;
    if (P == Nil) { cout << "List induk kosong.\n"; return; }
    while (P != Nil) { cout << "Induk: " << P->info << '\n'; printInfoAnak(P->lanak); P = P->next; }
}
int nbList(listinduk L) { int n = 0; for (address P=L.first; P!=Nil; P=P->next) ++n; return n; }
int nbListAnak(listanak L) { int n = 0; for (address_anak P=L.first; P!=Nil; P=P->next) ++n; return n; }
void delAll(listinduk &L) {
    while (!ListEmpty(L)) {
        address P; delFirst(L, P);
        while (!ListEmptyAnak(P->lanak)) { address_anak A; delFirstAnak(P->lanak, A); dealokasiAnak(A); }
        dealokasi(P);
    }
}
