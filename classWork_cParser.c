#include <stdio.h>
unsigned char m[4096];
int il;

int main(int argc, char **argv)
{
    // claculate and store the c code in the array
    if (argc != 2)
    {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");

    if (fp == NULL)
    {
        perror("File opening failed");
        return 1;
    }

    il = fread(m, 1, 4000, fp);

    // actual computation for class exercise
    // declaring all variables
    int arrPointer = 0;       // index pointer
    int storePointer = il;    // storing address pointer
    int startPointer;         // pointer array to store some values
    int pointerCounter = 0;   // pointer array position counter
    int curlyBracket = 0;     // curly bracket counter
    int statementCounter = 0; // statement counter for if and while

    // getting first '{' that is of main before main logic
    while (arrPointer < il && m[arrPointer] != '{')
    {
        arrPointer++;
    }

    // getting first valid character before main logic
    while (arrPointer < il &&
           !((m[arrPointer] >= 'a' && m[arrPointer] <= 'z') ||
             (m[arrPointer] >= 'A' && m[arrPointer] <= 'Z') ||
             m[arrPointer] == '_'))
        arrPointer++;

    // main while loop for iterating through all elements
    while (arrPointer < il)
    {

        // check for a valid if statement or not
        if (m[arrPointer] == 'i' || m[arrPointer] == 'w')
        {
            if ((arrPointer + 4 < il && m[arrPointer + 1] == 'h' && m[arrPointer + 2] == 'i' && m[arrPointer + 3] == 'l' && m[arrPointer + 4] == 'e') || (arrPointer + 4 < il && m[arrPointer + 1] == 'f'))
            {
                // setting curly bracket counter and statement counter to 0
                curlyBracket = 0;
                statementCounter = 0;

                // store the starting position only
                // counter and end position will be saved afterwords
                m[storePointer] = arrPointer - 1 & 0xFF;
                m[storePointer + 1] = (arrPointer - 1 >> 8) & 0xFF;
                storePointer += 2;

                // check for ')' because a condition can have alphabates tat we want to skip
                while (arrPointer < il && m[arrPointer] != ')')
                    arrPointer++;

                // checking for any valid character or any '{'
                while (arrPointer < il && m[arrPointer] != '{' && !((m[arrPointer] >= 'a' && m[arrPointer] <= 'z') || (m[arrPointer] >= 'A' && m[arrPointer] <= 'Z') || m[arrPointer] == '_'))
                {
                    arrPointer++;
                }
                // set startPointer to the bracket or alphabet position for after traversal
                pointerCounter = arrPointer;

                // check for the current character is a bracket or a alphabate
                if (m[arrPointer] == '{')
                {
                    // confirming that character is bracket and is multilined
                    curlyBracket++;
                    // repeate till bracket count is not 0
                    while (arrPointer < il && curlyBracket > 0)
                    {
                        // checking for a valid variable character
                        while (arrPointer < il &&
                               m[arrPointer] != '}' &&
                               !((m[arrPointer] >= 'a' && m[arrPointer] <= 'z') ||
                                 (m[arrPointer] >= 'A' && m[arrPointer] <= 'Z') ||
                                 m[arrPointer] == '_'))
                        {
                            arrPointer++;
                        }

                        // check for closing bracket at each character and if yes the decreament or get out of loop
                        if (arrPointer >= il)
                            break;

                        if (m[arrPointer] == '}')
                        {
                            if (curlyBracket <= 1)
                                break;

                            curlyBracket--;
                            arrPointer++;
                            continue;
                        }

                        // check for the found character is if/while or normal variable
                        if (m[arrPointer] == 'i' || m[arrPointer] == 'w')
                        {
                            if ((arrPointer + 4 < il && m[arrPointer + 1] == 'h' && m[arrPointer + 2] == 'i' && m[arrPointer + 3] == 'l' && m[arrPointer + 4] == 'e') || (arrPointer + 4 < il && m[arrPointer + 1] == 'f'))
                            {
                                // found that the variable is if/while
                                statementCounter++;
                                // increament till ')'
                                while (arrPointer < il && m[arrPointer] != ')')
                                    arrPointer++;

                                // chek for next '{' or any valid character
                                while (arrPointer < il && m[arrPointer] != '{' && !((m[arrPointer] >= 'a' && m[arrPointer] <= 'z') || (m[arrPointer] >= 'A' && m[arrPointer] <= 'Z') || m[arrPointer] == '_'))
                                    arrPointer++;

                                // '{' if found that means the if/while is multilined then search for appropriate closing }
                                if (m[arrPointer] == '{')
                                {
                                    int nestedDepth = 0;

                                    while (arrPointer < il)
                                    {
                                        if (m[arrPointer] == '{')
                                            nestedDepth++;

                                        else if (m[arrPointer] == '}')
                                        {
                                            nestedDepth--;

                                            if (nestedDepth == 0)
                                            {
                                                arrPointer++;
                                                break;
                                            }
                                        }

                                        arrPointer++;
                                    }
                                }
                                // else any valid charcter variabe is found means single ined statement is there so only search for the ';'
                                else
                                {
                                    while (arrPointer < il && m[arrPointer] != ';')
                                        arrPointer++;
                                }
                            }
                        }
                        // found that the vaiable is not if/while
                        else
                        {
                            statementCounter++;
                            while (arrPointer < il && m[arrPointer] != ';')
                            {
                                arrPointer++;
                            }
                        }
                    }
                    m[storePointer] = statementCounter;
                    m[storePointer + 1] = arrPointer & 0xFF;
                    m[storePointer + 2] = (arrPointer >> 8) & 0xFF;
                    storePointer += 3;
                }
                // confirming that the obtained character is not bracket and if/while id singuler statement
                else
                {
                    while (arrPointer < il && m[arrPointer] != ';')
                        arrPointer++;
                    m[storePointer] = 1;
                    m[storePointer + 1] = arrPointer & 0xFF;
                    m[storePointer + 2] = (arrPointer >> 8) & 0xFF;
                    storePointer += 3;
                }

                // setting array pointer to inner child position so that the each child can be taken into consideration
                arrPointer = pointerCounter;
            }
        }
        // else statement is singuler and store with count 0
        else if (
            (m[arrPointer] >= 'a' && m[arrPointer] <= 'z') ||
            (m[arrPointer] >= 'A' && m[arrPointer] <= 'Z') ||
            m[arrPointer] == '_')
        {
            // store starting address and count as 0 for atomic statements
            m[storePointer] = arrPointer - 1 & 0xFF;
            m[storePointer + 1] = (arrPointer - 1 >> 8) & 0xFF;
            m[storePointer + 2] = 0;
            storePointer += 3;
            // itterate for ';'
            while (arrPointer < il && m[arrPointer] != ';')
                arrPointer++;

            m[storePointer] = arrPointer & 0xFF;
            m[storePointer + 1] = (arrPointer >> 8) & 0xFF;
            storePointer += 2;
        }

        arrPointer++;
    }

    int uchoice = 1;
    int lineNumber = 0;
    do
    {
        printf("Enter your choice from below : \n");
        printf("1. Display a perticular statement \n2. display whole indexing system \n3. Display complete arrengment \n4. exit ");
        scanf("%d", &uchoice);
        if (uchoice > 5 && uchoice < 0)
        {
            printf("\nWrong choice given ... try again\n ");
        }
        switch (uchoice)
        {
        case 1:
            printf("Give line number you want to print ....");
            scanf("%d", &lineNumber);
            lineNumber = il + (lineNumber * 5);
            lineNumber -= 5;
            int linest = m[lineNumber] | m[lineNumber + 1] << 8;
            lineNumber += 2;
            int count = m[lineNumber];
            lineNumber++;
            int linend = m[lineNumber] | m[lineNumber + 1] << 8;
            lineNumber += 2;

            if (count == 0)
            {
                printf("\n\n");
                while (linest <= linend)
                {
                    putchar(m[linest]);
                    linest++;
                }
                printf("\n\n");
            }
            else
            {
                int tempEnd = linest + 6;
                printf("\n\n");
                while (linest < tempEnd)
                {
                    putchar(m[linest]);
                    linest++;
                }
                printf(".......");
                printf("\n\n");
            }
            break;
        case 2:
        {
            printf("\n\n");
            // print basic output
            for (int i = 0; i < il; i++)
            {
                printf("%d %c\t", i, m[i]);
            }
            printf("\n\n");
        }
        break;
        case 3:
            printf("\n\n");
            // Print metadata records (5 bytes each)
            for (int i = il; i < storePointer; i += 5)
            {
                int start = m[i] | (m[i + 1] << 8);
                int count = m[i + 2];
                int end = m[i + 3] | (m[i + 4] << 8);

                printf("%d %d %d\n",
                       start, count, end);
            }
            printf("\n\n");
            break;
        case 4:
            printf("User wants to quit  4\n");
            break;

        default:
            break;
        }
    } while (uchoice != 4);
    // for (int i = il; i < 4000; i=i+5) {
    //     printf("%d ", m[i] * 256 + m[i + 1]);
    // }
    fclose(fp);
    return 0;
}
