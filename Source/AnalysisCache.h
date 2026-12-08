#pragma once
#include "Acoustic.h"
#include <sqlite3.h>
#include <string>
#include <sstream>
#include <locale>
namespace cache {
inline bool init(sqlite3* db){return db && sqlite3_exec(db,"CREATE TABLE IF NOT EXISTS acoustic_v1(path TEXT PRIMARY KEY, stamp INTEGER, bytes INTEGER, bpm REAL, confidence REAL, energy REAL, rhythm TEXT)",nullptr,nullptr,nullptr)==SQLITE_OK;}
inline bool get(sqlite3* db,const std::string& path,long long stamp,long long bytes,acoustic::Result& r){sqlite3_stmt* s=nullptr; bool ok=false; if(db && sqlite3_prepare_v2(db,"SELECT bpm,confidence,energy,rhythm FROM acoustic_v1 WHERE path=? AND stamp=? AND bytes=?",-1,&s,nullptr)==SQLITE_OK){sqlite3_bind_text(s,1,path.c_str(),-1,SQLITE_TRANSIENT);sqlite3_bind_int64(s,2,stamp);sqlite3_bind_int64(s,3,bytes);if(sqlite3_step(s)==SQLITE_ROW){r={};r.bpm=sqlite3_column_double(s,0);r.confidence=sqlite3_column_double(s,1);r.energy=sqlite3_column_double(s,2);auto p=sqlite3_column_text(s,3);std::istringstream in(p?reinterpret_cast<const char*>(p):"");in.imbue(std::locale::classic());double x;while(in>>x)r.rhythm.push_back(x);ok=true;}}sqlite3_finalize(s);return ok;}
inline bool put(sqlite3* db,const std::string& path,long long stamp,long long bytes,const acoustic::Result& r){sqlite3_stmt* s=nullptr;bool ok=false;std::ostringstream out;out.imbue(std::locale::classic());out.precision(17);for(double x:r.rhythm)out<<x<<' ';auto rhythm=out.str();if(db && sqlite3_prepare_v2(db,"INSERT OR REPLACE INTO acoustic_v1 VALUES(?,?,?,?,?,?,?)",-1,&s,nullptr)==SQLITE_OK){sqlite3_bind_text(s,1,path.c_str(),-1,SQLITE_TRANSIENT);sqlite3_bind_int64(s,2,stamp);sqlite3_bind_int64(s,3,bytes);sqlite3_bind_double(s,4,r.bpm);sqlite3_bind_double(s,5,r.confidence);sqlite3_bind_double(s,6,r.energy);sqlite3_bind_text(s,7,rhythm.c_str(),-1,SQLITE_TRANSIENT);ok=sqlite3_step(s)==SQLITE_DONE;}sqlite3_finalize(s);return ok;}
}
