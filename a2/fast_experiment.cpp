#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <random>
#include <algorithm>
#include <chrono>
#include <numeric>
#include <functional>
#include <cmath>

using namespace std;
using namespace std::chrono;

const int MIN_SIZE = 500;
const int MAX_SIZE = 100000;
const vector<int> THRESHOLDS = {0, 5, 10, 20, 50};

class ArrayGenerator {
private:
    mt19937 gen;
    vector<int> base_random, base_reverse, base_nearly_sorted;
public:
    ArrayGenerator() : gen(42) {
        uniform_int_distribution<> dist(0, 6000);
        base_random.resize(100000);
        for (int& val : base_random) val = dist(gen);
        base_reverse = base_random;
        sort(base_reverse.begin(), base_reverse.end(), greater<int>());
        base_nearly_sorted = base_random;
        sort(base_nearly_sorted.begin(), base_nearly_sorted.end());
        for (int i = 0; i < 1000; ++i) {
            swap(base_nearly_sorted[i*50], base_nearly_sorted[i*50+25]);
        }
    }
    vector<int> getArray(const string& type, int size) const {
        if (type == "Random") return {base_random.begin(), base_random.begin() + size};
        if (type == "Reverse") return {base_reverse.begin(), base_reverse.begin() + size};
        return {base_nearly_sorted.begin(), base_nearly_sorted.begin() + size};
    }
};

class SortTester {
private:
    void insertionSort(vector<int>& a, int l, int r) {
        for (int i = l + 1; i <= r; ++i) {
            int key = a[i], j = i - 1;
            while (j >= l && a[j] > key) a[j + 1] = a[j--];
            a[j + 1] = key;
        }
    }
    void merge(vector<int>& a, int l, int m, int r, vector<int>& temp) {
        copy(a.begin() + l, a.begin() + r + 1, temp.begin() + l);
        int i = l, j = m + 1, k = l;
        while (i <= m && j <= r) a[k++] = (temp[i] <= temp[j]) ? temp[i++] : temp[j++];
        while (i <= m) a[k++] = temp[i++];
        while (j <= r) a[k++] = temp[j++];
    }
    void standardMergeSort(vector<int>& a, int l, int r, const vector<int>& temp) {
        if (l < r) {
            int m = l + (r - l) / 2;
            standardMergeSort(a, l, m, temp);
            standardMergeSort(a, m + 1, r, temp);
            vector<int> t = temp; merge(a, l, m, r, t);
        }
    }
    void hybridMergeSort(vector<int>& a, int l, int r, const vector<int>& temp, int K) {
        if (r - l + 1 <= K) { insertionSort(a, l, r); return; }
        if (l < r) {
            int m = l + (r - l) / 2;
            hybridMergeSort(a, l, m, temp, K);
            hybridMergeSort(a, m + 1, r, temp, K);
            vector<int> t = temp; merge(a, l, m, r, t);
        }
    }
    double timeSort(const function<void(vector<int>&)>& f, vector<int>& data) {
        auto s = high_resolution_clock::now();
        f(data);
        return duration<double, nano>(high_resolution_clock::now() - s).count();
    }

public:
    void run(const string& type, const string& file) {
        ArrayGenerator gen;
        ofstream out(file);
        out << "Size;Standard;Hybrid_K5;Hybrid_K10;Hybrid_K20;Hybrid_K50\n";

        for (int size = MIN_SIZE; size <= MAX_SIZE; ) {
            if (size % 10000 == 500) cout << "..." << size << "... ";

            int runs = (size < 20000) ? 3 : 2;
            vector<double> avg_times(THRESHOLDS.size(), 0.0);
            vector<int> temp(size);

            for (size_t i = 0; i < THRESHOLDS.size(); ++i) {
                vector<double> times;
                for (int r = 0; r < runs; ++r) {
                    auto data = gen.getArray(type, size);
                    auto task = [&](vector<int>& v) {
                        if (THRESHOLDS[i] == 0)
                            standardMergeSort(v, 0, v.size()-1, temp);
                        else
                            hybridMergeSort(v, 0, v.size()-1, temp, THRESHOLDS[i]);
                    };
                    double t = timeSort(task, data);
                    if (isfinite(t)) times.push_back(t);
                }
                if (!times.empty()) {
                    avg_times[i] = accumulate(times.begin(), times.end(), 0.0) / times.size();
                }
            }

            out << size;
            for (double t : avg_times) out << ";" << t;
            out << "\n";

            if (size < 10000) size += 200;
            else if (size < 50000) size += 1000;
            else size += 2500;
        }
        out.close();
        cout << "DONE " << type << endl;
    }
};

int main() {
    cout << "Starting FAST experiment. Will finish in ~5 min.\n";
    SortTester t;
    t.run("Random", "random_fast.csv");
    t.run("Reverse", "reverse_fast.csv");
    t.run("NearlySorted", "nearly_sorted_fast.csv");
    cout << "ALL DONE! Check CSV files.\n";
    return 0;
}