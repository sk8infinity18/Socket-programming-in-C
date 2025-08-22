#include <stdio.h>
#include <string.h>

int main() {
    char str[] = "Hello, this is a C programming example.";
    char *word = "C";

    char *result = strstr(str, word);  // Search for "C" in the sentence
    if (result != NULL)
        printf("Found '%s' at position: %ld\n", word, result - str);
    else
        printf("Not found!\n");

    return 0;
}
