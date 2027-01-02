// Detours de la base del motor (docs/MemoryMap/EngineBase.md, P1-P4). Cada uno tiene la ABI nativa de la
// original; las de registros van por manejador (Bridge.h). Son rutinas muy llamadas y desde varios hilos:
// no guardan estado propio.
#include "Replacements.h"
#include "ReplacementsBatch9.h"
#include "Bridge.h"

namespace reiv::hooks {
namespace {
using u32 = std::uint32_t;
const rage::engineMemoryDependencies& MemoryDeps() {
    static const rage::engineMemoryDependencies deps = MakeengineMemoryDependencies();
    return deps;
}
const ReferenceListDependencies& ReferenceDeps() {
    static const ReferenceListDependencies deps = MakeReferenceListDependencies();
    return deps;
}
const rage::cStringDependencies& StringDeps() {
    static const rage::cStringDependencies deps = MakecStringDependencies();
    return deps;
}
const rage::atStringBufferDependencies& BufferDeps() {
    static const rage::atStringBufferDependencies deps = MakeatStringBufferDependencies();
    return deps;
}
const rage::atStringMapDependencies& MapDeps() {
    static const rage::atStringMapDependencies deps = MakeatStringMapDependencies();
    return deps;
}
const rage::atHashTableDependencies& HashDeps() {
    static const rage::atHashTableDependencies deps = MakeatHashTableDependencies();
    return deps;
}
const rage::atStringArrayDependencies& ArrayDeps() {
    static const rage::atStringArrayDependencies deps = MakeatStringArrayDependencies();
    return deps;
}
const rage::datResourceDependencies& ResourceDeps() {
    static const rage::datResourceDependencies deps = MakedatResourceDependencies();
    return deps;
}
const rage::pgBaseDependencies& BaseDeps() {
    static const rage::pgBaseDependencies deps = MakepgBaseDependencies();
    return deps;
}

u32 __cdecl D_engineMemory_New(u32 a0);
Site S_engineMemory_New = { "engineMemory", "New", 0x004011D0, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_engineMemory_New), KeepMask(&D_engineMemory_New) };
u32 __cdecl D_engineMemory_New(u32 a0) {
    Count(S_engineMemory_New);
    return abi::Address(rage::engineMemory::New(a0, MemoryDeps()));
}

u32 __cdecl D_engineMemory_NewFromAllocator18(u32 a0);
Site S_engineMemory_NewFromAllocator18 = { "engineMemory", "NewFromAllocator18", 0x005D4FE0, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_engineMemory_NewFromAllocator18), KeepMask(&D_engineMemory_NewFromAllocator18) };
u32 __cdecl D_engineMemory_NewFromAllocator18(u32 a0) {
    Count(S_engineMemory_NewFromAllocator18);
    return abi::Address(rage::engineMemory::NewFromAllocator18(a0, MemoryDeps()));
}

void __cdecl D_engineMemory_Delete(u32 a0);
Site S_engineMemory_Delete = { "engineMemory", "Delete", 0x005B1C10, 6, { 0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_engineMemory_Delete), KeepMask(&D_engineMemory_Delete) };
void __cdecl D_engineMemory_Delete(u32 a0) {
    Count(S_engineMemory_Delete);
    rage::engineMemory::Delete(abi::Pointer(a0), MemoryDeps());
}

void __fastcall D_engineMemory_FreeMember00(void* self, void*);
Site S_engineMemory_FreeMember00 = { "engineMemory", "FreeMember00", 0x005ABB60, 6, { 0x8B, 0x01, 0x85, 0xC0, 0x74, 0x14 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_engineMemory_FreeMember00), KeepMask(&D_engineMemory_FreeMember00) };
void __fastcall D_engineMemory_FreeMember00(void* self, void*) {
    Count(S_engineMemory_FreeMember00);
    rage::engineMemory::FreeMember00(self, MemoryDeps());
}

void __fastcall D_engineMemory_FreeMemberF4(void* self, void*);
Site S_engineMemory_FreeMemberF4 = { "engineMemory", "FreeMemberF4", 0x004018F0, 6, { 0x8B, 0x81, 0xF4, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_engineMemory_FreeMemberF4), KeepMask(&D_engineMemory_FreeMemberF4) };
void __fastcall D_engineMemory_FreeMemberF4(void* self, void*) {
    Count(S_engineMemory_FreeMemberF4);
    rage::engineMemory::FreeMemberF4(self, MemoryDeps());
}

