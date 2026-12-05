#pragma once
// Shared constants used by every module (owner: Member 1).
// Change a number here instead of hard-coding it in your file.

const int MAX_CITIES = 20;          // max cities in the map (graph size)
const int HASH_SIZE = 101;          // buckets in the donor hash map (prime)
const int NUM_GROUPS = 8;           // O-, O+, A-, A+, B-, B+, AB-, AB+
const int EMERGENCY_CAPACITY = 20;  // emergency circular queue size
const int UNDO_CAPACITY = 50;       // undo stack size
const int ELIGIBLE_DAYS = 90;       // days a donor must wait between donations
const int MAX_RESULTS = 100;        // max donors returned by one search
