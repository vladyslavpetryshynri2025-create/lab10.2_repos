#include "pch.h"
#include "CppUnitTest.h"
#include "../pr10.2/pr10.2.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestSortFunction_ComplexOrder)
		{
			const int N = 3;
			Student* p = new Student[N];

			p[0].prizv = "Бойко";
			p[0].kurs = 2;
			p[0].specialty = IT;
			p[0].physics = 5; p[0].math = 5; p[0].inform = 5;

			p[1].prizv = "Шевченко";
			p[1].kurs = 1;
			p[1].specialty = ME;
			p[1].physics = 4; p[1].math = 4; p[1].inform = 4;

			p[2].prizv = "Бойко";
			p[2].kurs = 2;
			p[2].specialty = KN;
			p[2].physics = 3; p[2].math = 3; p[2].inform = 3;

			Sort(p, N);

			string expectedFirst = "Шевченко";
			string expectedSecond = "Бойко";
			Specialty expectedSpecSecond = KN;
			Specialty expectedSpecThird = IT;

			Assert::AreEqual(expectedFirst, p[0].prizv, L"Перший елемент має бути Шевченко (найменший курс)");
			Assert::AreEqual(expectedSecond, p[1].prizv, L"Другий елемент має бути Бойко");
			Assert::AreEqual((int)expectedSpecSecond, (int)p[1].specialty, L"У другого має бути спец. KN (0)");
			Assert::AreEqual((int)expectedSpecThird, (int)p[2].specialty, L"У третього має бути спец. IT (1)");

			delete[] p;
		}

		TEST_METHOD(TestBinSearch_FoundAndNotFound)
		{
			const int N = 3;
			Student* p = new Student[N];

			p[0].prizv = "Шевченко";
			p[0].kurs = 1;
			p[0].specialty = ME;

			p[1].prizv = "Бойко";
			p[1].kurs = 2;
			p[1].specialty = KN;

			p[2].prizv = "Бойко";
			p[2].kurs = 2;
			p[2].specialty = IT;

			int indexFound = BinSearch(p, N, "Бойко", 2, KN);
			Assert::AreEqual(1, indexFound, L"Має знайти Бойка (KN) під індексом 1");

			int indexNotFound = BinSearch(p, N, "Невідомий", 5, TN);
			Assert::AreEqual(-1, indexNotFound, L"Має повернути -1 для неіснуючого елемента");

			delete[] p;
		}
	};
}