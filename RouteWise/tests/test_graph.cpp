#include "graph.hpp"
#include <iostream>
#include <stdexcept>
using namespace routewise;
int checks=0;
void check(bool condition,const char* msg){++checks;if(!condition)throw std::runtime_error(msg);}
int main(){
    Graph small{{{"A","",0,0},{"B","",0,0},{"C","",0,0},{"D","",0,0}},{{0,1,10,30,true,false},{1,2,10,30,false,false},{0,2,30,10,false,true}}};
    check(small.shortest(0,2,Mode::Distance).meters==20,"shortest distance");
    check(small.shortest(0,2,Mode::Time).seconds==10,"fastest time");
    check(small.shortest(0,2,Mode::Accessible).meters==30,"step-free route");
    check(!small.shortest(0,2,Mode::Accessible,true).found,"blocked route");
    check(small.shortest(0,2,Mode::Time,true).seconds==60,"closure reroute");
    check(!small.shortest(0,3,Mode::Distance).found,"disconnected");
    check(small.shortest(1,1,Mode::Distance).nodes==std::vector<int>{1},"same node");
    bool invalid=false;try{small.shortest(-1,0,Mode::Time);}catch(const std::out_of_range&){invalid=true;}check(invalid,"invalid index");
    auto g=campus(); int n=g.nodes.size();
    // Independent Floyd-Warshall oracle for every pair and scenario.
    for(int c=0;c<2;++c)for(int m=0;m<3;++m){
        const int inf=10000000;std::vector<std::vector<int>> d(n,std::vector<int>(n,inf));
        for(int i=0;i<n;++i)d[i][i]=0;
        for(auto e:g.edges){if((c&&e.maintenance)||(m==2&&e.stairs))continue;int w=m==1?e.seconds:e.meters;d[e.a][e.b]=d[e.b][e.a]=w;}
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
        for(int a=0;a<n;++a)for(int b=0;b<n;++b){auto r=g.shortest(a,b,static_cast<Mode>(m),c);check(r.found==(d[a][b]!=inf),"reachability");if(!r.found)continue;check((m==1?r.seconds:r.meters)==d[a][b],"optimal cost");check(r.nodes.front()==a&&r.nodes.back()==b,"endpoints");int meters=0,seconds=0;
            for(size_t i=1;i<r.nodes.size();++i){bool ok=false;for(auto e:g.edges){if(!((e.a==r.nodes[i-1]&&e.b==r.nodes[i])||(e.b==r.nodes[i-1]&&e.a==r.nodes[i])))continue;if((c&&e.maintenance)||(m==2&&e.stairs))continue;ok=true;meters+=e.meters;seconds+=e.seconds;break;}check(ok,"valid path edge");}check(meters==r.meters&&seconds==r.seconds,"totals");}
    }
    std::cout<<checks<<" assertions passed\n";
}
