// chameleon_alpha.cpp

// Chameleon Search: a blended binary/interpolation search

// that adapts its behavior based on data distribution.



#include <iostream>

#include <algorithm>

#include <cmath>

#include <cstdlib>

#include <climits>

#include <iomanip>

#include "benchmark3.h"

#include <string>



using namespace std;



// Separate RNG for key selection so that advancing it never disturbs the

// global 'rng' used by generate_random (and vice-versa).

static mt19937 rng_key(99);



// Number of random keys sampled per distribution.

static const int NUM_TRIALS = 200;





// ─────────────────────────────────────────────────────────────────────────────

// computeAlpha

// Measures gap variance across the array (coefficient of variation).

// Returns a value in [0.0, 0.85]:

//   0.0  → perfectly uniform spacing → favor interpolation

//   0.85 → highly irregular spacing  → favor binary

// Capped at 0.85 so the algorithm never fully abandons interpolation.

// ─────────────────────────────────────────────────────────────────────────────

template<typename T>

double computeAlpha(const vector<T>& arr)

{

    int n = (int)arr.size();



    if (n <= 1)

        return 0.0;



    double meanGap = (double)(arr[n - 1] - arr[0]) / (n - 1);



    if (meanGap == 0)

        return 0.0;



    int    regions = max(2, (int)log2(n));

    double varianceSum = 0.0;

    int    count = 0;



    for (int r = 0; r < regions; r++)

    {

        int start = (r * n) / regions;

        int end = ((r + 1) * n) / regions - 1;



        int idx1 = start + (end - start) / 3;

        int idx2 = start + 2 * (end - start) / 3;



        if (idx1 < 1)    idx1 = 1;

        if (idx2 < 1)    idx2 = 1;

        if (idx1 >= n || idx2 >= n) continue;



        double gap1 = (double)arr[idx1] - (double)arr[idx1 - 1];

        double gap2 = (double)arr[idx2] - (double)arr[idx2 - 1];



        varianceSum += (gap1 - meanGap) * (gap1 - meanGap);

        varianceSum += (gap2 - meanGap) * (gap2 - meanGap);

        count += 2;

    }



    if (count == 0)

        return 0.0;



    double stddev = sqrt(varianceSum / count);

    double cv = stddev / meanGap;



    return max(0.0, min(0.85, cv));

}





// ─────────────────────────────────────────────────────────────────────────────

// chameleon_search  (Iterative Adaptive)

// Blends binary midpoint and interpolation probe using alpha:



template<typename T>

int chameleon_search(const vector<T>& arr,

    long long        key,

    double           alpha,

    int& ops)

{

    int low = 0;

    int high = (int)arr.size() - 1;

    ops = 0;



    while (low <= high &&

        key >= arr[low] &&

        key <= arr[high])

    {

        ops++;



        int previous_size = high - low;



        if (arr[high] == arr[low])

            return (arr[low] == key) ? low : -1;



        int    mid = low + (high - low) / 2;

        double interp = low + (static_cast<double>(high - low) /

            (arr[high] - arr[low])) *

            (key - arr[low]);



        int probe = (int)(alpha * mid + (1.0 - alpha) * interp);



        if (arr[probe] == key) return probe;

        else if (arr[probe] < key) low = probe + 1;

        else                        high = probe - 1;



        int current_size = high - low;



        if (previous_size > 0 && current_size >= 0)

        {

            double ratio = (double)current_size / previous_size;

            double error = ratio - 0.5;





            alpha = max(0.0, min(0.85, alpha + error));

        }

    }



    return -1;

}





// ─────────────────────────────────────────────────────────────────────────────

// chameleon_DnC_recursive

// Fixed-alpha divide-and-conquer version. Alpha is computed once

// ─────────────────────────────────────────────────────────────────────────────

template<typename T>

int chameleon_DnC_recursive(const vector<T>& arr,

    int              low,

    int              high,

    long long        key,

    double           alpha,

    int& ops)

