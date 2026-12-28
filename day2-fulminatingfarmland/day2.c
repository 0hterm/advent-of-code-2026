// 2026 Advent of Code Day Two - Fulminating Farmland
// (Completed: N/A)
//
// The robot follows a repeating pattern of 'roygbv'.
//
// The robot has a program (your puzzle input) which
// tells it which color of waypoint to go to next.
// The robot always goes to the very next waypoint of
// the indicated color. So, if the robot were at a
// red waypoint, an instruction of o would cause it
// to travel a distance of 1.
//
// Program: input.txt

#include <stdio.h>
#include <string.h>

struct Map {
    char key;
    int val;
};

struct Map find_by_key(char key, struct Map *map, int map_size) {
    for (int i=0; i<map_size; i++) {
        if (map[i].key == key) {
            return map[i];
        }
    }
    printf("Could not find key '%c' in map.\n", key);
    struct Map not_found = { key, -1 };
    return not_found;
};

int calculate_steps(struct Map curr, struct Map dest) {
    if (curr.val < dest.val) {
        return dest.val - curr.val;
    } else {
        return 6 - curr.val + dest.val;
    }
}


int main(int argc, char **argv) {

    const char* fname = "./input.txt";

    FILE* fp = fopen(fname, "r");
    if (!fp) {
        perror("File opening failed.");
        return 1;
    }

    // roygbv (n: 6)
    // r - 0
    // o - 1
    // y - 2
    // g - 3
    // b - 4
    // v - 5
    //
    // Plan:
    // Steps needed at point if current is
    // less than destination = value at destination - value at current position.
    //
    // Steps needed at point if current is greater than
    // destination = 6 - value at current position + value at destination

    int map_n = 6;
    char str[] = "vbgyor";
    struct Map map[map_n];

    for (int i=0; i<map_n; i++) {
        map[i].key = str[strlen(str)-1];
        str[strlen(str)-1] = '\0';
        map[i].val = i;
    }

    int total_steps = 0;

    for (int i=0; i<map_n; i++) {
        printf("k: %c \t v: %d\n", map[i].key, map[i].val);
    }

    int c;
    struct Map curr = find_by_key('r', map, map_n);
    int steps = 0;

    while ((c = fgetc(fp)) != EOF) {
        if (c != '\n') {
            printf("%c", c);

            struct Map dest = find_by_key(c, map, map_n);
            if (dest.val == -1) {
                printf("\nERROR: Invalid input: %c\n", c);
                fclose(fp);
                return 1;
            }

            steps += calculate_steps(curr, dest);
            curr = dest;
        }
    }

    printf("\nTotal steps taken: %d", steps);

    fclose(fp);

    return 0;
}
