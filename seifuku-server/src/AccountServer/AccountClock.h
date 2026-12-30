#ifndef	ACCOUNTCLOCK_H
#define ACCOUNTCLOCK_H

#include <time.h>

clock_t	AccountClock();
clock_t	AccountClockFromCount(__int64 i64Count, __int64 i64Frequency);

#define	clock	AccountClock

inline unsigned long	ClockElapsed(time_t tStamp, clock_t tNow)	{ unsigned long ul = (unsigned long)tNow - (unsigned long)tStamp; return ul > 0xFFFFFFFFul - 3600000ul ? 0 : ul; }
inline bool			ClockReached(time_t tWhen, clock_t tNow)	{ return (long)((unsigned long)tNow - (unsigned long)tWhen) >= 0; }
inline unsigned long	ClockElapsed(time_t tStamp)		{ return ClockElapsed(tStamp, clock()); }
inline bool			ClockReached(time_t tWhen)		{ return ClockReached(tWhen, clock()); }

#endif
