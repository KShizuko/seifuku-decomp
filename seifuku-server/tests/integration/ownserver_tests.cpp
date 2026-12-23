#include "CppUnitTest.h"
#include "ownserver.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(OwnServerTests)
{
public:
	TEST_METHOD(OnlyOurDataFolderIsOurs)
	{
		std::string strOurs = OwnDataDir();
		Assert::IsTrue(strOurs.size() > 8 && strOurs.substr(strOurs.size() - 8) == "\\db\\data");
		std::string strSlashes = strOurs + "\\", strUpper = strOurs;
		for(size_t i = 0; i < strSlashes.size(); i++)
			if(strSlashes[i] == '\\')
				strSlashes[i] = '/';
		::CharUpperBuffA(&strUpper[0], (DWORD)strUpper.size());
		Assert::IsTrue(IsSameDataDir(strOurs, strOurs));
		Assert::IsTrue(IsSameDataDir(strOurs + "\\", strOurs));
		Assert::IsTrue(IsSameDataDir(strSlashes, strOurs));
		Assert::IsTrue(IsSameDataDir(strUpper, strOurs));

		Assert::IsFalse(IsSameDataDir("C:\\other-server\\db\\data\\", strOurs));
		Assert::IsFalse(IsSameDataDir(strOurs + "2", strOurs));
		Assert::IsFalse(IsSameDataDir(strOurs + "\\cq", strOurs));
		Assert::IsFalse(IsSameDataDir("", strOurs));
		Assert::IsFalse(IsSameDataDir("", ""));
	}
};