void __fastcall D_engineMemory_FreeMember04(void* self, void*);
Site S_engineMemory_FreeMember04 = { "engineMemory", "FreeMember04", 0x00401910, 5, { 0x8B, 0x41, 0x04, 0x85, 0xC0 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_engineMemory_FreeMember04), KeepMask(&D_engineMemory_FreeMember04) };
void __fastcall D_engineMemory_FreeMember04(void* self, void*) {
    Count(S_engineMemory_FreeMember04);
    rage::engineMemory::FreeMember04(self, MemoryDeps());
}

u32 __fastcall D_datBase_DeletingDestructor(void* self, void*, u32 a0);
Site S_datBase_DeletingDestructor = { "datBase", "DeletingDestructor", 0x0046D1A0, 5, { 0xF6, 0x44, 0x24, 0x04, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_datBase_DeletingDestructor), KeepMask(&D_datBase_DeletingDestructor) };
u32 __fastcall D_datBase_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_datBase_DeletingDestructor);
    return abi::Address(rage::datBase::DeletingDestructor(self, a0, MemoryDeps()));
}

u32 __fastcall D_engineMemory_Destructor0050E980(void* self, void*);
Site S_engineMemory_Destructor0050E980 = { "engineMemory", "Destructor0050E980", 0x0050E980, 5, { 0x33, 0xC0, 0x89, 0x41, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_engineMemory_Destructor0050E980), KeepMask(&D_engineMemory_Destructor0050E980) };
u32 __fastcall D_engineMemory_Destructor0050E980(void* self, void*) {
    Count(S_engineMemory_Destructor0050E980);
    return rage::engineMemory::Destructor0050E980(self, MemoryDeps());
}

u32 __fastcall D_CPool_New(void* self, void*);
Site S_CPool_New = { "CPool", "New", 0x00439CB0, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPool_New), KeepMask(&D_CPool_New) };
u32 __fastcall D_CPool_New(void* self, void*) {
    Count(S_CPool_New);
    return abi::Address(static_cast<CPool*>(self)->New());
}

u32 __fastcall D_CPool_Sub0041F180(void* self, void*, u32 a0, u32 a1);
Site S_CPool_Sub0041F180 = { "CPool", "Sub0041F180", 0x0041F180, 5, { 0x0F, 0xB6, 0x44, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPool_Sub0041F180), KeepMask(&D_CPool_Sub0041F180) };
u32 __fastcall D_CPool_Sub0041F180(void* self, void*, u32 a0, u32 a1) {
    Count(S_CPool_Sub0041F180);
    return static_cast<CPool*>(self)->Sub0041F180(static_cast<std::int32_t>(a0), a1);
}

u32 __fastcall D_CPool_GetAt(void* self, void*, u32 a0);
Site S_CPool_GetAt = { "CPool", "GetAt", 0x00426700, 5, { 0x8B, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPool_GetAt), KeepMask(&D_CPool_GetAt) };
u32 __fastcall D_CPool_GetAt(void* self, void*, u32 a0) {
    Count(S_CPool_GetAt);
    return abi::Address(static_cast<CPool*>(self)->GetAt(static_cast<std::int32_t>(a0)));
}

u32 __fastcall D_CPool_Delete00448300(void* self, void*, u32 a0);
Site S_CPool_Delete00448300 = { "CPool", "Delete00448300", 0x00448300, 6, { 0x8B, 0x44, 0x24, 0x04, 0x2B, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPool_Delete00448300), KeepMask(&D_CPool_Delete00448300) };
u32 __fastcall D_CPool_Delete00448300(void* self, void*, u32 a0) {
    Count(S_CPool_Delete00448300);
    return static_cast<std::uint32_t>(static_cast<CPool*>(self)->Delete00448300(abi::Pointer(a0)));
}

u32 __fastcall D_CPool_Delete00C79660(void* self, void*, u32 a0);
Site S_CPool_Delete00C79660 = { "CPool", "Delete00C79660", 0x00C79660, 5, { 0x8B, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPool_Delete00C79660), KeepMask(&D_CPool_Delete00C79660) };
u32 __fastcall D_CPool_Delete00C79660(void* self, void*, u32 a0) {
    Count(S_CPool_Delete00C79660);
    return static_cast<std::uint32_t>(static_cast<CPool*>(self)->Delete00C79660(abi::Pointer(a0)));
}

