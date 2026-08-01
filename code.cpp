#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <climits>

using namespace std;

int main()
{
    ifstream file("graph.txt");

    if (!file.is_open())
    {
        cout << "Unable to open graph.txt\n";
        return 0;
    }

    // Graph represented as an adjacency list
    unordered_map<int, vector<pair<int, int>>> graph;

    // Stores every node appearing in the graph
    unordered_set<int> nodes;

    int u, v;

    // Read graph from file
    while (true)
    {
        file >> u;

        if (u == -1)
            break;

        file >> v;

        // Assume every edge has weight = 1
        graph[u].push_back({v, 1});

        // Keep track of all nodes
        nodes.insert(u);
        nodes.insert(v);
    }

    file.close();

    int source, destination;

    cout << "Enter Source Node : ";
    cin >> source;

    cout << "Enter Destination Node : ";
    cin >> destination;

    unordered_map<int, int> distance;
    unordered_map<int, int> parent;

    // Initialize every node
    for (int node : nodes)
    {
        distance[node] = INT_MAX;
    }

    distance[source] = 0;

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    pq.push({0, source});

    while (!pq.empty())
    {
        auto current = pq.top();
        pq.pop();

        int currDist = current.first;
        int currNode = current.second;

        // Ignore outdated entries
        if (currDist > distance[currNode])
            continue;

        for (auto neighbour : graph[currNode])
        {
            int nextNode = neighbour.first;
            int weight = neighbour.second;

            if (distance[currNode] + weight < distance[nextNode])
            {
                distance[nextNode] = distance[currNode] + weight;
                parent[nextNode] = currNode;

                pq.push({distance[nextNode], nextNode});
            }
        }
    }

    if (distance[destination] == INT_MAX)
    {
        cout << "\nNo Path Exists\n";
        return 0;
    }

    cout << "\nShortest Distance : " << distance[destination] << endl;

    vector<int> path;

    int current = destination;

    while (current != source)
    {
        path.push_back(current);
        current = parent[current];
    }

    path.push_back(source);

    reverse(path.begin(), path.end());

    cout << "Shortest Path : ";

    for (int i = 0; i < path.size(); i++)
    {
        cout << path[i];

        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << endl;

    return 0;
}
