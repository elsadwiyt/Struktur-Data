#include "multilist.h"
int main() {
    listinduk L;
    CreateList(L);

    address peg1 = alokasi(1);
    address peg2 = alokasi(2);
    address peg3 = alokasi(3);
    insertLast(L, peg1); insertLast(L, peg2); insertLast(L, peg3);

    insertLastAnak(peg1->lanak, alokasiAnak(101));
    insertLastAnak(peg1->lanak, alokasiAnak(102));
    insertLastAnak(peg2->lanak, alokasiAnak(201));
    insertLastAnak(peg3->lanak, alokasiAnak(301));

    cout << "Data Multi Linked List:\n";
    printInfo(L);
    cout << "Jumlah induk: " << nbList(L) << '\n';
    cout << "Jumlah anak pegawai 1: " << nbListAnak(peg1->lanak) << '\n';

    cout << "\nHapus anak 102 dari induk 1:\n";
    delPAnak(peg1->lanak, 102);
    printInfo(L);

    cout << "\nHapus induk 2 beserta seluruh anaknya:\n";
    delP(L, 2);
    printInfo(L);

    delAll(L);
    return 0;
}
