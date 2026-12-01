
#include <iostream>
using namespace std;

int main()
{
    int node, graph[10][10], dist[10], visit[10] = {0};
    cin >> node;

    for (int i = 1; i <= node; i++)
        for (int j = 1; j <= node; j++)
            cin >> graph[i][j];

    for (int i = 1; i <= node; i++)
        dist[i] = 999;

    int source;
    cin >> source;
    dist[source] = 0;

    for (int k = 1; k <= node; k++)
    {
        int current = 0;

        for (int i = 1; i <= node; i++)
            if (!visit[i] && (current == 0 || dist[i] < dist[current]))
                current = i;

        if (current == 0 || dist[current] == 999)
            break;

        visit[current] = 1;

        for (int i = 1; i <= node; i++)
            if (graph[current][i] > 0 && dist[current] + graph[current][i] < dist[i])
                dist[i] = dist[current] + graph[current][i];
    }

    for (int i = 1; i <= node; i++)
        cout << dist[i] << " ";
}
