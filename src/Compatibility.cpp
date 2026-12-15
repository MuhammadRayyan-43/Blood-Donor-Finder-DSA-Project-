#include "Compatibility.h"
#include "Sorting.h"
using namespace std;

// Order of groups everywhere (same as GroupIndex::groupIndex):
//   0    1    2    3    4    5    6     7
//   O-   O+   A-   A+   B-   B+   AB-   AB+
//
// Row = donor's group, column = patient's group.
// true means the donor CAN give blood to the patient.
const bool COMPATIBLE[NUM_GROUPS][NUM_GROUPS] = {
    //  O-     O+     A-     A+     B-     B+     AB-    AB+      <- patient
    {  true,  true,  true,  true,  true,  true,  true,  true },  // O-  (universal donor)
    { false,  true, false,  true, false,  true, false,  true },  // O+
    { false, false,  true,  true, false, false,  true,  true },  // A-
    { false, false, false,  true, false, false, false,  true },  // A+
    { false, false, false, false,  true,  true,  true,  true },  // B-
    { false, false, false, false, false,  true, false,  true },  // B+
    { false, false, false, false, false, false,  true,  true },  // AB-
    { false, false, false, false, false, false, false,  true },  // AB+
};

// Group names in the same order, so we can turn a row number back into "A+" etc.
static const string GROUP_NAMES[NUM_GROUPS] = { "O-", "O+", "A-", "A+", "B-", "B+", "AB-", "AB+" };

// O(1): two lookups and one table read.
bool canDonate(const string& donorGroup, const string& patientGroup) {
    int donor = GroupIndex::groupIndex(donorGroup);
    int patient = GroupIndex::groupIndex(patientGroup);
    if (donor == -1 || patient == -1) return false;
    return COMPATIBLE[donor][patient];
}

int searchCompatible(const GroupIndex& index, const string& patientGroup,
                     const string& city, Date onDate,
                     DonorNode* results[], int max) {
    int patient = GroupIndex::groupIndex(patientGroup);
    if (patient == -1 || max <= 0) return 0;

    // Step 1: collect every matching donor into a temporary list.
    DonorNode* found[MAX_RESULTS];
    int count = 0;

    for (int g = 0; g < NUM_GROUPS; g++) {
        if (!COMPATIBLE[g][patient]) continue;    // this group can't donate to the patient

        // walk the chain of donors in group g
        for (HashNode* node = index.getGroup(GROUP_NAMES[g]); node != nullptr; node = node->next) {
            DonorNode* donor = node->donor;

            bool sameCity = (donor->data.city == city);
            bool eligible = donor->data.isEligible(onDate);   // available + 90-day rule

            if (sameCity && eligible && count < MAX_RESULTS) {
                found[count] = donor;
                count++;
            }
        }
    }

    // Step 2: sort, longest since last donation first (Member 4's insertionSort).
    insertionSort(found, count);

    // Step 3: copy the best `max` donors into results[].
    if (count > max) count = max;
    for (int i = 0; i < count; i++)
        results[i] = found[i];

    return count;
}