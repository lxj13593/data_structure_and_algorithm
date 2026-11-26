#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

class DisjointSet
{
private:
    vector<int> data;
    vector<int> rank;
public:
    void init_set(vector<int> v,vector<int> rank_)
    { 
        data=v;
        rank=rank_;
    }
    int find(int i)
    {
        vector<int> d; 
        while(data[i]!=i)
        {
            d.push_back(i);
            i=data[i];
        }
        for(auto val:d)
        {
            data[val]=i;
        }
        return i;
    }
    int rfind(int i)
    {
        if(i==data[i])
        {
            return i;
        }    
        data[i]=rfind(data[i]);
        return data[i];
    }
    void merge(int i,int j)
    {
        int x=find(i);
        int y=find(j);
        if(x!=y)
        {
            if(rank[x]>rank[y])
            {
                data[y]=x;
            }
            else if(rank[x]<rank[y])
            {
                data[x]=y;
            }
            else
            {
                data[x]=y;
                rank[y]=rank[x]+1;
            }
        }
    }
    void show()
    {
        for(int val:data)
        {
            cout<<val<<" ";
        }
        cout<<endl;
    }
};

void test_1()
{
    vector<int> data = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};

    DisjointSet ds;
    // ds.init_set(data);

    // 合并操作
    ds.merge(1, 2);
    ds.merge(3, 4);
    ds.merge(5, 6);
    ds.merge(7, 8);
    ds.merge(9, 10);

    ds.merge(2, 3);
    ds.merge(6, 7);
    ds.merge(10, 11);

    ds.merge(4, 8);
    ds.merge(8, 12);

    cout<<(ds.find(1)==ds.find(9))<<endl;

}

void test_2()
{
    vector<int> data={0,1,1,1,2,1,4,6,7};
    DisjointSet ds;
    // ds.init_set(data);
    ds.show();
    cout<<ds.rfind(7)<<endl;
    ds.show();
}

void test_3()
{
    vector<int> data = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};

    vector<int> rank(13,1);
    rank[0]=0;

    DisjointSet ds;
    ds.init_set(data,rank);

    // 合并操作
    ds.merge(1, 2);
    ds.merge(3, 4);
    ds.merge(5, 6);
    ds.merge(7, 8);
    ds.merge(9, 10);

    ds.merge(2, 3);
    ds.merge(6, 7);
    ds.merge(10, 11);

    ds.merge(4, 8);
    ds.merge(8, 12);
}

// int main()
// {
//     // test_1();
//     // test_2();
//     test_3();
//     return 0;
// }