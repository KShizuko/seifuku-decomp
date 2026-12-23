#include "CppUnitTest.h"
#include <string.h>
#include "RuntimeNumber.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(RuntimeNumberTests)
{
public:
	TEST_METHOD(InsideTheRange)
	{
		Assert::AreEqual(0L, RuntimeAtol("0"));
		Assert::AreEqual(12L, RuntimeAtol("12"));
		Assert::AreEqual(-12L, RuntimeAtol("-12"));
		Assert::AreEqual(5L, RuntimeAtol("+5"));
		Assert::AreEqual(2147483647L, RuntimeAtol("2147483647"));
		Assert::AreEqual((long)0x80000000, RuntimeAtol("-2147483648"));
		Assert::AreEqual(7L, RuntimeAtol("0000000007"));
		Assert::AreEqual(12, RuntimeAtoi("12abc"));
		Assert::AreEqual(0, RuntimeAtoi(""));
		Assert::AreEqual(0, RuntimeAtoi("abc"));
		Assert::AreEqual(0, RuntimeAtoi("-"));
		Assert::AreEqual(0, RuntimeAtoi("0x10"));
		Assert::AreEqual(1, RuntimeAtoi("1 2"));
	}

	TEST_METHOD(PastTheRangeItWraps)
	{
		Assert::AreEqual((long)0x80000000, RuntimeAtol("2147483648"));
		Assert::AreEqual((long)0xB2D05E00, RuntimeAtol("3000000000"));
		Assert::AreEqual(-1L, RuntimeAtol("4294967295"));
		Assert::AreEqual(-7L, RuntimeAtol("4294967289"));
		Assert::AreEqual(0L, RuntimeAtol("4294967296"));
		Assert::AreEqual(1L, RuntimeAtol("4294967297"));
		Assert::AreEqual(1215752191L, RuntimeAtol("99999999999"));
		Assert::AreEqual(-1215752191L, RuntimeAtol("-99999999999"));
		Assert::AreEqual(1312754386L, RuntimeAtol("123456789012345678901234567890"));
		Assert::AreEqual(2147483647L, RuntimeAtol("-2147483649"));
		Assert::AreEqual((int)0xB2D05E00, RuntimeAtoi("3000000000"));
		Assert::AreEqual(3000000000UL, (unsigned long)RuntimeAtol("3000000000"));
	}

	TEST_METHOD(WhiteSpaceAndHighBytes)
	{
		Assert::AreEqual(12, RuntimeAtoi("  12"));
		Assert::AreEqual(7, RuntimeAtoi("\t\n\v\f\r 7"));
		Assert::AreEqual(-3, RuntimeAtoi(" \t-3"));
		Assert::AreEqual(0, RuntimeAtoi("- 3"));
		Assert::AreEqual(0, RuntimeAtoi("+-3"));
		Assert::AreEqual(0, RuntimeAtoi("\x81\x40""12"));
		Assert::AreEqual(0, RuntimeAtoi("\xA0""12"));
		Assert::AreEqual(1, RuntimeAtoi("1\xB5"));
	}

	TEST_METHOD(SixtyFourBits)
	{
		Assert::IsTrue(RuntimeAtoi64("4294967296") == 4294967296LL);
		Assert::IsTrue(RuntimeAtoi64("347859950814") == 347859950814LL);
		Assert::IsTrue(RuntimeAtoi64("9223372036854775807") == 9223372036854775807LL);
		Assert::IsTrue(RuntimeAtoi64("9223372036854775808") == (__int64)0x8000000000000000ULL);
		Assert::IsTrue(RuntimeAtoi64("18446744073709551616") == 0);
		Assert::IsTrue((unsigned __int64)RuntimeAtoi64("99999999999999999999") == 7766279631452241919ULL);
		Assert::IsTrue(RuntimeAtoi64("-5") == -5);
		Assert::IsTrue(RuntimeAtoi64("  +5x") == 5);
	}

	TEST_METHOD(FloatToIntKeepsTheLowBits)
	{
		volatile double d;
		d = 2.5;			Assert::AreEqual(2, RuntimeFtol(d));
		d = -2.5;			Assert::AreEqual(-2, RuntimeFtol(d));
		d = 2147483647.0;	Assert::AreEqual(2147483647, RuntimeFtol(d));
		d = -2147483648.0;	Assert::AreEqual((int)0x80000000, RuntimeFtol(d));

		d = 2147483648.0;	Assert::AreEqual((int)0x80000000, RuntimeFtol(d));
		d = 3e9;			Assert::AreEqual((int)0xB2D05E00, RuntimeFtol(d));
		d = 4294967295.0;	Assert::AreEqual(-1, RuntimeFtol(d));
		d = 4294967296.0;	Assert::AreEqual(0, RuntimeFtol(d));
		d = 1e10;			Assert::AreEqual((int)0x540BE400, RuntimeFtol(d));
		d = -3e9;			Assert::AreEqual((int)0x4D2FA200, RuntimeFtol(d));
		volatile float f = 3e9f;
		Assert::AreEqual((int)0xB2D05E00, RuntimeFtol(f));
		Assert::AreEqual(3000000000UL, (unsigned long)RuntimeFtol(f));
	}

	TEST_METHOD(SitesCallThem)
	{
		int (*pfnI)(const char*) = atoi;
		long (*pfnL)(const char*) = atol;
		__int64 (*pfn64)(const char*) = _atoi64;
		Assert::IsTrue(pfnI == RuntimeAtoi && pfnL == RuntimeAtol && pfn64 == RuntimeAtoi64);
		Assert::AreEqual(-7, atoi("4294967289"));
	}
};
