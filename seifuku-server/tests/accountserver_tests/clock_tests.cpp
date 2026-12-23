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