{

    if (low > high || key < arr[low] || key > arr[high])

        return -1;



    ops++;



    if (arr[high] == arr[low])

        return (arr[low] == key) ? low : -1;



    int    mid = low + (high - low) / 2;

    double interp = low + (static_cast<double>(high - low) /

        (arr[high] - arr[low])) *

        (key - arr[low]);



    int probe = (int)(alpha * mid + (1.0 - alpha) * interp);



    if (arr[probe] == key) return probe;



    if (arr[probe] < key)

        return chameleon_DnC_recursive(arr, probe + 1, high, key, alpha, ops);

    else

        return chameleon_DnC_recursive(arr, low, probe - 1, key, alpha, ops);

}





// ─────────────────────────────────────────────────────────────────────────────

// chameleon_DnC  (public entry point)

// ─────────────────────────────────────────────────────────────────────────────

template<typename T>

int chameleon_DnC(const vector<T>& arr,

    long long        key,

    int& ops)

{

    ops = 0;

    double alpha = computeAlpha(arr);



    return chameleon_DnC_recursive(arr, 0, (int)arr.size() - 1,

        key, alpha, ops);

}





// ─────────────────────────────────────────────────────────────────────────────

// binarySearch

// ─────────────────────────────────────────────────────────────────────────────

template<typename T>

int binarySearch(const vector<T>& arr,

    long long        target,

    int& ops)

{

    int left = 0;

    int right = (int)arr.size() - 1;

    ops = 0;



    while (left <= right)

    {

        ops++;



        int mid = left + (right - left) / 2;



        if (arr[mid] == target) return mid;

        else if (arr[mid] < target) left = mid + 1;

        else                         right = mid - 1;

    }



    return -1;

}





// ─────────────────────────────────────────────────────────────────────────────

// interpolationSearch

// ─────────────────────────────────────────────────────────────────────────────

template<typename T>

int interpolationSearch(const vector<T>& arr,

    long long        x,

    int& ops)

{

    int low = 0;

    int high = (int)arr.size() - 1;

    ops = 0;



    while (low <= high && x >= arr[low] && x <= arr[high])

    {

        ops++;



        if (low == high)

            return (arr[low] == x) ? low : -1;



        int pos = low + (int)(((double)(high - low) /

            (arr[high] - arr[low])) *

            (x - arr[low]));



        if (arr[pos] == x) return pos;

        else if (arr[pos] < x) low = pos + 1;

        else                    high = pos - 1;

    }



    return -1;

}





// ─────────────────────────────────────────────────────────────────────────────

// interpolatedBinarySearch (IBS)

// Follows the IBS procedure: interpolate first, then binary-search only the

// side of the interpolation point where the key can still exist.

// ─────────────────────────────────────────────────────────────────────────────

template<typename T>

int interpolatedBinarySearch(const vector<T>& arr,

    long long        x,

    int& ops)

{

    int left = 0;

    int right = (int)arr.size() - 1;

    ops = 0;



    while (left < right)

    {

        if (arr[right] == arr[left])

        {

            ops++;

            return (arr[left] == x) ? left : -1;

        }



        double interp = left + ((double)(x - arr[left]) /

            (arr[right] - arr[left])) *

            (right - left);



        int inter = (int)interp;

        inter = max(left, min(right, inter));



        ops++;

        if (x > arr[inter])

        {

            int mid = inter + (right - inter) / 2;



            ops++;

            if (x == arr[mid]) return mid;

            if (x <= arr[mid])

            {

                left = inter + 1;

                right = mid;

            }

            else

            {

                left = mid + 1;

            }

        }

        else if (x < arr[inter])

        {

            int mid = left + (inter - left) / 2;



            ops++;

            if (x == arr[mid]) return mid;

            if (x > arr[mid])

            {

                left = mid;

                right = inter - 1;

            }

            else

            {

                right = mid - 1;

            }

        }

        else

        {

            return inter;

        }

    }



    ops++;

    if (left >= 0 && left < (int)arr.size() && arr[left] == x)

        return left;



    return -1;

}





// ─────────────────────────────────────────────────────────────────────────────

// interpolationOnceBinarySearch (IOBS)

// Uses one interpolation probe to narrow the interval, then binary search.

// ─────────────────────────────────────────────────────────────────────────────

template<typename T>

int interpolationOnceBinarySearch(const vector<T>& arr,

    long long        x,

    int& ops)

