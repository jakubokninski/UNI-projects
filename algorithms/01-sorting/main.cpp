#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>
#include "sortowanie.hpp"

using namespace std;
using namespace std::chrono;

// Parser oddzielajacy przecinkami
bool parseLine(const string &line, MovieRecord &record)
{
    if (line.empty())
        return false;

    size_t lastComma = line.find_last_of(',');
    if (lastComma == string::npos)
        return false;

    string ratingStr = line.substr(lastComma + 1);
    string titleStr = line.substr(0, lastComma);

    // Usuwanie blednych znakow
    while (!ratingStr.empty() && isspace(ratingStr.back()))
        ratingStr.pop_back();

    if (ratingStr.empty())
        return false;

    try
    {
        record.rating = stof(ratingStr);
        record.title = titleStr;
        return true;
    }
    catch (...)
    {
        // jesli rating nie jest liczba, ignorujemy ten rekord
        return false;
    }
}

// wyliczanie sredniej i mediany
void calculateStats(const MovieRecord *arr, int n, double &mean, double &median)
{
    if (n == 0)
    {
        mean = 0;
        median = 0;
        return;
    }

    double sum = 0;
    MovieRecord *temp = new MovieRecord[n];
    for (int i = 0; i < n; ++i)
    {
        sum += arr[i].rating;
        temp[i] = arr[i];
    }
    mean = sum / n;

    // Uzywamy wlasnego quicksort w celu wyliczenia mediany
    quickSort(temp, n);

    if (n % 2 == 0)
    {
        median = (temp[n / 2 - 1].rating + temp[n / 2].rating) / 2.0;
    }
    else
    {
        median = temp[n / 2].rating;
    }
    delete[] temp;
}

int main()
{
    string filename = "projekt2_dane.csv";
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Nie udalo sie uruchomic pliku " << filename << endl;
        return 1;
    }

    cout << "Wczytywanie" << endl;

    // przeszukanie rekordow i wczytanie poprawnych do tablicy dynamicznej
    auto startSearch = high_resolution_clock::now();

    int capacity = 1000000;
    int dataSize = 0;
    MovieRecord *allDataTemp = new MovieRecord[capacity];

    string line;

    while (getline(file, line))
    {
        MovieRecord record;
        if (parseLine(line, record))
        {
            // realkoacja
            if (dataSize >= capacity)
            {
                int newCapacity = capacity * 2;
                MovieRecord *newData = new MovieRecord[newCapacity];
                for (int i = 0; i < dataSize; ++i)
                {
                    newData[i] = std::move(allDataTemp[i]);
                }
                delete[] allDataTemp;
                allDataTemp = newData;
                capacity = newCapacity;
            }
            allDataTemp[dataSize++] = std::move(record);
        }
    }
    file.close();

    // ostateczna tablica z poprawnymi rekordami
    MovieRecord *validData = new MovieRecord[dataSize];
    for (int i = 0; i < dataSize; ++i)
    {
        validData[i] = std::move(allDataTemp[i]);
    }
    delete[] allDataTemp;

    auto endSearch = high_resolution_clock::now();
    auto durationSearch = duration_cast<milliseconds>(endSearch - startSearch).count();

    cout << "Zakonczono. Czas przeszukiwania o zlozonosci szacowanej na O(N): " << durationSearch << " ms." << endl;
    cout << "Laczna liczba poprawnych rekordow: " << dataSize << "\n\n";

    // przygotowanie rozmiarow
    int testSizes[] = {10000, 100000, 500000, 1000000, dataSize};
    int numTests = sizeof(testSizes) / sizeof(testSizes[0]);

    cout << setfill('-') << setw(100) << "-" << setfill(' ') << endl;
    cout << left << setw(12) << "Rozmiar"
         << setw(12) << "Srednia"
         << setw(12) << "Mediana"
         << setw(18) << "Merge Sort (ms)"
         << setw(18) << "Shell Sort (ms)"
         << setw(18) << "Quick Sort (ms)" << endl;
    cout << setfill('-') << setw(100) << "-" << setfill(' ') << endl;

    for (int i = 0; i < numTests; ++i)
    {
        int n = testSizes[i];
        if (n > dataSize)
            n = dataSize; // by max nie przekroczyć rozmiaru danych
        if (n == 0)
            continue;

        double mean, median;
        calculateStats(validData, n, mean, median);

        // test algorytmow

        long long timeMerge = 0, timeShell = 0, timeQuick = 0;

        // scalanie
        MovieRecord *arrMerge = new MovieRecord[n];
        for (int j = 0; j < n; ++j)
            arrMerge[j] = validData[j]; // kopiowanie

        auto startLog = high_resolution_clock::now();
        mergeSort(arrMerge, n);
        auto endLog = high_resolution_clock::now();
        timeMerge = duration_cast<milliseconds>(endLog - startLog).count();

        if (!isSorted(arrMerge, n))
            cerr << "MergeSort nie zadzialal prawidlowo!" << endl;
        delete[] arrMerge;

        // shell
        MovieRecord *arrShell = new MovieRecord[n];
        for (int j = 0; j < n; ++j)
            arrShell[j] = validData[j];

        startLog = high_resolution_clock::now();
        shellSort(arrShell, n);
        endLog = high_resolution_clock::now();
        timeShell = duration_cast<milliseconds>(endLog - startLog).count();

        if (!isSorted(arrShell, n))
            cerr << "ShellSort nie zadzialal prawidlowo!" << endl;
        delete[] arrShell;

        // quicksort
        MovieRecord *arrQuick = new MovieRecord[n];
        for (int j = 0; j < n; ++j)
            arrQuick[j] = validData[j];

        startLog = high_resolution_clock::now();
        quickSort(arrQuick, n);
        endLog = high_resolution_clock::now();
        timeQuick = duration_cast<milliseconds>(endLog - startLog).count();

        if (!isSorted(arrQuick, n))
            cerr << "ALARM: QuickSort nie zadzialal prawidlowo!" << endl;
        delete[] arrQuick;

        // wyniki
        cout << left
             << setw(12) << n
             << fixed << setprecision(2)
             << setw(12) << mean
             << setw(12) << median
             << setw(18) << timeMerge
             << setw(18) << timeShell
             << setw(18) << timeQuick << endl;

        // break jesli przekroczylismy max
        if (i > 0 && n == dataSize && testSizes[i - 1] == dataSize)
        {
            break;
        }
    }

    cout << setfill('-') << setw(100) << "-" << setfill(' ') << endl;

    delete[] validData;
    return 0;
}
