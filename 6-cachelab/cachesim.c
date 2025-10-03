#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include <limits.h> // INT_MIN, INT_MAX
#include <stdbool.h>

#include "cachesim.h"
#include "main_logic/headers/main_logic.h"
#include "main_logic/headers/validations.h"
#include "main_logic/headers/prints.h"


int main(int argc, char *argv[]) {

    if (argc != 5 && argc != 8) {
        fprintf(stderr, 
            "Error: Incorrect number of arguments. Number of arguments must be 4 or 7 (using -v option).\n"
        );
        return 1;
    }

    const char *filename = argv[1];

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: File '%s' does not exist.\n", filename);
        return 1;
    }

    int C = atoi(argv[2]);
    int E = atoi(argv[3]);
    int S = atoi(argv[4]);
    bool isVerbose = false;
    int n = 0;
    int m = 0;

    if (!isValidCacheArgs(C, E, S))
        return 1;

    if (argc == 8)
        if (!isValidVerboseArgs(argv, &isVerbose, &n, &m))
            return 1;

    cacheSim(file, C, E, S, isVerbose, n, m);
    fclose(file);

    return 0;
}


bool isValidCacheArgs(int C, int E, int S) {
    if (!isPowerOfTwo(C) || !isPowerOfTwo(E) || !isPowerOfTwo(S)) {
        fprintf(stderr, "Error: C, E, and S must be powers of 2.\n");
        return false;
    }

    if (!canCreateValidCache(C, E, S)) {
        fprintf(stderr, "Error: Invalid cache parameters.\n");
        return false;
    }

    return true;
}


bool isValidVerboseArgs(char *argv[], bool *isVerbose, int *n, int *m) {

    if (strcmp(argv[5], "-v") != 0) {
        fprintf(stderr, "Error: Expected '-v' flag.\n");
        return false;
    }

    if (!isInteger(argv[6]) || !isInteger(argv[7])) {
        fprintf(stderr, "Error: n and m must be integers.\n");
        return false;
    }

    *isVerbose = true;
    *n = atoi(argv[6]);
    *m = atoi(argv[7]);

    if (*n < 0 || *n > *m) {
        fprintf(stderr, "Error: 0 ≤ n ≤ m must be satisfied.\n");
        return false;
    }

    return true;
}