u32 __fastcall D_CPool_Thunk00B25790(void* self, void*, u32 a0);
Site S_CPool_Thunk00B25790 = { "CPool", "Thunk00B25790", 0x00B25790, 5, { 0xE9, 0x9B, 0x6F, 0xE4, 0xFF }, 1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPool_Thunk00B25790), KeepMask(&D_CPool_Thunk00B25790) };
u32 __fastcall D_CPool_Thunk00B25790(void* self, void*, u32 a0) {
    Count(S_CPool_Thunk00B25790);
    return static_cast<std::uint32_t>(static_cast<CPool*>(self)->Thunk00B25790(abi::Pointer(a0)));
}

u32 __fastcall D_CPool_GetIndex(void* self, void*, u32 a0);
Site S_CPool_GetIndex = { "CPool", "GetIndex", 0x0096C730, 6, { 0x8B, 0x44, 0x24, 0x04, 0x2B, 0x01 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_CPool_GetIndex), KeepMask(&D_CPool_GetIndex) };
u32 __fastcall D_CPool_GetIndex(void* self, void*, u32 a0) {
    Count(S_CPool_GetIndex);
    return static_cast<std::uint32_t>(static_cast<CPool*>(self)->GetIndex(abi::Pointer(a0)));
}

u32 __fastcall D_ReferenceList_Add(void* self, void*, u32 a0);
Site S_ReferenceList_Add = { "ReferenceList", "Add", 0x009E6550, 5, { 0xE8, 0x2B, 0xFF, 0xFF, 0xFF }, 1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ReferenceList_Add), KeepMask(&D_ReferenceList_Add) };
u32 __fastcall D_ReferenceList_Add(void* self, void*, u32 a0) {
    Count(S_ReferenceList_Add);
    return abi::Address(ReferenceList::Add(self, a0, ReferenceDeps()));
}

u32 __fastcall D_ReferenceList_Remove(void* self, void*, u32 a0);
Site S_ReferenceList_Remove = { "ReferenceList", "Remove", 0x009E6580, 5, { 0xE8, 0xFB, 0xFE, 0xFF, 0xFF }, 1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_ReferenceList_Remove), KeepMask(&D_ReferenceList_Remove) };
u32 __fastcall D_ReferenceList_Remove(void* self, void*, u32 a0) {
    Count(S_ReferenceList_Remove);
    return abi::Address(ReferenceList::Remove(self, a0, ReferenceDeps()));
}

void __fastcall D_ReferenceList_Enter009E6480(void* self, void*);
Site S_ReferenceList_Enter009E6480 = { "ReferenceList", "Enter009E6480", 0x009E6480, 7, { 0x83, 0x05, 0x5C, 0x95, 0x63, 0x01, 0x01 }, -1, 2, false, nullptr,
    reinterpret_cast<void*>(&D_ReferenceList_Enter009E6480), KeepMask(&D_ReferenceList_Enter009E6480) };
void __fastcall D_ReferenceList_Enter009E6480(void* self, void*) {
    Count(S_ReferenceList_Enter009E6480);
    ReferenceList::Enter009E6480(ReferenceDeps());
}

void __fastcall D_ReferenceList_Leave009E6490(void* self, void*);
Site S_ReferenceList_Leave009E6490 = { "ReferenceList", "Leave009E6490", 0x009E6490, 7, { 0x83, 0x2D, 0x5C, 0x95, 0x63, 0x01, 0x01 }, -1, 2, false, nullptr,
    reinterpret_cast<void*>(&D_ReferenceList_Leave009E6490), KeepMask(&D_ReferenceList_Leave009E6490) };
void __fastcall D_ReferenceList_Leave009E6490(void* self, void*) {
    Count(S_ReferenceList_Leave009E6490);
    ReferenceList::Leave009E6490(ReferenceDeps());
}

u32 __cdecl D_cString_Duplicate(u32 a0);
Site S_cString_Duplicate = { "cString", "Duplicate", 0x0051F940, 5, { 0x57, 0x8B, 0x7C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_cString_Duplicate), KeepMask(&D_cString_Duplicate) };
u32 __cdecl D_cString_Duplicate(u32 a0) {
    Count(S_cString_Duplicate);
    return abi::Address(rage::cString::Duplicate(static_cast<const char*>(abi::Pointer(a0)), StringDeps()));
}

