
#include <iostream>
using namespace std;

int main()
{
    int node, edge, from[20], to[20], cost[20], dist[10];
    cin >> node >> edge;

    for (int i = 0; i < edge; i++)
        cin >> from[i] >> to[i] >> cost[i];

    for (int i = 1; i <= node; i++)
        dist[i] = 999;

    int source;
    cin >> source;
    dist[source] = 0;

    for (int k = 1; k < node; k++)
    {
        for (int i = 0; i < edge; i++)
        {
            if (dist[from[i]] != 999 && dist[from[i]] + cost[i] < dist[to[i]])
                dist[to[i]] = dist[from[i]] + cost[i];
        }
    }

    for (int i = 0; i < edge; i++)
        if (dist[from[i]] != 999 && dist[from[i]] + cost[i] < dist[to[i]])
        {
            cout << "Negative Cycle";
            return 0;
        }

    for (int i = 1; i <= node; i++)
        cout << dist[i] << " ";
}
