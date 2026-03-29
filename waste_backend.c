#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BINS 100

struct Bin {
    int id;
    char zone[50];
    int capacity;
    int threshold;
    int current_level;
};

struct Bin bins[MAX_BINS];
int bin_count = 0;

void save_output(const char *msg) {
    FILE *f = fopen("output.txt", "w");
    if (f) {
        fprintf(f, "%s", msg);
        fclose(f);
    }
}

void add_bin(int id, char zone[], int cap, int th) {
    if (bin_count >= MAX_BINS) {
        save_output("Error: Bin list full!");
        return;
    }
    bins[bin_count].id = id;
    strcpy(bins[bin_count].zone, zone);
    bins[bin_count].capacity = cap;
    bins[bin_count].threshold = th;
    bins[bin_count].current_level = 0;
    bin_count++;
    save_output("Bin added successfully!");
}

void update_bin(int id, int add) {
    for (int i = 0; i < bin_count; i++) {
        if (bins[i].id == id) {
            bins[i].current_level += add;
            if (bins[i].current_level > bins[i].capacity)
                bins[i].current_level = bins[i].capacity;
            if (bins[i].current_level >= bins[i].threshold)
                save_output("Alert: Bin reached threshold level!");
            else
                save_output("Bin fill level updated successfully!");
            return;
        }
    }
    save_output("Error: Bin not found!");
}

void collect_bins() {
    int collected = 0;
    for (int i = 0; i < bin_count; i++) {
        if (bins[i].current_level >= bins[i].threshold) {
            bins[i].current_level = 0;
            collected++;
        }
    }
    if (collected > 0)
        save_output("Collection completed for full bins!");
    else
        save_output("No bins needed collection.");
}

void process_command(char *cmd) {
    char action[20];
    sscanf(cmd, "%s", action);

    if (strcmp(action, "ADD") == 0) {
        int id, cap, th;
        char zone[50];
        sscanf(cmd, "ADD %d %s %d %d", &id, zone, &cap, &th);
        add_bin(id, zone, cap, th);
    }
    else if (strcmp(action, "UPDATE") == 0) {
        int id, add;
        sscanf(cmd, "UPDATE %d %d", &id, &add);
        update_bin(id, add);
    }
    else if (strcmp(action, "COLLECT") == 0) {
        collect_bins();
    }
    else {
        save_output("Invalid command!");
    }
}

int main() {
    printf("📡 Smart Waste Bin Backend Running...\n");
    char last_cmd[200] = "";
    while (1) {
        FILE *f = fopen("command.txt", "r");
        if (f) {
            char cmd[200];
            fgets(cmd, sizeof(cmd), f);
            fclose(f);

            if (strlen(cmd) > 0 && strcmp(cmd, last_cmd) != 0) {
                strcpy(last_cmd, cmd);
                process_command(cmd);
            }
        }
    }
    return 0;
}
