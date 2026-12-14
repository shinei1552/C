#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_HISTORY_SIZE 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    char meaning[MAX_WORD_LENGTH];
} DictionaryEntry;

typedef struct {
    DictionaryEntry entries[MAX_HISTORY_SIZE];
    int size;
} History;

void add_to_history(History *history, const DictionaryEntry *entry) {
    if (history->size < MAX_HISTORY_SIZE) {
        strcpy(history->entries[history->size].word, entry->word);
        strcpy(history->entries[history->size].meaning, entry->meaning);
        history->size++;
    }
}

void print_history(const History *history) {
    printf("Search History:\n");
    for (int i = 0; i < history->size; i++) {
        printf("%s: %s\n", history->entries[i].word, history->entries[i].meaning);
    }
}

int main() {
    DictionaryEntry dictionary[] = {
        {"apple", "a fruit"},
        {"banana", "a fruit"},
        {"cat", "a mammal"},
        // Add more entries as needed
    };

    History history = {0};

    char search_word[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a word to search (or type 'history' to see search history): ");
        scanf("%s", search_word);

        if (strcmp(search_word, "history") == 0) {
            print_history(&history);
            continue;
        }

        // Search for the word in the dictionary
        DictionaryEntry *found_entry = NULL;
        for (int i = 0; i < sizeof(dictionary) / sizeof(dictionary[0]); i++) {
            if (strcmp(search_word, dictionary[i].word) == 0) {
                found_entry = &dictionary[i];
                break;
            }
        }

        if (found_entry != NULL) {
            printf("%s: %s\n", found_entry->word, found_entry->meaning);
            add_to_history(&history, found_entry);
        } else {
            printf("Word not found in the dictionary.\n");
        }
    }

    return 0;
}
