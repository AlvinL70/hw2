#include <stdlib.h>
#include "caesar.h" 
#include "strPtr.h"

/**
 *  Feel free to use the functions that you made in strPtr.c
*/ 

int encryptCaesar(const char *plaintext, char *ciphertext, int key) {
    if(plaintext == NULL || ciphertext == NULL) {
        return -2;
    }

    int i = 0;
    int char_count = 0;
    const char marker[] = "__EOM__";
    const char undefined[] = "undefined";
    if(*plaintext == '\0') {
        for(int i = 0; undefined[i] != '\0'; i++) {
            *ciphertext = undefined[i];
            ciphertext++;
        }
    }
    else {
        while(*plaintext != '\0') {
            if(isalpha(*plaintext)) {
                if(islower(*plaintext)) {
                    *ciphertext = 'a' + ((*plaintext - 'a' + (i + key)) % 26);
                }
                else {
                    *ciphertext = 'A' + ((*plaintext - 'A' + (i + key)) % 26);
                }
                char_count++;
            }
            else if (isdigit(*plaintext)) {
                *ciphertext = '0' + ((*plaintext - '0'  + (key + (2 * i))) % 10);
                char_count++;
            }
            else { 
                *ciphertext = *plaintext;
            }
            i++;
            plaintext++;
            ciphertext++;
        }
    }
    for (int i = 0; marker[i] != '\0'; i++) {
        *ciphertext = marker[i];
        ciphertext++;
    }
    *ciphertext = '\0';
    return char_count;

    (void)plaintext;
    (void)ciphertext;
    (void)key;
    return 0;
}

int decryptCaesar(const char *ciphertext, char *plaintext, int key) {
    // check if length is 0
    int plaintext_len = strgLen(plaintext);
    if(plaintext_len == 0) {
        return 0;
    }

    // check if ciphertext has a marker and if it is missing
    int ciphertext_len = strgLen(ciphertext);
    int has_marker = 0;
    int i = 0;
    while((i + 6) < ciphertext_len) {
        if (ciphertext[i] == '_' && ciphertext[i + 1] == '_' && ciphertext[i + 2] == 'E' && 
            ciphertext[i + 3] == 'O' && ciphertext[i + 4] == 'M' && ciphertext[i + 5] == '_' &&
            ciphertext[i + 6] == '_')  {
                has_marker = 1;
                break;
        }
        i++;
    }
    if(has_marker == 0) {
        return -1;
    }

    // if ciphertext or plaintext is null
    if(ciphertext == NULL || plaintext == NULL) {
        return -2;
    }

    // ciphertext is equal to 'undefined'
    int is_undefined = 1;
    const char undefined[] = "undefined";
    for(int i = 0; undefined[i] != '\0'; i++) {
        if(ciphertext[i] != undefined[i]) {
            is_undefined = 0;
            break;
        }
    }
    if(is_undefined == 1) {
        int i = 0;
        while(undefined[i] != '\0') {
            plaintext[i] = undefined[i];
            i++;
        }
        plaintext[i] = '\0';
        return 0;
    }

    int char_count = 0;
    i = 0;
    while(ciphertext[i] != '\0') {
        if (ciphertext[i] == '_' && ciphertext[i + 1] == '_' && ciphertext[i + 2] == 'E' && 
            ciphertext[i + 3] == 'O' && ciphertext[i + 4] == 'M' && ciphertext[i + 5] == '_' &&
            ciphertext[i + 6] == '_')  {
                break;
        }
        
        char c = ciphertext[i];
        char decrypted = c;
        if(isalpha(c)) {
            if(islower(c)) {
                int pos = c - 'a'; // gets a int between 0 and 25
                pos = pos - (key + i); // backward shift
                if(pos < 0) {
                    pos += 26;
                }
                decrypted = 'a' + pos;
            }
            else {
                int pos = c - 'A'; // gets a int between 0 and 25
                pos = pos - (key + i); // backward shift
                if(pos < 0) {
                    pos += 26;
                }
                decrypted = 'A' + pos;
            }
            char_count++;
        }
        else if (isdigit(c)) {
            int pos = c - '0'; // gets a int between 0 and 25
            pos = pos - (key + 2 * i); // backward shift
            if(pos < 0) {
                pos += 10;
            }
            decrypted = '0' + pos;
            char_count++;
        }
        
        *plaintext = decrypted;
        i++;
        plaintext++;
    }
    *plaintext = '\0';

    return char_count;


    (void)ciphertext;
    (void)plaintext;
    (void)key;
    return 0;
}


