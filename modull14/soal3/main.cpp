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
