#include "graph.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
using namespace routewise;
std::string json(const Graph& g){
    std::ostringstream s;
    s<<"{\"nodes\":[";
    for(size_t i=0;i<g.nodes.size();++i){auto n=g.nodes[i]; if(i)s<<',';s<<"{\"name\":"<<std::quoted(n.name)<<",\"category\":"<<std::quoted(n.category)<<",\"x\":"<<n.x<<",\"y\":"<<n.y<<'}';}
    s<<"],\"edges\":[";
    for(size_t i=0;i<g.edges.size();++i){auto e=g.edges[i];if(i)s<<',';s<<'['<<e.a<<','<<e.b<<','<<e.meters<<','<<e.seconds<<','<<e.stairs<<','<<e.maintenance<<']';}
    s<<"],\"routes\":["; bool first=true;
    for(int closure=0;closure<2;++closure)for(int mode=0;mode<3;++mode)for(int a=0;a<(int)g.nodes.size();++a)for(int b=0;b<(int)g.nodes.size();++b){
        if(!first)s<<',';
        first=false;
        auto r=g.shortest(a,b,static_cast<Mode>(mode),closure);
        s<<'['<<r.found<<','<<r.meters<<','<<r.seconds<<','<<r.visited<<",[";
        for(size_t k=0;k<r.nodes.size();++k){if(k)s<<',';s<<r.nodes[k];}s<<"]]";
    }
    s<<"]}";return s.str();
}
int main(int argc,char** argv){
    try{
        auto g=campus(); std::string cmd=argc>1?argv[1]:"help";
        if(cmd=="generate"){
            std::string input=argc>2?argv[2]:"web/dashboard.template.html", output=argc>3?argv[3]:"dashboard.html";
            std::ifstream file(input); if(!file)throw std::runtime_error("Cannot open template: "+input);
            std::string html((std::istreambuf_iterator<char>(file)),{}); auto at=html.find("__ROUTE_DATA__");
            if(at==std::string::npos)throw std::runtime_error("Template missing data marker");
            html.replace(at,14,json(g)); std::ofstream out(output);out<<html;if(!out)throw std::runtime_error("Cannot write output");
            std::cout<<"Dashboard generated: "<<output<<"\nOpen it in any modern browser.\n";
        }else if(cmd=="route" && (argc==5||argc==6)){
            int a=std::stoi(argv[2]),b=std::stoi(argv[3]); std::string m=argv[4];
            if(m!="distance"&&m!="time"&&m!="accessible")throw std::invalid_argument("Unknown mode");
            if(argc==6&&std::string(argv[5])!="closed")throw std::invalid_argument("Expected closed");
            auto r=g.shortest(a,b,m=="time"?Mode::Time:m=="accessible"?Mode::Accessible:Mode::Distance,argc==6);
            if(!r.found){std::cout<<"No route found\n";return 0;}
            for(size_t i=0;i<r.nodes.size();++i)std::cout<<(i?" -> ":"")<<g.nodes[r.nodes[i]].name;
            std::cout<<"\nDistance: "<<r.meters<<" m | Time: "<<r.seconds<<" s | Settled nodes: "<<r.visited<<'\n';
        }else{
            std::cout<<"RouteWise | C++ campus navigation\n  routewise generate [template] [output]\n  routewise route START END distance|time|accessible [closed]\nNodes:\n";
            for(size_t i=0;i<g.nodes.size();++i)std::cout<<i<<"  "<<g.nodes[i].name<<'\n';
            if(cmd!="help")return 1;
        }
    }catch(const std::exception& e){std::cerr<<"Error: "<<e.what()<<'\n';return 1;}
}
