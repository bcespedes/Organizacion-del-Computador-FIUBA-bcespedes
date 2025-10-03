#include <stdbool.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>


bool isPowerOfTwo(int num) {
    return num > 0 && (num & (num - 1)) == 0;
}


bool isInteger(const char *str) {
    char *endptr;
    long value = strtol(str, &endptr, 10);

    return (*endptr == '\0') && (value >= INT_MIN && value <= INT_MAX);
}


bool canCreateValidCache(int cacheSizeBytes, int linesPerSet, int amountOfSets) {
    // max cache size: 2^32 bytes
    if (cacheSizeBytes <= 0 || cacheSizeBytes > pow(2, 32)) {
        return false;
    }

    if (linesPerSet <= 0 || amountOfSets <= 0) {
        return false;
    }

    // worst case: 1 byte per block
    if ((amountOfSets * linesPerSet * 1) > cacheSizeBytes) {
        return false;
    }

    return true;
}