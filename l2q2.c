#include <stdio.h>
#include <stdlib.h>

// Recursive function to find GCD
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s source_file destination_file\n", argv[0]);
        return 1;
    }

    FILE *src = fopen(argv[1], "r");
    if (src == NULL) {
        perror("Error opening source file");
        return 1;
    }

    FILE *dest = fopen(argv[2], "w");
    if (dest == NULL) {
        perror("Error opening destination file");
        fclose(src);
        return 1;
    }

    int a, b, count = 0;
    while (fscanf(src, "%d %d", &a, &b) == 2) {
        count++;
        int result = gcd(a, b);
        fprintf(dest, "%d %d -> %d\n", a, b, result);
    }

    fclose(src);
    fclose(dest);

    if (count < 20) {
        printf("Warning: The source file contains less than 20 pairs (%d pairs found)\n", count);
    }

    // Display contents of destination file
    dest = fopen(argv[2], "r");
    if (dest == NULL) {
        perror("Error opening destination file");
        return 1;
    }

    char line[100];
    printf("Results (Decimal pairs and their GCD) from %s:\n", argv[2]);
    while (fgets(line, sizeof(line), dest)) {
        printf("%s", line);
    }

    fclose(dest);
    return 0;
}

