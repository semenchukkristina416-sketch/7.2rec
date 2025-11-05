#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;

void Create(int** a, int n, int Low, int High, int i = 0, int j = 0);
void Print(int** a, int n, int i = 0, int j = 0);
void FindAndSwap(int** a, int n, int& sum, int& maxAbove, int& minBelow);
void FindMaxAbove(int** a, int n, int i, int j, int& maxVal, int& iMax, int& jMax);
void FindMinBelow(int** a, int n, int i, int j, int& minVal, int& iMin, int& jMin);

int main()
{
    srand((unsigned)time(NULL));

    int n;
    cout << "n = ";
    cin >> n;

    int Low = -20, High = 20;

    int** a = new int* [n];
    for (int i = 0; i < n; i++)
        a[i] = new int[n];

    Create(a, n, Low, High);
    cout << "\nInitial matrix:\n";
    Print(a, n);

    int sum, maxAbove, minBelow;
    FindAndSwap(a, n, sum, maxAbove, minBelow);

    cout << "\nModified matrix:\n";
    Print(a, n);

    cout << "Max above diagonal: " << maxAbove << endl;
    cout << "Min below diagonal: " << minBelow << endl;
    cout << "Sum (max + min): " << sum << endl;

    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}


void Create(int** a, int n, int Low, int High, int i, int j)
{
    if (i == n) return;
    a[i][j] = Low + rand() % (High - Low + 1);
    if (j == n - 1)
        Create(a, n, Low, High, i + 1, 0);
    else
        Create(a, n, Low, High, i, j + 1);
}


void Print(int** a, int n, int i, int j)
{
    if (i == n) return;
    cout << setw(5) << a[i][j];
    if (j == n - 1)
    {
        cout << endl;
        Print(a, n, i + 1, 0);
    }
    else
        Print(a, n, i, j + 1);
}


void FindAndSwap(int** a, int n, int& sum, int& maxAbove, int& minBelow)
{
    int iMax = 0, jMax = 1;
    int iMin = 1, jMin = 0;

    maxAbove = a[0][1];
    minBelow = a[1][0];

    FindMaxAbove(a, n, 0, 1, maxAbove, iMax, jMax);
    FindMinBelow(a, n, 1, 0, minBelow, iMin, jMin);

    // обм≥н м≥сц€ми
    int temp = a[iMax][jMax];
    a[iMax][jMax] = a[iMin][jMin];
    a[iMin][jMin] = temp;

    sum = maxAbove + minBelow;
}

//  пошук максимуму над д≥агоналлю
void FindMaxAbove(int** a, int n, int i, int j, int& maxVal, int& iMax, int& jMax)
{
    if (i >= n) return;
    if (j < n)
    {
        if (j > i && a[i][j] > maxVal)
        {
            maxVal = a[i][j];
            iMax = i;
            jMax = j;
        }
        FindMaxAbove(a, n, i, j + 1, maxVal, iMax, jMax);
    }
    else
        FindMaxAbove(a, n, i + 1, 0, maxVal, iMax, jMax);
}

//  пошук м≥н≥муму п≥д д≥агоналлю
void FindMinBelow(int** a, int n, int i, int j, int& minVal, int& iMin, int& jMin)
{
    if (i >= n) return;
    if (j < n)
    {
        if (j < i && a[i][j] < minVal)
        {
            minVal = a[i][j];
            iMin = i;
            jMin = j;
        }
        FindMinBelow(a, n, i, j + 1, minVal, iMin, jMin);
    }
    else
        FindMinBelow(a, n, i + 1, 0, minVal, iMin, jMin);
}
