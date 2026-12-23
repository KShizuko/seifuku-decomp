#include "CppUnitTest.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <crtdbg.h>
#include "RuntimeFault.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	template <class T> T Hidden(T v) { static volatile int s_nZero = 0; return s_nZero ? T() : v; }

	DWORD CodeOfTheFault()
	{
		DWORD dwCode = 0;
		__try { RuntimeFaultHandler(NULL, NULL, NULL, 0, 0); }
		__except (dwCode = GetExceptionCode(), EXCEPTION_EXECUTE_HANDLER) { }
		return dwCode;
	}
	struct Installed
	{
		_invalid_parameter_handler	m_pOld;
		int							m_nOldMode;
		int							m_nOldCount;
		Installed()
		{
			m_pOld = _set_invalid_parameter_handler(NULL);
			m_nOldMode = _CrtSetReportMode(_CRT_ASSERT, 0);
			m_nOldCount = _get_printf_count_output();
			RuntimeFaultInstall();
		}
		~Installed() { _set_invalid_parameter_handler(m_pOld); _CrtSetReportMode(_CRT_ASSERT, m_nOldMode); _set_printf_count_output(m_nOldCount); }
	};
}

TEST_CLASS(RuntimeFaultTests)
{
public:
	TEST_METHOD(InstallsTheHandler)
	{
		Installed x;
		Assert::IsTrue(_get_invalid_parameter_handler() == RuntimeFaultHandler);
	}

	TEST_METHOD(ANullStringFaultsIntoTheCatch)
	{
		Installed x;
		bool bCaught = false;
		try { atoi(Hidden<const char*>(NULL)); } catch (...) { bCaught = true; }
		Assert::IsTrue(bCaught, L"atoi(NULL)");
		bCaught = false;
		try { _stricmp(Hidden<const char*>(NULL), "a"); } catch (...) { bCaught = true; }
		Assert::IsTrue(bCaught, L"_stricmp(NULL, ..)");
		bCaught = false;
		char sz[16];
		try { sprintf(sz, Hidden<const char*>(NULL)); } catch (...) { bCaught = true; }
		Assert::IsTrue(bCaught, L"sprintf(buf, NULL)");
	}

	TEST_METHOD(ANullStreamFaultsIntoTheCatch)
	{
		Installed x;
		bool bCaught = false;
		try { fclose(Hidden<FILE*>(NULL)); } catch (...) { bCaught = true; }
		Assert::IsTrue(bCaught, L"fclose(NULL)");
		bCaught = false;
		char sz[16];
		try { fgets(sz, 16, Hidden<FILE*>(NULL)); } catch (...) { bCaught = true; }
		Assert::IsTrue(bCaught, L"fgets(.., NULL)");
	}

	TEST_METHOD(ANullTimeFaultsIntoTheCatch)
	{
		Installed x;
		bool bCaught = false;
		try { localtime(Hidden<time_t*>(NULL)); } catch (...) { bCaught = true; }
		Assert::IsTrue(bCaught, L"localtime(NULL)");
	}

	TEST_METHOD(PercentNStoresTheCount)
	{
		Installed x;
		Assert::AreEqual(1, _get_printf_count_output());
		int n = -1;
		char sz[32];
		int nRet = sprintf(sz, Hidden<const char*>("ab%ncd"), &n);
		Assert::AreEqual(4, nRet);
		Assert::AreEqual("abcd", sz);
		Assert::AreEqual(2, n);
	}
	TEST_METHOD(TheFaultIsAnAccessViolation)
	{
		Assert::AreEqual((DWORD)EXCEPTION_ACCESS_VIOLATION, CodeOfTheFault());
	}

	TEST_METHOD(TheRuntimeGoesOnWorking)
	{
		Installed x;
		for (int i = 0; i < 3; i++)
		{
			try { fputs("x", Hidden<FILE*>(NULL)); } catch (...) { }
			try { atoi(Hidden<const char*>(NULL)); } catch (...) { }
		}
		char sz[32];
		sprintf(sz, "%d %s", 42, "ok");
		Assert::AreEqual("42 ok", sz);
		Assert::AreEqual(17, atoi("17"));
		Assert::AreEqual(0, _stricmp("a", "A"));
		time_t t = 1200000000;
		Assert::IsNotNull(localtime(&t));
	}
};
