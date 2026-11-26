#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <list>
#include <map>
#include <queue>

using namespace std;

const int INF = 999999;

class DirectedGraph
{
private:
    vector<vector<int>> graph;
    map<string, int> m;

public:
    void init_matrix_and_map(vector<vector<int>> g, map<string, int> map)
    {
        graph = g;
        m = map;
    }
    void show()
    {
        for (auto v : graph)
        {
            for (auto val : v)
            {
                cout << val << "\t";
            }
            cout << endl;
        }
    }
    void show_path(vector<int> path, int start, int end)
    {
        if (end == start)
        {
            cout << start << ' ';
            return;
        }
        show_path(path, start, path[end]);
        cout << end << ' ';
    }
    void dijkstra(string start1, string end1)
    {
        int start = m[start1];
        int end = m[end1];
        vector<int> path(graph.size(), -1);
        vector<int> min_dis(graph.size(), INF);
        vector<bool> check_s(graph.size(), false);
        check_s[start] = true;
        for (int i = 0; i < graph[start].size(); i++)
        {
            min_dis[i] = graph[start][i];
            if (i != start && graph[start][i] != INF)
            {
                path[i] = start;
            }
        }
        for (int i = 0; i < graph.size() - 1; i++)
        {
            int k = INF;
            int kk = 0;
            for (int j = 0; j < min_dis.size(); j++)
            {
                if (check_s[j] != true && min_dis[j] < k)
                {
                    k = min_dis[j];
                    kk = j;
                }
            }
            if (k == INF)
            {
                break;
            }
            check_s[kk] = true;
            for (int l = 0; l < graph.size(); l++)
            {
                if (check_s[l] != true)
                {
                    int t = min_dis[kk] + graph[kk][l];
                    if (t < min_dis[l])
                    {
                        path[l] = kk;
                    }
                    min_dis[l] = min(min_dis[l], t);
                }
            }
        }
        if (min_dis[end] != INF)
        {
            cout << min_dis[end] << endl;
            show_path(path, start, end);
        }
        else
        {
            cout << "no path" << endl;
        }
    }
    void dijkstra_optimize(string start1, string end1)
    {
        int start = m[start1];
        int end = m[end1];

        vector<int> min_dis(graph.size(), INF);
        vector<bool> check_s(graph.size(), false);

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> p;

        check_s[start] = true;
        for (int i = 0; i < graph[start].size(); i++)
        {
            min_dis[i] = graph[start][i];
            if (i != start && min_dis[i] != INF)
            {
                p.emplace(min_dis[i], i);
            }
        }

        while (!p.empty())
        {

            pair<int, int> t = p.top();
            int k = t.first;
            int kk = t.second;
            p.pop();

            if (check_s[kk] == true)
            {
                continue;
            }

            if (k == INF)
            {
                break;
            }

            check_s[kk] = true;
            for (int l = 0; l < graph.size(); l++)
            {
                if (check_s[l] != true)
                {
                    int t = min_dis[kk] + graph[kk][l];
                    if (t < min_dis[l])
                    {
                        min_dis[l] = t;
                        p.emplace(t, l);
                    }
                }
            }
        }

        if (min_dis[end] != INF)
        {
            cout << min_dis[end] << endl;
        }
        else
        {
            cout << "no path" << endl;
        }
    }
};

void test_1()
{
    DirectedGraph dg;
    vector<vector<int>> graph = {
        {0, 6, 3, INF, INF, INF},
        {6, 0, 2, 5, INF, INF},
        {3, 2, 0, 3, 4, INF},
        {INF, 5, 3, 0, 2, 3},
        {INF, INF, 4, 2, 0, 5},
        {INF, INF, INF, 3, 5, 0}};
    map<string, int> vertex_map = {
        {"A", 0},
        {"B", 1},
        {"C", 2},
        {"D", 3},
        {"E", 4},
        {"F", 5}};

    dg.init_matrix_and_map(graph, vertex_map);
    dg.show();
    // dg.dijkstra("A", "D");
    dg.dijkstra_optimize("A", "D");
}

int main()
{
    test_1();
    return 0;
}