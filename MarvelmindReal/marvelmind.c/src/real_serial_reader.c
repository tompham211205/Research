#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "marvelmind.h"

int main() {
    struct MarvelmindDevice device;

    if (!openMarvelmindDevice(&device)) {
        fprintf(stderr, "Error: cannot open Marvelmind device.\n");
        return -1;
    }

    printf("Reading Marvelmind position data...\n");

    FILE *f = fopen("real_xyz_data.csv", "w");
    if (!f) {
        perror("Failed to create output file");
        closeMarvelmindDevice(&device);
        return 1;
    }

    fprintf(f, "timestamp,x,y,z,quality\n");

    while (true) {
        if (readMarvelmindData(&device)) {
            fprintf(f, "%u,%.3f,%.3f,%.3f,%d\n",
                device.timestamp,
                device.x / 1000.0,
                device.y / 1000.0,
                device.z / 1000.0,
                device.rssi);
            fflush(f); // ensures real-time logging
        }
        usleep(100000); // 100ms = 10 Hz update rate
    }

    fclose(f);
    closeMarvelmindDevice(&device);
    return 0;
}
