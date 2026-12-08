#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "Acoustic.h"
#include <atomic>
inline bool analyseFile(juce::AudioFormatManager& formats,const juce::File& file,const std::atomic<bool>& cancel,acoustic::Result& result){
 std::unique_ptr<juce::AudioFormatReader> reader(formats.createReaderFor(file));
 if(!reader || reader->sampleRate<1000 || reader->sampleRate>384000 || reader->lengthInSamples<=0)return false;
 const int hop=int(std::round(reader->sampleRate/100)); const auto length=std::min<juce::int64>(reader->lengthInSamples,juce::int64(reader->sampleRate*90));
 juce::AudioBuffer<float> buf(2,hop*100);std::vector<double> rms; rms.reserve(9000);
 for(juce::int64 pos=0;pos<length;){if(cancel.load())return false;int n=int(std::min<juce::int64>(buf.getNumSamples(),length-pos));buf.clear();if(!reader->read(&buf,0,n,pos,true,true))return false;for(int i=0;i+hop<=n;i+=hop){double sum=0;for(int ch=0;ch<2;++ch)for(int j=0;j<hop;++j){double x=buf.getSample(ch,i+j);sum+=x*x;}rms.push_back(std::sqrt(sum/(2*hop)));}pos+=n;}
 result=acoustic::analyse(rms,reader->sampleRate/hop);return true;
}
