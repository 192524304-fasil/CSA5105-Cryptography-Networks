#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to calculate Greatest Common Divisor (GCD)
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to find the modular multiplicative inverse of 'a' modulo 26
int modInverse(int a) {
    a = ((a % 26) + 26) % 26;
    for (int x = 1; x < 26; x++) {
        if ((a * x) % 26 == 1) {
            return x;
        }
    }
    return -1; // Inverse does not exist
}

// Function to encrypt plaintext
void encrypt(char text[], int a, int b) {
    // Normalize b to handle negative values
    b = ((b % 26) + 26) % 26; 
    
    for (int i = 0; text[i] != '\0'; i++) {
        if (isupper(text[i])) {
            int p = text[i] - 'A';
            text[i] = (char)(((a * p + b) % 26) + 'A');
        } else if (islower(text[i])) {
            int p = text[i] - 'a';
            text[i] = (char)(((a * p + b) % 26) + 'a');
        }
    }
}

// Function to decrypt ciphertext
void decrypt(char text[], int a, int b) {
    int a_inv = modInverse(a);
    b = ((b % 26) + 26) % 26;

    for (int i = 0; text[i] != '\0'; i++) {
        if (isupper(text[i])) {
            int c = text[i] - 'A';
            // Adding 26 before modulo handles negative results in C
            int p = (a_inv * ((c - b + 26) % 26)) % 26;
            text[i] = (char)(p + 'A');
        } else if (islower(text[i])) {
            int c = text[i] - 'a';
            int p = (a_inv * ((c - b + 26) % 26)) % 26;
            text[i] = (char)(p + 'a');
        }
    }
}

int main() {
    char message[256];
    int a, b;

    printf("Enter plaintext message: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove trailing newline

    printf("Enter key 'a': ");
    scanf("%d", &a);

    // Check if 'a' is valid (must be coprime to 26)
    if (gcd(a, 26) != 1) {
        printf("\nError: Invalid key 'a' = %d.\n", a);
        printf("'a' must be coprime to 26 (gcd(a, 26) = 1) for a one-to-one mapping.\n");
        return 1;
    }

    printf("Enter key 'b': ");
    scanf("%d", &b);

    encrypt(message, a, b);
    printf("\nEncrypted Ciphertext: %s\n", message);

    decrypt(message, a, b);
    printf("Decrypted Plaintext:  %s\n", message);

    return 0;
}

