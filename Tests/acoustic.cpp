#include "../Source/Acoustic.h"
#include "../Source/SmartLink.h"
#include <cassert>
#include <iostream>
int main(){for(int period:{40,50,75}){std::vector<double> x(6000);for(size_t i=0;i<x.size();i+=period)x[i]=1;auto r=acoustic::analyse(x);assert(std::abs(r.bpm-6000.0/period)<1);assert(r.rhythm.size()==16);std::cout<<r.bpm<<" BPM; confidence "<<r.confidence<<'\n';}assert(acoustic::analyse(std::vector<double>(6000)).bpm==0);assert(acoustic::analyse({}).bpm==0);}
