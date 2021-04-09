#pragma once
#include <Windows.h>
#include <vector>

class MemMan
{
public:
	MemMan();
	~MemMan();
	template <class val>
	val read(uintptr_t addr)
	{
		val x;
		ReadProcessMemory(handle, (LPBYTE*)addr, &x, sizeof(x), NULL);
		return x;
	}
	template <class val>
	val write(uintptr_t addr, val x)
	{
		WriteProcessMemory(handle, (LPBYTE*)addr, &x, sizeof(x), NULL);
		return x;
	}

	uintptr_t get_process(const wchar_t*);
	uintptr_t get_module(uintptr_t, const wchar_t*);
	uintptr_t get_address(uintptr_t, std::vector<uintptr_t>);
	
private:
	HANDLE handle;

};