u32 __cdecl D_cString_Hash(u32 a0);
Site S_cString_Hash = { "cString", "Hash", 0x005B4CA0, 6, { 0x8B, 0x54, 0x24, 0x04, 0x8A, 0x0A }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_cString_Hash), KeepMask(&D_cString_Hash) };
u32 __cdecl D_cString_Hash(u32 a0) {
    Count(S_cString_Hash);
    return rage::cString::Hash(static_cast<const char*>(abi::Pointer(a0)));
}

u32 __cdecl H_atStringMap_PrimeSize(Frame& f);
Site S_atStringMap_PrimeSize = { "atStringMap", "PrimeSize", 0x005B4BE0, 5, { 0x66, 0x8B, 0x44, 0x24, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_atStringMap_PrimeSize), 0, true };
u32 __cdecl H_atStringMap_PrimeSize(Frame& f) {
    Count(S_atStringMap_PrimeSize);
    // Solo AX; el resto de EAX, como llegó.
    f.eax = (f.eax & 0xFFFF0000u) | rage::atStringMap::PrimeSize(static_cast<std::uint16_t>(f.args[0]));
    return 0;
}

u32 __fastcall D_atStringBuffer_Append(void* self, void*, u32 a0, u32 a1);
Site S_atStringBuffer_Append = { "atStringBuffer", "Append", 0x005AFFD0, 5, { 0x55, 0x8B, 0x6C, 0x24, 0x0C }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_atStringBuffer_Append), KeepMask(&D_atStringBuffer_Append) };
u32 __fastcall D_atStringBuffer_Append(void* self, void*, u32 a0, u32 a1) {
    Count(S_atStringBuffer_Append);
    return abi::Address(rage::atStringBuffer::Append(self, static_cast<const char*>(abi::Pointer(a0)), static_cast<std::int32_t>(a1), BufferDeps()));
}

u32 __cdecl H_atStringMap_InsertLowercase(Frame& f);
Site S_atStringMap_InsertLowercase = { "atStringMap", "InsertLowercase", 0x00450180, 6, { 0x83, 0xEC, 0x10, 0x56, 0x33, 0xF6 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_atStringMap_InsertLowercase), 0, true };
u32 __cdecl H_atStringMap_InsertLowercase(Frame& f) {
    Count(S_atStringMap_InsertLowercase);
    rage::atStringMap::InsertLowercase(Ptr<const char>(f.edx), Ptr(f.args[0]), f.args[1], MapDeps());
    return 8;
}

u32 __cdecl H_atStringMap_Create(Frame& f);
Site S_atStringMap_Create = { "atStringMap", "Create", 0x00450440, 9, { 0x53, 0x57, 0x6A, 0x0A, 0xE8, 0x97, 0x47, 0x16, 0x00 }, 5, -1, false, nullptr,
    reinterpret_cast<void*>(&H_atStringMap_Create), 0, true };
u32 __cdecl H_atStringMap_Create(Frame& f) {
    Count(S_atStringMap_Create);
    f.eax = rage::atStringMap::Create(Ptr(f.esi), MapDeps());
    return 0;
}

void __stdcall D_atStringMap_Rehash(u32 a0, u32 a1);
Site S_atStringMap_Rehash = { "atStringMap", "Rehash", 0x0051FEF0, 8, { 0x83, 0xEC, 0x08, 0x53, 0x8B, 0x5C, 0x24, 0x10 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_atStringMap_Rehash), KeepMask(&D_atStringMap_Rehash) };
void __stdcall D_atStringMap_Rehash(u32 a0, u32 a1) {
    Count(S_atStringMap_Rehash);
    rage::atStringMap::Rehash(abi::Pointer(a0), static_cast<std::uint16_t>(a1), MapDeps());
}

u32 __stdcall D_atStringMap_NewNode(u32 a0, u32 a1, u32 a2);
Site S_atStringMap_NewNode = { "atStringMap", "NewNode", 0x00520000, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_atStringMap_NewNode), KeepMask(&D_atStringMap_NewNode) };
u32 __stdcall D_atStringMap_NewNode(u32 a0, u32 a1, u32 a2) {
    Count(S_atStringMap_NewNode);
    return abi::Address(rage::atStringMap::NewNode(static_cast<const char* const*>(abi::Pointer(a0)), static_cast<const u32*>(abi::Pointer(a1)), abi::Pointer(a2), MapDeps()));
}

