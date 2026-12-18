
#include <stdio.h>
#include <stdint.h>

#define MAX_SIZE 100

// Calculate 16-bit One's Complement Checksum
uint16_t calculateChecksum(uint16_t data[], int n)
{
    uint32_t sum = 0;

    for (int i = 0; i < n; i++)
    {
        sum += data[i];

        // End-around carry
        sum = (sum & 0xFFFF) + (sum >> 16);
    }

    while (sum >> 16)
        sum = (sum & 0xFFFF) + (sum >> 16);

    return (uint16_t)(~sum);
}

// Verify received data
int verifyChecksum(uint16_t data[], int n, uint16_t checksum)
{
    uint32_t sum = checksum;

    for (int i = 0; i < n; i++)
    {
        sum += data[i];
        sum = (sum & 0xFFFF) + (sum >> 16);
    }

    while (sum >> 16)
        sum = (sum & 0xFFFF) + (sum >> 16);

    return (sum == 0xFFFF);
}

int main()
{
    uint16_t data[MAX_SIZE];
    uint16_t checksum;
    int n, choice;

    printf("===== CHECKSUM ERROR DETECTION =====\n");

    printf("Enter number of 16-bit words (1-%d): ", MAX_SIZE);
    scanf("%d", &n);

    if (n < 1 || n > MAX_SIZE)
    {
        printf("Invalid number of words!\n");
        return 1;
    }

    // Sender
    printf("\n--- SENDER ---\n");

    for (int i = 0; i < n; i++)
    {
        unsigned int value;

        printf("Enter word %d in HEX: ", i + 1);
        scanf("%x", &value);

        if (value > 0xFFFF)
        {
            printf("Invalid 16-bit value!\n");
            return 1;
        }

        data[i] = (uint16_t)value;
    }

    checksum = calculateChecksum(data, n);

    printf("\nCalculated Checksum: 0x%04X\n", checksum);

    // Transmission channel
    printf("\n--- TRANSMISSION CHANNEL ---\n");
    printf("1. Send data without error\n");
    printf("2. Simulate transmission error\n");
    printf("Choose: ");
    scanf("%d", &choice);

    if (choice == 2)
    {
        int index, bit;

        printf("Enter word index (1-%d): ", n);
        scanf("%d", &index);

        printf("Enter bit position (0-15): ");
        scanf("%d", &bit);

        if (index < 1 || index > n || bit < 0 || bit > 15)
        {
            printf("Invalid input!\n");
            return 1;
        }

        data[index - 1] ^= (uint16_t)(1U << bit);

        printf("Error injected successfully!\n");
    }
    else if (choice != 1)
    {
        printf("Invalid choice!\n");
        return 1;
    }

    // Receiver
    printf("\n--- RECEIVER ---\n");

    printf("Received Checksum: 0x%04X\n", checksum);

    if (verifyChecksum(data, n, checksum))
    {
        printf("Result: Data accepted. No error detected.\n");
    }
    else
    {
        printf("Result: ERROR DETECTED!\n");
    }

    return 0;
}
