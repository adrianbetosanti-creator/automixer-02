#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
#include <numeric>
namespace acoustic {
struct Result { double bpm=0, confidence=0, energy=0; std::vector<double> rhythm; };
// Input: RMS envelope sampled at 100 Hz, with nonnegative values.
inline Result analyse(const std::vector<double>& rms, double rate=100) {
 Result r; if(rate<20 || rms.size()<rate*8) return r;
 r.energy=std::sqrt(std::inner_product(rms.begin(),rms.end(),rms.begin(),0.0)/rms.size());
 std::vector<double> onset(rms.size());
 for(size_t i=1;i<rms.size();++i) onset[i]=std::max(0.0,rms[i]-rms[i-1]);
 double power=std::inner_product(onset.begin(),onset.end(),onset.begin(),0.0); if(power<1e-12)return r;
 auto corr=[&](int lag){double xy=0,x=0,y=0; for(size_t i=lag;i<onset.size();++i){double a=onset[i],b=onset[i-lag];xy+=a*b;x+=a*a;y+=b*b;}return x*y>0?xy/std::sqrt(x*y):0.0;};
 int lo=int(std::ceil(rate*60/180)),hi=int(std::floor(rate*60/65)),best=0; double score=0;
 for(int lag=lo;lag<=hi;++lag){double c=corr(lag); if(c>score+0.015){score=c;best=lag;}}
 r.confidence=score; if(!best||score<0.18)return r;
 r.bpm=60*rate/best;
 // Tempo-relative onset autocorrelation, invariant to starting phase.
 for(int i=1;i<=16;++i)r.rhythm.push_back(corr(std::max(1,int(std::round(best*i/8.0)))));
 return r;
}
}
