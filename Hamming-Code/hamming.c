
#include <stdio.h>
#include <string.h>

// Generate Hamming (7,4) code
void generateHamming(int data[], int code[])
{
    // Data bits
    code[3] = data[0];
    code[5] = data[1];
    code[6] = data[2];
    code[7] = data[3];

    // Even parity bits
    code[1] = code[3] ^ code[5] ^ code[7];
    code[2] = code[3] ^ code[6] ^ code[7];
    code[4] = code[5] ^ code[6] ^ code[7];
}

// Detect and correct one-bit error
int correctHamming(int code[])
{
    int p1, p2, p4;
    int syndrome;

    // Calculate parity checks
    p1 = code[1] ^ code[3] ^ code[5] ^ code[7];
    p2 = code[2] ^ code[3] ^ code[6] ^ code[7];
    p4 = code[4] ^ code[5] ^ code[6] ^ code[7];

    // Calculate syndrome
    syndrome = p1 + (p2 * 2) + (p4 * 4);

    if (syndrome != 0)
    {
        printf("Error detected at position: %d\n",
               syndrome);

        // Correct the error
        code[syndrome] ^= 1;

        printf("Error corrected successfully!\n");
    }
    else
    {
        printf("No error detected.\n");
    }

    return syndrome;
}

int main()
{
    int data[4];
    int code[8] = {0};
    int received[8];
    int choice;
    int position;

    printf("===== HAMMING CODE (7,4) =====\n");

    // Sender
    printf("\n--- SENDER ---\n");

    printf("Enter 4 data bits (0 or 1):\n");

    for (int i = 0; i < 4; i++)
    {
        scanf("%d", &data[i]);

        if (data[i] != 0 && data[i] != 1)
        {
            printf("Invalid input! Only 0 or 1 allowed.\n");
            return 1;
        }
    }

    generateHamming(data, code);

    printf("\nGenerated Hamming Code: ");

    for (int i = 1; i <= 7; i++)
        printf("%d", code[i]);

    // Transmission channel
    printf("\n\n--- TRANSMISSION CHANNEL ---\n");
    printf("1. No error\n");
    printf("2. Inject one-bit error\n");
    printf("Choose: ");
    scanf("%d", &choice);

    for (int i = 1; i <= 7; i++)
        received[i] = code[i];

    if (choice == 2)
    {
        printf("Enter error position (1-7): ");
        scanf("%d", &position);

        if (position < 1 || position > 7)
        {
            printf("Invalid position!\n");
            return 1;
        }

        received[position] ^= 1;
    }
    else if (choice != 1)
    {
        printf("Invalid choice!\n");
        return 1;
    }

    // Receiver
    printf("\n--- RECEIVER ---\n");

    printf("Received Code: ");

    for (int i = 1; i <= 7; i++)
        printf("%d", received[i]);

    printf("\n");

    correctHamming(received);

    printf("\nCorrected Code: ");

    for (int i = 1; i <= 7; i++)
        printf("%d", received[i]);

    printf("\n");

    printf("Recovered Data: ");

    printf("%d%d%d%d\n",
           received[3],
           received[5],
           received[6],
           received[7]);

    return 0;
}
