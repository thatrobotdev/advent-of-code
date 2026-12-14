#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BUFFER_SIZE 30
#define MAX_UNIQUE_IDS 10000

struct IdFrequency {
        int id;
        int frequency;
};

int idcmp(const void *p1, const void *p2) {
    const int i1 = ((const struct IdFrequency *)p1)->frequency;
    const int i2 = ((const struct IdFrequency *)p2)->frequency;
    
    if(i1 < i2) {
        return -1;
    }

    if(i1 == i2) {
        return 0;
    }

    if(i1 > i2) {
        return 1;
    }

    exit(1);
}

int main(int argc, char *argv[])
{
    if(argc < 2) {
        printf("Usage: ./a.out input.txt\n");
        exit(0);
    }

    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Unable to open \"%s\".\n", argv[1]);
        exit(1);
    }

    char buffer[BUFFER_SIZE];

    struct IdFrequency ids[MAX_UNIQUE_IDS] = {0};
    int uniqueIds = 0;

    while (fgets(buffer, sizeof(buffer), fp)) {
        // printf("buffer: %s", buffer);
        int input = atoi(buffer);
        // printf("input: %i\n", input);

        bool idFound = false;
        for(int i = 0; i < uniqueIds && !idFound; i++) {
            if(ids[i].id == input) {
                // printf("ID Found: %i (%i previous)\n", input, ids[i].frequency);
                ids[i].frequency++;
                idFound = true;
            }
        }

        if(!idFound) {
            // printf("New ID:   %i\n", input);
            ids[uniqueIds].id = input;
            ids[uniqueIds].frequency++;
            uniqueIds++;
        }

    }

    fclose(fp);

    qsort(ids, uniqueIds, sizeof(struct IdFrequency), idcmp);

    // for(int i = 0; i < uniqueIds; i++) {
    //     printf("ids[%i]: %i (%i occurrences).\n", i, ids[i].id, ids[i].frequency);
    // }

    // printf("There are %i Unique IDs.\n", uniqueIds);

    const struct IdFrequency firstMostCommon = ids[uniqueIds - 1];
    const struct IdFrequency secondMostCommon = ids[uniqueIds - 2];
    const struct IdFrequency thirdMostCommon = ids[uniqueIds - 3];

    printf("The three most common IDs are %i (%i occurrences), %i (%i occurrences), and %i (%i occurrences).\n", firstMostCommon.id, firstMostCommon.frequency, secondMostCommon.id, secondMostCommon.frequency, thirdMostCommon.id, thirdMostCommon.frequency);
    
    const int answer1 = ids[uniqueIds - 1].id * ids[uniqueIds - 2].id * ids[uniqueIds - 3].id;
    printf("Answer 1: If you multiply together the three IDs which appear most often, you get %i.\n", answer1);

    const struct IdFrequency firstLeastCommon = ids[0];
    const struct IdFrequency secondLeastCommon = ids[1];
    const struct IdFrequency thirdLeastCommon = ids[2];

    printf("The three least common IDs are %i (%i occurrences), %i (%i occurrences), and %i (%i occurrences).\n", firstLeastCommon.id, firstLeastCommon.frequency, secondLeastCommon.id, secondLeastCommon.frequency, thirdLeastCommon.id, thirdLeastCommon.frequency);
    
    const int answer2 = firstLeastCommon.id * secondLeastCommon.id * thirdLeastCommon.id;
    printf("Answer 2: If you multiply together the three IDs which appear least often, you get %i.\n", answer2);
    
    exit(0);
}