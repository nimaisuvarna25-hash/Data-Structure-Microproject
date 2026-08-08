#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100

// 1. Doubly Linked List Node (Song)
typedef struct Song {
    char title[50];
    char artist[50];
    struct Song* prev;
    struct Song* next;
} Song;

// 2. Singly Linked List Node (Playlist)
typedef struct Playlist {
    char name[50];
    Song* head;
    Song* tail;
    struct Playlist* next;
} Playlist;

// 3. Stack Node (Play History)
typedef struct HistoryNode {
    Song* song;
    struct HistoryNode* next;
} HistoryNode;

// 4. Hash Table Node (Fast Searching)
typedef struct HashNode {
    Song* songPtr;
    struct HashNode* next;
} HashNode;

// 5. Queue Node (Up Next)
typedef struct QueueNode {
    Song* song;
    struct QueueNode* next;
} QueueNode;

// 6. Tree Node (Binary Search Tree for Artists)
typedef struct TreeNode {
    char artist[50];
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// Global Pointers
Playlist* allPlaylists = NULL;
Playlist* currentPlaylist = NULL;
Song* currentSong = NULL;
HistoryNode* historyTop = NULL;
HashNode* hashTable[TABLE_SIZE] = {NULL};
QueueNode* queueFront = NULL;
QueueNode* queueRear = NULL;


void stripNewline(char* str) {
    str[strcspn(str, "\n")] = 0;
}

unsigned int hashFunction(const char* title) {
    unsigned int hash = 0;
    while (*title) {
        hash = (hash * 31) + *title;
        title++;
    }
    return hash % TABLE_SIZE;
}

void insertIntoHashTable(Song* newSong) {
    unsigned int index = hashFunction(newSong->title);
    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));
    newNode->songPtr = newSong;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

Song* searchSong(const char* title) {
    unsigned int index = hashFunction(title);
    HashNode* current = hashTable[index];
    while (current != NULL) {
        if (strcmp(current->songPtr->title, title) == 0) {
            return current->songPtr;
        }
        current = current->next;
    }
    return NULL;
}



void enqueue(Song* s) {
    if (s == NULL) return;
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    newNode->song = s;
    newNode->next = NULL;

    if (queueRear == NULL) {
        queueFront = queueRear = newNode;
    } else {
        queueRear->next = newNode;
        queueRear = newNode;
    }
    printf("Queued up next: '%s' by %s\n", s->title, s->artist);
}

Song* dequeue() {
    if (queueFront == NULL) return NULL;
    QueueNode* temp = queueFront;
    Song* s = temp->song;

    queueFront = queueFront->next;
    if (queueFront == NULL) {
        queueRear = NULL;
    }
    free(temp);
    return s;
}

void viewQueue() {
    if (queueFront == NULL) {
        printf("\n[Up Next Queue] is currently empty.\n");
        return;
    }
    printf("\n[ UP NEXT QUEUE ]\n");
    QueueNode* temp = queueFront;
    int count = 1;
    while (temp != NULL) {
        printf("  %d. %s - %s\n", count, temp->song->title, temp->song->artist);
        temp = temp->next;
        count++;
    }
    printf("\n");
}


TreeNode* insertBST(TreeNode* root, const char* artist) {
    if (root == NULL) {
        TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
        strcpy(newNode->artist, artist);
        newNode->left = newNode->right = NULL;
        return newNode;
    }

    int cmp = strcmp(artist, root->artist);
    if (cmp < 0) {
        root->left = insertBST(root->left, artist);
    } else if (cmp > 0) {
        root->right = insertBST(root->right, artist);
    }
    return root;
}

void inorderBST(TreeNode* root) {
    if (root != NULL) {
        inorderBST(root->left);
        printf("  - %s\n", root->artist);
        inorderBST(root->right);
    }
}

void freeBST(TreeNode* root) {
    if (root != NULL) {
        freeBST(root->left);
        freeBST(root->right);
        free(root);
    }
}

void pushHistory(Song* playedSong) {
    if (playedSong == NULL) return;
    HistoryNode* newNode = (HistoryNode*)malloc(sizeof(HistoryNode));
    newNode->song = playedSong;
    newNode->next = historyTop;
    historyTop = newNode;
}

