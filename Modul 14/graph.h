#ifndef GRAPH_H
#define GRAPH_H

struct ElmEdge;
struct ElmNode;

typedef ElmNode* adrNode;
typedef ElmEdge* adrEdge;

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct ElmNode {
    char info;
    int visited;
    adrEdge first;
    adrNode Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, char X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(const Graph &G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);
adrNode FindNode(Graph G, char X);
void ResetVisited(Graph G);
void DeleteGraph(Graph &G);

#endif
