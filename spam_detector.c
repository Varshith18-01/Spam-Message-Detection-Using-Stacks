#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS     100   /* maximum size of the stack          */
#define WORD_LEN      50    /* maximum length of one word         */
#define MSG_LEN       500   /* maximum length of one message      */
#define KEYWORD_COUNT 15

/* ---------- STACK (ARRAY IMPLEMENTATION) ---------- */
char stack[MAX_WORDS][WORD_LEN];
int top = -1;

int isEmpty() {
    return top == -1;
}

int isFull() {
    return top == MAX_WORDS - 1;
}

void push(char word[]) {
    if (isFull()) {
        printf("Stack overflow! Extra words are ignored.\n");
        return;
    }
    top++;
    strcpy(stack[top], word);
}

void pop(char word[]) {
    if (isEmpty()) {
        printf("Stack underflow!\n");
        word[0] = '\0';
        return;
    }
    strcpy(word, stack[top]);
    top--;
}

void peek(char word[]) {
    if (isEmpty())
         word[0] = '\0';
    else
         strcpy(word, stack[top]);
}

/* ---------- SPAM DETECTION DATA ---------- */
char keywords[KEYWORD_COUNT][WORD_LEN] = {
    "free", "win", "winner", "prize", "lottery",
    "cash", "offer", "urgent", "claim", "congratulations",
    "click", "bonus", "verify", "password", "limited"
};

/* Converts a word to lower case and removes punctuation
   from its beginning and end. */
void cleanWord(char src[], char dest[]) {
    int start = 0, end = strlen(src) - 1, i, j = 0;

    while (start <= end && !isalnum((unsigned char)src[start]))
        start++;
    while (end >= start && !isalnum((unsigned char)src[end]))
        end--;
    for (i = start; i <= end; i++)
        dest[j++] = tolower((unsigned char)src[i]);
    dest[j] = '\0';
}

/* Returns 1 if the word looks like a web link. */
int isUrl(char word[]) {
    char lower[WORD_LEN];
    int i;
    for (i = 0; word[i] != '\0'; i++)
        lower[i] = tolower((unsigned char)word[i]);
    lower[i] = '\0';

    if (strstr(lower, "http://") || strstr(lower, "https://") ||
        strstr(lower, "www.") || strstr(lower, ".com") ||
        strstr(lower, ".xyz") || strstr(lower, "bit.ly"))
        return 1;
    return 0;
}

/* Returns 1 if the word is present in the keyword list. */
int isKeyword(char word[]) {
    int i;
    for (i = 0; i < KEYWORD_COUNT; i++) {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

/* ---------- MAIN PROGRAM ---------- */
int main() {
    char message[MSG_LEN], copy[MSG_LEN];
    char word[WORD_LEN], clean[WORD_LEN], topWord[WORD_LEN];
    char *token;
    int i, score, wordCount, keywordCount, urlCount;
    int exclamations, specials;

    printf("==========================================\n");
    printf("   SPAM MESSAGE DETECTION USING STACK\n");
    printf("==========================================\n");

    while (1) {
        printf("\nEnter a message (type EXIT to stop): ");
        if (fgets(message, MSG_LEN, stdin) == NULL)
            break;
        message[strcspn(message, "\n")] = '\0';

        if (strcmp(message, "EXIT") == 0 || strcmp(message, "exit") == 0)
            break;
        if (strlen(message) == 0) {
            printf("Message is empty. Try again.\n");
            continue;
        }

        /* Step 1: count special characters and exclamation marks */
        exclamations = 0;
        specials = 0;
        for (i = 0; message[i] != '\0'; i++) {
            if (message[i] == '!')
                exclamations++;
            else if (message[i] == '$' || message[i] == '%' ||
                      message[i] == '@' || message[i] == '#' ||
                      message[i] == '*')
                specials++;
        }

        /* Step 2: split the message into words and push them */
        top = -1;

        wordCount = 0;
        strcpy(copy, message);
        token = strtok(copy, " \t");
        while (token != NULL) {
            strncpy(word, token, WORD_LEN - 1);
            word[WORD_LEN - 1] = '\0';
            push(word);
            wordCount++;
            token = strtok(NULL, " \t");
        }

        peek(topWord);
        printf("\nWords pushed onto the stack : %d\n", top + 1);
        printf("Word at the top of the stack: %s\n", topWord);

        /* Step 3: pop every word and check it */
        score = 0;
        keywordCount = 0;
        urlCount = 0;
        printf("\n--- Popping and checking words ---\n");
        while (!isEmpty()) {
            pop(word);
            cleanWord(word, clean);

            if (isUrl(word)) {
                urlCount++;
                score += 3;
                printf("Suspicious URL found   : %-20s (+3)\n", word);
            } else if (isKeyword(clean)) {
                keywordCount++;
                score += 2;
                printf("Spam keyword found     : %-20s (+2)\n", clean);
            }
        }

        /* Step 4: add the scores for ! and special characters */
        if (exclamations >= 3) {
            score += 2;
            printf("Excessive exclamations : %-20d (+2)\n", exclamations);
        }
        if (specials >= 2) {
            score += 2;
            printf("Special characters     : %-20d (+2)\n", specials);
        }

        /* Step 5: display the result */
        printf("\n--- RESULT ---\n");
        printf("Total words       : %d\n", wordCount);
        printf("Keywords found    : %d\n", keywordCount);
        printf("URLs found        : %d\n", urlCount);
        printf("Exclamation marks : %d\n", exclamations);
        printf("Special symbols   : %d\n", specials);
        printf("Spam score        : %d\n", score);

        if (score <= 3)
             printf("Classification   : NORMAL\n");
        else if (score <= 7)
             printf("Classification   : SUSPICIOUS\n");
        else
             printf("Classification   : SPAM\n");
    }

    printf("\nThank you for using the Spam Message Detector!\n");
    return 0;
}
