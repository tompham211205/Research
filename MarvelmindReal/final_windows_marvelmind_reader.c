#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define COM_PORT "COM3"  // Change this to the actual COM port your modem uses (e.g., COM4, COM5, etc.)

#define BUFFER_SIZE 100
#define PACKET_SIZE 20  // Marvelmind packet size is usually 20 bytes

// Convert 2 bytes to int16_t
int16_t bytes_to_int16(uint8_t low, uint8_t high) {
    return (int16_t)((high << 8) | low);
}

int main() {
    HANDLE hSerial;
    DCB dcbSerialParams = {0};
    COMMTIMEOUTS timeouts = {0};
    DWORD bytesRead;
    uint8_t buffer[BUFFER_SIZE];
    FILE *logFile = NULL;

    printf("Opening port %s...\n", COM_PORT);

    hSerial = CreateFileA(COM_PORT, GENERIC_READ | GENERIC_WRITE, 0, NULL,
                          OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

    if (hSerial == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "Error opening serial port\n");
        return 1;
    }

    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);

    if (!GetCommState(hSerial, &dcbSerialParams)) {
        fprintf(stderr, "Failed to get current serial parameters\n");
        CloseHandle(hSerial);
        return 1;
    }

    dcbSerialParams.BaudRate = CBR_9600;
    dcbSerialParams.ByteSize = 8;
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity   = NOPARITY;

    if (!SetCommState(hSerial, &dcbSerialParams)) {
        fprintf(stderr, "Failed to set serial parameters\n");
        CloseHandle(hSerial);
        return 1;
    }

    timeouts.ReadIntervalTimeout         = 50;
    timeouts.ReadTotalTimeoutConstant    = 50;
    timeouts.ReadTotalTimeoutMultiplier  = 10;
    timeouts.WriteTotalTimeoutConstant   = 50;
    timeouts.WriteTotalTimeoutMultiplier = 10;

    if (!SetCommTimeouts(hSerial, &timeouts)) {
        fprintf(stderr, "Failed to set timeouts\n");
        CloseHandle(hSerial);
        return 1;
    }

    printf("Connected. Reading position data...\n");
    logFile = fopen("xyz_output.csv", "w");
    if (logFile == NULL) {
        fprintf(stderr, "Failed to create output file.\n");
        CloseHandle(hSerial);
        return 1;
    }

    fprintf(logFile, "X,Y,Z\n");

    while (1) {
        if (!ReadFile(hSerial, buffer, PACKET_SIZE, &bytesRead, NULL)) {
            fprintf(stderr, "Read error\n");
            break;
        }

        if (bytesRead >= PACKET_SIZE) {
            // Assuming x, y, z are in positions 5-10 in little-endian
            int16_t x = bytes_to_int16(buffer[4], buffer[5]);
            int16_t y = bytes_to_int16(buffer[6], buffer[7]);
            int16_t z = bytes_to_int16(buffer[8], buffer[9]);

            printf("X: %d, Y: %d, Z: %d\n", x, y, z);
            fprintf(logFile, "%d,%d,%d\n", x, y, z);
        }

        Sleep(100);  // Wait a bit before next read
    }

    fclose(logFile);
    CloseHandle(hSerial);
    return 0;
}
