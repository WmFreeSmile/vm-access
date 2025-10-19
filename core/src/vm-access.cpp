
//兼容MSVC
#ifndef _SAL_H_

#define _SAL_H_
#define _In_
#define _Out_
#define _In_opt_
#define _Out_opt_
#define _Check_return_
#define _Check_return_opt_
#define _Post_ptr_invalid_
#define _Frees_ptr_opt_
#define _Printf_format_string_
#define _In_z_

#endif  // _SAL_H_

#include "../inc/vmmdll.h"
#include "../inc/vm-access.h"
//#include "assist.h"
#include <string>
#include <iostream>


VMM_HANDLE hVMM;

// WideToConsoleA 用于将宽字符串（WCHAR*）转换为多字节字符串（char*）
std::string WideToConsoleA(const WCHAR* wstr) {
    int len = WideCharToMultiByte(CP_ACP, 0, wstr, -1, NULL, 0, NULL, NULL);
    if (len <= 0) return "";
    std::string str(len, 0);
    WideCharToMultiByte(CP_ACP, 0, wstr, -1, &str[0], len, NULL, NULL);
    return str;
}

// Utf8ToConsoleEncoding 用于将 UTF-8 转换为控制台编码
std::string Utf8ToConsoleEncoding(const char* utf8str) {
    int wlen = MultiByteToWideChar(CP_UTF8, 0, utf8str, -1, NULL, 0);
    if (wlen <= 0) return "";
    std::wstring wstr(wlen, 0);
    MultiByteToWideChar(CP_UTF8, 0, utf8str, -1, &wstr[0], wlen);
    return WideToConsoleA(wstr.c_str());  // 复用上面的函数
}

// 读取特定注册表键值的函数
extern "C" BOOL VA_ReadRegistryValue(const char* regPath,void* (*allocator)(size_t count) , char** outputValue)
{
	// 分配缓冲区（一般注册表产品名不会很长），按字节数
	std::vector<BYTE> buf(4096);
	DWORD cb = (DWORD)buf.size();
	DWORD dwType = 0;
	std::string result;

	BOOL ok = VMMDLL_WinReg_QueryValueExU(hVMM, regPath, &dwType, buf.data(), &cb);
	if (!ok) {
		return FALSE;
	}

	// 根据注册表类型解析并存储结果
	if ((dwType == REG_SZ || dwType == REG_EXPAND_SZ) && cb >= 2) {
		// buf 中通常为 UTF-16 LE (wchar_t) 字节序列
		const wchar_t* wval = reinterpret_cast<const wchar_t*>(buf.data());
		
		result = WideToConsoleA(wval);
		
		*outputValue = (char*)allocator(result.size() + 1);
		memcpy(*outputValue, result.data(), result.size());
		*outputValue[result.size()]='\0';
		
		return TRUE;
	}
	else if (dwType == REG_MULTI_SZ && cb >= 2) {
		// 多字符串（双零结尾），仅演示第一个字符串
		const wchar_t* wval = reinterpret_cast<const wchar_t*>(buf.data());
		result = WideToConsoleA(wval);
		
		*outputValue = (char*)allocator(result.size() + 1);
		memcpy(*outputValue, result.data(), result.size());
		*outputValue[result.size()]='\0';
		
		return TRUE;
	}
	else if (dwType == REG_BINARY) {
		result = "binary data (bytes=" + std::to_string(cb) + "): ";

		// 只显示前一部分数据以避免字符串过长
		DWORD displayCount = (cb > 64) ? 64 : cb;
		for (DWORD i = 0; i < displayCount; ++i) {
			char hex[4];
			sprintf_s(hex, sizeof(hex), "%02X ", buf[i]);
			result += hex;
		}
		if (cb > displayCount) {
			result += "...";
		}
		
		*outputValue = (char*)allocator(result.size() + 1);
		memcpy(*outputValue, result.data(), result.size());
		*outputValue[result.size()]='\0';
		
		return TRUE;
	}
	else {
		// 兜底：尝试把缓冲当作 UTF-8 输出
		result = std::string(reinterpret_cast<char*>(buf.data()), cb);
		
		*outputValue = (char*)allocator(result.size() + 1);
		memcpy(*outputValue, result.data(), result.size());
		*outputValue[result.size()]='\0';
		
		return TRUE;
	}
}


extern "C" BOOL VA_init(DWORD pid)
{
	const char* argv[] = { "", "-device", "vmware://id=" };
	std::string idArg = "vmware://id=" + std::to_string(pid);
	argv[2] = idArg.c_str();

	hVMM = VMMDLL_Initialize(sizeof(argv) / sizeof(LPSTR), (LPCSTR*)argv);
	if (!hVMM) {
		return false;
	}
	return true;

}

extern "C" DWORD VA_EnumProcess(void* (*allocator)(size_t count),ProcessInfoList* processList)
{
	BOOL result;
	DWORD i, cProcessInformation = 0;
	PVMMDLL_PROCESS_INFORMATION pProcessInformationAll = NULL;
	PVMMDLL_PROCESS_INFORMATION p;

	result = VMMDLL_ProcessGetInformationAll(hVMM, &pProcessInformationAll, &cProcessInformation);
	if (!result) {
		VMMDLL_Close(hVMM);
		return 1;
	}

	processList->count = cProcessInformation;
	processList->list = (ProcessInfo*)allocator(cProcessInformation * sizeof(ProcessInfo));
	
	for (i = 0; i < cProcessInformation; i++) {
		p = &pProcessInformationAll[i];
		std::string name = Utf8ToConsoleEncoding(p->szNameLong);

		memcpy(&processList->list[i].name,name.data(),name.size());
		processList->list[i].name[name.size()]='\0';
		processList->list[i].pid = p->dwPID;
	}

	return cProcessInformation;
}

extern "C" ULONG64 VA_GetModuleBaseAddress(DWORD pid, const char* moduleName)
{
	ULONG64 addrs = VMMDLL_ProcessGetModuleBaseU(hVMM, pid, moduleName);
	return addrs;
}

extern "C" LONG64 VA_GetProcAddress(DWORD pid, const char* moduleName, const char* funcName)
{
	ULONG64 addrs = VMMDLL_ProcessGetProcAddressU(hVMM, pid, moduleName, funcName);
	return addrs;
}

extern "C" BOOL VA_ReadMemory(DWORD pid, ULONG64 addrs, PBYTE pb, DWORD size)
{
	return VMMDLL_MemRead(hVMM, pid, addrs, pb, size);
}

extern "C" BOOL VA_WriteMemory(DWORD pid, ULONG64 addrs, PBYTE pb, DWORD size)
{
	return VMMDLL_MemWrite(hVMM, pid, addrs, pb, size);
}
