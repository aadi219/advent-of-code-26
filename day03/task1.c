#include <stdio.h>

int bin_search(int lo, int hi, int arr[], int key)
{
    while (lo <= hi)
    {
        int mid = (lo + hi) / 2;
        if (arr[mid] == key)
        {
            return mid;
        }
        else if (arr[mid] > key)
        {
            hi = mid - 1;
        }
        else
        {
            lo = mid + 1;
        }
    }
    return -1;
}

int grid_to_linear(int x, int y, int cols)
{
    return (y * cols) + x;
}

int min(int a, int b)
{
    return a < b ? a : b;
}

void find_squares(int arr[], int len, int rows, int cols)
{

    int bound = rows > cols ? rows : cols;
    int num_squares = 0;

    for (int i = 0; i < len; i++)
    {
        int col_idx = arr[i] % cols;
        int row_idx = arr[i] / cols;

        // find squares of size j
        for (int j = 1; j < bound; j++)
        {
            // ignore vertical or horizontal overflow
            if (col_idx + j >= cols || row_idx + j >= rows)
            {
                continue;
            }

            int right = col_idx + j;
            int down = row_idx + j;

            int corners[3] = {grid_to_linear(right, row_idx, cols), grid_to_linear(col_idx, down, cols), grid_to_linear(right, down, cols)};
            int found_square = 1;

            for (int c = 0; c < 3; c++)
            {
                if (bin_search(i, min(corners[2], len), arr, corners[c]) < 0)
                {
                    found_square = 0;
                    break;
                }
            }
            if (found_square != 0)
            {
                num_squares++;
            }
        }
    }

    printf("num squares: %d", num_squares);
}

void find_hash_indicies(int arr[], char file_path[])
{
    FILE *fptr = fopen(file_path, "r");

    int arr_idx = 0, found_idx = 0;
    int rows = 1, cols = 0;
    char next;

    while ((next = fgetc(fptr)) != EOF)
    {
        if (next == '#')
        {
            arr[arr_idx++] = found_idx;
        }
        else if (next == '\n')
        {
            rows++;
            // don't increment found_idx for this
            continue;
        }
        if (rows == 1 && next != '\n')
        {
            cols++;
        }
        found_idx++;
    }
    fclose(fptr);

    printf("\n");
    find_squares(arr, arr_idx, rows, cols);
    printf("\n");
}

int main()
{
    int arr[1500];
    char input[] = "./input/input.txt";
    find_hash_indicies(arr, input);
    return 0;
}
