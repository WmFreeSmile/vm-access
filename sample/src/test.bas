#include once "../core/inc/vm-access.bi"

#include once "win/tlhelp32.bi"

declare sub enter()

enter()

function GetVmxPid() as DWORD
	dim hSnapshot as HANDLE = CreateToolhelp32Snapshot(TH32CS_SNAPALL,0)
	
	if hSnapshot = INVALID_HANDLE_VALUE then
		return 0
	end if
	
	dim result as DWORD
	dim pe32 as PROCESSENTRY32A
	pe32.dwSize = sizeof(PROCESSENTRY32A)
	
	dim bHas as WINBOOL = Process32FirstA(hSnapshot, @pe32)
	
	while bHas
		if pe32.szExeFile = "vmware-vmx.exe" then
			result = pe32.th32ProcessID
			exit while
		end if
		
		bHas = Process32NextA(hSnapshot, @pe32)
	wend
	
	CloseHandle (hSnapshot)
	function = result
end function

sub enter()
    dim vmx_pid as DWORD
	
	vmx_pid = GetVmxPid()
	
	if vmx_pid < 4 then
		print "vmx not found"
		return
	end if
	
    if VA_init(vmx_pid) = 0 then
        print "failed to init"
        return
	end if
    
	dim pid as DWORD = 1928
	dim addr as ULONG64 = 4985008
	dim value as DWORD = 0
	
	VA_ReadMemory(pid,addr,cast(PBYTE,@value), sizeof(DWORD))
	
	print value
	sleep
	
end sub
