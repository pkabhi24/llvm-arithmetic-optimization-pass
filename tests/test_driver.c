#include <stdio.h>

int add_zero_right(int x);
int add_zero_left(int x);
int mul_one_right(int x);
int mul_one_left(int x);

int main(void)
{
    int values[] = {-100, -1, 0, 1, 100};

    int count = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < count; i++)
    {
        int x = values[i];

        if (add_zero_right(x) != x ||
            add_zero_left(x) != x ||
            mul_one_right(x) != x ||
            mul_one_left(x) != x)
        {
            printf("FAILED for input %d\n", x);
            return 1;
        }
    }

    printf("All functional tests passed!\n");

    return 0;
}
