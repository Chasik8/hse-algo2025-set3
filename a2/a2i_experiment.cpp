
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <random>
#include <algorithm>
#include <chrono>
#include <numeric>
#include <stdexcept>
#include <functional>
#include <cmath>

using namespace std;
using namespace std::chrono;

const int MIN_SIZE = 500;
const int MAX_SIZE = 100000;
const int SIZE_STEP = 100;
const int MIN_VAL = 0;
const int MAX_VAL = 6000;
const int NUM_RUNS = 5;
const vector<int> THRESHOLDS = {0, 5, 10, 15, 20, 30, 50};

struct TestData {
    string type;
    string filename;
};

class ArrayGenerator {
private:
    mt19937 gen;
    vector<int> base_random;
    vector<int> base_reverse;
    vector<int> base_nearly_sorted;
    int max_size;

public:
    ArrayGenerator(int maxSize = MAX_SIZE, int minVal = MIN_VAL, int maxVal = MAX_VAL)
        : gen(random_device{}()), max_size(maxSize) {

        uniform_int_distribution<> dist(minVal, maxVal);
        base_random.resize(maxSize);
        for (int i = 0; i < maxSize; ++i) {
            base_random[i] = dist(gen);
        }

        base_reverse = base_random;
        sort(base_reverse.begin(), base_reverse.end(), greater<int>());

        base_nearly_sorted = base_random;
        sort(base_nearly_sorted.begin(), base_nearly_sorted.end());

        int swaps = maxSize / 100;
        uniform_int_distribution<> swap_dist(0, maxSize - 1);
        for (int i = 0; i < swaps; ++i) {
             int idx1 = swap_dist(gen);
             int idx2 = swap_dist(gen);
             if (idx1 != idx2) {
                 swap(base_nearly_sorted[idx1], base_nearly_sorted[idx2]);
             }
        }
    }

    vector<int> getArray(const string& type, int size) const {
        if (size > max_size || size <= 0) throw out_of_range("Size error");

        if (type == "Random") return vector<int>(base_random.begin(), base_random.begin() + size);
        if (type == "Reverse") return vector<int>(base_reverse.begin(), base_reverse.begin() + size);
        if (type == "NearlySorted") return vector<int>(base_nearly_sorted.begin(), base_nearly_sorted.begin() + size);
        throw invalid_argument("Unknown type");
    }
};

class SortTester {
private:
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
        copy(a.begin() + l, a.begin() + r + 1, temp.begin() + l);
        int i = l, j = m + 1, k = l;
        while (i <= m && j <= r) {
            if (temp[i] <= temp[j]) a[k++] = temp[i++];
            else a[k++] = temp[j++];
        }
        while (i <= m) a[k++] = temp[i++];
        while (j <= r) a[k++] = temp[j++];
    }

    void standardMergeSort(vector<int>& a, int l, int r, const vector<int>& temp) {
        if (l < r) {
            int m = l + (r - l) / 2;
            standardMergeSort(a, l, m, temp);
            standardMergeSort(a, m + 1, r, temp);
            vector<int> mutable_temp = temp;
            merge(a, l, m, r, mutable_temp);
        }
    }

    void hybridMergeSort(vector<int>& a, int l, int r, const vector<int>& temp, int threshold_value) {
        if (r - l + 1 <= threshold_value) {
            insertionSort(a, l, r);
            return;
        }
        if (l < r) {
            int m = l + (r - l) / 2;
            hybridMergeSort(a, l, m, temp, threshold_value);
            hybridMergeSort(a, m + 1, r, temp, threshold_value);
            vector<int> mutable_temp = temp;
            merge(a, l, m, r, mutable_temp);
        }
    }

    double timeSort(const function<void(vector<int>&)>& sortFunc, vector<int>& data) {
        auto start = high_resolution_clock::now();
        sortFunc(data);
        auto elapsed = high_resolution_clock::now() - start;
        return duration<double, nano>(elapsed).count();
    }

public:
    void runExperimentForType(const string& type, const string& filename) {
        ArrayGenerator gen(MAX_SIZE, MIN_VAL, MAX_VAL);
        ofstream file(filename);

        if (!file.is_open()) {
            cerr << "Error: Could not open " << filename << endl;
            return;
        }

        file << "Size;Standard";
        for (int th : {5, 10, 15, 20, 30, 50}) {
            file << ";Hybrid_K" << th;
        }
        file << "\n";

        for (int size = MIN_SIZE; size <= MAX_SIZE; size += SIZE_STEP) {
            cout << "Processing " << type << " size: " << size << endl;
            vector<int> temp(size);

            vector<double> avg_times(THRESHOLDS.size(), 0.0);

            for (size_t idx = 0; idx < THRESHOLDS.size(); ++idx) {
                int threshold_value = THRESHOLDS[idx];
                vector<double> run_times;

                for (int run = 0; run < NUM_RUNS; ++run) {
                    vector<int> data = gen.getArray(type, size);
                    function<void(vector<int>&)> sortTask;

                    if (threshold_value == 0) {
                        sortTask = [&](vector<int>& v) {
                            standardMergeSort(v, 0, static_cast<int>(v.size()) - 1, temp);
                        };
                    } else {
                        sortTask = [&](vector<int>& v) {
                            hybridMergeSort(v, 0, static_cast<int>(v.size()) - 1, temp, threshold_value);
                        };
                    }

                    double time_taken = timeSort(sortTask, data);
                    if (isfinite(time_taken)) {
                        run_times.push_back(time_taken);
                    }
                }

                if (!run_times.empty()) {
                    double sum = accumulate(run_times.begin(), run_times.end(), 0.0);
                    avg_times[idx] = sum / static_cast<double>(run_times.size());
                }
            }

            file << size << ";" << avg_times[0];
            for (size_t i = 1; i < avg_times.size(); ++i) {
                file << ";" << avg_times[i];
            }
            file << "\n";
        }
        file.close();
        cout << "Data for " << type << " saved to " << filename << endl;
    }
};

int main() {
    SortTester tester;
    vector<TestData> test_cases = {
        {"Random", "random_data.csv"},
        {"Reverse", "reverse_data.csv"},
        {"NearlySorted", "nearly_sorted_data.csv"}
    };

    for (const auto& test : test_cases) {
        cout << "\n--- Starting " << test.type << " ---\n";
        tester.runExperimentForType(test.type, test.filename);
    }

    cout << "\nAll experiments complete!" << endl;
    return 0;
}