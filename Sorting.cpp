#include "Sorting.h"
#include <iostream>
using namespace std;

bool comesBefore(const Donor& a, const Donor& b, SortKey key) {
    // TODO (Member 4)
    return false;
}

void mergeSort(Donor arr[], int left, int right, SortKey key) {
    // TODO (Member 4)
}

void mergeHalves(Donor arr[], int left, int mid, int right, SortKey key) {
    // TODO (Member 4)
}

void insertionSort(DonorNode* arr[], int n) {
    // TODO (Member 4): longest since last donation first
}

void bubbleSort(Donor arr[], int n) {
    // TODO (Member 4): most donations first, stop early if no swaps
}

int binarySearch(Donor arr[], int n, const string& id) {
    // TODO (Member 4)
    return -1;
}

void reportSorted(const DonorList& list, SortKey key) {
    // TODO (Member 4): toArray -> mergeSort -> print
}

void topDonors(const DonorList& list, int count) {
    // TODO (Member 4): toArray -> bubbleSort -> print first `count`
}
