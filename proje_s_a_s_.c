#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 2000
#define MAX_POS   200

typedef struct {
    char value[50];
    int occurrences;
    int length;
    int positions[MAX_POS];
    int nb_positions;
} Word;

Word words[MAX_WORDS];
int nb_words = 0;


void clenSent(char *sent) {
    int i = 0, j = 0;
    while (sent[i] != '\0') {
        if (!ispunct(sent[i])) {
            sent[j++] = tolower(sent[i]);
        }
        i++;
    }
    sent[j] = '\0';
}

void addWord(char *mot, int position) {
    for (int i = 0; i < nb_words; i++) {
        if (strcmp(words[i].value, mot) == 0) {
            words[i].occurrences++;
            words[i].positions[words[i].nb_positions++] = position;
            return;
        }
    }

    strcpy(words[nb_words].value, mot);
    words[nb_words].occurrences = 1;
    words[nb_words].length = strlen(mot);
    words[nb_words].positions[0] = position;
    words[nb_words].nb_positions = 1;
    nb_words++;
}


void takeSentence() {
    char sent[2000];
    printf("Enter a text (max 2000 chars):\n");
    fgets(sent, sizeof(sent), stdin);
    sent[strcspn(sent, "\n")] = '\0';

    clenSent(sent);

    char *word = strtok(sent, " \n\t");
    int position = 1;

    while (word != NULL) {
        addWord(word, position);
        word = strtok(NULL, " \n\t");
        position++;
    }
}


void showWords() {
    printf("\nDictionary:\n");
    for (int i = 0; i < nb_words; i++) {
        printf("%s | occ=%d | len=%d | pos: ",
               words[i].value,
               words[i].occurrences,
               words[i].length);

        for (int j = 0; j < words[i].nb_positions; j++) {
            printf("%d ", words[i].positions[j]);
        }
        printf("\n");
    }
}

void searchExact() {
    char mot[50];
    printf("Enter exact word to search: ");
    scanf("%s", mot);
    clenSent(mot);

    for (int i = 0; i < nb_words; i++) {
        if (strcmp(words[i].value, mot) == 0) {
            printf("Found: %s | occ=%d | len=%d | pos: ",
                   words[i].value,
                   words[i].occurrences,
                   words[i].length);

            for (int j = 0; j < words[i].nb_positions; j++) {
                printf("%d ", words[i].positions[j]);
            }
            printf("\n");
            return;
        }
    }

    printf("Word not found!\n");
}


void searchPartial() {
    char mot[50];
    printf("Enter partial word to search: ");
    scanf("%s", mot);

    int found = 0;
    for (int i = 0; i < nb_words; i++) {
        if (strstr(words[i].value, mot) != NULL) {
            printf("Match: %s\n", words[i].value);
            found = 1;
        }
    }

    if (!found) {
        printf("No match found!\n");
    }
}


void sortByLength() {
    for (int i = 0; i < nb_words - 1; i++) {
        for (int j = i + 1; j < nb_words; j++) {
            if (words[i].length > words[j].length) {
                Word tmp = words[i];
                words[i] = words[j];
                words[j] = tmp;
            }
        }
    }
    printf("Sorted by length.\n");
}


void stats() {
    if (nb_words == 0) {
        printf("No words to analyze.\n");
        return;
    }

    int total = 0, totalLength = 0;
    Word longest = words[0], shortest = words[0], frequent = words[0];

    for (int i = 0; i < nb_words; i++) {
        total += words[i].occurrences;
        totalLength += words[i].length;

        if (words[i].length > longest.length)   longest = words[i];
        if (words[i].length < shortest.length)  shortest = words[i];
        if (words[i].occurrences > frequent.occurrences) frequent = words[i];
    }

    printf("\n--- Statistics ---\n");
    printf("Total words: %d\n", total);
    printf("Unique words: %d\n", nb_words);
    printf("Average length: %.2f\n", (float)totalLength / nb_words);
    printf("Longest word: %s\n", longest.value);
    printf("Shortest word: %s\n", shortest.value);
    printf("Most frequent: %s (%d times)\n", frequent.value, frequent.occurrences);
}


int isPalindrome(char *w) {
    int i = 0, j = strlen(w) - 1;
    while (i < j) {
        if (w[i] != w[j]) return 0;
        i++; j--;
    }
    return 1;
}


void palindromes() {
    printf("Palindromes:\n");
    for (int i = 0; i < nb_words; i++) {
        if (isPalindrome(words[i].value)) {
            printf("%s\n", words[i].value);
        }
    }
}


void menu() {
    int choice;
    do {
        printf("\n--- MENU ---\n");
        printf("1. Enter text and analyze\n");
        printf("2. Show dictionary\n");
        printf("3. Search exact\n");
        printf("4. Search partial\n");
        printf("5. Sort words\n");
        printf("6. Statistics\n");
        printf("7. Advanced analysis\n");
        printf("8. Quit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1: nb_words = 0; takeSentence(); break;
            case 2: showWords(); break;
            case 3: searchExact(); break;
            case 4: searchPartial(); break;
            case 5: sortByLength(); break;
            case 6: stats(); break;
            case 7: palindromes(); break;
            case 8: printf("Bye!\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 8);
}


int main() {
    menu();
    return 0;
}
