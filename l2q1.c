#include <stdio.h>
#include <stdlib.h>

// Recursive function to convert decimal to binary and store in a string
void decimalToBinary(int num, char *binary, int *index) {
    if (num > 1)
        decimalToBinary(num / 2, binary, index);
    binary[(*index)++] = (num % 2) + '0';
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s n source_file destination_file\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]); // number of decimal numbers to read
    char *sourceFile = argv[2];
    char *destFile = argv[3];

    FILE *src = fopen(sourceFile, "r");
    if (src == NULL) {
        perror("Error opening source file");
        return 1;
    }

    FILE *dest = fopen(destFile, "w");
    if (dest == NULL) {
        perror("Error opening destination file");
        fclose(src);
        return 1;
    }

    int number, count = 0;
    while (count < n && fscanf(src, "%d", &number) == 1) {
        char binary[50];
        int index = 0;
        decimalToBinary(number, binary, &index);
        binary[index] = '\0'; // null terminate binary string

        fprintf(dest, "%d -> %s\n", number, binary);
        count++;
    }

    fclose(src);
    fclose(dest);

    // Display from destination file
    dest = fopen(destFile, "r");
    if (dest == NULL) {
        perror("Error opening destination file");
        return 1;
    }

    char line[100];
    printf("Decimal and Binary values from %s:\n", destFile);
    while (fgets(line, sizeof(line), dest)) {
        printf("%s", line);
    }
    fclose(dest);

    return 0;
}

