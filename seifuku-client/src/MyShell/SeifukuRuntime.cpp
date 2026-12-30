#include <windows.h>
#include <stdlib.h>
#include "SeifukuRuntime.h"

static void __cdecl SeifukuInvalidParameter ( const wchar_t* , const wchar_t* , const wchar_t* ,
											  unsigned int , uintptr_t )
{
	ULONG_PTR args[2] = { 0, 0 };
	RaiseException ( EXCEPTION_ACCESS_VIOLATION, 0, 2, args );
}

void SeifukuRuntimeFaultsLikeVc6 ( void )
{
	_set_invalid_parameter_handler ( SeifukuInvalidParameter );
}
