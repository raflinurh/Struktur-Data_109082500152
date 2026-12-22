<div align="center">

# **Laporan Praktikum Modul 14 - Graph**

Rafli Nurhidayat - 109082500152

</div>

## Dasar Teori

### A. Pengertian dan Komponen Graph

Graph adalah struktur data yang terdiri atas himpunan vertex (simpul) dan edge
(sisi) yang menghubungkan pasangan simpul. Graph sering ditulis sebagai
`G = (V, E)`, dengan `V` menyatakan himpunan vertex dan `E` himpunan edge.
Graph dapat memodelkan jaringan jalan, hubungan pertemanan, jalur komunikasi,
dan ketergantungan antartugas [1].

Simpul yang dihubungkan langsung oleh sebuah edge disebut bertetangga.
Lintasan (path) adalah urutan simpul yang setiap pasangan berurutannya
dihubungkan oleh edge. Derajat suatu simpul pada graph tidak berarah adalah
banyaknya edge yang bersisian dengannya. Graph dapat memiliki beberapa
komponen terhubung; simpul dalam komponen yang berbeda tidak dapat dicapai
dari satu sama lain melalui lintasan.

### B. Graph Berarah dan Tidak Berarah

Pada graph berarah (directed graph), setiap edge memiliki arah. Edge dari
`A` ke `B` tidak berarti terdapat edge dari `B` ke `A`. Pada graph tidak
berarah (undirected graph), hubungan antara dua simpul bersifat dua arah:
jika `A` terhubung dengan `B`, maka `B` juga bertetangga dengan `A`.
Implementasi graph tidak berarah harus menjaga hubungan tersebut pada kedua
daftar ketetanggaan.

Graph juga dapat berbobot atau tidak berbobot. Graph berbobot menyimpan nilai
seperti jarak atau biaya pada setiap edge. Latihan Modul 14 menggunakan
informasi simpul bertipe karakter dan edge tanpa bobot [1].

### C. Representasi Adjacency List dengan Pointer

Adjacency list menyimpan satu node untuk setiap vertex. Setiap node memiliki
informasi vertex serta pointer ke daftar edge yang berisi simpul-simpul
tetangganya. Node vertex juga terhubung ke node vertex selanjutnya, sedangkan
setiap node edge menyimpan pointer menuju node vertex tujuan dan pointer
menuju edge selanjutnya. Representasi bertaut ini dapat tumbuh dinamis tanpa
menyediakan matriks berukuran tetap.

Pada graph sederhana tak berarah dengan `V` vertex dan `E` edge, adjacency
list menggunakan ruang `O(V + E)` karena setiap hubungan dicatat pada daftar
tetangga. Setiap edge tak berarah tercatat dua kali, satu kali pada daftar
masing-masing endpoint. Menambahkan edge ke awal daftar dapat dilakukan dalam
`O(1)` setelah kedua node ditemukan; mencari node atau edge memerlukan
penelusuran daftar [1][2].

### D. Breadth First Search (BFS)

BFS menelusuri graph berdasarkan jarak dari simpul awal: simpul awal
dikunjungi lebih dahulu, kemudian tetangga langsungnya, lalu simpul pada
lapisan berikutnya. Algoritma menggunakan queue FIFO. Penanda `visited`
mencegah simpul yang sama dimasukkan berulang kali dan memungkinkan
penelusuran berhenti dengan benar ketika graph memiliki siklus.

BFS dapat menemukan jarak minimum dalam jumlah edge pada graph tidak berbobot.
Dengan adjacency list, waktu penelusurannya `O(V + E)` untuk simpul-simpul yang
dapat dicapai dari titik awal [2].

### E. Depth First Search (DFS)

DFS menelusuri satu cabang sedalam mungkin sebelum kembali untuk melanjutkan
cabang lain. DFS dapat menggunakan rekursi (call stack) atau struktur stack
eksplisit. Sama seperti BFS, setiap simpul ditandai `visited` agar siklus tidak
menyebabkan traversal tak berujung. Urutan DFS dapat berbeda bergantung pada
urutan tetangga di adjacency list dan cara traversal diterapkan.

Dengan adjacency list, DFS memerlukan waktu `O(V + E)` pada komponen yang
dapat dicapai dari simpul awal. DFS berguna untuk memeriksa keterhubungan,
mencari komponen, serta berbagai masalah graph lainnya [2].

## Guided

### Implementasi Graph dan Traversal

