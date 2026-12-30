#include "StdAfx.h"
#include "CppUnitTest.h"
#include "AccountClock.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	const __int64 FREQ = 10000000;
	__int64 Ticks(__int64 nMilli) { return nMilli * (FREQ / 1000); }
}

TEST_CLASS(AccountClockTests)
{
public:
	TEST_METHOD(CountsMilliseconds)
	{
		Assert::AreEqual(1000, (int)CLOCKS_PER_SEC);
		Assert::AreEqual(0L, (long)AccountClockFromCount(0, FREQ));
		Assert::AreEqual(1000L, (long)AccountClockFromCount(FREQ, FREQ));
		Assert::AreEqual(1L, (long)AccountClockFromCount(Ticks(1), FREQ));
		Assert::AreEqual(0L, (long)AccountClockFromCount(Ticks(1) - 1, FREQ));
		Assert::AreEqual(86400000L, (long)AccountClockFromCount(Ticks(86400000), FREQ));
		Assert::AreEqual(2500L, (long)AccountClockFromCount(8250, 3300));
	}

	TEST_METHOD(WrapsAndNeverSticks)
	{
		Assert::AreEqual(2147483647L, (long)AccountClockFromCount(Ticks(2147483647LL), FREQ));
		long a = AccountClockFromCount(Ticks(2147483648LL), FREQ);
		long b = AccountClockFromCount(Ticks(2147483649LL), FREQ);
		long c = AccountClockFromCount(Ticks(2147483648LL + 30000), FREQ);
		Assert::AreEqual((long)0x80000000, a);
		Assert::AreEqual((long)0x80000001, b);
		Assert::AreNotEqual(-1L, a);
		Assert::AreEqual(30000L, c - a);
		Assert::AreEqual(-1L, (long)AccountClockFromCount(Ticks(4294967295LL), FREQ));
		Assert::AreEqual(0L, (long)AccountClockFromCount(Ticks(4294967296LL), FREQ));
		Assert::AreEqual(5L, (long)AccountClockFromCount(Ticks(4294967296LL * 3 + 5), FREQ));
		long before = AccountClockFromCount(Ticks(2147483647LL - 10), FREQ), after = AccountClockFromCount(Ticks(2147483647LL + 15), FREQ);
		Assert::AreEqual(25L, (long)((unsigned long)after - (unsigned long)before));
	}

	TEST_METHOD(YearsOfTicks)
	{
		__int64 nMilli = 10LL * 365 * 86400 * 1000;
		Assert::AreEqual((long)(unsigned long)nMilli, (long)AccountClockFromCount(Ticks(nMilli), FREQ));
		Assert::AreEqual((long)(unsigned long)nMilli, (long)AccountClockFromCount(nMilli * 3579, 3579000));
	}

	TEST_METHOD(DeadlinesAcrossBothWraps)
	{
		auto old = [](long stamp, long n, long now) { return now >= (long)((unsigned long)stamp + (unsigned long)n); };
		const long N = 30000;
		const unsigned long wraps[2] = { 0x80000000ul, 0ul };
		for(int w = 0; w < 2; w++)
		{
			for(unsigned long before = 1000; before <= 60000; before += 59000)
			{
				const long stamp = (long)(wraps[w] - before);
				const long justBefore = (long)((unsigned long)stamp + N - 1), due = (long)((unsigned long)stamp + N), late = (long)(wraps[w] + 60000);
				Assert::AreEqual((unsigned long)N - 1, ClockElapsed(stamp, justBefore));
				Assert::AreEqual((unsigned long)N, ClockElapsed(stamp, due));
				Assert::AreEqual(before + 60000, ClockElapsed(stamp, late));
				Assert::IsFalse(ClockReached(due, justBefore));
				Assert::IsTrue(ClockReached(due, due));
				Assert::IsTrue(ClockReached(due, late));
			}
		}
		Assert::IsFalse(old((long)(0x80000000ul - 60000), N, (long)(0x80000000ul + 60000)));
		Assert::IsTrue(old((long)(0x80000000ul - 1000), N, (long)(0x80000000ul - 999)));
	}

	TEST_METHOD(DeadlineLimits)
	{
		Assert::AreEqual(0ul, ClockElapsed(5000, 4000));
		Assert::AreEqual(0x80000005ul, ClockElapsed(0, (clock_t)0x80000005ul));
		Assert::IsFalse(ClockReached(0x7FFF0000, 0));
		const clock_t t = clock();
		Assert::IsTrue(ClockElapsed(t - 5000) >= 5000 && ClockElapsed(t - 5000) < 10000);
		Assert::IsFalse(ClockReached(t + 60000));
		Assert::IsTrue(ClockReached(t - 1));
	}

	TEST_METHOD(SitesCallIt)
	{
		clock_t (*pfn)() = clock;
		Assert::IsTrue(pfn == AccountClock);
		long a = clock();
		::Sleep(60);
		long b = clock();
		Assert::IsTrue(a >= 0, L"the test host has not run this process for 24.8 days");
		Assert::IsTrue(b - a >= 40 && b - a < 5000);
	}
};
