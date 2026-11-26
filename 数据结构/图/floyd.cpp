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
    void floyd(string a,string b)
    {
        int aa=m[a];
        int bb=m[b];
        for(int k=0;k<graph.size();k++)
        {
            for(int i=0;i<graph.size();i++)
            {
                for(int j=0;j<graph.size();j++)
                {
                    graph[i][j]=min(graph[i][k]+graph[k][j],graph[i][j]);
                }
            }
        }
        cout<<graph[aa][bb]<<endl;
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
    dg.floyd("A","D");
}

int main()
{
    test_1();
    return 0;
}