**File: [graph.h](./guided/graph.h)**

```cpp
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void PrintInfoGraph(Graph G);

void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);
#endif
```

**File: [graph.cpp](./guided/graph.cpp)**

```cpp
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

void CreateGraph(Graph &G)
{
    G.First = NULL;
}

adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if(node1 != NULL && node2 != NULL)
    {
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge;
        node1->firstEdge = Edge1;

        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout<< "Node tidak ditemukan!" << endl;
    }
}

void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while(edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

void DisconnectNode(adrNode Node1, adrNode Node2)
{
    if (Node1 != NULL && Node2 != NULL)
    {
        adrEdge edgeBantu = Node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != Node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                Node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

void DeleteNode(Graph &G, infoGraph X)
{
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    adrNode nodeLainnya = G.First;
    while(nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus);
        nodeLainnya = nodeLainnya->Next;
    }

    adrEdge edgeBantu = nodeHapus->firstEdge;
    while(edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    if(G.First == nodeHapus)
    {
        G.First = nodeHapus->Next;
    }
    else
    {
        adrNode nodeBantu = G.First;
        while(nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    delete nodeHapus;
}

void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if(StartNode == NULL)
        return;
    
    queue<adrNode> Qyu;

    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while(!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info<< " - ";

        adrEdge edgeBantu = nodeBantu->firstEdge;
        while(edgeBantu != NULL)
        {
            if(edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout<< endl;
}

void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if(StartNode == NULL)
        return;

    stack<adrNode>Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while(!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if(nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```

**File: [main.cpp](./guided/main.cpp)**

```cpp
#include "graph.h"
#include <iostream>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    ConnectNode (G, 'A', 'B');
    ConnectNode (G, 'A', 'D');
    ConnectNode (G, 'B', 'C');
    ConnectNode (G, 'D', 'C');
    ConnectNode (G, 'B', 'E');
    ConnectNode (G, 'C', 'E');
    ConnectNode (G, 'C', 'F');
    ConnectNode (G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout <<"=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if(FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" <<endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```

### Output Guided

```text
=== REPRESENTASI ADJACENCY LIST ===
Node A terhubung ke: D B 
Node B terhubung ke: E C A 
Node C terhubung ke: F E D B 
Node D terhubung ke: C A 
Node E terhubung ke: F C B 
Node F terhubung ke: E C 

=== HASIL TRAVERSAL ===
BFS Traversal: A - D - B - C - E - F - 
DFS Traversal: A - B - C - D - E - F - 

=== HAPUS NODE E ===
Node E berhasil terhapus

=== REPRESENTASI ADJACENCY LIST ===
Node A terhubung ke: D B 
Node B terhubung ke: C A 
Node C terhubung ke: F D B 
Node D terhubung ke: C A 
Node F terhubung ke: C 

=== HASIL TRAVERSAL ===
BFS Traversal: A - D - B - C - F - 
DFS Traversal: A - B - C - D - F -
```

### Pembahasan Guided

Program Guided membentuk graph tidak berarah dari enam vertex `A` sampai
`F`, menampilkan adjacency list, lalu menjalankan BFS dan DFS mulai dari
`A`. Setelah itu node `E` dihapus. Output kedua memperlihatkan bahwa node
tersebut hilang dan edge yang menuju kepadanya ikut terhapus dari daftar
tetangga lainnya. Traversal setelah penghapusan hanya mengunjungi vertex yang
masih dapat dicapai dari `A`.

Pada kode asli `week14`, Guided gagal dikompilasi karena fungsi `PrintBFS`
mendeklarasikan parameter sebagai `StarttInfo`, tetapi menggunakan nama
`StartInfo` di dalam fungsi. Salinan pada folder laporan memperbaiki typo
parameter tersebut; kode sumber asli di `week14` tidak diubah.

## Unguided

### 1. ADT Graph Tidak Berarah

**File: [graph.h](./common/graph.h)**

```cpp
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void DisconnectNode(adrNode N1, adrNode N2);
adrNode FindNode(Graph G, infoGraph X);
adrEdge FindEdge(adrNode N, adrNode NFind);
void PrintInfoGraph(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);
void DestroyGraph(Graph &G);

#endif
```

**File: [graph.cpp](./common/graph.cpp)**

```cpp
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
```

**File: [main.cpp](./soal1/main.cpp)**

