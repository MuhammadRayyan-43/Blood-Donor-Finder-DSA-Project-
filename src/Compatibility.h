#pragma once
#include <string>
#include "Config.h"
#include "Date.h"
#include "HashMap.h"

// Owner: Member 3
// Rows = donor's group, columns = patient's group,
// order: O-, O+, A-, A+, B-, B+, AB-, AB+ (same as GroupIndex::groupIndex)
extern const bool COMPATIBLE[NUM_GROUPS][NUM_GROUPS];

bool canDonate(const std::string& donorGroup, const std::string& patientGroup);  // O(1)

// Fills results[] with eligible, compatible donors living in `city`,
// sorted longest-since-last-donation first. Returns how many were found.
int searchCompatible(const GroupIndex& index, const std::string& patientGroup,
                     const std::string& city, Date onDate,
                     DonorNode* results[], int max);
