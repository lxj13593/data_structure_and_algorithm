#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <map>
#include "../树/并查集.cpp"
#include <queue>
#include <functional>

using namespace std;

const int INF = 999999;

struct Edge
{
    int start;
    int end;
    int weight;
};

struct Compare
{
    bool operator()(const Edge &a, const Edge &b) const
    {
        return a.weight > b.weight;
    }
};

class Graph
{
private:
    vector<vector<int>> graph;
    map<string, int> vertex;
    map<int, string> index_vertex;
    vector<Edge> edges;

public:
    void init_matrix_and_map(vector<vector<int>> g, map<string, int> v, map<int, string> v1, vector<Edge> edges_)
    {
        graph = g;
        vertex = v;
        index_vertex = v1;
        edges = edges_;
    }

    void prime(string s)
    {
        vector<int> min_dis(graph.size(), 0);
        vector<bool> check(graph.size(), false);
        vector<pair<int, int>> result;
        vector<int> path(graph.size(), -1);

        int l = vertex[s];

        for (int i = 0; i < min_dis.size(); i++)
        {
            min_dis[i] = graph[i][l];
            if (i != l && min_dis[i] != INF)
            {
                path[i] = l;
            }
        }
        check[l] = true;

        for (int i = 0; i < graph.size() - 1; i++)
        {
            int min = INF;
            int min_pos = 0;
            for (int j = 0; j < graph.size(); j++)
            {
                if (check[j] != true && min_dis[j] < min)
                {
                    min = min_dis[j];
                    min_pos = j;
                }
            }
            check[min_pos] = true;
            result.emplace_back(path[min_pos], min_pos);
            for (int j = 0; j < graph.size(); j++)
            {
                if (check[j] != true)
                {
                    if (graph[j][min_pos] < min_dis[j])
                    {
                        min_dis[j] = graph[j][min_pos];
                        path[j] = min_pos;
                    }
                }
            }
        }
        for (auto val : result)
        {
            cout << index_vertex[val.first] << index_vertex[val.second] << " " << graph[val.first][val.second] << endl;
        }
    }

    void kruskal()
    {
        // 初始化并查集
        DisjointSet ds1;
        vector<int> data;
        for (int i = 0; i < graph.size(); i++)
        {
            data.push_back(i);
        }
        vector<int> rank(graph.size(), 1);
        ds1.init_set(data, rank);

        // 初始化小根堆
        priority_queue<Edge, vector<Edge>, Compare> p;
        for (auto val : edges)
        {
            p.push(val);
        }

        // 结果数组
        vector<Edge> result;

        // 判断是否选择该边
        while (!p.empty())
        {
            Edge e = p.top();
            p.pop();
            if (ds1.find(e.start) != ds1.find(e.end))
            {
                result.push_back(e);
                ds1.merge(e.start, e.end);
            }
        }

        // 打印结果
        for (auto val : result)
        {
            cout << index_vertex[val.start] << " " << index_vertex[val.end] << " " << val.weight << endl;
        }
    }
};

void test_prime()
{
    vector<vector<int>> graph = {
        {0, 1, 3, INF, INF, INF},
        {1, 0, 2, 6, INF, INF},
        {3, 2, 0, 5, 7, INF},
        {INF, 6, 5, 0, 4, 8},
        {INF, INF, 7, 4, 0, 9},
        {INF, INF, INF, 8, 9, 0}};

    map<string, int> vertex_map = {
        {"A", 0},
        {"B", 1},
        {"C", 2},
        {"D", 3},
        {"E", 4},
        {"F", 5}};
    map<int, string> vertex_map1 = {
        {0, "A"},
        {1, "B"},
        {2, "C"},
        {3, "D"},
        {4, "E"},
        {5, "F"}};

    vector<Edge> edges = {
        {0, 1, 1}, // AB
        {0, 2, 3}, // AC
        {1, 2, 2}, // BC
        {1, 3, 6}, // BD
        {2, 3, 5}, // CD
        {2, 4, 7}, // CE
        {3, 4, 4}, // DE
        {3, 5, 8}, // DF
        {4, 5, 9}  // EF
    };
    Graph g;
    g.init_matrix_and_map(graph, vertex_map, vertex_map1, edges);
    g.prime("A");
    g.kruskal();
}

int main()
{
    test_prime();
    return 0;
}