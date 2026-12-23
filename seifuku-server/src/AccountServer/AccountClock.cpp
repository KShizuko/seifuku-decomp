#include <windows.h>
#include "AccountClock.h"

#undef	clock

static __int64	s_i64Frequency	= 0;
static __int64	s_i64Start		= 0;

static void	TakeStart()
{
	LARGE_INTEGER	liFrequency, liNow;
	::QueryPerformanceFrequency(&liFrequency);
	::QueryPerformanceCounter(&liNow);

	__int64		i64Lived = 0;
	FILETIME	ftCreate, ftExit, ftKernel, ftUser, ftNow;
	if(::GetProcessTimes(::GetCurrentProcess(), &ftCreate, &ftExit, &ftKernel, &ftUser))
	{
		::GetSystemTimeAsFileTime(&ftNow);
		i64Lived	= (((__int64)ftNow.dwHighDateTime << 32) | ftNow.dwLowDateTime)
					- (((__int64)ftCreate.dwHighDateTime << 32) | ftCreate.dwLowDateTime);
		if(i64Lived < 0)
			i64Lived = 0;
	}

	s_i64Start		= liNow.QuadPart - (i64Lived / 10000000) * liFrequency.QuadPart - (i64Lived % 10000000) * liFrequency.QuadPart / 10000000;
	s_i64Frequency	= liFrequency.QuadPart;
}

static struct CAccountClockStart { CAccountClockStart() { if(!s_i64Frequency) TakeStart(); } }	s_objStart;

clock_t	AccountClockFromCount(__int64 i64Count, __int64 i64Frequency)
{
	__int64	i64Milli = (i64Count / i64Frequency) * CLOCKS_PER_SEC + (i64Count % i64Frequency) * CLOCKS_PER_SEC / i64Frequency;
	return (clock_t)(unsigned long)i64Milli;
}

clock_t	AccountClock()
{
	if(!s_i64Frequency)
		TakeStart();

	LARGE_INTEGER	liNow;
	::QueryPerformanceCounter(&liNow);
	return AccountClockFromCount(liNow.QuadPart - s_i64Start, s_i64Frequency);
}
