// 2026 Advent of Code Day One - Dusty Shed
// (Completed: December 28 2026)
// Identify the three most common IDs in input.txt

// Plan:
// - open file
// - loop through contents, create key-value map with counts
// - Return 3 most common IDs

#include <stdio.h>
#include <stdlib.h>
#include <math.h> // For INFINITY

int main(int argc, char **argv) {

    const char* file_name = "./input.txt";

    FILE* input_file = fopen(file_name, "r");
    if (!input_file) {
        perror("File opening failed.");
        return 1;
    }

    int map[1001] = {0};

    char buf[5];
    while ((fgets(buf, sizeof buf, input_file)) != NULL) {
        //printf("%s", buf);
        //printf("Buffer: [%s]\n", buf);
        int key = atoi(buf);
        map[key] += 1;
    }


    if (ferror(input_file)) {
        puts("I/O Error when reading.");
        return 1;
    }
    else if (feof(input_file)) {
        puts("End of file reached successfully.");
    }

    /*for (int i=0; i<1000; i++) {
        printf("%d %d\n", i, map[i]);
        }*/

    // PART 1
    // Get the 3 keys with highest counts
    int common_ids[3] = {0,1,2};
    for (int i = 1; i < 1000; i++) {
        if (map[i] > map[common_ids[0]]) {
            common_ids[2] = common_ids[1];
            common_ids[1] = common_ids[0];
            common_ids[0] = i;
        } else if (map[i] > map[common_ids[1]]) {
            common_ids[2] = common_ids[1];
            common_ids[1] = i;
        } else if (map[i] > map[common_ids[2]]) {
            common_ids[2] = i;
        }
    }

    for (int i=0; i<3; i++) {
        printf("\n%d", common_ids[i]);
    }
    printf("\n");

    int result = 1;
    for (int i=0; i<3; i++) {
        result *= common_ids[i];
    }

    printf("Result (Part1): %d\n", result);

    // PART 2
    // Get 3 with lowest counts
    int least_common_ids[3] = {*common_ids};
    for (int i = 1; i < 1000; i++) {
        //printf("%d, %d\n",i, map[i]);
        if (map[i] != 0) {
            if (map[i] < map[least_common_ids[0]]) {
                least_common_ids[2] = least_common_ids[1];
                least_common_ids[1] = least_common_ids[0];
                least_common_ids[0] = i;
            } else if (map[i] < map[least_common_ids[1]]) {
                least_common_ids[2] = least_common_ids[1];
                least_common_ids[1] = i;
            } else if (map[i] < map[least_common_ids[2]]) {
                least_common_ids[2] = i;
            }
        }
    }

    for (int i=0; i<3; i++) {
        printf("%d\n", least_common_ids[i]);
    }

    int result_2 = 1;
    for (int i=0; i<3; i++) {
        result_2 *= least_common_ids[i];
    }

    printf("Result (Part2): %d\n", result_2);


    fclose(input_file);
    return 0;
}
