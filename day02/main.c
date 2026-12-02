#include <stdio.h>

int dist_to_next(char curr, char next)
{
    char seq[] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int size = sizeof(seq) / sizeof(seq[0]);

    int curr_idx = -1, next_idx = -1;
    for (int i = 0; i < size; i++)
    {
        if (seq[i] == curr)
        {
            curr_idx = i;
        }
        if (seq[i] == next)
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

int run_on_file(char path[])
{
    FILE *fptr = fopen(path, "r");

    if (fptr == NULL)
    {
        printf("unable to open file");
        return -1;
    }

    char curr = 'r';
    char next;
    int total_dist = 0;
    while ((next = fgetc(fptr)) != EOF)
    {
        total_dist += dist_to_next(curr, next);
        curr = next;
    }

    fclose(fptr);

    return total_dist;
}

void test()
{
    char seq[] = "vvvvvv";
    int seq_len = sizeof(seq) / sizeof(seq[0]);
    int total_dist = dist_to_next('r', seq[0]);

    int i = 0;
    while (i + 1 < seq_len - 1)
    {
        total_dist += dist_to_next(seq[i], seq[i + 1]);
        printf("%c -> %c | dist: %d", seq[i], seq[i + 1], total_dist);
        printf("\n");
        i++;
    }

    printf("total distance: %d\n", total_dist);
}

int main()
{
    char input_file[] = "./input.txt";
    int result = run_on_file(input_file);
    printf("total distance: %d", result);
    printf("\n");
    return 0;
}
