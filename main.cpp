#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <random>
#include <algorithm>

using namespace std;
using namespace std::chrono;

void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped)break;
    }
}

void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int temp = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > temp) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = temp;
    }
}

void merge(int a[], int m, int l, int r) {
    int mid = m - l + 1;
    int nid = r - m;
    int L[mid], R[nid];

    for (int i = 0; i < mid; i++) {
        L[i] = a[l + i];
    }
    for (int j = 0; j < nid; j++) {
        R[j] = a[m + j + 1];
    }
    int i = 0, j = 0, k = l;
    while (i < mid && j < nid) {
        if (L[i] <= R[j]) {
            a[k] = L[i];
            i++;
        }else {
            a[k] = R[j];
            j++;
        }
        k++;
    }
    while (i < mid) {
            a[k] = L[i];
            i++;
            k++;
        }
    while (j < nid) {
        a[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(int a[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;

        mergeSort(a, l, m);
        mergeSort(a, m + 1, r);

        merge(a, m, l, r);
    }
}

void printArray(int a[], int n) {
    for (int i = 0; i < n; i++) {
        cout << a[i];
        if (i<n-1) cout << ",";
    }
    cout << endl;
}

int partition(int a[], int l, int r) {
    int pivot = a[l];
    int i = l - 1;
    int j = r + 1;

    while (true) {
        do i++; while (a[i] < pivot);
        do j--; while (a[j] > pivot);
        if (i>=j) return j;
        swap(a[i], a[j]);
    }
}

void quickSort(int a[], int l, int r) {
    if (l<r) {
        int p = partition(a, l, r);
        quickSort(a, l, p);
        quickSort(a, p+1, r);
    }

}

void heapify(int a[], int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l<n && a[l] > a[i]) {
        largest = l;
    }
    if (r<n && a[r] > a[i]) {
        largest = r;
    }
    if (largest != i) {
        swap(a[i], a[largest]);
        heapify(a, n, largest);
    }
}

void heapSort(int a[], int n) {
    for (int i = n/2 - 1; i >= 0; i--) {
        heapify(a, n, i);
    }
    for (int i = n-1; i > 0; i--) {
        swap(a[0], a[i]);
        heapify(a, i, 0);
    }
}

void shellSort(int a[], int n) {
    for (int gap = n / 2; gap > 0; gap = gap / 2) {
        for (int i = gap; i < n; i++) {
            int temp = a[i];
            int j;
            for (j = i; j >=gap && a[j-gap] > temp; j -= gap) {
                a[j] = a[j-gap];
            }
            a[j]=temp;
        }
    }
}

int randBetween() {
    const int minvalue = -1000;
    const int maxvalue = 1000;
    static std::mt19937 prng(random_device{}());
    std::uniform_int_distribution<int> dist(minvalue, maxvalue);
    return dist(prng);
}

int main() {

    int n;
    cout<<"Enter number of elements :  ";
    cin>>n;

    int b[n];
    int a[n];
    for (int i = 0; i < n; i++) {
        b[i] = randBetween();
    }
            copy(b,b+n,a);
            auto start = chrono::high_resolution_clock::now();
            insertionSort(a, n);
            auto end = chrono::high_resolution_clock::now();
            auto duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
            double duration_us = duration_ns /1000.0;
            double duration_ms = duration_ns /1000000.0;
            cout<<"\n(INSERTION)Sorted Array : "<<endl;
            printArray(a,n);
            cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;

            copy(b,b+n,a);
            start = chrono::high_resolution_clock::now();
            bubbleSort(a, n);
            end = chrono::high_resolution_clock::now();
            duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
            duration_us = duration_ns /1000.0;
            duration_ms = duration_ns /1000000.0;
            cout<<"\n(BUBBLE)Sorted Array : "<<endl;
            printArray(a,n);
            cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;

            copy(b,b+n,a);
            start = chrono::high_resolution_clock::now();
            mergeSort(a, 0, n - 1);
            end = chrono::high_resolution_clock::now();
            duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
            duration_us = duration_ns /1000.0;
            duration_ms = duration_ns /1000000.0;
            cout<<"\n(MERGE)Sorted Array : "<<endl;
            printArray(a,n);
            cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;

            copy(b,b+n,a);
            start = chrono::high_resolution_clock::now();
            quickSort(a, 0, n - 1);
            end = chrono::high_resolution_clock::now();
            duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
            duration_us = duration_ns /1000.0;
            duration_ms = duration_ns /1000000.0;
            cout<<"\n(QUICK)Sorted Array : "<<endl;
            printArray(a,n);
            cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;

            copy(b,b+n,a);
            start = chrono::high_resolution_clock::now();
            heapSort(a,n);
            end = chrono::high_resolution_clock::now();
            duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
            duration_us = duration_ns /1000.0;
            duration_ms = duration_ns /1000000.0;
            cout<<"\n(HEAP)Sorted Array : "<<endl;
            printArray(a,n);
            cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;

            copy(b,b+n,a);
            start = chrono::high_resolution_clock::now();
            shellSort(a,n);
            end = chrono::high_resolution_clock::now();
            duration_ns = duration_cast<chrono::nanoseconds>(end - start).count();
            duration_us = duration_ns /1000.0;
            duration_ms = duration_ns /1000000.0;
            cout<<"\n(SHELL)Sorted Array : "<<endl;
            printArray(a,n);
            cout<<"Process Time : "<<fixed<<setprecision(2)<<duration_ns<<" ns. "<<duration_us<<" us. "<<duration_ms<<" ms. "<<endl;
            return 0;
    }

