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

int find_index(char key, struct Map *map, int map_size) {
    for (int i=0; i<map_size; i++) {
        if(map[i].key == key) {
            return i;
        }
    }
    return -1;
}

int calculate_steps(struct Map curr, struct Map dest) {
    if (curr.val < dest.val) {
        return dest.val - curr.val;
    } else {
        return 6 - curr.val + dest.val;
    }
}

struct Map find_next(int curr, struct Map *map, int map_n) {
    for (int i=curr+1; i<map_n; i++) {
        if (map[i].val > 0) {
            return map[i];
        }
    }
    struct Map not_found = { 'z', -1 };
    return not_found;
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

    /*for (int i=0; i<map_n; i++) {
        printf("k: %c \t v: %d\n", map[i].key, map[i].val);
    }*/

    int c;
    struct Map curr = find_by_key('r', map, map_n);
    int steps = 0;

    while ((c = fgetc(fp)) != EOF) {
        if (c != '\n') {
            //printf("%c", c);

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

    printf("\nTotal steps taken (Part 1): %d\n", steps);

    // Part 2 - Rearrange input to make maximum steps
    // Example Program 'rybryb':
    // Answer: 'rrbbyy', steps = 32
    //
    // Plan:
    // - Get count map of input.txt
    // - Start with 'r' than go backwards from 'v'.
    // - Add 6 for all jumps between the same char key
    // - Add 6 - value at current + value at destination for jumps between different char keys IF curr key > dest
    //   else add value at destination
    // - return steps

    struct Map count_map[map_n];
    char str2[] = "oygbvr";

    for (int i=0; i<map_n; i++) {
        count_map[i].key = str2[strlen(str2)-1];
        str2[strlen(str2)-1] = '\0';
        count_map[i].val = 0;
    }

    rewind(fp);
    while ((c = fgetc(fp)) != EOF) {
        if (c != '\n') {
            int curr_i = find_index(c, count_map, map_n);
            count_map[curr_i].val++;
        }
    }

    char curr_key = 'r';
    int longest_steps = 6 * count_map[0].val;
    int i = 0;
    while (i<map_n) {

        struct Map next = find_next(i, count_map, map_n);
        if (next.val == -1) {
            break;
        }

        //printf("%d, %c, %d\n", i, next.key, next.val);
        //printf("key: %c \t count: %d\n", count_map[i].key, count_map[i].val);

        // - Add 6 - value at current + value at destination for jumps between different char keys IF curr key > dest
        //   else add value at destination
        if (curr_key == 'r') {
            longest_steps += find_by_key(next.key, map, map_n).val;
            longest_steps += 6 * (find_by_key(next.key, count_map, map_n).val - 1);
        } else {
            longest_steps += 6 - find_by_key(curr_key, map, map_n).val + find_by_key(next.key, map, map_n).val;
            longest_steps += 6 * (find_by_key(next.key, count_map, map_n).val - 1);
        }

        i = find_index(next.key, count_map, map_n);
        curr_key = next.key;
    }

    printf("Longest trip possible (Part 2): %d\n", longest_steps);
    fclose(fp);

    return 0;
}
