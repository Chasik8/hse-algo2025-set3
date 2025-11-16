
#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;


void insertionSort(vector<int>& a, int l, int r) {
    for (int i = l + 1; i <= r; ++i) {
        int key = a[i];
        int j = i - 1;
        while (j >= l && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

void merge(vector<int>& a, int l, int m, int r, vector<int>& temp) {
    for (int i = l; i <= r; ++i) {
        temp[i] = a[i];
    }

    int i = l;
    int j = m + 1;
    int k = l;

    while (i <= m && j <= r) {
        if (temp[i] <= temp[j]) {
            a[k] = temp[i];
            i++;
        } else {
            a[k] = temp[j];
            j++;
        }
        k++;
    }

    while (i <= m) {
        a[k] = temp[i];
        i++;
        k++;
    }
    while (j <= r) {
        a[k] = temp[j];
        j++;
        k++;
    }
}

void hybridSort(vector<int>& a, int l, int r, vector<int>& temp, const int K) {
    if (r - l + 1 <= K) {
        insertionSort(a, l, r);
        return;
    }

    if (l < r) {
        int m = l + (r - l) / 2;
        hybridSort(a, l, m, temp, K);
        hybridSort(a, m + 1, r, temp, K);
        merge(a, l, m, r, temp);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int n;
    cin >> n;

    if (n == 0) {
        return 0;
    }

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<int> temp(n);

    const int K = 15;

    hybridSort(a, 0, n - 1, temp, K);

    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";

    return 0;
}