u32 __cdecl H_atStringMap_Insert(Frame& f);
Site S_atStringMap_Insert = { "atStringMap", "Insert", 0x005ADF50, 9, { 0x53, 0x56, 0x8B, 0xF0, 0x66, 0x83, 0x7E, 0x04, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_atStringMap_Insert), 0, true };
u32 __cdecl H_atStringMap_Insert(Frame& f) {
    Count(S_atStringMap_Insert);
    f.eax = U32(rage::atStringMap::Insert(Ptr(f.eax), Ptr<const char* const>(f.args[0]), Ptr<const u32>(f.args[1]), MapDeps()));
    return 8;
}

u32 __cdecl H_atHashTable_Allocate(Frame& f);
Site S_atHashTable_Allocate = { "atHashTable", "Allocate", 0x005A7660, 6, { 0x64, 0xA1, 0x2C, 0x00, 0x00, 0x00 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_atHashTable_Allocate), 0, true };
u32 __cdecl H_atHashTable_Allocate(Frame& f) {
    Count(S_atHashTable_Allocate);
    rage::atHashTable::Allocate(static_cast<std::int32_t>(f.esi), HashDeps());
    return 0;
}

bool __stdcall D_atHashTable_Insert(u32 a0, u32 a1);
Site S_atHashTable_Insert = { "atHashTable", "Insert", 0x005A7720, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_atHashTable_Insert), KeepMask(&D_atHashTable_Insert) };
bool __stdcall D_atHashTable_Insert(u32 a0, u32 a1) {
    Count(S_atHashTable_Insert);
    return rage::atHashTable::Insert(a0, a1, HashDeps());
}

u32 __cdecl H_atStringArray_Fill(Frame& f);
Site S_atStringArray_Fill = { "atStringArray", "Fill", 0x005C9C90, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_atStringArray_Fill), 0, true };
u32 __cdecl H_atStringArray_Fill(Frame& f) {
    Count(S_atStringArray_Fill);
    f.eax = rage::atStringArray::Fill(Ptr(f.esi), Ptr<const void* const>(f.args[0]), ArrayDeps());
    return 4;
}

u32 __fastcall D_atNamedTable_Find(void* self, void*, u32 a0);
Site S_atNamedTable_Find = { "atNamedTable", "Find", 0x005B35B0, 7, { 0x83, 0xEC, 0x10, 0xF6, 0x41, 0x04, 0x02 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_atNamedTable_Find), KeepMask(&D_atNamedTable_Find) };
u32 __fastcall D_atNamedTable_Find(void* self, void*, u32 a0) {
    Count(S_atNamedTable_Find);
    return abi::Address(rage::atNamedTable::Find(self, static_cast<const char*>(abi::Pointer(a0))));
}

u32 __cdecl H_atNamedTable_LowerBound(Frame& f);
Site S_atNamedTable_LowerBound = { "atNamedTable", "LowerBound", 0x005B3BD0, 5, { 0x55, 0x8B, 0x6C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_atNamedTable_LowerBound), 0, true };
u32 __cdecl H_atNamedTable_LowerBound(Frame& f) {
    Count(S_atNamedTable_LowerBound);
    f.eax = U32(rage::atNamedTable::LowerBound(Ptr(f.args[0]), Ptr(f.eax), Ptr<const char* const>(f.args[1])));
    return 0;
}

u32 __fastcall D_datResourceMap_FindOld(void* self, void*, u32 a0);
Site S_datResourceMap_FindOld = { "datResourceMap", "FindOld", 0x0043B470, 5, { 0x0F, 0xB7, 0x01, 0x53, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_datResourceMap_FindOld), KeepMask(&D_datResourceMap_FindOld) };
u32 __fastcall D_datResourceMap_FindOld(void* self, void*, u32 a0) {
    Count(S_datResourceMap_FindOld);
    return static_cast<u32>(rage::datResourceMap::FindOld(self, a0));
}

u32 __fastcall D_datResourceMap_FindNew(void* self, void*, u32 a0);
Site S_datResourceMap_FindNew = { "datResourceMap", "FindNew", 0x0043B4C0, 5, { 0x0F, 0xB7, 0x01, 0x53, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_datResourceMap_FindNew), KeepMask(&D_datResourceMap_FindNew) };
u32 __fastcall D_datResourceMap_FindNew(void* self, void*, u32 a0) {
    Count(S_datResourceMap_FindNew);
    return static_cast<u32>(rage::datResourceMap::FindNew(self, a0));
}

