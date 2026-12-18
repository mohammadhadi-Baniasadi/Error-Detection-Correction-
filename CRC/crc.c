
#include <stdio.h>
#include <string.h>

#define MAX 256

// Modulo-2 division using XOR
void calculateCRC(char data[], char generator[],
                  char remainder[])
{
    int dataLen = strlen(data);
    int genLen = strlen(generator);

    char temp[MAX];

    strcpy(temp, data);

    // Append zeros
    for (int i = 0; i < genLen - 1; i++)
        temp[dataLen + i] = '0';

    temp[dataLen + genLen - 1] = '\0';

    // Modulo-2 division
    for (int i = 0; i < dataLen; i++)
    {
        if (temp[i] == '1')
        {
            for (int j = 0; j < genLen; j++)
            {
                temp[i + j] =
                    (temp[i + j] == generator[j])
                    ? '0' : '1';
            }
        }
    }

    // Extract remainder
    strncpy(remainder,
            temp + dataLen,
            genLen - 1);

    remainder[genLen - 1] = '\0';
}

// Check received data
int verifyCRC(char received[], char generator[])
{
    int dataLen = strlen(received);
    int genLen = strlen(generator);

    char temp[MAX];

    strcpy(temp, received);

    for (int i = 0; i <= dataLen - genLen; i++)
    {
        if (temp[i] == '1')
        {
            for (int j = 0; j < genLen; j++)
            {
                temp[i + j] =
                    (temp[i + j] == generator[j])
                    ? '0' : '1';
            }
        }
    }

    // Check whether remainder is zero
    for (int i = dataLen - genLen + 1;
         i < dataLen; i++)
    {
        if (temp[i] != '0')
            return 0;
    }

    return 1;
}

int main()
{
    char data[MAX];
    char generator[MAX];
    char remainder[MAX];
    char transmitted[MAX];
    char received[MAX];

    int choice;

    printf("===== CRC ERROR DETECTION =====\n");

    printf("Enter binary data: ");
    scanf("%255s", data);

    printf("Enter generator polynomial (binary): ");
    scanf("%255s", generator);

    int dataLen = strlen(data);
    int genLen = strlen(generator);

    if (dataLen + genLen >= MAX ||
        genLen < 2 ||
        generator[0] != '1' ||
        generator[genLen - 1] != '1')
    {
        printf("Invalid input!\n");
        return 1;
    }

    for (int i = 0; i < dataLen; i++)
    {
        if (data[i] != '0' && data[i] != '1')
        {
            printf("Data must be binary!\n");
            return 1;
        }
    }

    for (int i = 0; i < genLen; i++)
    {
        if (generator[i] != '0' &&
            generator[i] != '1')
        {
            printf("Generator must be binary!\n");
            return 1;
        }
    }

    // Sender
    calculateCRC(data, generator, remainder);

    printf("\n--- SENDER ---\n");
    printf("Data: %s\n", data);
    printf("CRC Remainder: %s\n", remainder);

    strcpy(transmitted, data);
    strcat(transmitted, remainder);

    printf("Transmitted Frame: %s\n", transmitted);

    // Transmission channel
    printf("\n--- TRANSMISSION CHANNEL ---\n");
    printf("1. No error\n");
    printf("2. Inject one-bit error\n");
    printf("Choose: ");
    scanf("%d", &choice);

    strcpy(received, transmitted);

    if (choice == 2)
    {
        int position;

        printf("Enter bit position (0-%d): ",
               (int)strlen(received) - 1);

        scanf("%d", &position);

        if (position < 0 ||
            position >= (int)strlen(received))
        {
            printf("Invalid position!\n");
            return 1;
        }

        received[position] =
            (received[position] == '0') ? '1' : '0';
    }
    else if (choice != 1)
    {
        printf("Invalid choice!\n");
        return 1;
    }

    // Receiver
    printf("\n--- RECEIVER ---\n");
    printf("Received Frame: %s\n", received);

    if (verifyCRC(received, generator))
        printf("Result: No error detected.\n");
    else
        printf("Result: ERROR DETECTED!\n");

    return 0;
}
