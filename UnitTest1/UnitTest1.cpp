#include "pch.h"
#include "CppUnitTest.h"
#include "../LR10.2/LR10.2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			vector<string> lines = { "Apple banana cat" };
			int result = findShortestWordLength(lines);
			Assert::AreEqual(3, result);
		}
	};
}