u32 __fastcall D_datResource_GetFixup(void* self, void*, u32 a0);
Site S_datResource_GetFixup = { "datResource", "GetFixup", 0x0043B540, 5, { 0x8B, 0x44, 0x24, 0x04, 0x56 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_datResource_GetFixup), KeepMask(&D_datResource_GetFixup) };
u32 __fastcall D_datResource_GetFixup(void* self, void*, u32 a0) {
    Count(S_datResource_GetFixup);
    return rage::datResource::GetFixup(self, a0, ResourceDeps());
}

u32 __fastcall D_pgBase_DeletingDestructor(void* self, void*, u32 a0);
Site S_pgBase_DeletingDestructor = { "pgBase", "DeletingDestructor", 0x005B4D30, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_pgBase_DeletingDestructor), KeepMask(&D_pgBase_DeletingDestructor) };
u32 __fastcall D_pgBase_DeletingDestructor(void* self, void*, u32 a0) {
    Count(S_pgBase_DeletingDestructor);
    return abi::Address(rage::pgBase::DeletingDestructor(self, a0, BaseDeps()));
}

u32 __fastcall D_pgBase_Constructor(void* self, void*);
Site S_pgBase_Constructor = { "pgBase", "Constructor", 0x005B4D80, 9, { 0x53, 0x8B, 0xD9, 0xC7, 0x03, 0xE8, 0x43, 0xDB, 0x00 }, -1, 5, false, nullptr,
    reinterpret_cast<void*>(&D_pgBase_Constructor), KeepMask(&D_pgBase_Constructor) };
u32 __fastcall D_pgBase_Constructor(void* self, void*) {
    Count(S_pgBase_Constructor);
    return abi::Address(rage::pgBase::Constructor(self, BaseDeps()));
}

void __fastcall D_pgBase_Destructor(void* self, void*);
Site S_pgBase_Destructor = { "pgBase", "Destructor", 0x005B4E00, 6, { 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x04 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&D_pgBase_Destructor), KeepMask(&D_pgBase_Destructor) };
void __fastcall D_pgBase_Destructor(void* self, void*) {
    Count(S_pgBase_Destructor);
    rage::pgBase::Destructor(self, BaseDeps());
}

u32 __cdecl H_datResourceMap_FillPageMap(Frame& f);
Site S_datResourceMap_FillPageMap = { "datResourceMap", "FillPageMap", 0x005B4E30, 5, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, -1, -1, false, nullptr,
    reinterpret_cast<void*>(&H_datResourceMap_FillPageMap), 0, true };
u32 __cdecl H_datResourceMap_FillPageMap(Frame& f) {
    Count(S_datResourceMap_FillPageMap);
    rage::datResourceMap::FillPageMap(Ptr(f.eax), Ptr(f.args[0]));
    return 4;
}

}  // namespace

extern Site* const Batch9Sites[] = {
    &S_engineMemory_New,
    &S_engineMemory_NewFromAllocator18,
    &S_engineMemory_Delete,
    &S_engineMemory_FreeMember00,
    &S_engineMemory_FreeMemberF4,
    &S_engineMemory_FreeMember04,
    &S_datBase_DeletingDestructor,
    &S_engineMemory_Destructor0050E980,
    &S_CPool_New,
    &S_CPool_Sub0041F180,
    &S_CPool_GetAt,
    &S_CPool_Delete00448300,
    &S_CPool_Delete00C79660,
    &S_CPool_Thunk00B25790,
    &S_CPool_GetIndex,
    &S_ReferenceList_Add,
    &S_ReferenceList_Remove,
    &S_ReferenceList_Enter009E6480,
    &S_ReferenceList_Leave009E6490,
    &S_cString_Duplicate,
    &S_cString_Hash,
    &S_atStringMap_PrimeSize,
    &S_atStringBuffer_Append,
    &S_atStringMap_InsertLowercase,
    &S_atStringMap_Create,
    &S_atStringMap_Rehash,
    &S_atStringMap_NewNode,
    &S_atStringMap_Insert,
    &S_atHashTable_Allocate,
    &S_atHashTable_Insert,
    &S_atStringArray_Fill,
    &S_atNamedTable_Find,
    &S_atNamedTable_LowerBound,
    &S_datResourceMap_FindOld,
    &S_datResourceMap_FindNew,
    &S_datResource_GetFixup,
    &S_pgBase_DeletingDestructor,
    &S_pgBase_Constructor,
    &S_pgBase_Destructor,
    &S_datResourceMap_FillPageMap,
};
extern const std::size_t Batch9SiteCount = 40;

}  // namespace reiv::hooks
