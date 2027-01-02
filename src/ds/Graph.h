#pragma once
#include <iostream>
#include <stdexcept>
#include "ds/DynamicArray.h"
#include "ds/Heap.h"
using namespace std;

struct Edge
{
    int to;
    long long weight;
};

class Graph
{
private:
    DynamicArray<DynamicArray<Edge>> adj;
    bool directed;
    void checkVertex(int v) const
    {
        if(v<0 || v>=adj.size())
        {
            throw runtime_error("This vertex does not exist");
        }
    }
    bool dfs(int v, DynamicArray<int>& state, DynamicArray<int>& path) const
    {
        state[v]=1;
        path.pushBack(v);
        for(int i=0;i<adj[v].size();i++)
        {
            int next=adj[v][i].to;
            if(state[next]==1)
            {
                while(path[0]!=next)
                {
                    path.removeAt(0);
                }
                return true;
            }
            if(state[next]==0 && dfs(next,state,path))
            {
                return true;
            }
        }
        state[v]=2;
        path.popBack();
        return false;
    }
public:
    Graph()
    {
        directed=false;
    }
    Graph(int vertices, bool isDirected)
    {
        directed=isDirected;
        for(int i=0;i<vertices;i++)
        {
            addVertex();
        }
    }
    void addVertex()
    {
        DynamicArray<Edge> temp;
        adj.pushBack(temp);
    }
    void addEdge(int from, int to, long long weight)
    {
        checkVertex(from);
        checkVertex(to);
        Edge a;
        a.to=to;
        a.weight=weight;
        adj[from].pushBack(a);
        if(!directed)
        {
            Edge aa;
            aa.to=from;
            aa.weight=weight;
            adj[to].pushBack(aa);
        }
    }
    const DynamicArray<Edge>& neighbours(int v) const
    {
        checkVertex(v);
        return adj[v];
    }
    int vertexCount() const
    {
        return adj.size();
    }
    bool isDirected() const
    {
        return directed;
    }
    DynamicArray<int> bfs(int start) const
    {
        checkVertex(start);
        DynamicArray<int> hops;
        for(int i=0;i<adj.size();i++)
        {
            hops.pushBack(-1);
        }
        DynamicArray<int> queue;
        int front=0;
        hops[start]=0;
        queue.pushBack(start);
        while(front<queue.size())
        {
            int current=queue[front];
            front++;
            for(int i=0;i<adj[current].size();i++)
            {
                int next=adj[current][i].to;
                if(hops[next]==-1)
                {
                    hops[next]=hops[current]+1;
                    queue.pushBack(next);
                }
            }
        }
        return hops;
    }
    DynamicArray<int> findCycle() const
    {
        DynamicArray<int> state;
        for(int i=0;i<adj.size();i++)
        {
            state.pushBack(0);
        }
        DynamicArray<int> path;
        for(int i=0;i<adj.size();i++)
        {
            if(state[i]==0 && dfs(i,state,path))
            {
                return path;
            }
        }
        return path;
    }
    DynamicArray<long long> dijkstra(int start) const
    {
        checkVertex(start);
        DynamicArray<long long> dist;
        for(int i=0;i<adj.size();i++)
        {
            dist.pushBack(-1);
        }
        Heap<int> pq;
        dist[start]=0;
        pq.push(start,0);
        while(!pq.isEmpty())
        {
            int current=pq.top();
            long long d=pq.topPriority();
            pq.pop();
            if(d>dist[current])
            {
                continue;
            }
            for(int i=0;i<adj[current].size();i++)
            {
                int next=adj[current][i].to;
                long long aa=d+adj[current][i].weight;
                if(dist[next]==-1 || aa<dist[next])
                {
                    dist[next]=aa;
                    pq.push(next,aa);
                }
            }
        }
        return dist;
    }
};