void showHistory() {
    if (historyTop == NULL) {
        printf("\n[History] No recently played songs.\n");
        return;
    }
    printf("\n[ RECENTLY PLAYED ]\n");
    HistoryNode* temp = historyTop;
    int count = 1;
    while (temp != NULL && count <= 5) {
        printf("  %d. %s - %s\n", count, temp->song->title, temp->song->artist);
        temp = temp->next;
        count++;
    }
    printf("\n");
}

Playlist* createPlaylist(const char* name) {
    Playlist* newPlaylist = (Playlist*)malloc(sizeof(Playlist));
    strcpy(newPlaylist->name, name);
    newPlaylist->head = NULL;
    newPlaylist->tail = NULL;
    newPlaylist->next = allPlaylists;
    allPlaylists = newPlaylist;
    printf("Playlist '%s' created successfully.\n", name);
    return newPlaylist;
}

Playlist* findPlaylist(const char* name) {
    Playlist* temp = allPlaylists;
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) return temp;
        temp = temp->next;
    }
    return NULL;
}

void insertSong(Playlist* pl, const char* title, const char* artist) {
    if (pl == NULL) {
        printf("Error: No active playlist to add songs to.\n");
        return;
    }
    Song* newSong = (Song*)malloc(sizeof(Song));
    strcpy(newSong->title, title);
    strcpy(newSong->artist, artist);
    newSong->next = NULL;

    if (pl->head == NULL) {
        newSong->prev = NULL;
        pl->head = newSong;
        pl->tail = newSong;
    } else {
        newSong->prev = pl->tail;
        pl->tail->next = newSong;
        pl->tail = newSong;
    }

    insertIntoHashTable(newSong);

    printf("Added '%s' to [%s].\n", title, pl->name);
}

void deleteSong(Playlist* pl, const char* title) {
    if (pl == NULL) {
        printf("Error: No active playlist selected.\n");
        return;
    }
    if (pl->head == NULL) {
        printf("Playlist [%s] is empty.\n", pl->name);
        return;
    }
    Song* temp = pl->head;
    while (temp != NULL) {
        if (strcmp(temp->title, title) == 0) {
            if (currentSong == temp) currentSong = temp->next;
            if (temp->prev == NULL) pl->head = temp->next;
            else temp->prev->next = temp->next;
            if (temp->next == NULL) pl->tail = temp->prev;
            else temp->next->prev = temp->prev;

            free(temp);
            printf("Deleted '%s' from [%s].\n", title, pl->name);
            return;
        }
        temp = temp->next;
    }
    printf("Song '%s' not found in [%s].\n", title, pl->name);
}

void viewPlaylist(Playlist* pl) {
    if (pl == NULL) {
        printf("\nNo active playlist. Please create or select one.\n");
        return;
    }
    printf("\n[ Playlist: %s ]\n", pl->name);
    if (pl->head == NULL) {
        printf("  (Playlist Empty)\n\n");
        return;
    }
    Song* temp = pl->head;
    int index = 1;
    while (temp != NULL) {
        if (temp == currentSong) {
            printf("  -> %d. %s - %s \n", index, temp->title, temp->artist);
        } else {
            printf("  %d. %s - %s\n", index, temp->title, temp->artist);
        }
        temp = temp->next;
        index++;
    }
    printf("\n");
}

void viewAllPlaylists() {
    if (allPlaylists == NULL) {
        printf("\nNo playlists exist yet.\n");
        return;
    }
    printf("\n[ ALL AVAILABLE PLAYLISTS ]\n");
    Playlist* temp = allPlaylists;
    int count = 1;
    while (temp != NULL) {
        printf("  %d. %s\n", count, temp->name);
        temp = temp->next;
        count++;
    }
    printf("\n");
}

