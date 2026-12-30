#include "CppUnitTest.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "SeifukuRuntime.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	struct HandlerScope
	{
		_invalid_parameter_handler old;
		HandlerScope() { old = _get_invalid_parameter_handler(); SeifukuRuntimeFaultsLikeVc6(); }
		~HandlerScope() { _set_invalid_parameter_handler(old); }
	};

	int CloseIt(FILE* volatile fp) { return fclose(fp); }
	int NumberOf(const char* volatile psz) { return atoi(psz); }
	FILE* OpenIt(const char* pszMode) { return fopen("seifuku_no_such_file", pszMode); }

	DWORD FaultCodeOf(void (*call)())
	{
		DWORD code = 0;
		__try { call(); }
		__except (code = GetExceptionCode(), EXCEPTION_EXECUTE_HANDLER) { }
		return code;
	}
}

TEST_CLASS(SeifukuRuntimeTests)
{
public:
	TEST_METHOD(ANullStreamIsAFaultTheGuardCatches)
	{
		HandlerScope scope;
		bool bCaught = false, bAfter = false;
		try { CloseIt(NULL); bAfter = true; }
		catch (...) { bCaught = true; }
		Assert::IsTrue(bCaught, L"the guard catches it");
		Assert::IsFalse(bAfter, L"and the statements after the call do not run, as after the original's fault");
	}

	TEST_METHOD(TheFaultIsAnAccessViolation)
	{
		HandlerScope scope;
		Assert::AreEqual<DWORD>(EXCEPTION_ACCESS_VIOLATION, FaultCodeOf([]() { CloseIt(NULL); }));
		Assert::AreEqual<DWORD>(EXCEPTION_ACCESS_VIOLATION, FaultCodeOf([]() { NumberOf(NULL); }));
		Assert::AreEqual<DWORD>(EXCEPTION_ACCESS_VIOLATION, FaultCodeOf([]() { OpenIt("rb++"); }));
		Assert::AreEqual<DWORD>(0, FaultCodeOf([]() { Assert::IsNull(OpenIt("rb")); Assert::AreEqual(12, NumberOf("12")); }));
	}
};
