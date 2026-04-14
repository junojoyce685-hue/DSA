#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>  // for toupper()

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *inFile = fopen(argv[1], "r");
    if (inFile == NULL) {
        perror("Error opening input file");
        return 1;
    }

    FILE *outFile = fopen(argv[2], "w");
    if (outFile == NULL) {
        perror("Error opening output file");
        fclose(inFile);
        return 1;
    }

    int ch;
    while ((ch = fgetc(inFile)) != EOF) {
        ch = toupper(ch);          // convert to uppercase
        fputc(ch, outFile);        // write to output file
        putchar(ch);               // print on screen
    }

    printf("\nConversion completed: Output written to %s\n", argv[2]);

    fclose(inFile);
    fclose(outFile);
    return 0;
}

