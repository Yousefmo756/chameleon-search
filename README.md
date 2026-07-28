# Chameleon Search

## Overview

Chameleon Search is a hybrid search algorithm designed for sorted arrays that dynamically adapts between **Binary Search** and **Interpolation Search** based on the distribution of the data.

Unlike traditional hybrid algorithms that switch between search methods using fixed rules, Chameleon Search continuously adjusts its probing strategy using an adaptive weighting factor (**α**). This allows the algorithm to behave like:

* **Interpolation Search** on uniformly distributed data.
* **Binary Search** on irregular or highly skewed data.
* A balanced hybrid for partially uniform distributions.

This project implements and benchmarks Chameleon Search against several existing search algorithms on multiple data distributions.

---

## Features

* Adaptive hybrid search algorithm (Chameleon Search)
* Two implementations:

  * Iterative adaptive version
  * Divide-and-Conquer recursive version
* Automatic distribution analysis using sampled gap variance
* Dynamic alpha (α) adjustment during iterative search
* Benchmarking against:

  * Binary Search
  * Interpolation Search
  * Interpolated Binary Search (IBS)
  * Interpolation-Once Binary Search (IOBS)
* Multiple synthetic dataset generators
* Performance comparison using average probe count

---

## Algorithm

For every search, Chameleon Search computes a probe position as

```
probe = α × midpoint + (1 − α) × interpolation_position
```

where

* **midpoint** is the Binary Search midpoint.
* **interpolation_position** is the estimated position used by Interpolation Search.
* **α** is an adaptive parameter in the range:

```
0 ≤ α ≤ 0.85
```

Interpretation:

| α Value | Behavior                  |
| ------- | ------------------------- |
| 0.0     | Pure Interpolation Search |
| 0.85    | Mostly Binary Search      |
| Between | Hybrid behavior           |

The iterative version further updates α after each probe according to how effectively the search interval shrinks.

---

## Computing α

The algorithm estimates the distribution of the array by sampling gaps between adjacent elements.

Instead of scanning the entire array, it:

1. Divides the array into logarithmically many regions.
2. Samples two gaps from each region.
3. Computes the coefficient of variation (CV).
4. Uses the CV as α (capped at 0.85).

This provides a lightweight estimate of distribution irregularity while avoiding a full O(n) preprocessing pass.

---

## Search Algorithms Included

* Chameleon Search (Iterative)
* Chameleon Search (Divide-and-Conquer)
* Binary Search
* Interpolation Search
* Interpolated Binary Search (IBS)
* Interpolation-Once Binary Search (IOBS)

---

## Dataset Distributions

The benchmark supports the following sorted datasets:

1. Uniform
2. Random
3. Quadratic
4. Exponential
5. Clustered
6. Duplicates
7. Single-gap Adversarial

Users may benchmark a single distribution or all distributions sequentially.

---

## Benchmarking

Performance is measured using the average number of probes (comparisons) required to locate keys.

Two categories of searches are tested:

* Successful searches (existing keys)
* Unsuccessful searches (missing keys)

By default:

* 200 existing keys are selected randomly.
* 200 missing keys are generated.

The benchmark reports:

* Average probes
* Number of successful searches
* Best-performing algorithm

Example output:

```
Algorithm                  Found       Avg Probes

Chameleon (Iterative)      200/200     4.11
Chameleon (DnC)            200/200     4.34
Binary Search              200/200     13.00
Interpolation Search       200/200     2.97
IBS                        200/200     5.21
IOBS                       200/200     7.10
```

---

## Program Usage

Compile the project:

```bash
g++ chameleon_alpha.cpp -o chameleon
```

Run:

```bash
./chameleon
```

The program will prompt for:

1. Array size
2. Distribution type
3. Key selection mode

Example:

```
Enter array size n:
1000000

Select distribution:
1. Uniform
2. Random
3. Quadratic
4. Exponential
5. Clustered
6. Duplicates
7. Single-gap Adversarial
8. All

Choice:
```

---

## Project Structure

```
.
├── chameleon.cpp      # Main implementation
├── benchmark3.h             # Dataset generation utilities
└── README.md
```

---

## Complexity

| Algorithm            | Average                          | Worst Case          |
| -------------------- | -------------------------------- | ------------------- |
| Binary Search        | O(log n)                         | O(log n)            |
| Interpolation Search | O(log log n) on uniform data     | O(n)                |
| IBS                  | Between Binary and Interpolation | O(log n)            |
| IOBS                 | O(log n)                         | O(log n)            |
| Chameleon Search     | Adaptive                         | O(log n) worst case |

---

## Motivation

Interpolation Search is extremely efficient on uniformly distributed data but performs poorly when spacing becomes irregular.

Binary Search guarantees logarithmic performance regardless of distribution but ignores valuable distribution information.

Chameleon Search combines the strengths of both by adapting its probing strategy to the characteristics of the input data, aiming to improve practical search efficiency across a wide range of distributions.

---

## Future Improvements

* Automatic learning of α from previous searches
* Support for dynamic arrays
* Parallel benchmarking
* Real-world dataset evaluation
* Additional adaptive heuristics

---

## Authors

Developed as a university research project exploring adaptive hybrid search algorithms and their performance across different data distributions.
