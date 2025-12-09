#include <iostream>
#include <vector>
#include <ctime>
#include <iomanip>
#include <windows.h>

using namespace std;

long long comparisons = 0;
long long assignments = 0;

void merge(vector<int>& arr, int p, int q, int r) {
    int n1 = q - p + 1;
    int n2 = r - q;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++) {
        L[i] = arr[p + i];
        assignments++;
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[q + 1 + j];
        assignments++;
    }

    int i = 0;
    int j = 0;
    int k = p;

    while (i < n1 && j < n2) {
        comparisons++;
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            assignments++;
            i++;
        }
        else {
            arr[k] = R[j];
            assignments++;
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        assignments++;
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        assignments++;
        j++;
        k++;
    }
}

void mergeSort(vector<int>& arr, int p, int r) {
    if (p < r) {
        int q = p + (r - p) / 2;
        mergeSort(arr, p, q);
        mergeSort(arr, q + 1, r);
        merge(arr, p, q, r);
    }
}

void generateRandom(vector<int>& arr, int n) {
    arr.clear();
    for (int i = 0; i < n; i++) {
        arr.push_back(rand() % 10000);
    }
}

void generateAscending(vector<int>& arr, int n) {
    arr.clear();
    for (int i = 0; i < n; i++) {
        arr.push_back(i);
    }
}

void generateDescending(vector<int>& arr, int n) {
    arr.clear();
    for (int i = 0; i < n; i++) {
        arr.push_back(n - i);
    }
}

void runTest(int n, string type) {
    vector<int> arr;

    if (type == "Random") generateRandom(arr, n);
    else if (type == "Sorted") generateAscending(arr, n);
    else if (type == "Reverse") generateDescending(arr, n);

    comparisons = 0;
    assignments = 0;

    clock_t start = clock();
    mergeSort(arr, 0, arr.size() - 1);
    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;

    cout << "|" << setw(8) << n << " | "
        << setw(10) << type << " | "
        << setw(10) << fixed << setprecision(5) << seconds << " | "
        << setw(15) << comparisons << " | "
        << setw(15) << assignments << " |" << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(time(NULL));

    int sizes[] = { 10, 100, 1000, 5000, 10000 };

    cout << "Дослідження алгоритму сортування злиттям (Merge Sort)\n" << endl;

    cout << "-----------------------------------------------------------------------" << endl;
    cout << "| Size (N) |    Type    |  Time (s)  |   Comparisons   |   Assignments   |" << endl;
    cout << "-----------------------------------------------------------------------" << endl;

    for (int n : sizes) {
        runTest(n, "Random");
        runTest(n, "Sorted");
        runTest(n, "Reverse");
        cout << "-----------------------------------------------------------------------" << endl;
    }

    cout << "\nЕксперименти завершено." << endl;
    system("pause");
    return 0;
}