#ifndef SORTOWANIE_HPP
#define SORTOWANIE_HPP

#include <string>
#include <utility>

struct MovieRecord
{
    std::string title;
    float rating;
};

// funkcja pomocniczna do sprawdzenia czy tablica jest posortowana
bool isSorted(const MovieRecord *arr, int n)
{
    for (int i = 0; i < n - 1; ++i)
    {
        if (arr[i].rating > arr[i + 1].rating)
        {
            return false;
        }
    }
    return true;
}

// MERGE SORT

void merge(MovieRecord *arr, int left, int mid, int right, MovieRecord *temp)
{
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right)
    {
        // sortowanie rosnaco wedlug rating
        if (arr[i].rating <= arr[j].rating)
        {
            temp[k] = std::move(arr[i]);
            i++;
        }
        else
        {
            temp[k] = std::move(arr[j]);
            j++;
        }
        k++;
    }

    while (i <= mid)
    {
        temp[k] = std::move(arr[i]);
        k++;
        i++;
    }

    while (j <= right)
    {
        temp[k] = std::move(arr[j]);
        k++;
        j++;
    }

    for (int idx = left; idx <= right; ++idx)
    {
        arr[idx] = std::move(temp[idx]);
    }
}

void mergeSortRecursive(MovieRecord *arr, int left, int right, MovieRecord *temp)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        mergeSortRecursive(arr, left, mid, temp);
        mergeSortRecursive(arr, mid + 1, right, temp);
        merge(arr, left, mid, right, temp);
    }
}

void mergeSort(MovieRecord *arr, int n)
{
    if (n <= 1)
        return;
    MovieRecord *temp = new MovieRecord[n];
    mergeSortRecursive(arr, 0, n - 1, temp);
    delete[] temp;
}

// SHELL SORT
void shellSort(MovieRecord *arr, int n)
{
    int h = 1;
    while (h < n / 3)
    {
        h = 3 * h + 1;
    }

    while (h >= 1)
    {
        for (int i = h; i < n; i++)
        {
            MovieRecord current = std::move(arr[i]);
            int j = i;
            while (j >= h && arr[j - h].rating > current.rating)
            {
                arr[j] = std::move(arr[j - h]);
                j -= h;
            }
            arr[j] = std::move(current);
        }
        h /= 3;
    }
}

// QUICK SORT
void quickSortRecursive(MovieRecord *arr, int low, int high)
{
    if (low >= high)
        return;

    // Wybór elementu PIVOT, ktory bedzie dalszym punktem odniesienia, srodek jest bezpiecznym i wydajnym wyborem
    float pivot = arr[low + (high - low) / 2].rating;

    int lt = low;  // Wskaznik na koniec sekcji mniejszych od pivota
    int gt = high; // Wskaznik na początek sekcji wiekszych od pivota
    int i = low;   // Wskaznik biezacy

    // partycjonowanie na 3, zapewnia ochrone przed O(n^2), w wypadku wielu duplikatow
    while (i <= gt)
    {
        if (arr[i].rating < pivot)
        {
            std::swap(arr[lt], arr[i]);
            lt++;
            i++;
        }
        else if (arr[i].rating > pivot)
        {
            std::swap(arr[i], arr[gt]);
            gt--;
            // i pozostaje bez zmian by nowy zamieniony element tez sprawdzic
        }
        else
        {
            i++;
        }
    }

    // wywolanie rekurencji dla sekcji mniejszych i wiekszych, sekcja rownych jest juz na miejscu
    quickSortRecursive(arr, low, lt - 1);
    quickSortRecursive(arr, gt + 1, high);
}

void quickSort(MovieRecord *arr, int n)
{
    if (n <= 1)
        return;
    quickSortRecursive(arr, 0, n - 1);
}

#endif // SORTERS_HPP
