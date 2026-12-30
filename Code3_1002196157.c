// Van Quach 1002196157 //

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define ROW 5
#define COLUMN 5

void FillBingoCard(int unique_random_number[5][5]);
void PrintCard(int unique_random_number[5][5]);
void PrintCardToFile(FILE *output_file, int unique_random_number[5][5]);
int PickNumber(int unique_call_number[], int call_number_counter);
bool CheckNumber(int unique_random_number[5][5], int call_number);
int CheckRow(int unique_random_number[5][5]);
int CheckColumn(int unique_random_number[5][5]);
int CheckDiagonal(int unique_random_number[5][5]);
void PrintFinalCardToFile(FILE *output_file, int unique_random_number[5][5]);
void PrintCallNumberToFile(FILE *output_file, int unique_call_number[]);

int main()
{
    srand(time(0));

    bool found;

    char input_response;

    int unique_random_number[5][5];

    FILE *output_file = NULL;

    int unique_call_number[75] = {0};

    int call_number_counter = 0;

    int call_number;

    FillBingoCard(unique_random_number);

    while (((!CheckRow(unique_random_number)) && (!CheckColumn(unique_random_number)) && (!CheckDiagonal(unique_random_number))) && (call_number_counter < 75))
    {
        call_number = PickNumber(unique_call_number, call_number_counter);

        printf("Do you have it? (Y/N) ");

        scanf(" %c", &input_response);

        printf("\n");

        if (input_response != 'Y')
        {
            PrintCard(unique_random_number);
        }
        else if (input_response == 'Y')
        {
            found = CheckNumber(unique_random_number, call_number);

            if (!found)
            {
                printf("That value is not on your BINGO card - are you trying to cheat??\n");

                printf("\n");
            }
            else if (found)
            {
                PrintCard(unique_random_number);

                if (CheckRow(unique_random_number) && CheckColumn(unique_random_number))
                {
                    printf("You filled out a row and a column - BINGO!!!\n");

                    PrintFinalCardToFile(output_file, unique_random_number);

                    PrintCallNumberToFile(output_file, unique_call_number);
                }
                else if (CheckRow(unique_random_number))
                {
                    printf("You filled out a row - BINGO!!!\n");

                    PrintFinalCardToFile(output_file, unique_random_number);

                    PrintCallNumberToFile(output_file, unique_call_number);
                }
                else if (CheckColumn(unique_random_number))
                {
                    printf("You filled out a column - BINGO!!!\n");

                    PrintFinalCardToFile(output_file, unique_random_number);

                    PrintCallNumberToFile(output_file, unique_call_number);
                }
                else if (CheckDiagonal(unique_random_number))
                {
                    printf("You filled out a diagonal - BINGO!!!\n");

                    PrintFinalCardToFile(output_file, unique_random_number);

                    PrintCallNumberToFile(output_file, unique_call_number);
                }
            }
        }

        call_number_counter++;
    }

    return 0;
}

void FillBingoCard(int unique_random_number[5][5])
{
    FILE *output_file = NULL;

    int counter;

    int first_index;

    int second_index;

    for (first_index = 0; first_index < COLUMN; first_index++)
    {
        for (second_index = 0; second_index < ROW; second_index++)
        {
            ((second_index == 2) && (first_index == 2)) ? (unique_random_number[second_index][first_index] = 0) : (unique_random_number[second_index][first_index] = rand() % 15 + (15 * first_index) + 1);

            if (second_index != 0)
            {
                counter = 1;

                while (counter <= second_index)
                {
                    if (unique_random_number[second_index][first_index] == unique_random_number[second_index - counter][first_index])
                    {
                        unique_random_number[second_index][first_index] = rand() % 15 + (15 * first_index) + 1;

                        counter = 1;
                    }
                    else
                    {
                        counter++;
                    }
                }
            }
        }
    }

    PrintCard(unique_random_number);

    PrintCardToFile(output_file, unique_random_number);
}

void PrintCard(int unique_random_number[5][5])
{
    int first_index;

    int second_index;

    printf("    B       I       N       G       O\n");

    printf("-----------------------------------------\n");

    printf("|  ");

    for (first_index = 0; first_index < ROW; first_index++)
    {
        for (second_index = 0; second_index < COLUMN; second_index++)
        {
            (unique_random_number[first_index][second_index] == 0) ? (printf(" X   |  ")) : (printf("%2d   |  ", unique_random_number[first_index][second_index]));
        }

        printf("\n");

        printf("-----------------------------------------\n");

        if (first_index < (ROW - 1))
        {
            printf("|  ");
        }
    }
}

void PrintCardToFile(FILE *output_file, int unique_random_number[5][5])
{
    int first_index;

    int second_index;

    output_file = fopen("BINGO.card", "w+");

    if (output_file == NULL)
    {
        exit(0);
    }

    fprintf(output_file, "    B       I       N       G       O\n");

    fprintf(output_file, "-----------------------------------------\n");

    fprintf(output_file, "|  ");

    for (first_index = 0; first_index < ROW; first_index++)
    {
        for (second_index = 0; second_index < COLUMN; second_index++)
        {
            (unique_random_number[first_index][second_index] == 0) ? (fprintf(output_file, " X   |  ")) : (fprintf(output_file, "%2d   |  ", unique_random_number[first_index][second_index]));
        }

        fprintf(output_file, "\n");

        fprintf(output_file, "-----------------------------------------\n");

        if (first_index < (ROW - 1))
        {
            fprintf(output_file, "|  ");
        }
    }

    fclose(output_file);
}

