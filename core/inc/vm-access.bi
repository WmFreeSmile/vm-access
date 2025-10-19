#pragma once

#include once "windows.bi"

extern "C"

type ProcessInfo
    pid as DWORD
    state as DWORD
    name_ as zstring * 256
end type

type ProcessInfoList
    count as long
    list as ProcessInfo ptr
end type

declare function VA_init cdecl(pid as DWORD) as BOOL
declare function VA_EnumProcess cdecl(allocator as function cdecl(count as integer) as any ptr, processList as ProcessInfoList ptr) as DWORD
declare function VA_GetModuleBaseAddress cdecl(pid as DWORD, moduleName as zstring ptr) as ULONG64
declare function VA_GetProcAddress cdecl(pid as DWORD, moduleName as zstring ptr, funcName as zstring ptr) as LONG64
declare function VA_ReadMemory cdecl(pid as DWORD, addrs as ULONG64, pb as PBYTE, size as DWORD) as BOOL
declare function VA_WriteMemory cdecl(pid as DWORD, addrs as ULONG64, pb as PBYTE, size as DWORD) as BOOL

end extern
