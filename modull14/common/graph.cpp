#include "graph.h"

#include <iostream>
#include <queue>

namespace
{
bool containsNode(Graph G, adrNode target)
{
    for (adrNode node = G.First; node != nullptr; node = node->Next)
    {
        if (node == target)
        {
            return true;
        }
    }
    return false;
}

void appendEdge(adrNode from, adrNode to)
{
    adrEdge edge = AllocateEdge(to);
    if (from->firstEdge == nullptr)
    {
        from->firstEdge = edge;
        return;
    }
    adrEdge last = from->firstEdge;
    while (last->Next != nullptr)
    {
        last = last->Next;
    }
    last->Next = edge;
}

void resetVisited(Graph G)
{
    for (adrNode node = G.First; node != nullptr; node = node->Next)
    {
        node->visited = 0;
    }
}

void visitDepthFirst(adrNode node)
{
    node->visited = 1;
    std::cout << node->info << ' ';
    for (adrEdge edge = node->firstEdge; edge != nullptr; edge = edge->Next)
    {
        if (edge->Node->visited == 0)
        {
            visitDepthFirst(edge->Node);
        }
    }
}
}

adrNode AllocateNode(infoGraph X)
{
    adrNode node = new ElmNode;
    node->info = X;
    node->visited = 0;
    node->firstEdge = nullptr;
    node->Next = nullptr;
    return node;
}

adrEdge AllocateEdge(adrNode N)
{
    adrEdge edge = new ElmEdge;
    edge->Node = N;
    edge->Next = nullptr;
    return edge;
}

void CreateGraph(Graph &G)
{
    G.First = nullptr;
}

void InsertNode(Graph &G, infoGraph X)
{
    if (FindNode(G, X) != nullptr)
    {
        return;
    }
    adrNode node = AllocateNode(X);
    if (G.First == nullptr)
    {
        G.First = node;
        return;
    }
    adrNode last = G.First;
    while (last->Next != nullptr)
    {
        last = last->Next;
    }
    last->Next = node;
}

void ConnectNode(adrNode N1, adrNode N2)
{
    if (N1 == nullptr || N2 == nullptr || N1 == N2 ||
        FindEdge(N1, N2) != nullptr || FindEdge(N2, N1) != nullptr)
    {
        return;
    }
    appendEdge(N1, N2);
    appendEdge(N2, N1);
}

void DisconnectNode(adrNode N1, adrNode N2)
{
    if (N1 == nullptr || N2 == nullptr)
    {
        return;
    }
    adrNode nodes[] = {N1, N2};
    adrNode targets[] = {N2, N1};
    for (int i = 0; i < 2; ++i)
    {
        adrEdge *link = &nodes[i]->firstEdge;
        while (*link != nullptr)
        {
            if ((*link)->Node == targets[i])
            {
                adrEdge removed = *link;
                *link = removed->Next;
                delete removed;
                break;
            }
            link = &(*link)->Next;
        }
    }
}

adrNode FindNode(Graph G, infoGraph X)
{
    for (adrNode node = G.First; node != nullptr; node = node->Next)
    {
        if (node->info == X)
        {
            return node;
        }
    }
    return nullptr;
}

adrEdge FindEdge(adrNode N, adrNode NFind)
{
    if (N == nullptr || NFind == nullptr)
    {
        return nullptr;
    }
    for (adrEdge edge = N->firstEdge; edge != nullptr; edge = edge->Next)
    {
        if (edge->Node == NFind)
        {
            return edge;
        }
    }
    return nullptr;
}

void PrintInfoGraph(Graph G)
{
    for (adrNode node = G.First; node != nullptr; node = node->Next)
    {
        std::cout << "Node " << node->info << " terhubung ke: ";
        for (adrEdge edge = node->firstEdge; edge != nullptr; edge = edge->Next)
        {
            std::cout << edge->Node->info << ' ';
        }
        std::cout << '\n';
    }
}

void PrintDFS(Graph G, adrNode N)
{
    resetVisited(G);
    if (!containsNode(G, N))
    {
        std::cout << "DFS: node awal tidak ditemukan.\n";
        return;
    }
    std::cout << "DFS: ";
    visitDepthFirst(N);
    std::cout << '\n';
}

void PrintBFS(Graph G, adrNode N)
{
    resetVisited(G);
    if (!containsNode(G, N))
    {
        std::cout << "BFS: node awal tidak ditemukan.\n";
        return;
    }
    std::queue<adrNode> nodes;
    N->visited = 1;
    nodes.push(N);
    std::cout << "BFS: ";
    while (!nodes.empty())
    {
        adrNode current = nodes.front();
        nodes.pop();
        std::cout << current->info << ' ';
        for (adrEdge edge = current->firstEdge; edge != nullptr; edge = edge->Next)
        {
            if (edge->Node->visited == 0)
            {
                edge->Node->visited = 1;
                nodes.push(edge->Node);
            }
        }
    }
    std::cout << '\n';
}

void DestroyGraph(Graph &G)
{
    adrNode node = G.First;
    while (node != nullptr)
    {
        adrNode nextNode = node->Next;
        adrEdge edge = node->firstEdge;
        while (edge != nullptr)
        {
            adrEdge nextEdge = edge->Next;
            delete edge;
            edge = nextEdge;
        }
        delete node;
        node = nextNode;
    }
    G.First = nullptr;
}
