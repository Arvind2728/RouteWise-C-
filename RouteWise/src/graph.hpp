#pragma once
#include <vector>
#include <string>
#include <queue>
#include <limits>
#include <algorithm>
#include <stdexcept>

namespace routewise {
struct Node { std::string name, category; int x,y; };
struct Edge { int a,b,meters,seconds; bool stairs, maintenance; };
enum class Mode { Distance, Time, Accessible };
struct Route { bool found=false; int meters=0,seconds=0,visited=0; std::vector<int> nodes; };
struct Graph {
    std::vector<Node> nodes;
    std::vector<Edge> edges;
    Route shortest(int start,int end, Mode mode, bool closure=false) const {
        int n=static_cast<int>(nodes.size());
        if(start<0 || end<0 || start>=n || end>=n) throw std::out_of_range("Unknown node");
        std::vector<std::vector<int>> adj(n);
        for(int i=0;i<(int)edges.size();++i){
            auto e=edges[i];
            if(e.a<0||e.b<0||e.a>=n||e.b>=n||e.meters<=0||e.seconds<=0) throw std::invalid_argument("Invalid edge");
            if((closure && e.maintenance)||(mode==Mode::Accessible && e.stairs)) continue;
            adj[e.a].push_back(i); adj[e.b].push_back(i);
        }
        const long long inf=std::numeric_limits<long long>::max();
        std::vector<long long> dist(n,inf);
        std::vector<int> prev(n,-1), via(n,-1);
        using Item=std::pair<long long,int>;
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
        dist[start]=0; q.push({0,start}); Route r;
        while(!q.empty()){
            auto [d,u]=q.top(); q.pop(); if(d!=dist[u]) continue;
            ++r.visited; if(u==end) break;
            for(int i:adj[u]){
                auto e=edges[i]; int v=e.a==u?e.b:e.a;
                int w=mode==Mode::Time?e.seconds:e.meters;
                if(d+w<dist[v]){dist[v]=d+w; prev[v]=u; via[v]=i; q.push({dist[v],v});}
            }
        }
        if(dist[end]==inf) return r;
        r.found=true;
        for(int v=end;v!=-1;v=prev[v]){
            r.nodes.push_back(v);
            if(via[v]!=-1){r.meters+=edges[via[v]].meters;r.seconds+=edges[via[v]].seconds;}
        }
        std::reverse(r.nodes.begin(),r.nodes.end()); return r;
    }
};
inline Graph campus(){
    return {
      {{"Main Gate","Entrance",95,330},{"Admin Block","Services",235,320},{"Central Library","Academic",350,190},{"Engineering Hall","Academic",520,180},{"Innovation Lab","Academic",680,130},{"Student Centre","Services",435,330},{"Cafeteria","Services",610,310},{"Sports Arena","Recreation",805,320},{"Hostel A","Residence",260,485},{"Hostel B","Residence",535,480},{"Health Centre","Services",710,485},{"East Gate","Entrance",875,480}},
      {{0,1,145,115,false,false},{0,8,235,175,false,false},{1,2,170,160,true,false},{1,5,205,145,false,false},{1,8,170,135,false,false},{2,3,175,155,false,true},{2,5,165,125,false,false},{3,4,175,140,false,false},{3,5,180,190,true,false},{3,6,160,115,false,false},{4,6,205,165,false,false},{4,7,250,195,false,false},{5,6,185,130,false,false},{5,8,250,190,false,false},{5,9,185,145,true,false},{6,7,195,140,false,false},{6,9,185,140,false,false},{6,10,215,150,false,false},{7,10,195,150,true,false},{7,11,195,150,false,false},{8,9,275,195,false,false},{9,10,185,135,false,false},{10,11,170,125,false,false}}
    };
}
}
