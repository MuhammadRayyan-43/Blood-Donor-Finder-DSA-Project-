
#include "Sorting.h"
#include <iostream>
using namespace std;

bool comesBefore(const Donor& a, const Donor& b, SortKey key) {
    if(key==BY_NAME)
        return a.name<b.name;

    if(key==BY_BLOOD_GROUP)
        return a.bloodGroup<b.bloodGroup;

    if(key==BY_LAST_DONATION)
        return a.lastDonation.toDays()<b.lastDonation.toDays();

    if(key==BY_ID)
        return a.id<b.id;

    return false;
}

void mergeSort(Donor arr[], int left, int right, SortKey key) {
    if(left<right) {
        int mid=(left+right)/2;

        mergeSort(arr,left,mid,key);
        mergeSort(arr,mid+1,right,key);

        mergeHalves(arr,left,mid,right,key);
    }
}

void mergeHalves(Donor arr[], int left, int mid, int right, SortKey key) {
    int n1=mid-left+1;
    int n2=right-mid;

    Donor* L=new Donor[n1];
    Donor* R=new Donor[n2];

    for(int i=0;i<n1;i++)
        L[i]=arr[left+i];

    for(int j=0;j<n2;j++)
        R[j]=arr[mid+1+j];

    int i=0,j=0,k=left;

    while(i<n1 && j<n2) {
        if(comesBefore(L[i],R[j],key))
            arr[k++]=L[i++];
        else
            arr[k++]=R[j++];
    }

    while(i<n1)
        arr[k++]=L[i++];

    while(j<n2)
        arr[k++]=R[j++];

    delete[] L;
    delete[] R;
}

void insertionSort(DonorNode* arr[], int n) {
    for(int i=1;i<n;i++) {
        DonorNode* temp=arr[i];
        int j=i-1;

        while(j>=0 && arr[j]->data.lastDonation.toDays()<temp->data.lastDonation.toDays()) {
            arr[j+1]=arr[j];
            j--;
        }

        arr[j+1]=temp;
    }
}

void bubbleSort(Donor arr[], int n) {
    for(int i=0;i<n-1;i++) {
        bool swapped=false;

        for(int j=0;j<n-i-1;j++) {
            if(arr[j].history.totalDonations()<arr[j+1].history.totalDonations()) {
                Donor temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
                swapped=true;
            }
        }

        if(!swapped)
            break;
    }
}

int binarySearch(Donor arr[], int n, const string& id) {
    int left=0;
    int right=n-1;

    while(left<=right) {
        int mid=(left+right)/2;

        if(arr[mid].id==id)
            return mid;

        if(arr[mid].id<id)
            left=mid+1;
        else
            right=mid-1;
    }

    return -1;
}

void reportSorted(const DonorList& list, SortKey key) {
    int n=list.getSize();

    if(n==0) {
        cout<<"No donors found"<<endl;
        return;
    }

    Donor* arr=new Donor[n];

    list.toArray(arr,n);

    mergeSort(arr,0,n-1,key);

    for(int i=0;i<n;i++) {
        arr[i].display();
        cout<<"-------------------"<<endl;
    }

    delete[] arr;
}

void topDonors(const DonorList& list, int count) {
    int n=list.getSize();

    if(n==0) {
        cout<<"No donors found"<<endl;
        return;
    }

    Donor* arr=new Donor[n];

    list.toArray(arr,n);

    bubbleSort(arr,n);

    if(count>n)
        count=n;

    for(int i=0;i<count;i++) {
        arr[i].display();
        cout<<"Total Donations: "<<arr[i].history.totalDonations()<<endl;
        cout<<"-------------------"<<endl;
    }

    delete[] arr;
}