void viewAllArtists() {
    if (allPlaylists == NULL) {
        printf("\nNo artists available. Add some songs first!\n");
        return;
    }

    printf("\n[ ALL AVAILABLE ARTISTS  ]\n");
    TreeNode* root = NULL;

    // Traverse all playlists and insert artists into the BST
    Playlist* pTemp = allPlaylists;
    while (pTemp != NULL) {
        Song* sTemp = pTemp->head;
        while (sTemp != NULL) {
            root = insertBST(root, sTemp->artist);
            sTemp = sTemp->next;
        }
        pTemp = pTemp->next;
    }

    // Print alphabetically
    inorderBST(root);

    // Free the tree to prevent memory leaks
    freeBST(root);
    printf("\n");
}

void viewSongsByArtist(const char* artistName) {
    if (allPlaylists == NULL) {
        printf("\nNo playlists exist yet.\n");
        return;
    }

    printf("\n[ SONGS BY: %s ]\n", artistName);
    int found = 0;
    Playlist* pTemp = allPlaylists;

    while (pTemp != NULL) {
        Song* sTemp = pTemp->head;
        while (sTemp != NULL) {
            if (strcmp(sTemp->artist, artistName) == 0) {
                printf("  - '%s' (found in playlist: [%s])\n", sTemp->title, pTemp->name);
                found = 1;
            }
            sTemp = sTemp->next;
        }
        pTemp = pTemp->next;
    }

    if (!found) {
        printf("  (No songs found by this artist)\n");
    }
    printf("\n");
}


void playCurrent() {
    if (currentPlaylist == NULL) {
        printf("\nNo playlist selected.\n");
        return;
    }
    if (currentSong == NULL) {
        printf("\nPlaylist is empty or no song is currently queued.\n");
        return;
    }
    printf("\n NOW PLAYING: %s - %s\n", currentSong->title, currentSong->artist);
    pushHistory(currentSong);
}

void playNext() {
    // 1. Prioritize the Queue (FIFO)
    if (queueFront != NULL) {
        Song* nextFromQueue = dequeue();
        printf("\n  NOW PLAYING : %s - %s\n", nextFromQueue->title, nextFromQueue->artist);
        pushHistory(nextFromQueue);
        return;
    }

    // 2. Fallback to Doubly Linked List logic
    if (currentPlaylist == NULL) {
        printf("\nNo playlist selected.\n");
        return;
    }
    if (currentSong == NULL) {
        printf("\nPlaylist is empty. Cannot play next.\n");
        return;
    }
    if (currentSong->next != NULL) {
        currentSong = currentSong->next;
        playCurrent();
    } else {
        printf("\nYou are at the end of the playlist. No next song available.\n");
    }
}

void playPrevious() {
    if (currentPlaylist == NULL) {
        printf("\nNo playlist selected.\n");
        return;
    }
    if (currentSong == NULL) {
        printf("\nPlaylist is empty. Cannot play previous.\n");
        return;
    }
    if (currentSong->prev != NULL) {
        currentSong = currentSong->prev;
        playCurrent();
    } else {
        printf("\nYou are at the beginning of the playlist. No previous song available.\n");
    }
}


