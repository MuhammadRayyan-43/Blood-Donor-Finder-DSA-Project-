#pragma once
#include <string>
#include "DonorList.h"

// Owner: Member 4
enum SortKey { BY_NAME, BY_BLOOD_GROUP, BY_LAST_DONATION, BY_ID };

bool comesBefore(const Donor& a, const Donor& b, SortKey key);      // shared by all sorts

void mergeSort(Donor arr[], int left, int right, SortKey key);      // O(n log n), reports
void mergeHalves(Donor arr[], int left, int mid, int right, SortKey key);
void insertionSort(DonorNode* arr[], int n);                        // search results
void bubbleSort(Donor arr[], int n);                                // top donors
int binarySearch(Donor arr[], int n, const std::string& id);        // arr sorted BY_ID

void reportSorted(const DonorList& list, SortKey key);              // Admin report
void topDonors(const DonorList& list, int count);                   // leaderboard
