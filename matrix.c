
#include <stdio.h>

int main()
{
    int a[10][10], b[10][10], c[10][10];
    int r1, c1, r2, c2;
    int i, j, k, choice;

    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Transpose\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    printf("Enter rows and columns of Matrix A: ");
    scanf("%d %d", &r1, &c1);

    if(r1 < 1 || r1 > 10 || c1 < 1 || c1 > 10)
    {
        printf("Invalid matrix size.");
        return 0;
    }

    printf("Enter Matrix A elements:\n");
    for(i = 0; i < r1; i++)
        for(j = 0; j < c1; j++)
            scanf("%d", &a[i][j]);

    if(choice != 5)
    {
        printf("Enter rows and columns of Matrix B: ");
        scanf("%d %d", &r2, &c2);

        if(r2 < 1 || r2 > 10 || c2 < 1 || c2 > 10)
        {
            printf("Invalid matrix size.");
            return 0;
        }

        printf("Enter Matrix B elements:\n");
        for(i = 0; i < r2; i++)
            for(j = 0; j < c2; j++)
                scanf("%d", &b[i][j]);
    }

    int rows = r1, cols = c1;

    if(choice == 1 || choice == 2 || choice == 4)
    {
        if(r1 != r2 || c1 != c2)
        {
            printf("Matrix dimensions must be equal.");
            return 0;
        }

        for(i = 0; i < r1; i++)
            for(j = 0; j < c1; j++)
            {
                if(choice == 1)
                    c[i][j] = a[i][j] + b[i][j];
                else if(choice == 2)
                    c[i][j] = a[i][j] - b[i][j];
                else
                {
                    if(b[i][j] == 0)
                    {
                        printf("Division by zero is not allowed.");
                        return 0;
                    }
                    c[i][j] = a[i][j] / b[i][j];
                }
            }
    }
    else if(choice == 3)
    {
        if(c1 != r2)
        {
            printf("Multiplication is not possible.");
            return 0;
        }

        rows = r1;
        cols = c2;

        for(i = 0; i < rows; i++)
            for(j = 0; j < cols; j++)
            {
                c[i][j] = 0;
                for(k = 0; k < c1; k++)
                    c[i][j] += a[i][k] * b[k][j];
            }
    }
    else if(choice == 5)
    {
        rows = c1;
        cols = r1;

        for(i = 0; i < rows; i++)
            for(j = 0; j < cols; j++)
                c[i][j] = a[j][i];
    }
    else
    {
        printf("Invalid choice.");
        return 0;
    }

    printf("\nResult Matrix:\n");

    for(i = 0; i < rows; i++)
    {
        for(j = 0; j < cols; j++)
            printf("%d\t", c[i][j]);
        printf("\n");
    }

    FILE *fp = fopen("matrix_output.csv", "w");

    if(fp == NULL)
    {
        printf("Unable to create CSV file.");
        return 1;
    }

    fprintf(fp, "Matrix Operation Result\n");

    for(i = 0; i < rows; i++)
    {
        for(j = 0; j < cols; j++)
            fprintf(fp, "%d,", c[i][j]);
        fprintf(fp, "\n");
    }

    fclose(fp);

    printf("\nOutput saved in matrix_output.csv\n");

    return 0;
}
