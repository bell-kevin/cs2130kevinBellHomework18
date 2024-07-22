/*
 * Kevin Bell
 * Program - Finite State Machines: Cryptoquotes
 * CS 2130
 * Dr. Mark Huson
 * File: cs2130kevinBellHomework18.c
 * This program creates and checks cryptoquotes by 
 * encoding and decoding text using a user-provided 
 * substitution cipher key. 
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 26

// Function to extract a valid key from the input string
void extractValidKey(char *input, char *key) {
    int charCount[ALPHABET_SIZE] = {0};
    int keyLength = 0;

    // Iterate through the input string
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalpha(input[i])) { // Check if the character is alphabetic
            char upperChar = toupper(input[i]);
            if (charCount[upperChar - 'A'] == 0) { // Check if char. is unique
                charCount[upperChar - 'A']++;
                key[keyLength++] = upperChar; // Add the character to the key
                if (keyLength == ALPHABET_SIZE) {
                    break; // Stop if the key is complete
                }
            }
        }
    }

    key[keyLength] = '\0'; // Null-terminate the key
}

// Function to create a cryptoquote from the input string using the key
void createCryptoquote(char *key, char *input, char *output) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalpha(input[i])) { // Check if the character is alphabetic
            output[i] = key[toupper(input[i]) - 'A']; // Encode the character
        } else {
            output[i] = input[i]; // Copy non-alphabetic characters as is
        }
    }
    output[strlen(input)] = '\0'; // Null-terminate the output
}

// Function to check (decode) a cryptoquote using the key
void checkCryptoquote(char *key, char *cryptoquote, char *output) {
    char reverseKey[ALPHABET_SIZE];
    // Create a reverse key for decoding
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        reverseKey[key[i] - 'A'] = 'A' + i;
    }

    for (int i = 0; cryptoquote[i] != '\0'; i++) {
        if (isalpha(cryptoquote[i])) { // Check if the character is alphabetic
            output[i] = reverseKey[toupper(cryptoquote[i]) - 'A'];//Decode char
        } else {
            output[i] = cryptoquote[i]; // Copy non-alphabetic characters as is
        }
    }
    output[strlen(cryptoquote)] = '\0'; // Null-terminate the output
}

int main() {
    char key[ALPHABET_SIZE + 1];
    char input[256];
    char output[256];
    int choice;

    while (1) {
        printf("\nPlease choose from the following options:\n");
        printf("1 - Enter a key\n");
        printf("2 - Display a key\n");
        printf("3 - Encode a quote\n");
        printf("4 - Decode a Cryptoquote\n");
        printf("5 - Exit program\n");
        printf("Choice? ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Please enter a string of characters: ");
                while (1) {
                    fgets(input, sizeof(input), stdin);
                    input[strcspn(input, "\n")] = '\0'; // remove newline
                    extractValidKey(input, key);
                    if (strlen(key) == ALPHABET_SIZE) {
                        break;
                    } else {
                        printf("Invalid. Enter 26 unique alphabetic chars.\n");
                    }
                }
                break;
            case 2:
                printf("The key value is:\n");
                for (int i = 0; i < ALPHABET_SIZE; i++) {
                    printf("%c ", 'A' + i);
                }
                printf("\n");
                for (int i = 0; i < ALPHABET_SIZE; i++) {
                    printf("%c ", key[i]);
                }
                printf("\n");
                break;
            case 3:
                printf("Please enter string to create the Cryptoquote from: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0'; // remove newline
                createCryptoquote(key, input, output);
                printf("The resulting string is:\n%s\n", output);
                break;
            case 4:
                printf("Please enter the Cryptoquote string to decode: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0'; // remove newline
                checkCryptoquote(key, input, output);
                printf("The resulting string is:\n%s\n", output);
                break;
            case 5:
                printf("Bye!!! Hope you solved your Cryptoquote!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
