#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;
using namespace std::chrono;

struct Stats {
    long long comparisons = 0;
    long long swaps = 0;
};

void bubbleSort(vector<int>& v, Stats& s) {
    int n = v.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            s.comparisons++;
            if (v[j] > v[j + 1]) {
                swap(v[j], v[j + 1]);
                s.swaps++;
            }
        }
    }
}

void selectionSort(vector<int>& v, Stats& s) {
    int n = v.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            s.comparisons++;
            if (v[j] < v[min_idx]) min_idx = j;
        }
        if (min_idx != i) {
            swap(v[min_idx], v[i]);
            s.swaps++;
        }
    }
}

void insertionSort(vector<int>& v, Stats& s) {
    int n = v.size();
    for (int i = 1; i < n; i++) {
        int key = v[i];
        int j = i - 1;
        while (j >= 0) {
            s.comparisons++;
            if (v[j] > key) {
                v[j + 1] = v[j];
                s.swaps++;
                j--;
            } else break;
        }
        v[j + 1] = key;
    }
}

int partition(vector<int>& v, int low, int high, Stats& s) {
    int pivot = v[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        s.comparisons++;
        if (v[j] < pivot) {
            i++;
            swap(v[i], v[j]);
            s.swaps++;
        }
    }
    swap(v[i + 1], v[high]);
    s.swaps++;
    return (i + 1);
}

void quickSort(vector<int>& v, int low, int high, Stats& s) {
    if (low < high) {
        int pi = partition(v, low, high, s);
        quickSort(v, low, pi - 1, s);
        quickSort(v, pi + 1, high, s);
    }
}

void merge(vector<int>& v, int l, int m, int r, Stats& s) {
    int n1 = m - l + 1;
    int n2 = r - m;
    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = v[l + i];
        for (int j = 0; j < n2; j++) R[j] = v[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        s.comparisons++;
        if (L[i] <= R[j]) { v[k] = L[i]; i++; }
        else { v[k] = R[j]; j++; }
        s.swaps++;
        k++;
    }
    while (i < n1) { v[k++] = L[i++]; s.swaps++; }
    while (j < n2) { v[k++] = R[j++]; s.swaps++; }
}

void mergeSort(vector<int>& v, int l, int r, Stats& s) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(v, l, m, s);
        mergeSort(v, m + 1, r, s);
        merge(v, l, m, r, s);
    }
}
vector<int> generateData(int n, ofstream& fout) {
    vector<int> v;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, 1000000);
    fout << "--- Set date: N = " << n << " ---\n";
    for (int i = 0; i < n; i++) {
        int val = dis(gen);
        v.push_back(val);
        fout << val << (i == n-1 ? "" : ", ");
    }
    fout << "\n\n";
    return v;
}

void runAndPrint(string name, vector<int> data, int type) {
    Stats s;
    if (data.size() >= 100000 && (type == 1 || type == 4 || type == 5)) {
        cout << left << setw(18) << name << " | In lucru... (asteptati)" << flush;
    }

    auto start = high_resolution_clock::now();
    if (type == 1) bubbleSort(data, s);
    else if (type == 2) quickSort(data, 0, data.size() - 1, s);
    else if (type == 3) mergeSort(data, 0, data.size() - 1, s);
    else if (type == 4) selectionSort(data, s);
    else if (type == 5) insertionSort(data, s);
    auto end = high_resolution_clock::now();

    auto duration = duration_cast<nanoseconds>(end - start).count();

    if (data.size() >= 100000 && (type == 1 || type == 4 || type == 5)) {
        cout << "\r" << string(80, ' ') << "\r";
    }

    cout << left << setw(18) << name
         << " | Timp: " << setw(15) << duration << " ns"
         << " | Comp: " << setw(15) << s.comparisons
         << " | Swaps: " << s.swaps << endl;
}

int main() {
    ofstream fout("date_testate.txt");
    if (!fout) { cerr << "Eroare la crearea fisierului!"; return 1; }

    vector<int> sizes = {10, 10, 10, 100, 1000, 10000, 100000};

    cout << "===================================================================" << endl;
    cout << "                       TESTARE COMPARATIVA                         " << endl;
    cout << "===================================================================" << endl;

    for (int n : sizes) {
        cout << "\n>>> ANALIZA PENTRU N = " << n << " ELEMENTE" << endl;
        vector<int> originalData = generateData(n, fout);

        runAndPrint("Quick Sort", originalData, 2);
        runAndPrint("Merge Sort", originalData, 3);
        runAndPrint("Insertion Sort", originalData, 5);
        runAndPrint("Selection Sort", originalData, 4);
        runAndPrint("Bubble Sort", originalData, 1);

        cout << string(90, '-') << endl;
    }

    fout.close();
    cout << "\nGata! Verifica 'date_testate.txt' pentru numerele folosite." << endl;
    return 0;
}