{

    int low = 0;

    int high = (int)arr.size() - 1;

    ops = 0;



    if (low <= high && x >= arr[low] && x <= arr[high])

    {

        ops++;



        if (arr[high] == arr[low])

            return (arr[low] == x) ? low : -1;



        double interp = low + (static_cast<double>(high - low) /

            (arr[high] - arr[low])) *

            (x - arr[low]);



        int pos = (int)interp;

        pos = max(low, min(high, pos));



        if (arr[pos] == x) return pos;

        else if (arr[pos] < x) low = pos + 1;

        else                    high = pos - 1;

    }



    while (low <= high)

    {

        ops++;



        int mid = low + (high - low) / 2;



        if (arr[mid] == x) return mid;

        else if (arr[mid] < x) low = mid + 1;

        else                    high = mid - 1;

    }



    return -1;

}





// ─────────────────────────────────────────────────────────────────────────────

// print_searches

// Runs all four algorithms against every key, accumulates ops,

// then prints the results table with the lowest-ops algorithm tagged.

// ─────────────────────────────────────────────────────────────────────────────

template<typename T>

void print_searches(const string& label,

    const vector<T>& arr,

    const vector<long long>& keys)

{

    int    n = (int)arr.size();

    int    m = (int)keys.size();

    double alpha = computeAlpha(arr);



    double chameleon_avg = 0.0;

    double chameleon_dnc_avg = 0.0;

    double bin_avg = 0.0;

    double interp_avg = 0.0;

    double ibs_avg = 0.0;

    double iobs_avg = 0.0;



    int chameleon_found = 0;

    int chameleon_dnc_found = 0;

    int bin_found = 0;

    int interp_found = 0;

    int ibs_found = 0;

    int iobs_found = 0;



    for (long long key : keys)

    {

        int ops = 0;



        if (chameleon_search(arr, key, alpha, ops) != -1) ++chameleon_found;

        chameleon_avg += ops;   ops = 0;



        if (chameleon_DnC(arr, key, ops) != -1) ++chameleon_dnc_found;

        chameleon_dnc_avg += ops;   ops = 0;



        if (binarySearch(arr, key, ops) != -1) ++bin_found;

        bin_avg += ops;   ops = 0;



        if (interpolationSearch(arr, key, ops) != -1) ++interp_found;

        interp_avg += ops;   ops = 0;



        if (interpolatedBinarySearch(arr, key, ops) != -1) ++ibs_found;

        ibs_avg += ops;   ops = 0;



        if (interpolationOnceBinarySearch(arr, key, ops) != -1) ++iobs_found;

        iobs_avg += ops;

    }



    chameleon_avg /= m;

    chameleon_dnc_avg /= m;

    bin_avg /= m;

    interp_avg /= m;

    ibs_avg /= m;

    iobs_avg /= m;



    // ── Header ───────────────────────────────────────────────────────────────

    cout << "\n=== "

        << label

        << " | n=" << n

        << " | trials=" << m

        << " | alpha=" << fixed << setprecision(3) << alpha

        << " ===\n";



    cout << left

        << setw(26) << "Algorithm"

        << setw(12) << "Found"

        << setw(12) << "Avg Probes"

        << "\n"

        << string(50, '-') << "\n";



    // ── Rows ─────────────────────────────────────────────────────────────────

    double min_avg = min({ chameleon_avg, chameleon_dnc_avg,

                           bin_avg,       interp_avg,

                           ibs_avg,       iobs_avg });



    auto row = [&](const string& name, double avg, int found)

        {

            string tag = (avg == min_avg) ? "  <-- WINNER" : "";



            cout << setw(26) << name

                << setw(12) << (to_string(found) + "/" + to_string(m))

                << fixed << setprecision(2) << setw(8) << avg

                << tag << "\n";

        };



    row("Chameleon (Iterative)", chameleon_avg, chameleon_found);

    row("Chameleon (DnC)", chameleon_dnc_avg, chameleon_dnc_found);

    row("Binary Search", bin_avg, bin_found);

    row("Interpolation Search", interp_avg, interp_found);

    row("IBS", ibs_avg, ibs_found);

    row("IOBS", iobs_avg, iobs_found);



}





// ─────────────────────────────────────────────────────────────────────────────

// run_distribution

// Builds key vectors (successful and unsuccessful lookups, or one custom key),

// prints the informational line, then delegates to print_searches.

