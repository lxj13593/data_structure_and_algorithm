#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <list>
#include <map>
#include <queue>

using namespace std;

class DirectedGraph
{
private:
    struct vertex
    {
        vertex(int data) : data(data) {}
        int data;
        list<int> list;
    };
    vector<vertex> adj_list;

    void dfs_1(int i, vector<int> &v)
    {
        for (auto val : adj_list[i].list)
        {
            if (v[val] != 1)
            {
                cout << val << " ";
                v[val] = 1;
                dfs_1(val - 1, v);
            }
        }
    }

    void bfs_1(int i,vector<int> &v)
    {
        queue<int> q;
        q.push(i);
        v[i] = 1;
        while (!q.empty())
        {
            int t=q.front();
            cout<<t<<" ";
            q.pop();
            for (auto val : adj_list[t - 1].list)
            {
                if (v[val] != 1)
                {
                    q.push(val);
                    v[val] = 1;
                }
            }
        }
    }

public:
    void make_adj_list(map<int, vector<int>> graph)
    {
        for (const auto &val : graph)
        {
            vertex v_node(val.first);
            v_node.list.assign(val.second.begin(), val.second.end());
            adj_list.push_back(v_node);
        }
    }

    void show_adj_list()
    {
        for (const auto &val : adj_list)
        {
            cout << "[" << val.data << "]";
            for (int v : val.list)
            {
                cout << "->" << v;
            }
            cout << endl;
        }
    }

    void dfs(int i)
    {
        vector<int> v(10, 0);

        cout << i << ' ';
        v[i] = 1;

        dfs_1(i - 1, v);

        for (auto val : adj_list)
        {
            int data = val.data;
            if (v[data] != 1)
            {
                cout << data << " ";
                v[data] = 1;
                dfs_1(data - 1, v);
            }
        }

        cout << endl;
    }

    void bfs(int i)
    {
        vector<int> v(10, 0);
        bfs_1(i,v);
        for(auto val:adj_list)
        {
            int data=val.data;
            if(v[data]!=1)
            {
                bfs_1(data,v);
            }
        }
        cout<<endl;
    }

    void shorted_path_no_weight(int i,int j)
    {
        vector<int> v(10, 0);
        vector<int> path(10,0);
        queue<int> q;
        q.push(i);
        v[i] = 1;
        while (!q.empty())
        {
            int t=q.front();
            if(t==j)
            {
                break;
            }
            q.pop();
            for (auto val : adj_list[t - 1].list)
            {
                if (v[val] != 1)
                {
                    q.push(val);
                    v[val] = 1;
                    path[val]=t;
                }
            }
        }

        if(v[j]==0)
        {
            return ;
        }
        vector<int> result;
        for(int k=j;k!=i;k=path[k])
        {
            result.push_back(k);
        }
        cout<<i<<' ';
        reverse(result.begin(),result.end());
        for(auto val:result)
        {
            cout<<val<<" ";
        }
        cout<<endl;
    }
};

void test_1()
{
    map<int, vector<int>> graph = {
        {1, {2, 4, 5}},
        {2, {6}},
        {3, {2, 4}},
        {4, {3, 8}},
        {5, {8}},
        {6, {7, 9}},
        {7, {2, 3}},
        {8, {}},
        {9, {8}}};
    DirectedGraph dg;
    dg.make_adj_list(graph);
    dg.show_adj_list();
    dg.dfs(2);
    dg.bfs(2);
    dg.shorted_path_no_weight(1,8);
}

int main()
{
    test_1();
    return 0;
}