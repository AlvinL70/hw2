#include <stdlib.h>
#include "strPtr.h"

#include <stdlib.h>
#include "strPtr.h"

int strgLen(const char *s) {
    if(s == NULL) {
        return -1;
    }

    unsigned int length = 0;
    while(*s != '\0') {
        length++;
        s++; // Makes s point to the next char
    }
    return length;
}

void strgCopy(char *dest, char *src) {
    if(dest == NULL || src == NULL) {
        return;
    }

    while(*src != '\0') {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';

    (void)dest;
    (void)src;
}

//fix
void strgChangeCase(char *s) {
    if(s == NULL) {
        return;
    }

    char *prev = NULL;
    char *cur = s;
    char *next = s + 1;

    while(*cur != '\0') {
        if(isalpha(*cur)) {
            int is_left_digit = (prev != NULL) && (isdigit(*prev));
            int is_right_digit = (*next != '\0') && (isdigit(*next));

            if(!is_left_digit && !is_right_digit) {
                if(isupper(*cur)) {
                    *cur = tolower(*cur);
                }
                else {
                    *cur = toupper(*cur);
                }
            }
        }
        prev = cur;
        cur++;
        next++;
    }
    (void)s;
}

int strgDiff(char *s1, char *s2) {
    if(s1 == NULL || s2 == NULL) {
        return -2;
    }

    int index = 0;
    while((*s1 != '\0') && (*s2 != '\0')) {
        if(*s1 != *s2) {
            return index;
        }
        index++;
        s1++;
        s2++;
    }
    
    if(*s1 != '\0' || *s2 != '\0') {
        return index;
    }
    else {
        return -1;
    }
    (void)s1;
    (void)s2;
}

void strgInterleave(char *s1, char *s2, char *d) {
    if(s1 == NULL || s2 == NULL || d == NULL) {
        return;
    }

    while(*s1 != '\0' && *s2 != '\0') {
        *d= *s1;
        d++;
        *d = *s2;
        d++;
        s1++;
        s2++;
    }
    
    while(*s1 != '\0') {
        *d = *s1;
        d++;
        s1++;
    }

    while(*s2 != '\0') {
        *d = *s2;
        d++;
        s2++;
    }

    *d = '\0';

    (void)s1;
    (void)s2;
    (void)d;
}

void strgReverseLetters(char *s) {
    if(s == NULL) {
        return;
    }

    int l = 0;
    int r = 0;
    while(s[r] != '\0') {
        r++;
    }
    r--;
    while(l < r) {
        if(!isalpha(s[l])) {
            l++;
        }
        else if (!isalpha(s[r])) {
            r--;
        }
        else {
            char temp = s[l];
            s[l] = s[r];
            s[r] = temp;
            l++;
            r--;
        }
    }
}




