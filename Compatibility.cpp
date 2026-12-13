#include "Compatibility.h"
#include "Sorting.h"
using namespace std;

const bool COMPATIBLE[NUM_GROUPS][NUM_GROUPS] = {
//  patient: O-  O+  A-  A+  B-  B+  AB- AB+
/* O-  */  { 1,  1,  1,  1,  1,  1,  1,  1 },
/* O+  */  { 0,  1,  0,  1,  0,  1,  0,  1 },
/* A-  */  { 0,  0,  1,  1,  0,  0,  1,  1 },
/* A+  */  { 0,  0,  0,  1,  0,  0,  0,  1 },
/* B-  */  { 0,  0,  0,  0,  1,  1,  1,  1 },
/* B+  */  { 0,  0,  0,  0,  0,  1,  0,  1 },
/* AB- */  { 0,  0,  0,  0,  0,  0,  1,  1 },
/* AB+ */  { 0,  0,  0,  0,  0,  0,  0,  1 }
};

bool canDonate(const string& donorGroup, const string& patientGroup) {
    // TODO (Member 3)
    return false;
}

int searchCompatible(const GroupIndex& index, const string& patientGroup,
                     const string& city, Date onDate,
                     DonorNode* results[], int max) {
    // TODO (Member 3)
    return 0;
}
