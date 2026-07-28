#pragma once
#include <iostream>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <climits>
#include <iomanip>
#include <random>
#include <vector>


std::mt19937 rng(99);

inline std::vector<long long> generate_uniform(int n) {
    std::vector<long long> a(n);
    for (int i = 0; i < n; i++)
        a[i] = (long long)i * 10;       // cast before multiply — i*10 overflows int at n>214M
    return a;
}

inline std::vector<long long> generate_random(int n) {
    std::uniform_int_distribution<int> d(1, 1000);
    std::vector<long long> a(n);
    a[0] = 0;
    for (int i = 1; i < n; i++)       
        a[i] = a[i - 1] + d(rng);
    return a;
}

inline std::vector<long long> generate_quadratic(int n) {
    std::vector<long long> a(n);
    for (int i = 0; i < n; i++)
        a[i] = (long long)i * i;       
    return a;
}

// Exponential: values grow as e^x — very skewed, dense at the start,
// sparse at the end. Stresses interpolation search badly because it
// assumes uniform spacing, which is maximally violated here.
//

inline std::vector<long long> generate_exponential(int n) {
    std::vector<long long> a(n);
    for (int i = 0; i < n; i++)
        a[i] = (long long)(exp((double)i / n * 20));  // range: e^0=1 to e^20
    return a;
}

// Clustered: small steps within a cluster, large jumps between clusters.
// Tests alpha adaptation directly — interpolation overshoots across gaps,
// so chameleon should shift alpha toward binary at cluster boundaries.
static const int CLUSTER_SIZE = 20;    // elements per cluster
static const int CLUSTER_STEP = 1;     // value increment within a cluster
static const int CLUSTER_GAP = 300;   // value jump between clusters

inline std::vector<long long> generate_clustered(int n) {
    std::vector<long long> a(n);
    long long val = 0;                  
    for (int i = 0; i < n; i++) {
        if (i > 0 && i % CLUSTER_SIZE == 0) val += CLUSTER_GAP;  // big jump between clusters
        else                                 val += CLUSTER_STEP;  // tiny step within cluster
        a[i] = val;
    }
    return a;
}


inline std::vector<long long> generate_duplicates(int n) {
    std::vector<long long> a(n);
    for (int i = 0; i < n; i++)
        a[i] = (long long)(i / 10) * 10;   // 0,0,...,10,10,...,20,...
    return a;
}

// Single-gap adversarial:
// Perfect uniform spacing interrupted by exactly one massive gap at the
// midpoint. Pure interpolation search will severely overshoot when the

std::vector<long long> generate_adversarial(int n) {
    std::vector<long long> a(n);
    long long mid_val = (long long)(n / 2) * 10; // value at the halfway point
    long long fixed_gap = mid_val * 50;           // gap is always 50x the midpoint — controlled

    for (int i = 0; i < n; i++) {
        if (i < n / 2)
            a[i] = (long long)i * 10;
        else
            a[i] = (long long)i * 10 + fixed_gap;
    }
    return a;
}