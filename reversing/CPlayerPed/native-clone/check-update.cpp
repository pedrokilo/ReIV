#include <windows.h>
#include <array>
#include <vector>
#include <cstdio>
#include <xmmintrin.h>
#include "game/Peds/CPlayerPed.h"
#include "update-fixture.h"
namespace P=reiv::game::player_update;
static std::array<unsigned char,16384> player,member,transform,related,action,actionInfo,query,task,vehicle,taskNested;
static std::array<unsigned char,8192> complexEntity;
static unsigned vtable[82],taskVtable[4],scenario,pattern,activeRandom,actions;
static ULONG_PTR stackLow,stackHigh;
static unsigned frameBase,eventBuffer,uninitializedViolations;
static bool rebuiltRun;
// Bytes the original never computes: the reconstruction must hand them over as zero.
static void RequireZero(const void*p,unsigned size){if(rebuiltRun)for(unsigned i=0;i<size;++i)if(static_cast<const unsigned char*>(p)[i]){++uninitializedViolations;return;}}
static void Content(std::vector<unsigned>&t,const void*p){for(unsigned i=0;i<24;i+=4){unsigned w;std::memcpy(&w,static_cast<const unsigned char*>(p)+i,4);t.push_back(w);}}
static unsigned visitedCalls[29]{};
static std::vector<unsigned> trace;
static const unsigned floatPatterns[]={0,0x80000000,0x3F800000,0xBF800000,0x3DCCCCCD,0x7FC00001,0x7F800001,1,0x7F800000,0xFF800000,0x40000000};
static unsigned U(const void*p){return static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(p));}
static void W(void*p,unsigned off,unsigned x){std::memcpy(static_cast<unsigned char*>(p)+off,&x,4);}
static unsigned R(void*p,unsigned off){unsigned x;std::memcpy(&x,static_cast<unsigned char*>(p)+off,4);return x;}
static unsigned Normalize(unsigned value){
 struct Buffer{const unsigned char*p;unsigned size,tag;};
 const Buffer buffers[]={{player.data(),4096,0x10000000},{member.data(),4096,0x20000000},{transform.data(),4096,0x30000000},{related.data(),4096,0x40000000},{action.data(),4096,0x50000000},{actionInfo.data(),4096,0x60000000},{query.data(),4096,0x70000000},{task.data(),4096,0x80000000},{vehicle.data(),4096,0x90000000},{complexEntity.data(),8192,0xA0000000},{taskNested.data(),4096,0xB0000000}};
 for(auto b:buffers)if(value>=U(b.p)&&value<U(b.p)+b.size)return b.tag+value-U(b.p);
 // Caller locals are compared by content (approved relaxation): only their kind and 16-byte alignment are kept here.
 if(value>=stackLow&&value<stackHigh)return (value==eventBuffer?0xCCCC0010u:0xCCCC0000u)+(value&15u);
 return value;
}
// Randomized second phase: every input the caller reads, distinct NaN payloads and callees that mutate state.
static bool randomMode;static unsigned randomSeed,randomState;
static unsigned Next(){randomState^=randomState<<13;randomState^=randomState>>17;randomState^=randomState<<5;return randomState;}
static const unsigned randomFloats[]={0,0x80000000,0x3F800000,0xBF800000,0x3DCCCCCD,0x3F000000,0x40000000,0x42C80000,0x447A0000,1,0x80000001,0x007FFFFF,0x7F800000,0xFF800000,0x7FC00001,0x7FC01234,0xFFC05555,0x7F800001,0xFF812345,0x7F7FFFFF,0x33800000,0x4B800001};
static unsigned F(){return (Next()&3)?randomFloats[Next()%12]:randomFloats[Next()%(sizeof randomFloats/4)];}
static unsigned taskTypeValue=0x841;
static void Mutate();
static unsigned __cdecl Record(unsigned f,void*receiver,unsigned*args,unsigned words){
 trace.push_back(f);
 if(f==0x91A050){RequireZero(receiver,32);eventBuffer=U(receiver);}
 bool callerPops=f==0x401950||f==0x462F90||f==0x924E80||f==0x987730||f==0xAA83F0||f==0xAB3B60;
 trace.push_back(callerPops?0:Normalize(U(receiver)));trace.push_back(words);for(unsigned i=0;i<words;++i)trace.push_back(Normalize(args[i]));
 for(unsigned i=0;i<27;++i)if(UpdateCallBindings[i].original==f)++visitedCalls[i];
 if(f==0xAA80D0)Content(trace,reinterpret_cast<const void*>(args[0]));
 if(f==0x91A0A0)Content(trace,receiver);
 if(f==0x976E90){RequireZero(reinterpret_cast<void*>(args[2]),16);RequireZero(reinterpret_cast<void*>(args[3]),16);const unsigned d=args[2]>args[3]?args[2]-args[3]:args[3]-args[2];trace.push_back(d>=16);}
 if(randomMode){Mutate();switch(f){
  case 0x401950:return Next()%101;
  case 0x462F90:return (Next()&1)|0x5500;
  case 0x4269B0:return Next()&1;
  case 0x89EA80:return (Next()&1)?U(task.data()):0;
  case 0x9BE5D0:return (Next()&3)?U(related.data()):0;
  case 0x9A9CF0:return (scenario&8)?0:U(action.data());
  case 0x924E80:W(actionInfo.data(),0xC,Next()%3);return U(actionInfo.data());
 }}
 switch(f){
 case 0xF0000002:++visitedCalls[28];return 0;
 case 0x401950:return args[0]==45?60:activeRandom;
 case 0x4389D0:return U(member.data()+0x60);
 case 0x462F90:return scenario&1;
 case 0x88F5D0:return 0x1234;
 case 0x4269B0:return 1;
 case 0x89EA80:return(scenario&4)?U(task.data()):0;
 case 0x8AADC0:P::g011DDE74+=17;return 0xABCD1234;
 case 0x9BE5D0:return(scenario&2)?0:U(related.data());
 case 0x9A9CF0:return(scenario&8)?0:U(action.data());
 case 0x924E80:return U(actionInfo.data());
 case 0x91A050:std::memset(receiver,0x5A,24);return U(receiver);
 case 0xAA83F0:return U(query.data());
 case 0xAA80D0:return 0;
 case 0x976E90:std::memset(reinterpret_cast<void*>(args[2]),0x3C,16);std::memset(reinterpret_cast<void*>(args[3]),0x4D,16);return 0;
 case 0x987730:++actions;return 0;
 case 0xAFE160:return 0x4567;
 default:return 0;
 }
}
#include "update-stubs.h"
static unsigned __cdecl RecordVelocity(unsigned,void*,unsigned*,unsigned);
__declspec(naked) static void Velocity(){__asm{
 mov frameBase,ebp
 mov eax,esp
 add eax,4
 push 1
 push eax
 push ecx
 push 0F0000001h
 call RecordVelocity
 add esp,16
 ret 4
}}
static unsigned __cdecl RecordVelocity(unsigned f,void*receiver,unsigned*args,unsigned words){
 ++visitedCalls[27];trace.insert(trace.end(),{f,Normalize(U(receiver)),words,Normalize(args[0])});auto p=reinterpret_cast<void*>(args[0]);RequireZero(p,32);W(p,0,randomMode?F():floatPatterns[pattern]);W(p,4,randomMode?F():floatPatterns[(pattern+3)%11]);W(p,8,0);W(p,12,0);return U(p);
}
__declspec(naked) static void TaskType(){__asm{
 mov frameBase,ebp
 push 0
 push 0
 push ecx
 push 0F0000002h
 call Record
 add esp,16
 mov eax,taskTypeValue
 ret
}}
static void Initialize(){
 for(auto*p:{&player,&member,&transform,&related,&action,&actionInfo,&query,&task,&vehicle,&taskNested})p->fill(0);complexEntity.fill(0);trace.clear();actions=0;eventBuffer=0;
 for(auto g:UpdateGlobalBindings)*g.storage=0;
 P::g010E1984=P::g00E3447C=0xFFFFFFFF;P::g011DDE74=1000;P::g011DDE7C=0x3DCCCCCD;
 P::g00F317B8=0x3F800000;P::g00D819B8=0x3F800000;P::g00D81944=0x3F800000;P::g00D582A0=0x3F000000;P::g00DC9290=0x3DCCCCCD;
 P::g00EBDED4=0x3F800000;P::g00DCB2AC=0x3F000000;P::g00D796E4=0x3F000000;P::g00D50398=0x3F800000;P::g00D8F340=0x42C80000;P::g00D81958=0x40000000;
 P::g016180EC=(scenario&16)?2000:0;P::g016180F0=scenario&32;P::g016180F4=500;P::g01618110=scenario&64;P::g0161810C=60000;
 P::g01724286=scenario&1;P::g016180E8=(scenario&128)?1:0;P::g011DDF38=(scenario&256)?1:0;
 vtable[59]=U(reinterpret_cast<void*>(&Velocity));taskVtable[3]=U(reinterpret_cast<void*>(&TaskType));
 W(player.data(),0,U(vtable));W(player.data(),0x228,U(member.data()));W(player.data(),0x20,U(transform.data()));W(player.data(),0x224,U(query.data()));
 player[0x218]=(scenario&512)?1:0;player[0x219]=(scenario&1024)?1:0;member[0x60+0x3BC]=static_cast<unsigned char>(scenario%3);member[0x60+0x3DD]=1;member[0x60+0x3DC]=static_cast<unsigned char>(scenario%3);member[0x60+0x416]=1;
 W(member.data(),0x60+0x3C0,(scenario&4)?700:0);W(member.data(),0x60+0x3D0,1);
 W(transform.data(),0x30,floatPatterns[pattern]);W(transform.data(),0x34,floatPatterns[(pattern+1)%11]);W(transform.data(),0x38,floatPatterns[(pattern+2)%11]);
 W(player.data(),0x118,1);for(unsigned off:{0xEE0u,0xEE4u,0xEE8u,0xEECu})W(player.data(),off,floatPatterns[pattern]);
 W(player.data(),0xB90,scenario%5);W(player.data(),0xA84,(scenario&2048)?1:0);W(player.data(),0xEF4,(scenario&4096)?0xFFFFFFFF:3);
 W(player.data(),0x26C,4);W(player.data(),0xB40,U(vehicle.data()));
 W(player.data(),0xAC0,U(complexEntity.data()));W(complexEntity.data(),0x28,(scenario&4)?0x100:0x80);W(complexEntity.data(),0xFA0,U(taskNested.data()));complexEntity[0xF6F]=0x40;W(taskNested.data(),0x21C,U(query.data()));W(query.data(),0x12C,2);
 W(player.data(),0x3A8,U(vehicle.data()));W(action.data(),0x18,1234);W(action.data(),0x1C,1);W(actionInfo.data(),0xC,(scenario&1)?1:0);
 W(player.data(),0x38,U(task.data()));W(player.data(),0x7C4,U(task.data()));W(player.data(),0x2DC,U(complexEntity.data()));W(complexEntity.data(),0x25C,U(query.data()));W(complexEntity.data(),0x20,U(transform.data()));W(task.data(),0,U(taskVtable));related[0x26DE]=200;
 W(player.data(),0xB0,1);W(player.data(),0xB8,1);activeRandom=(scenario&64)?96:91;
}
static void Mutate(){
 if(Next()%5)return;
 switch(Next()%10){
 case 0:W(player.data(),0x228,U(member.data()+((Next()&1)?0x800:0)));break;
 case 1:P::g011DDE74=Next()%3000;break;
 case 2:P::g016180EC=(Next()&1)?0x80000000u+(Next()&7):Next()%3000;break;
 case 3:W(player.data(),0xB40,(Next()&1)?U(vehicle.data()):U(vehicle.data()+0x2000));break;
 case 4:P::g016180E8=Next()%3;break;
 case 5:W(player.data(),0xB90,Next()%6);W(player.data(),0xA84,Next()%4);break;
 case 6:player[0x26C]=static_cast<unsigned char>(Next());break;
 case 7:P::g011DDE7C=F();break;
 case 8:W(player.data(),0x20,U(transform.data()+((Next()&1)?0x400:0)));break;
 default:W(player.data(),0xEF4,Next()%5-2);break;
 }
}
static void Randomize(){
 randomState=randomSeed*2654435761u+1;for(unsigned i=0;i<4;++i)Next();
 auto pick=[](unsigned a,unsigned b){return (Next()&1)?a:b;};
 auto rare=[](unsigned usual,unsigned other){return (Next()%12)?usual:other;};
 for(unsigned off:{0x60u,0x860u}){auto*m=member.data()+off;m[0x3BC]=static_cast<unsigned char>(Next()%3?Next()%3:Next());m[0x3DD]=static_cast<unsigned char>(Next()&1);m[0x3DC]=static_cast<unsigned char>(Next()%3?Next()%3:Next());m[0x416]=static_cast<unsigned char>(Next()&1);m[0x415]=static_cast<unsigned char>(Next());W(m,0x3C0,pick(0,Next()%3000));W(m,0x3D0,Next());W(m,0x3CC,Next());W(m,0x3F8,Next());}
 player[0x218]=static_cast<unsigned char>(rare(0,1));player[0x219]=static_cast<unsigned char>(Next()&1);player[0x118]=static_cast<unsigned char>(Next());player[0x26C]=static_cast<unsigned char>(Next());
 P::g010D0170=rare(0,1);P::g010E1984=rare(0xFFFFFFFF,5);P::g00F0E4A0=rare(0,0x12);
 P::g016180E8=Next()%3;P::g016180EC=pick(Next()%3000,0x80000000u+Next()%9);P::g011DDE74=pick(Next()%3000,0xFFFFF000u);P::g016180F0=pick(0,Next()%3);P::g016180F4=pick(Next()%3000,0xFFFFFF00u);P::g01618110=Next()&3;P::g0161810C=Next();
 P::g01724286=Next()&1;P::g011DDF38=pick(0,Next());P::g00F21A70=Next();P::g01618020=Next();
 P::g016180F8=(Next()%3==0)?0:((Next()&1)?U(vehicle.data()):U(vehicle.data()+0x2000));
 for(unsigned*g:{&P::g00F317B8,&P::g00D819B8,&P::g00D81944,&P::g00D582A0,&P::g00DC9290,&P::g011DDE7C,&P::g00EBDED4,&P::g00DCB2AC,&P::g00D796E4,&P::g00D50398,&P::g00D8F340,&P::g00D81958})*g=F();
 for(unsigned base:{0x30u,0x430u})for(unsigned i=0;i<12;i+=4)W(transform.data(),base+i,F());
 for(unsigned off:{0xEE0u,0xEE4u,0xEE8u,0xEECu,0xB38u})W(player.data(),off,F());
 W(player.data(),0xB90,Next()%6);W(player.data(),0xA84,rare(0,Next()%4));W(player.data(),0xEF4,pick(Next()%4,Next()));
 W(player.data(),0x28,Next());W(player.data(),0x29C,Next());player[0xE71]=static_cast<unsigned char>(Next());
 W(player.data(),0x3A8,pick(0,U(vehicle.data())));W(action.data(),0x1C,Next()%3);W(action.data(),0x18,Next());
 W(player.data(),0x38,rare(U(task.data()),0));W(player.data(),0x7C4,rare(U(task.data()),0));W(player.data(),0x2DC,rare(U(complexEntity.data()),0));W(complexEntity.data(),0x25C,rare(U(query.data()),0));
 related[0x26DE]=static_cast<unsigned char>(Next());related[0x26DC]=static_cast<unsigned char>(Next());taskTypeValue=pick(0x841,Next()&0x1FFF);
 W(player.data(),0xAC0,rare(U(complexEntity.data()),0));W(complexEntity.data(),0x28,pick(pick(0x80,0x100),Next()));W(complexEntity.data(),0x1354,rare(0,1));complexEntity[0xF6F]=static_cast<unsigned char>(rare(0x40,Next()));W(complexEntity.data(),0xFA0,rare(U(taskNested.data()),0));W(query.data(),0x12C,rare(2,1));
 W(player.data(),0xB40,rare(U(vehicle.data()),0));W(player.data(),0xB0,rare(1,0));W(player.data(),0xB8,rare(1,Next()));
 scenario=Next()&8;
}
static std::vector<unsigned char> Snapshot(){std::vector<unsigned char> b;for(auto g:UpdateGlobalBindings){auto p=reinterpret_cast<unsigned char*>(g.storage);b.insert(b.end(),p,p+4);}for(auto*p:{&player,&member,&transform,&related,&action,&actionInfo,&query,&task,&vehicle,&taskNested})b.insert(b.end(),p->begin(),p->end());b.insert(b.end(),complexEntity.begin(),complexEntity.end());return b;}

