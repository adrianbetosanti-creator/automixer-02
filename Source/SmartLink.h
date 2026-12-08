#pragma once
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <unordered_set>
namespace smart {
struct Track { std::string path, genre; double bpm=0; std::vector<double> rhythm; double energy=-1; };
inline double similarity(const Track& a,const Track& b) {
 if(a.bpm<=0||b.bpm<=0||a.rhythm.empty()||a.rhythm.size()!=b.rhythm.size()) return -1;
 double dot=0,x=0,y=0; for(size_t i=0;i<a.rhythm.size();++i){dot+=a.rhythm[i]*b.rhythm[i];x+=a.rhythm[i]*a.rhythm[i];y+=b.rhythm[i]*b.rhythm[i];}
 if(x<=0||y<=0)return -1;
 double tempo=std::max(0.0,1-std::abs(a.bpm-b.bpm)/a.bpm*4);
 return .45*tempo+.55*std::clamp(dot/std::sqrt(x*y),0.0,1.0);
}
inline int next(const Track& seed,const std::vector<Track>& library,const std::unordered_set<std::string>& excluded,bool fixed) {
 int best=-1; double score=-1; for(size_t i=0;i<library.size();++i){const auto& t=library[i];if(t.path==seed.path||excluded.count(t.path)||(fixed&&(seed.genre.empty()||t.genre!=seed.genre)))continue;double s=similarity(seed,t);if(s>=0&&s>score){score=s;best=int(i);}}return best;
}
}
