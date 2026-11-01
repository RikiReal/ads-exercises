/* Part of 051024 ADS1
   University of Vienna
   Author: Sagar Kale, earlier version updated with help of ChatGPT (OpenAI), 2026
   NOTE: THE MAIN PURPOSE OF THIS CODE IS DEMONSTRATION OF DATA STRUCTURE
   CONCEPTS. THIS CODE MAY NOT NECESSARILY SHOW BEST SOFTWARE ENGINEERING
   PRACTICES!
*/

#include "answer.h"
#include <iostream>
#include <utility>

using namespace std;

void radix_sort(int arr[], int n) {
    if (n <= 0)
        return;

    int max_val = arr[0];

    for (int i = 1; i < n; ++i) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }

    // Question 1
    int exp = 1;

    while (max_val / exp > 0) {
        int count[10] = {0};
        int output[n];

        // Count the frequency of each digit first
        for (int i = 0; i < n; i++) {
            int digit = (arr[i] / exp) % 10;
            count[digit] = count[digit] + 1;
        }

        // Then count the number of numbers that match that digit (stable array)
        for (int digit = 1; digit <= 9; digit++) {
            count[digit] += count[digit-1];
        }

        // Finally sort the array, from right to left
        for (int i = n - 1; i >= 0; i--) {
            int digit = (arr[i] / exp) % 10;
            output[count[digit] - 1] = arr[i];
            count[digit] = count[digit] - 1;
        }

        // Prepare array for next iteration
        for (int i = 0; i < n; i++) {
            arr[i] = output[i];
        }

        for (int i = 0; i < n; i++) {
            std::cout << arr[i] << " ";
        }
        std::cout << "\n";

        exp *= 10;
    }
}

int partition(int arr[], int i, int k) {
    int tail1 = i - 1;
    for (int tail2 = i; tail2 < k; ++tail2) {
        if (arr[tail2] < arr[k]) {
            std::swap(arr[tail1 + 1], arr[tail2]);
            ++tail1;
        }
    }
    std::swap(arr[tail1 + 1], arr[k]);
    return tail1 + 1;
}

int mystery(int arr[], int n, int k) {
    int i = 0;
    int j = n - 1;

    while (i < j) {
        int p = partition(arr, i, j);

        if (p == k - 1)
            return arr[p];

        if (p < k - 1) {
            // Question 2
            i = p + 1;
        } else {
            // Question 3
            j = p - 1;
        }
    }

    return arr[i];
}