void playlistMenu() {
    int choice;
    char input1[50], input2[50];

    while (1) {
        printf("\n[ PLAYLIST MANAGER ]\n");
        if (currentPlaylist != NULL) printf("Active: [%s]\n", currentPlaylist->name);
        else printf("Active: [None]\n");

        printf("1. Create New Playlist\n");
        printf("2. Select Playlist\n");
        printf("3. Add Song\n");
        printf("4. Delete Song\n");
        printf("5. View Current Playlist\n");
        printf("0. Back to Main Menu\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) break;
        int c; while ((c = getchar()) != '\n' && c != EOF);

        switch (choice) {
            case 1:
                printf("Enter Playlist Name: ");
                fgets(input1, sizeof(input1), stdin);
                stripNewline(input1);
                currentPlaylist = createPlaylist(input1);
                currentSong = NULL;
                break;
            case 2:
                if (allPlaylists == NULL) {
                    printf("No playlists exist yet.\n");
                    break;
                }
                printf("Enter Playlist Name: ");
                fgets(input1, sizeof(input1), stdin);
                stripNewline(input1);
                Playlist* found = findPlaylist(input1);
                if (found) {
                    currentPlaylist = found;
                    currentSong = currentPlaylist->head;
                    printf("Switched to [%s].\n", currentPlaylist->name);
                } else {
                    printf("Playlist '%s' not found.\n", input1);
                }
                break;
            case 3:
                if (!currentPlaylist) {
                    printf("No active playlist. Create or select one first.\n");
                    break;
                }
                printf("Enter Song Title: ");
                fgets(input1, sizeof(input1), stdin);
                stripNewline(input1);
                printf("Enter Artist Name: ");
                fgets(input2, sizeof(input2), stdin);
                stripNewline(input2);
                insertSong(currentPlaylist, input1, input2);
                if (currentPlaylist->head != NULL && currentSong == NULL) {
                    currentSong = currentPlaylist->head;
                }
                break;
            case 4:
                if (!currentPlaylist) {
                    printf("No active playlist.\n");
                    break;
                }
                printf("Enter Song Title to Delete: ");
                fgets(input1, sizeof(input1), stdin);
                stripNewline(input1);
                deleteSong(currentPlaylist, input1);
                break;
            case 5:
                viewPlaylist(currentPlaylist);
                break;
            case 0:
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

void playerMenu() {
    int choice;
    char input1[50];

    while (1) {
        printf("\n[ PLAYER CONTROLS & QUEUE ]\n");
        printf("1. Play Current Song\n");
        printf("2. Play Next Song (Checks Queue First)\n");
        printf("3. Play Previous Song\n");
        printf("4. Add Song to Up Next Queue\n");
        printf("5. View Up Next Queue\n");
        printf("0. Back to Main Menu\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) break;
        int c; while ((c = getchar()) != '\n' && c != EOF);

        switch (choice) {
            case 1: playCurrent(); break;
            case 2: playNext(); break;
            case 3: playPrevious(); break;
            case 4:
                printf("Enter Title of Song to Queue: ");
                fgets(input1, sizeof(input1), stdin);
                stripNewline(input1);

                Song* foundSong = searchSong(input1);
                if (foundSong != NULL) {
                    enqueue(foundSong);
                } else {
                    printf("Song not found. You can only queue songs that exist in your playlists.\n");
                }
                break;
            case 5: viewQueue(); break;
            case 0: return;
            default: printf("Invalid choice.\n");
        }
    }
}



int main() {
    int choice;
    char input1[50];
    printf("Welcome to the Music Player!\n");

    while (1) {
        printf("\n[ MAIN MENU ]\n");
        printf("1. Playlist Manager (Create, Add, Delete)\n");
        printf("2. Player Controls & Up Next Queue\n");
        printf("3. View History\n");
        printf("4. View All Playlists\n");
        printf("5. View All Artists (A-Z)\n");
        printf("6. Search (By Title or Artist)\n");
        printf("0. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) break;
        int c; while ((c = getchar()) != '\n' && c != EOF);

        switch (choice) {
            case 1:
                playlistMenu();
                break;
            case 2:
                playerMenu();
                break;
            case 3:
                showHistory();
                break;
            case 4:
                viewAllPlaylists();
                break;
            case 5:
                viewAllArtists();
                break;
            case 6: {
                int searchChoice;
                printf("\n[ SEARCH MENU ]\n");
                printf("1. Search by Song Title (Hash Table O(1))\n");
                printf("2. Search Songs by Artist Name\n");
                printf("Choice: ");

                if (scanf("%d", &searchChoice) == 1) {
                    while ((c = getchar()) != '\n' && c != EOF);

                    if (searchChoice == 1) {
                        printf("Enter Song Title to Search: ");
                        fgets(input1, sizeof(input1), stdin);
                        stripNewline(input1);

                        Song* fSong = searchSong(input1);
                        if (fSong != NULL) {
                            printf("\n SEARCH RESULT: '%s' by %s found!\n", fSong->title, fSong->artist);
                        } else {
                            printf("\n SEARCH RESULT: Song '%s' not found.\n", input1);
                        }
                    } else if (searchChoice == 2) {
                        printf("Enter Artist Name to Search: ");
                        fgets(input1, sizeof(input1), stdin);
                        stripNewline(input1);
                        viewSongsByArtist(input1);
                    } else {
                        printf("Invalid search choice.\n");
                    }
                }
                break;
            }
            case 0:
                printf("Exiting Music Player. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}
