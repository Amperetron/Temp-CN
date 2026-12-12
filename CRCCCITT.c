#include <stdio.h>
#include <string.h>

void crcDivision(char data[], const char generator[], int dataLen, int genLen) {
    for (int i = 0; i <= dataLen - genLen; i++) {
        if (data[i] == '1') {
            for (int j = 0; j < genLen; j++) {
                data[i + j] = (data[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }
}

int main() {
    char generator[50];
    char message[150];   // Sized to hold message + appended checksum
    char temp[150];
    char received[150];
    int error = 0;

    printf("Enter the generator polynomial (e.g., 10001000000100001 for CRC-CCITT):\n");
    scanf("%49s", generator);
    int genLen = strlen(generator);

    if (genLen < 2 || generator[0] != '1') {
        printf("Error: Generator polynomial must be at least 2 bits and start with '1'.\n");
        return 1;
    }

    printf("Generator polynomial is CRC-CCITT: %s\n", generator);

    printf("Enter the message:\n");
    scanf("%99s", message);
    int msgLen = strlen(message);

    // Append (genLen - 1) zeros to the message
    strcpy(temp, message);
    for (int i = 0; i < genLen - 1; i++) {
        temp[msgLen + i] = '0';
    }
    temp[msgLen + genLen - 1] = '\0';

    printf("\nMessage polynomial appended with zeros:\n%s\n", temp);

    // Perform CRC division
    crcDivision(temp, generator, msgLen + genLen - 1, genLen);

    // Extract and display checksum
    printf("\nChecksum (remainder):\n");
    for (int i = msgLen; i < msgLen + genLen - 1; i++) {
        printf("%c", temp[i]);
    }

    // Append checksum to original message
    for (int i = msgLen; i < msgLen + genLen - 1; i++) {
        message[i] = temp[i];
    }
    message[msgLen + genLen - 1] = '\0';

    printf("\n\nMessage with checksum appended:\n%s\n", message);

    // Receive the transmitted message
    printf("\nEnter the received message:\n");
    scanf("%149s", received);
    int recLen = strlen(received);

    if (recLen < genLen) {
        printf("Received polynomial contains error (too short)\n");
        return 0;
    }

    // Perform CRC checking
    strcpy(temp, received);
    crcDivision(temp, generator, recLen, genLen);

    // Check remainder for any non-zero bits
    for (int i = recLen - genLen + 1; i < recLen; i++) {
        if (temp[i] != '0') {
            error = 1;
            break;
        }
    }

    if (error == 0) {
        printf("Received polynomial is error-free\n");
    } else {
        printf("Received polynomial contains error\n");
    }

    return 0;
}