```cpp
#include "graph.h"

#include <iostream>

int main()
{
    Graph graph;
    CreateGraph(graph);

    for (char label = 'A'; label <= 'H'; ++label)
    {
        InsertNode(graph, label);
    }

    ConnectNode(FindNode(graph, 'A'), FindNode(graph, 'B'));
    ConnectNode(FindNode(graph, 'A'), FindNode(graph, 'C'));
    ConnectNode(FindNode(graph, 'B'), FindNode(graph, 'D'));
    ConnectNode(FindNode(graph, 'B'), FindNode(graph, 'E'));
    ConnectNode(FindNode(graph, 'C'), FindNode(graph, 'F'));
    ConnectNode(FindNode(graph, 'C'), FindNode(graph, 'G'));
    ConnectNode(FindNode(graph, 'D'), FindNode(graph, 'H'));
    ConnectNode(FindNode(graph, 'E'), FindNode(graph, 'H'));
    ConnectNode(FindNode(graph, 'F'), FindNode(graph, 'H'));
    ConnectNode(FindNode(graph, 'G'), FindNode(graph, 'H'));

    std::cout << "Representasi adjacency list graph tidak berarah:\n";
    PrintInfoGraph(graph);
    std::cout << "Node Z ditemukan: "
              << (FindNode(graph, 'Z') != nullptr ? "ya" : "tidak") << '\n';

    DestroyGraph(graph);
    return 0;
}
```

#### Output Unguided 1

![Screenshot Output Unguided 1](output/soal1.png)

#### Pembahasan Unguided 1

ADT menyimpan vertex sebagai linked list dan menyimpan tetangga setiap vertex
sebagai linked list edge. `ConnectNode` menambahkan edge pada kedua endpoint,
sehingga koneksi selalu simetris sebagaimana syarat graph tidak berarah.
`PrintInfoGraph` menampilkan adjacency list, dan `FindNode` digunakan untuk
mencari vertex berdasarkan label. Contoh mengimplementasikan graph pada
ilustrasi latihan serta menunjukkan hasil pencarian label yang tidak ada.

Latihan meminta operasi `CreateGraph`, `InsertNode`, `ConnectNode`, dan
`PrintInfoGraph`. Fungsi `FindNode` serta `DestroyGraph` turut disediakan
sebagai dukungan pencarian dan pembersihan memori. Tipe `adrEdge` pada soal
tertulis sebagai pointer ke `ElmNode`, tetapi struktur `ElmEdge` dan field
`firstEdge` menunjukkan bahwa tipe yang konsisten adalah pointer ke
`ElmEdge`; implementasi mengikuti struktur tersebut.

### 2. Penelusuran Depth First Search

**File: [graph.h](./common/graph.h)**

```cpp
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void DisconnectNode(adrNode N1, adrNode N2);
adrNode FindNode(Graph G, infoGraph X);
adrEdge FindEdge(adrNode N, adrNode NFind);
void PrintInfoGraph(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);
void DestroyGraph(Graph &G);

#endif
```

**File: [graph.cpp](./common/graph.cpp)**

```cpp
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
```

**File: [main.cpp](./soal2/main.cpp)**

```cpp
#include "graph.h"

#include <iostream>

int main()
{
    Graph graph;
    CreateGraph(graph);

    for (char label = 'A'; label <= 'H'; ++label)
    {
        InsertNode(graph, label);
    }

    ConnectNode(FindNode(graph, 'A'), FindNode(graph, 'B'));
    ConnectNode(FindNode(graph, 'A'), FindNode(graph, 'C'));
    ConnectNode(FindNode(graph, 'B'), FindNode(graph, 'D'));
    ConnectNode(FindNode(graph, 'B'), FindNode(graph, 'E'));
    ConnectNode(FindNode(graph, 'C'), FindNode(graph, 'F'));
    ConnectNode(FindNode(graph, 'C'), FindNode(graph, 'G'));
    ConnectNode(FindNode(graph, 'D'), FindNode(graph, 'H'));
    ConnectNode(FindNode(graph, 'E'), FindNode(graph, 'H'));
    ConnectNode(FindNode(graph, 'F'), FindNode(graph, 'H'));
    ConnectNode(FindNode(graph, 'G'), FindNode(graph, 'H'));

    std::cout << "Penelusuran Depth First Search dari A:\n";
    PrintDFS(graph, FindNode(graph, 'A'));

    DestroyGraph(graph);
    return 0;
}
```

#### Output Unguided 2

![Screenshot Output Unguided 2](output/soal2.png)

