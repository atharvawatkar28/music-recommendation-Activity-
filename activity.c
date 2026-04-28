#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Song {
    char name[50];
    char genre[20];
    int favorite;
    int playCount;
    struct Song *prev;
    struct Song *next;
};

struct Song *head = NULL;
struct Song *current = NULL;

/* Add song */
void addSong(char name[], char genre[]) {
    struct Song *newSong = (struct Song *)malloc(sizeof(struct Song));
    strcpy(newSong->name, name);
    strcpy(newSong->genre, genre);
    newSong->favorite = 0;
    newSong->playCount = 0;

    if (head == NULL) {
        head = newSong;
        newSong->next = newSong;
        newSong->prev = newSong;
        current = newSong;
    } else {
        struct Song *last = head->prev;
        last->next = newSong;
        newSong->prev = last;
        newSong->next = head;
        head->prev = newSong;
    }

    printf("Song added: %s (%s)\n", name, genre);
}

/* Play current */
void playCurrent() {
    if (current == NULL) {
        printf("No songs!\n");
        return;
    }

    current->playCount++;
    printf("Now Playing: %s [%s] (Played %d times)\n",
           current->name, current->genre, current->playCount);
}

/* Next */
void playNext() {
    if (current != NULL) {
        current = current->next;
        playCurrent();
    }
}

/* Previous */
void playPrevious() {
    if (current != NULL) {
        current = current->prev;
        playCurrent();
    }
}

/* Display */
void displayPlaylist() {
    if (head == NULL) return;

    struct Song *temp = head;
    printf("\nPlaylist:\n");

    do {
        printf("%s (%s)", temp->name, temp->genre);
        if (temp->favorite) printf(" ❤️");
        printf(" [Played: %d]\n", temp->playCount);
        temp = temp->next;
    } while (temp != head);
}

/* Favorite */
void markFavorite(char name[]) {
    struct Song *temp = head;

    do {
        if (strcmp(temp->name, name) == 0) {
            temp->favorite = 1;
            printf("Marked favorite!\n");
            return;
        }
        temp = temp->next;
    } while (temp != head);
}

/* Play favorites first */
void playFavorites() {
    struct Song *temp = head;
    int found = 0;

    printf("\nFavorite Songs:\n");

    do {
        if (temp->favorite) {
            printf("%s\n", temp->name);
            found = 1;
        }
        temp = temp->next;
    } while (temp != head);

    if (!found) printf("No favorites!\n");
}

/* Most played (recommendation) */
void mostPlayed() {
    if (head == NULL) return;

    struct Song *temp = head;
    struct Song *max = head;

    do {
        if (temp->playCount > max->playCount)
            max = temp;
        temp = temp->next;
    } while (temp != head);

    printf("Recommended Song: %s (Played %d times)\n",
           max->name, max->playCount);
}

/* Shuffle */
void shufflePlay() {
    if (head == NULL) return;

    int count = 0;
    struct Song *temp = head;

    do {
        count++;
        temp = temp->next;
    } while (temp != head);

    int r = rand() % count;

    temp = head;
    for (int i = 0; i < r; i++)
        temp = temp->next;

    current = temp;
    printf("Shuffle Selected:\n");
    playCurrent();
}

/* Recently played (last 3) */
void recentlyPlayed() {
    struct Song *temp = head;

    printf("\nRecently Played (approx by count):\n");

    do {
        if (temp->playCount > 0)
            printf("%s (%d times)\n", temp->name, temp->playCount);
        temp = temp->next;
    } while (temp != head);
}

/* Main */
int main() {
    int choice;
    char name[50], genre[20];

    srand(time(0));

    do {
        printf("\n--- Smart Music System ---\n");
        printf("1. Add Song\n");
        printf("2. Play Current\n");
        printf("3. Next\n");
        printf("4. Previous\n");
        printf("5. Display\n");
        printf("6. Mark Favorite\n");
        printf("7. Show Favorites\n");
        printf("8. Recommended Song\n");
        printf("9. Shuffle Play\n");
        printf("10. Recently Played\n");
        printf("0. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf(" %[^\n]", name);
                printf("Enter genre: ");
                scanf(" %[^\n]", genre);
                addSong(name, genre);
                break;

            case 2:
                playCurrent();
                break;

            case 3:
                playNext();
                break;

            case 4:
                playPrevious();
                break;

            case 5:
                displayPlaylist();
                break;

            case 6:
                printf("Enter name: ");
                scanf(" %[^\n]", name);
                markFavorite(name);
                break;

            case 7:
                playFavorites();
                break;

            case 8:
                mostPlayed();
                break;

            case 9:
                shufflePlay();
                break;

            case 10:
                recentlyPlayed();
                break;

            case 0:
                printf("Exit...\n");
                break;

            default:
                printf("Invalid!\n");
        }

    } while (choice != 0);

    return 0;
}