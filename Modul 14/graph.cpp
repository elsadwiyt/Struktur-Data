#include <iostream>
#include <queue>
#include "graph.h"

using namespace std;

void CreateGraph(Graph &G) {
    G.first = NULL;
}
adrNode FindNode(Graph G, char X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

void InsertNode(Graph &G, char X) {
    if (FindNode(G, X) != NULL) {
        return; 
    }

    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->first = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

static void AddEdge(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) {
        return;
    }

    adrEdge cek = N1->first;
    while (cek != NULL) {
        if (cek->Node == N2) {
            return;
        }
        cek = cek->Next;
    }

    adrEdge E = new ElmEdge;
    E->Node = N2;
    E->Next = NULL;

    if (N1->first == NULL) {
        N1->first = E;
    } else {
        adrEdge Q = N1->first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL || N1 == N2) {
        return;
    }
    AddEdge(N1, N2);
    AddEdge(N2, N1);
}

void PrintInfoGraph(const Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << P->info << " : ";
        adrEdge E = P->first;
        while (E != NULL) {
            cout << E->Node->info;
            if (E->Next != NULL) {
                cout << " -> ";
            }
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

static void DFSVisit(adrNode N) {
    if (N == NULL || N->visited == 1) {
        return;
    }

    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->first;
    while (E != NULL) {
        if (E->Node->visited == 0) {
            DFSVisit(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    ResetVisited(G);
    if (N == NULL) {
        cout << "Node awal tidak ditemukan.";
        return;
    }
    DFSVisit(N);
    cout << endl;
    ResetVisited(G);
}

void PrintBFS(Graph G, adrNode N) {
    ResetVisited(G);
    if (N == NULL) {
        cout << "Node awal tidak ditemukan." << endl;
        return;
    }

    queue<adrNode> Q;
    N->visited = 1;
    Q.push(N);

    while (!Q.empty()) {
        adrNode P = Q.front();
        Q.pop();
        cout << P->info << " ";

        adrEdge E = P->first;
        while (E != NULL) {
            adrNode Tetangga = E->Node;
            if (Tetangga->visited == 0) {
                Tetangga->visited = 1;
                Q.push(Tetangga);
            }
            E = E->Next;
        }
    }
    cout << endl;
    ResetVisited(G);
}

void DeleteGraph(Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        adrNode NodeBerikutnya = P->Next;
        adrEdge E = P->first;
        while (E != NULL) {
            adrEdge EdgeBerikutnya = E->Next;
            delete E;
            E = EdgeBerikutnya;
        }
        delete P;
        P = NodeBerikutnya;
    }
    G.first = NULL;
}
