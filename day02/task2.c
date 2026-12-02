#include <stdio.h>

char SEQ[] = {'r', 'o', 'y', 'g', 'b', 'v'};
size_t SEQLEN = 6;

int dist_to_next(char curr, char next)
{
    int curr_idx = -1, next_idx = -1;
    for (int i = 0; i < SEQLEN; i++)
    {
        if (SEQ[i] == curr)
        {
            curr_idx = i;
        }
        if (SEQ[i] == next)
        {
            next_idx = i;
        }
        if (curr_idx > 0 && next_idx > 0)
        {
            break;
        }
    }
    int distance = ((6 - curr_idx) + next_idx) % 6;
    distance = distance == 0 ? 6 : distance;

    return distance;
}

int max_dist_perm(char file_path[])
{
    int seq_freq[6] = {0};
    FILE *fptr = fopen(file_path, "r");

    char c;
    while ((c = fgetc(fptr)) != EOF)
    {
        for (int i = 0; i < SEQLEN; i++)
        {
            if (SEQ[i] == c)
            {
                seq_freq[i]++;
                break;
            }
        }
    }
    printf("\n");
    int total_dist = 0;
    int prev = -1;
    char first = -1;
    for (int i = SEQLEN - 1; i >= 0; i--)
    {
        // go in reverse order for max distance
        // shift left and traverse in reverse
        int shifted = (i + 1) % 6;
        int count = seq_freq[shifted];
        if (first < 0 && count > 0)
        {
            // store first char with an occurrence
            first = shifted;
        }
        if (count > 0)
        {
            total_dist += 6 * (count - 1);
            if (prev >= 0)
            {
                total_dist += dist_to_next(SEQ[prev], SEQ[shifted]);
            }
            prev = shifted;
        }
    }

    total_dist += dist_to_next('r', SEQ[first]);
    printf("total dist: %d\n", total_dist);

    return total_dist;
}

int main()
{
    char input_file[] = "./input/input.txt";
    int result = max_dist_perm(input_file);
    // printf("total distance: %d", result);
    // printf("\n");
    return 0;
}
