#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <ctype.h>
#include "hangman.h"

int get_word(char secret[]){
    FILE *fp = fopen(WORDLIST_FILENAME, "rb");
    if( fp == NULL ){
        fprintf(stderr, "No such file or directory: %s\n", WORDLIST_FILENAME);
        return 1;
    }

    struct stat st;
    stat(WORDLIST_FILENAME, &st);
    long int size = st.st_size;

    do{
        long int random = (rand() % size) + 1;
        fseek(fp, random, SEEK_SET);
        int result = fscanf(fp, "%*s %20s", secret);
        if( result != EOF )
            break;
    }while(1);

    fclose(fp);

    return 0;
}

int is_word_guessed(const char secret[], const char letters_guessed[]) {
    int i = 0;
    while (secret[i] != '\0') {
        int found = 0;
        for (int j = 0; letters_guessed[j] != '\0'; j++) {
            if (tolower((unsigned char)secret[i]) == tolower((unsigned char)letters_guessed[j])) {
                found = 1;
                break;
            }
        }
        if (found == 0) {
            return 0;
        }
        i++;
    }
    return 1;
}

void get_guessed_word(const char secret[], const char letters_guessed[], char guessed_word[]) {
    int i = 0;
    while (secret[i] != '\0') {
        int found = 0;
        for (int j = 0; letters_guessed[j] != '\0'; j++) {
            if (tolower((unsigned char)secret[i]) == tolower((unsigned char)letters_guessed[j])) {
                found = 1;
                break;
            }
        }
        if (found) {
            guessed_word[i] = secret[i];
        } else {
            guessed_word[i] = '_';
        }
        i++;
    }
    guessed_word[i] = '\0';
}

void get_available_letters(const char letters_guessed[], char available_letters[]) {
    int lgLen = strlen(letters_guessed);
    int symbol = 97;
    int alIndex = 0;

    while (symbol <= 122) {
        int findFlag = 0;

        for (int i = 0; i < lgLen; i++) {
            if (tolower((unsigned char)letters_guessed[i]) == symbol) {
                findFlag = 1;
                break;
            }
        }

        if (findFlag == 0) {
            available_letters[alIndex] = symbol;
            alIndex++;
        }

        symbol++;
    }

    available_letters[alIndex] = '\0';
}
int isThatLetter (char c) {
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
        return 1;
    }
    return 0;
}

char upperToLower (char c) {
    if (c >= 'A' && c <= 'Z') {
        c += 32;
    }
    return c;
}

int letterInString (char c, const char string[], int stringLen) {
    for (int i = 0; i < stringLen; i++) {
        if (string[i] == c) {
            return 1;
        }
    }
    return 0;
}

void addToLettersGuessed (char c, char letters_guessed[]) {
    int lettersGuessedLen = strlen(letters_guessed);
    letters_guessed[lettersGuessedLen] = c;
    letters_guessed[lettersGuessedLen + 1] = '\0';
}

void hangman(const char secret[]) {
    int secretLen = strlen(secret);
    int attempts = 8;
    char available_letters[255] = "";
    char letters_guessed[255] = "";
    char guessed_word[255] = "";
    char input[20];

    printf("Welcome to the game, Hangman!\n");
    printf("I am thinking of a word that is %d letters long.\n", secretLen);
    get_guessed_word(secret, letters_guessed, guessed_word);
    while (attempts > 0 && !is_word_guessed(secret, letters_guessed)) {
        printf("-------------\n");
        printf("You have %d guesses left.\n", attempts);

        get_available_letters(letters_guessed, available_letters);

        printf("Available letters: %s\n", available_letters);

        printf("Please guess a letter: ");
        fgets(input, 20, stdin);
        if (input[1] == 10) {
            // we are working with symbol 
            // first of all, convert letter from uppercase to lowercase
            char c = upperToLower(input[0]);
            if (! isThatLetter(c)) {
                printf("Oops! '%c' is not a valid letter: %s\n", c, guessed_word);
                continue;
            }
            if (letterInString(c, letters_guessed, strlen(letters_guessed))) {
                printf("Oops! You've already guessed that letter: %s\n", guessed_word);
            } else if (letterInString(c, secret, secretLen)) {
                addToLettersGuessed(c, letters_guessed);
                get_guessed_word(secret, letters_guessed, guessed_word);
                printf("Good guess: %s\n", guessed_word);
            } else {
                addToLettersGuessed(c, letters_guessed);
                attempts--;
                printf("Oops! That letter is not in my word: %s\n", guessed_word);
            }
        } else {
            // string here
            int inputLen = strlen(input);
            input[inputLen - 1] = '\0';
            int compareResult = strcmp(secret, input);
            if (!compareResult) {
                printf("Congratulations, you won!\n");
                break;
            } else {
                printf("Sorry, bad guess. The word was %s.\n", secret);
                break;
            }
        }
    }

    if (is_word_guessed(secret, letters_guessed)) {
        printf("-------------\n");
        printf("Congratulations, you won!\n");
    } else if (attempts == 0) {
        printf("-------------\n");
        printf("Sorry, you ran out of guesses. The word was %s.\n", secret);
    }
}