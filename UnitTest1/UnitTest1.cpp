#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab10_2A/lab102A.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			const int N = 3;
			Student p[N] = {
				{ "Kovalenko", 2, INF, 5, 5, 5 },
				{ "Petrenko",  1, CS,  3, 3, 3 },
				{ "Ivanenko",  3, ME,  4, 4, 4 } 
			};

			Sort(p, N);
	
			int index = BinSearch(p, N, "Ivanenko", 4.0, 4);

			Assert::AreEqual(1, index);
		}
	};
}