#### Pembahasan Unguided 2

Program membangun graph `A` sampai `H` sesuai ilustrasi dan memanggil `PrintDFS`
dengan `A` sebagai simpul awal. Hasilnya adalah `A B D H E F C G`, sama
dengan urutan DFS yang dicontohkan dalam modul. Fungsi traversal menggunakan
rekursi serta menandai setiap node sebelum menelusuri tetangganya, sehingga
siklus pada graph tidak membuat node dikunjungi berulang kali.

### 3. Penelusuran Breadth First Search

**File: [graph.h](./common/graph.h)**

```cpp
#ifndef GRAPH_H_INCLUDED
#define GRAPH_H_INCLUDED

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void DisconnectNode(adrNode N1, adrNode N2);
adrNode FindNode(Graph G, infoGraph X);
adrEdge FindEdge(adrNode N, adrNode NFind);
void PrintInfoGraph(Graph G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);
void DestroyGraph(Graph &G);

#endif
```

**File: [graph.cpp](./common/graph.cpp)**

```cpp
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
```

**File: [main.cpp](./soal3/main.cpp)**

```cpp
#include "graph.h"

#include <iostream>

int main()
{
    Graph graph;
    CreateGraph(graph);

    for (char label = 'A'; label <= 'H'; ++label)
    {
        InsertNode(graph, label);
    }

    ConnectNode(FindNode(graph, 'A'), FindNode(graph, 'B'));
    ConnectNode(FindNode(graph, 'A'), FindNode(graph, 'C'));
    ConnectNode(FindNode(graph, 'B'), FindNode(graph, 'D'));
    ConnectNode(FindNode(graph, 'B'), FindNode(graph, 'E'));
    ConnectNode(FindNode(graph, 'C'), FindNode(graph, 'F'));
    ConnectNode(FindNode(graph, 'C'), FindNode(graph, 'G'));
    ConnectNode(FindNode(graph, 'D'), FindNode(graph, 'H'));
    ConnectNode(FindNode(graph, 'E'), FindNode(graph, 'H'));
    ConnectNode(FindNode(graph, 'F'), FindNode(graph, 'H'));
    ConnectNode(FindNode(graph, 'G'), FindNode(graph, 'H'));

    std::cout << "Penelusuran Breadth First Search dari A:\n";
    PrintBFS(graph, FindNode(graph, 'A'));

    DestroyGraph(graph);
    return 0;
}
```

#### Output Unguided 3

![Screenshot Output Unguided 3](output/soal3.png)

#### Pembahasan Unguided 3

Program menggunakan graph yang sama dengan latihan DFS. `PrintBFS`
memasukkan simpul awal ke queue, kemudian mengunjungi tetangganya berdasarkan
urutan adjacency list. Hasil `A B C D E F G H` sesuai urutan BFS pada modul:
level simpul ditelusuri dari yang paling dekat dengan `A` menuju level
berikutnya. Penanda `visited` diatur ketika node dimasukkan ke queue agar satu
node tidak dimasukkan berkali-kali melalui edge yang berbeda.

Nomor 3 pada bagian Latihan menyebut DFS dalam kalimat instruksi, tetapi
signature yang diberikan adalah `PrintBFS(Graph G, adrNode N)` dan bagian
teori mencantumkan contoh urutan BFS. Karena itu, latihan ketiga
diimplementasikan sebagai BFS sesuai nama prosedur dan konteks tersebut.

## Kesimpulan

Praktikum Modul 14 menunjukkan cara merepresentasikan graph tidak berarah
menggunakan adjacency list berbasis pointer. Setiap koneksi harus tercatat
pada kedua simpul yang dihubungkan. BFS dan DFS mengunjungi simpul dengan
strategi berbeda—berdasarkan lapisan menggunakan queue atau menelusuri cabang
sedalam mungkin—dan keduanya memerlukan penanda `visited` untuk menangani
siklus. Guided dan tiga program latihan berhasil dikompilasi dan dijalankan;
urutan traversal latihan sesuai contoh dalam modul.

## Daftar Pustaka

[1] Telkom University. *Modul Praktikum Struktur Data: Modul 14 - Graph*.
Bandung: Laboratorium Struktur Data, hlm. 102–111.

[2] T. H. Cormen, C. E. Leiserson, R. L. Rivest, dan C. Stein.
*Introduction to Algorithms*. 3rd ed. Cambridge, MA: MIT Press, 2009.
