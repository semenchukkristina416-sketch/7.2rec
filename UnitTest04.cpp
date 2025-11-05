#include "pch.h"
#include "CppUnitTest.h"
#include "../7.2rec/7.2rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestFindAndSwap)
		{
			const int n = 3;
			int** a = new int* [n];
			for (int i = 0; i < n; i++)
				a[i] = new int[n];

			// Створюємо матрицю вручну
			int temp[3][3] = {
				{ 1, 9, 2 },
				{ -5, 3, 4 },
				{ 7, 8, -6 }
			};
			for (int i = 0; i < n; i++)
				for (int j = 0; j < n; j++)
					a[i][j] = temp[i][j];

			int sum = 0, maxAbove = 0, minBelow = 0;

			FindAndSwap(a, n, sum, maxAbove, minBelow);

			Assert::AreEqual(9, maxAbove);
			Assert::AreEqual(-5, minBelow);
			Assert::AreEqual(4, sum);

			for (int i = 0; i < n; i++)
				delete[] a[i];
			delete[] a;
		}
	};
}