#include "templates.h"
static unsigned CloneResolve(reiv::player_clone::Kind kind,unsigned va){
 if(kind==reiv::player_clone::Kind::Call){for(auto b:UpdateCallBindings)if(b.original==va)return U(*b.target);}
 if(kind==reiv::player_clone::Kind::Call&&va==0xF0000001)return U(P::helperF0000001);
 if(kind==reiv::player_clone::Kind::Object&&va==0x168F910)return U(P::object0168F910);
 for(auto g:UpdateGlobalBindings)if(g.original==va)return U(g.storage);return 0;
}
int main(){
 GetCurrentThreadStackLimits(&stackLow,&stackHigh);
 for(auto b:UpdateCallBindings)*b.target=StubAddress(b.original);
 reiv::player_clone::CoffClone clones[2];
 for(auto& clone:clones)clone.Create(reiv::player_clone::UpdateBody,CloneResolve);
 const auto binding0=clones[0].BindingSnapshot(),binding1=clones[1].BindingSnapshot();
 if(clones[0].Entry()==clones[1].Entry()||!clones[0].Immutable()||!clones[1].Immutable())return 90;
 auto code=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));std::memcpy(code,UpdateBytes,sizeof UpdateBytes);
 for(auto p:UpdateCallPatches){unsigned delta=U(StubAddress(p.target))-U(code+p.offset+4);std::memcpy(code+p.offset,&delta,4);}
 for(auto p:UpdateGlobalPatches){unsigned address=0;if(p.original==0x168F910)address=U(P::object0168F910);else for(auto g:UpdateGlobalBindings)if(g.original==p.original)address=U(g.storage);if(!address)return 2;std::memcpy(code+p.offset,&address,4);}
 auto patched=std::fopen("build/privateNativeBinding/clone-update-update-patched.bin","wb");if(!patched)return 4;std::fwrite(code,1,sizeof UpdateBytes,patched);std::fclose(patched);
 DWORD old;VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old);FlushInstructionCache(GetCurrentProcess(),code,4096);
 using Native=unsigned char(__thiscall*)(void*);unsigned comparisons=0;
 for(unsigned rounding=0;rounding<4;++rounding)for(unsigned denorm=0;denorm<4;++denorm)for(unsigned precision:{0u,0x200u,0x300u}){
 const unsigned fpControl=0x1F80|(rounding<<13)|((denorm&1)?0x40:0)|((denorm&2)?0x8000:0);
 const unsigned short x87Control=static_cast<unsigned short>(0x7F|precision|(rounding<<10));
 for(scenario=0;scenario<8192;scenario+=31)for(pattern=0;pattern<11;++pattern){
  rebuiltRun=false;Initialize();_mm_setcsr(fpControl);__asm{fninit}__asm{fldcw x87Control}auto value=reinterpret_cast<Native>(code)(player.data());auto expected=Snapshot();auto log=trace;unsigned mxcsr=_mm_getcsr();unsigned short status;__asm{fnstsw status}
  rebuiltRun=true;Initialize();_mm_setcsr(fpControl);__asm{fninit}__asm{fldcw x87Control}auto rebuilt=P::Update(player.data(),nullptr);auto actual=Snapshot();unsigned short actualStatus;__asm{fnstsw actualStatus}
  if(value!=rebuilt||expected!=actual||log!=trace||mxcsr!=_mm_getcsr()||status!=actualStatus||uninitializedViolations){std::printf("FAIL scenario=%u pattern=%u return=%u/%u memory=%d log=%d fp=%04X/%04X\n",scenario,pattern,value,rebuilt,expected!=actual,log!=trace,status,actualStatus);return 3;}for(auto& clone:clones){Initialize();_mm_setcsr(fpControl);__asm{fninit}__asm{fldcw x87Control}auto cloneResult=reinterpret_cast<Native>(clone.Entry())(player.data());unsigned short cloneStatus;__asm{fnstsw cloneStatus}if(value!=cloneResult||expected!=Snapshot()||log!=trace||mxcsr!=_mm_getcsr()||status!=cloneStatus)return 91;}++comparisons;
 }
 std::printf("group rounding=%u denorm=%u precision=%u passed\n",rounding,denorm,precision);std::fflush(stdout);
 }
 unsigned randomCount=0;randomMode=true;
 for(randomSeed=0;randomSeed<400000;++randomSeed){
  const unsigned fpControl=0x1F80|((randomSeed%4)<<13)|((randomSeed&4)?0x40:0)|((randomSeed&8)?0x8000:0);
  const unsigned short x87Control=static_cast<unsigned short>(0x7F|(((randomSeed>>4)%3==1)?0x200:((randomSeed>>4)%3==2)?0x300:0)|((randomSeed%4)<<10));
  rebuiltRun=false;scenario=0;Initialize();Randomize();_mm_setcsr(fpControl);__asm{fninit}__asm{fldcw x87Control}auto value=reinterpret_cast<Native>(code)(player.data());auto expected=Snapshot();auto log=trace;unsigned mxcsr=_mm_getcsr();unsigned short status;__asm{fnstsw status}
  rebuiltRun=true;scenario=0;Initialize();Randomize();_mm_setcsr(fpControl);__asm{fninit}__asm{fldcw x87Control}auto rebuilt=P::Update(player.data(),nullptr);auto actual=Snapshot();unsigned short actualStatus;__asm{fnstsw actualStatus}
  if(value!=rebuilt||expected!=actual||log!=trace||mxcsr!=_mm_getcsr()||status!=actualStatus||uninitializedViolations){std::printf("FAIL random seed=%u return=%u/%u memory=%d log=%d fp=%04X/%04X mxcsr=%04X/%04X residue=%u\n",randomSeed,value,rebuilt,expected!=actual,log!=trace,status,actualStatus,mxcsr,_mm_getcsr(),uninitializedViolations);return 3;}++randomCount;
 }
 _mm_setcsr(0x1F80);randomMode=false;std::printf("PASS random_cases=%u failures=0\n",randomCount);
 if(!clones[0].Immutable()||!clones[1].Immutable()||clones[0].BindingSnapshot()!=binding0||clones[1].BindingSnapshot()!=binding1)return 92;std::printf("CLONE PASS two_allocations original_source_and_clones_match immutable_bindings=1\n");std::printf("PASS comparisons=%u failures=0 masked_fp_state_matched=1\n",comparisons);
 for(unsigned i=0;i<27;++i)std::printf("dependency %08X calls=%u\n",UpdateCallBindings[i].original,visitedCalls[i]);
 std::printf("virtual 59 calls=%u\nvirtual 3 calls=%u\n",visitedCalls[27],visitedCalls[28]);
 _mm_setcsr(0x1F80);__asm{fninit}VirtualFree(code,0,MEM_RELEASE);return 0;
}
