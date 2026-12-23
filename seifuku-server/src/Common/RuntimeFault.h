#ifndef	RUNTIMEFAULT_H
#define RUNTIMEFAULT_H

#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

inline void __cdecl RuntimeFaultHandler(const wchar_t* , const wchar_t* , const wchar_t* , unsigned int , uintptr_t )
{
	ULONG_PTR	args[2] = { 0, 0 };
	::RaiseException(EXCEPTION_ACCESS_VIOLATION, 0, 2, args);
}

inline void	RuntimeFaultInstall()
{
	_set_invalid_parameter_handler(RuntimeFaultHandler);
	_set_printf_count_output(1);
}

#endif
