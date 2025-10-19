#pragma once
#include <windows.h>
#include <string>
#include <vector>

struct ProcessInfo{
    DWORD pid;
    DWORD state;
    char name[256];
};

struct ProcessInfoList{
    int count;
    ProcessInfo* list;
};

extern "C" BOOL VA_ReadRegistryValue(const char* regPath,void* (*allocator)(size_t count), char** outputValue);
extern "C" BOOL VA_init(DWORD pid);
extern "C" DWORD VA_EnumProcess(void *(*allocator)(size_t count), ProcessInfoList *processList);
extern "C" ULONG64 VA_GetModuleBaseAddress(DWORD pid, const char* moduleName);
extern "C" LONG64 VA_GetProcAddress(DWORD pid, const char* moduleName, const char* funcName);
extern "C" BOOL VA_ReadMemory(DWORD pid, ULONG64 addrs, PBYTE pb, DWORD size);
extern "C" BOOL VA_WriteMemory(DWORD pid, ULONG64 addrs, PBYTE pb, DWORD size);
