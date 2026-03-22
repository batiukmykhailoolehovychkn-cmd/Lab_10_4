#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <string>
#include "../Lab_10_4/Lab_10_4.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;


namespace UnitTestLab104
{
	TEST_CLASS(UnitTestLab104)
	{
	public:

		TEST_METHOD(TestProcessAndFindMaxInRow)
		{
			string inName = "test_row_in.txt";
			string outName = "test_row_out.txt";

			ofstream prepOut(inName);
			prepOut << "10 -5 24 0" << endl;
			prepOut.close();

			ifstream fin(inName);
			ofstream fout(outName);

			int maxVal = ProcessAndFindMaxInRow(fin, fout, 4);

			Assert::AreEqual(24, maxVal, L"Максимальне значення серед (10, -5, 24, 0) має бути 24");

			fin.close();
			fout.close();
		}

		TEST_METHOD(TestProcessMatrixFile)
		{
			string inName = "test_matrix_in.txt";
			string outName = "test_matrix_out.txt";

			ofstream prepOut(inName);
			prepOut << "2 3\n";
			prepOut << "1 5 2\n";
			prepOut << "8 3 4\n";
			prepOut.close();

			bool result = ProcessMatrixFile(inName, outName);

			Assert::IsTrue(result, L"Функція ProcessMatrixFile має повернути true");

			ifstream finResult(outName);
			int n, m;
			finResult >> n >> m;
			Assert::AreEqual(2, n, L"Кількість рядків має залишитись 2");
			Assert::AreEqual(3, m, L"Кількість стовпців має залишитись 3");

			int v1, v2, v3, max1;
			finResult >> v1 >> v2 >> v3 >> max1;
			Assert::AreEqual(5, max1, L"Максимум першого рядка (1, 5, 2) має бути 5");

			int v4, v5, v6, max2;
			finResult >> v4 >> v5 >> v6 >> max2;
			Assert::AreEqual(8, max2, L"Максимум другого рядка (8, 3, 4) має бути 8");

			finResult.close();
		}
	};
}