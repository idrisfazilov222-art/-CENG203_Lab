#include "Graph.h"
#include <iostream>
#include <iomanip>
#include <queue>                    // std::queue for Kahn's method (Q6)
using namespace std;

Graph::Graph(int vertices, bool isDirected)
{
    numVertices = vertices;
    numEdges = 0;
    directed = isDirected;
    adjList.resize(vertices);       // one empty list per vertex
}

// ============================ Q1 ============================
bool Graph::addEdge(int source, int destination)
{
    if (source < 0 || source >= numVertices ||
        destination < 0 || destination >= numVertices)
        return false;               // no such vertex
    if (source == destination)
        return false;               // no loops
    if (hasEdge(source, destination))
        return false;               // no double edges

    adjList[source].push_back(destination);
    if (!directed)                  // undirected: store both directions
        adjList[destination].push_back(source);
    numEdges++;                     // but count the edge once
    return true;
}

// ============================ Q2 ============================
int Graph::outDegree(int v) const
{
    if (v < 0 || v >= numVertices)
        return 0;
    return (int)adjList[v].size();  // the length of v's own list
}

int Graph::inDegree(int v) const
{
    if (v < 0 || v >= numVertices)
        return 0;
    int count = 0;
    for (int u = 0; u < numVertices; u++)   // count v in ALL the lists
        for (int w : adjList[u])
            if (w == v)
                count++;
    return count;
}

// ============================ Q3 ============================
vector<vector<int>> Graph::toMatrix() const
{
    vector<vector<int>> m(numVertices, vector<int>(numVertices, 0));
    for (int u = 0; u < numVertices; u++)
        for (int v : adjList[u])
            m[u][v] = 1;            // edge u -> v
    return m;
}

bool Graph::hasEdge(int source, int destination) const
{
    if (source < 0 || source >= numVertices)
        return false;
    for (int w : adjList[source])   // walk source's list
        if (w == destination)
            return true;
    return false;
}

// ============================ Q4 ============================
bool Graph::cycleFromDirected(int v, vector<bool>& visited,
                              vector<bool>& onStack) const
{
    visited[v] = true;              // mark FIRST (no endless recursion)
    onStack[v] = true;              // v is on the current path
    for (int w : adjList[v]) {
        if (onStack[w])
            return true;            // edge back into the path: a cycle
        if (!visited[w] && cycleFromDirected(w, visited, onStack))
            return true;
    }
    onStack[v] = false;             // v is finished
    return false;
}

bool Graph::hasCycle() const
{
    vector<bool> visited(numVertices, false);
    vector<bool> onStack(numVertices, false);
    for (int v = 0; v < numVertices; v++)   // every part of the graph
        if (!visited[v] && cycleFromDirected(v, visited, onStack))
            return true;
    return false;
}

bool Graph::isDAG() const
{
    return directed && !hasCycle();
}

// ============================ Q5 ============================
bool Graph::cycleFromUndirected(int v, int parent,
                                vector<bool>& visited) const
{
    visited[v] = true;
    for (int w : adjList[v]) {
        if (w == parent)
            continue;               // the edge we came along
        if (visited[w])
            return true;            // a second way to w: a cycle
        if (cycleFromUndirected(w, v, visited))
            return true;
    }
    return false;
}

bool Graph::hasCycleUndirected() const
{
    vector<bool> visited(numVertices, false);
    for (int v = 0; v < numVertices; v++)
        if (!visited[v] && cycleFromUndirected(v, -1, visited))
            return true;
    return false;
}

// ============================ Q6 ============================
bool Graph::topologicalSort(vector<int>& order) const
{
    order.clear();
    if (!directed)
        return false;               // only directed graphs have an order

    vector<int> inDeg(numVertices, 0);      // all in-degrees in O(n + m)
    for (int u = 0; u < numVertices; u++)
        for (int v : adjList[u])
            inDeg[v]++;

    queue<int> ready;                       // vertices without an open
    for (int v = 0; v < numVertices; v++)   // prerequisite
        if (inDeg[v] == 0)
            ready.push(v);

    while (!ready.empty()) {
        int u = ready.front();
        ready.pop();
        order.push_back(u);
        for (int v : adjList[u]) {
            inDeg[v]--;
            if (inDeg[v] == 0)
                ready.push(v);
        }
    }
    return (int)order.size() == numVertices; // fewer = a cycle
}

// ============================ Q7 ============================
bool Graph::removeEdge(int source, int destination)
{
    if (!hasEdge(source, destination))
        return false;
    adjList[source].remove(destination);
    if (!directed)
        adjList[destination].remove(source);
    numEdges--;
    return true;
}

// ============================ given ============================
int Graph::vertexCount() const
{
    return numVertices;
}

int Graph::edgeCount() const
{
    return numEdges;
}

bool Graph::isDirected() const
{
    return directed;
}

void Graph::display() const
{
    for (int v = 0; v < numVertices; v++) {
        cout << setw(4) << v << ":";
        for (int w : adjList[v])
            cout << " " << w;
        cout << endl;
    }
}

void Graph::printDegrees() const
{
    cout << "  vertex  out  in  out+in" << endl;
    for (int v = 0; v < numVertices; v++) {
        int out = outDegree(v);
        int in = inDegree(v);
        cout << setw(8) << v << setw(5) << out << setw(4) << in
             << setw(8) << out + in << endl;
    }
}

void Graph::printMatrix() const
{
    vector<vector<int>> m = toMatrix();
    cout << "     ";
    for (int v = 0; v < numVertices; v++)
        cout << setw(3) << v;
    cout << endl;
    for (int u = 0; u < numVertices; u++) {
        cout << setw(4) << u << ":";
        for (int v = 0; v < numVertices; v++) {
            bool inside = u < (int)m.size() && v < (int)m[u].size();
            cout << setw(3) << (inside ? m[u][v] : 0);   // safe size
        }
        cout << endl;
    }
}