// ─────────────────────────────────────────────────────────────────────────────

void run_distribution(const string& label,

    const vector<long long>& arr,

    bool              randomKey,

    long long         customKey)

{

    vector<long long> keys;



    if (randomKey)

    {

        for (int i = 0; i < NUM_TRIALS; i++)

            keys.push_back(arr[rng_key() % arr.size()]);



        auto make_missing_key = [&]() -> long long

            {

                if (arr.size() < 2)

                    return arr.front() + 1;



                for (int attempt = 0; attempt < 100; attempt++)

                {

                    int idx = (int)(rng_key() % (arr.size() - 1));

                    long long lo = arr[idx];

                    long long hi = arr[idx + 1];



                    if (hi - lo > 1)

                    {

                        long long candidate = lo + (hi - lo) / 2;

                        if (!binary_search(arr.begin(), arr.end(), candidate))

                            return candidate;

                    }

                }



                if (rng_key() % 2 == 0)

                    return arr.front() - 1;



                return arr.back() + 1;

            };



        for (int i = 0; i < NUM_TRIALS; i++)

            keys.push_back(make_missing_key());



        cout << "\n[Averaging successful and unsuccessful searches separately over "

            << label << " array: "

            << NUM_TRIALS << " existing + "

            << NUM_TRIALS << " missing]\n";



        vector<long long> existingKeys(keys.begin(), keys.begin() + NUM_TRIALS);

        vector<long long> missingKeys(keys.begin() + NUM_TRIALS, keys.end());



        print_searches(label + " | Successful lookups", arr, existingKeys);

        print_searches(label + " | Unsuccessful lookups", arr, missingKeys);

        return;

    }

    else

    {

        keys.push_back(customKey);

        cout << "\n[Testing single custom key=" << customKey << "]\n";

    }



    print_searches(label, arr, keys);

}





// ─────────────────────────────────────────────────────────────────────────────

// main

// ─────────────────────────────────────────────────────────────────────────────

int main()

{

    long long n;

    cout << "Enter array size n: ";

    cin >> n;



    cout << "\nSelect distribution:\n"

        << "  1. Uniform\n"

        << "  2. Random\n"

        << "  3. Quadratic\n"

        << "  4. Exponential\n"

        << "  5. Clustered\n"

        << "  6. Duplicates\n"

        << "  7. Single-gap Adversarial\n"

        << "  8. All\n"

        << "Choice: ";



    int distChoice;

    cin >> distChoice;



    cout << "\nKey selection:\n"

        << "  1. " << NUM_TRIALS << " existing + "

        << NUM_TRIALS << " missing keys\n"

        << "  2. Enter custom key\n"

        << "Choice: ";



    int keyChoice;

    cin >> keyChoice;



    bool      randomKey = (keyChoice == 1);

    long long customKey = 0;



    if (!randomKey)

    {

        cout << "Enter key: ";

        cin >> customKey;

    }



    switch (distChoice)

    {

    case 1: run_distribution("Uniform", generate_uniform(n), randomKey, customKey); break;

    case 2: run_distribution("Random", generate_random(n), randomKey, customKey); break;

    case 3: run_distribution("Quadratic", generate_quadratic(n), randomKey, customKey); break;

    case 4: run_distribution("Exponential", generate_exponential(n), randomKey, customKey); break;

    case 5: run_distribution("Clustered", generate_clustered(n), randomKey, customKey); break;

    case 6: run_distribution("Duplicates", generate_duplicates(n), randomKey, customKey); break;

    case 7: run_distribution("Adversarial", generate_adversarial(n), randomKey, customKey); break;



    case 8:

        run_distribution("Uniform", generate_uniform(n), randomKey, customKey);

        run_distribution("Random", generate_random(n), randomKey, customKey);

        run_distribution("Quadratic", generate_quadratic(n), randomKey, customKey);

        run_distribution("Exponential", generate_exponential(n), randomKey, customKey);

        run_distribution("Clustered", generate_clustered(n), randomKey, customKey);

        run_distribution("Duplicates", generate_duplicates(n), randomKey, customKey);

        run_distribution("Adversarial", generate_adversarial(n), randomKey, customKey);

        break;



    default:

        cout << "Invalid choice.\n";

    }



    return 0;

}
