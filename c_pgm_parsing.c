#include <stdio.h>
unsigned char m[2048];
int il ;

int main(int argc, char **argv)
{
    //claculate and store the c code in the array 
    if (argc != 2)
    {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");

    if (fp == NULL)
    {
        perror("File opening failed");
        fclose(fp);
        return 1;
    }

    il = fread(m, 1, 2048, fp);

    //actual computation for class exercise
    int arrPointer = il;
    int extra =0;
    int sp = 0;
    int counter = 0;
    int arrCounter =0;
    int temp[5];
    while(arrCounter < il){
        counter = 0;
        if(arrCounter == 0 || m[arrCounter-1] == 10 || m[arrCounter -1] == 9){
            sp = arrCounter; 
        }
        //checking for if and while statements and storing them in the array
        if ((m[arrCounter] == 'i' && m[arrCounter + 1] == 'f') || (m[arrCounter] == 'w' && m[arrCounter + 1] == 'h' && m[arrCounter + 2] == 'i' && m[arrCounter + 3] == 'l' && m[arrCounter + 4] == 'e'))
        {
            sp = arrCounter;
            // getting closing bracket of if or while condition statement
            while (m[arrCounter] != ')' && arrCounter < il)
                arrCounter++;
            // getting opening braket or any statement starting with '_' or 'a-z' or 'A-Z'
            while (m[arrCounter] == '{' || ((m[arrCounter] >= 'a' && m[arrCounter] <= 'z') || (m[arrCounter] >= 'A' && m[arrCounter] <= 'Z') || m[arrCounter] == '_'))
                arrCounter++;
            // if statement found multilined
            if (m[arrCounter - 1] != '{')
            {
                temp[0] = arrCounter;
                while (m[arrCounter] != '}')
                {
                    if (m[arrCounter] == ';')
                    {
                        counter++;
                    }
                    arrCounter++;
                }
                // storing main statement 2 bytes for and end and 1 byte for counting sub statements
                m[arrPointer] = sp & 0xFF;
                m[arrPointer + 1] = (sp >> 8) & 0xFF;
                m[arrPointer + 2] = counter & 0xFF;
                m[arrPointer + 3] = arrCounter & 0xFF;
                m[arrPointer + 4] = (arrCounter >> 8) & 0xFF;
                arrPointer += 5;

                // moving array counter back to '{'
                arrCounter = temp[0];
                // storing all sub statements
                while (m[arrCounter] != '}')
                {
                    if (m[arrCounter - 1] == 9 || m[arrCounter - 1] == 10)
                    {
                        temp[0] = arrCounter;
                    }
                    if (m[arrCounter] == ';')
                    {
                        m[arrPointer] = temp[0] & 0xFF;
                        m[arrPointer + 1] = (temp[0] >> 8) & 0xFF;
                        m[arrPointer + 2] = 0 & 0xFF;
                        m[arrPointer + 3] = arrCounter & 0xFF;
                        m[arrPointer + 4] = (arrCounter >> 8) & 0xFF;
                        arrPointer += 5;
                    }
                    arrCounter++;
                }
            }
            // if single lined statement found
            else
            {
                temp[0] = arrCounter;
                while (m[arrCounter] != ';')
                    arrCounter++;
                // storing main statement

                m[arrPointer] = sp & 0xFF;
                m[arrPointer + 1] = (sp >> 8) & 0xFF;
                m[arrPointer + 2] = (counter + 1) & 0xFF;
                m[arrPointer + 3] = arrCounter & 0xFF;
                m[arrPointer + 4] = (arrCounter >> 8) & 0xFF;
                arrPointer += 5;

                // storing single sub statement
                m[arrPointer] = temp[0] & 0xFF;
                m[arrPointer + 1] = (temp[0] >> 8) & 0xFF;
                m[arrPointer + 2] = 0 & 0xFF;
                m[arrPointer + 3] = arrCounter & 0xFF;
                m[arrPointer + 4] = (arrCounter >> 8) & 0xFF;
                arrPointer += 5;
            }
            arrCounter++;
        }

        if (m[arrCounter] == ';' || m[arrCounter] == '}')
        {
            m[arrPointer] = sp & 0xFF;
            m[arrPointer + 1] = (sp >> 8) & 0xFF;
            m[arrPointer + 2] = counter & 0xFF;
            m[arrPointer + 3] = arrCounter & 0xFF;
            m[arrPointer + 4] = (arrCounter >> 8) & 0xFF;
            arrPointer += 5;
        }
        arrCounter++;
    }

    arrPointer -=5;
    // print basic output
    for (int i = 0; i < il; i++)
    {
        printf("%d %c\t", i, m[i]);
    }
    printf("\n\n");
    // Print metadata records (5 bytes each)
    for (int i = il; i < arrPointer; i += 5)
    {
        int start = m[i] | (m[i + 1] << 8);
        int count = m[i + 2];
        int end = m[i + 3] | (m[i + 4] << 8);

        printf("%d %d %d\n",
               start, count, end);
    }
    fclose(fp);
    return 0;
}
