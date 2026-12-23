#ifndef	ACCOUNTCLOCK_H
#define ACCOUNTCLOCK_H

#include <time.h>

clock_t	AccountClock();
clock_t	AccountClockFromCount(__int64 i64Count, __int64 i64Frequency);

#define	clock	AccountClock

#endif