void PrintFinalCardToFile(FILE *output_file, int unique_random_number[5][5])
{
    int first_index;

    int second_index;

    output_file = fopen("BINGO.card", "a+");

    fprintf(output_file, "    B       I       N       G       O\n");

    fprintf(output_file, "-----------------------------------------\n");

    fprintf(output_file, "|  ");

    for (first_index = 0; first_index < ROW; first_index++)
    {
        for (second_index = 0; second_index < COLUMN; second_index++)
        {
            (unique_random_number[first_index][second_index] == 0) ? (fprintf(output_file, " X   |  ")) : (fprintf(output_file, "%2d   |  ", unique_random_number[first_index][second_index]));
        }

        fprintf(output_file, "\n");

        fprintf(output_file, "-----------------------------------------\n");

        if (first_index < (ROW - 1))
        {
            fprintf(output_file, "|  ");
        }
    }

    fclose(output_file);
}

int PickNumber(int unique_call_number[], int call_number_counter)
{
    int index;

    int counter;

    int call_number;

    counter = 1;

    call_number = rand() % (75 - 1 + 1) + 1;

    unique_call_number[call_number_counter] = call_number;

    for (index = 0; index < call_number_counter; index++)
    {
        while (counter <= call_number_counter)
        {
            if (unique_call_number[call_number_counter] == unique_call_number[call_number_counter - counter])
            {
                call_number = rand() % (75 - 1 + 1) + 1;

                unique_call_number[call_number_counter] = call_number;

                counter = 1;
            }
            else
            {
                counter++;
            }
        }
    }

    unique_call_number[call_number_counter] = call_number;

    if ((call_number >= 1) && (call_number <= 15))
    {
        printf("The next number is B%d\n", call_number);

        printf("\n");
    }
    else if ((call_number >= 16) && (call_number <= 30))
    {
        printf("The next number is I%d\n", call_number);

        printf("\n");
    }
    else if ((call_number >= 31) && (call_number <= 45))
    {
        printf("The next number is N%d\n", call_number);

        printf("\n");
    }
    else if ((call_number >= 46) && (call_number <= 60))
    {
        printf("The next number is G%d\n", call_number);

        printf("\n");
    }
    else if ((call_number >= 61) && (call_number <= 75))
    {
        printf("The next number is O%d\n", call_number);

        printf("\n");
    }

    return call_number;
}

void PrintCallNumberToFile(FILE *output_file, int unique_call_number[])
{
    int index;

    int first_value = 0;

    int second_value = 10;

    output_file = fopen("BINGO.card", "a+");

    while (second_value <= 75)
    {
        for (index = first_value; index < second_value; index++)
        {
            if (unique_call_number[index] != 0)
            {
                if ((unique_call_number[index] >= 1) && (unique_call_number[index] <= 15))
                {
                    fprintf(output_file, "B%d ", unique_call_number[index]);
                }
                else if ((unique_call_number[index] >= 16) && (unique_call_number[index] <= 30))
                {
                    fprintf(output_file, "I%d ", unique_call_number[index]);
                }
                if ((unique_call_number[index] >= 31) && (unique_call_number[index] <= 45))
                {
                    fprintf(output_file, "N%d ", unique_call_number[index]);
                }
                if ((unique_call_number[index] >= 46) && (unique_call_number[index] <= 60))
                {
                    fprintf(output_file, "G%d ", unique_call_number[index]);
                }
                if ((unique_call_number[index] >= 61) && (unique_call_number[index] <= 75))
                {
                    fprintf(output_file, "O%d ", unique_call_number[index]);
                }
            }
        }

        fprintf(output_file, "\n");

        if (second_value == 60)
        {
            second_value += 5;
        }

        first_value += 10;

        second_value += 10;
    }

    fclose(output_file);
}

bool CheckNumber(int unique_random_number[5][5], int call_number)
{
    int found = false;

    int first_index;

    int second_index;

    for (first_index = 0; ((first_index < COLUMN) && (found == false)); first_index++)
    {
        for (second_index = 0; ((second_index < ROW) && (found == false)); second_index++)
        {
            if (unique_random_number[second_index][first_index] == call_number)
            {
                unique_random_number[second_index][first_index] = 0;

                found = true;
            }
            else
            {
                found = false;
            }
        }
    }

    return found;
}

int CheckRow(int unique_random_number[5][5])
{
    int found = 0;

    int counter = 0;

    int first_index;

    int second_index;

    for (first_index = 0; ((first_index < ROW) && (found == 0)); first_index++)
    {
        for (second_index = 0; ((second_index < COLUMN) && (found == 0)); second_index++)
        {
            if (unique_random_number[first_index][second_index] == 0)
            {
                counter++;
            }
        }

        if (counter == ROW)
        {
            found = 1;
        }
        else
        {
            found = 0;
        }

        counter = 0;
    }

    return found;
}

int CheckColumn(int unique_random_number[5][5])
{
    int found = 0;

    int counter = 0;

    int first_index;

    int second_index;

    for (first_index = 0; ((first_index < COLUMN) && (found == 0)); first_index++)
    {
        for (second_index = 0; ((second_index < ROW) && (found == 0)); second_index++)
        {
            if (unique_random_number[second_index][first_index] == 0)
            {
                counter++;
            }
        }

        if (counter == COLUMN)
        {
            found = 1;
        }
        else
        {
            found = 0;
        }

        counter = 0;
    }

    return found;
}

int CheckDiagonal(int unique_random_number[5][5])
{
    int index;

    int found = 0;

    int first_counter = 0;

    int second_counter = 0;

    for (index = 0; index < ROW; index++)
    {
        if (unique_random_number[index][index] == 0)
        {
            first_counter++;
        }

        if (unique_random_number[index][ROW - 1 - index])
        {
            second_counter++;
        }
    }

    if ((first_counter == ROW) || (second_counter == ROW))
    {
        found = 1;
    }
    else
    {
        found = 0;
    }

    return found;
}
