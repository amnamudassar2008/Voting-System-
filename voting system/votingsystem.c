#include <stdio.h>
#include <string.h>

#define MAX_VOTERS 100
#define NUM_CANDIDATES 3

// Stores information about a single candidate
struct Candidate {
    int id;
    char name[30];
    int votes;
};

// Stores information about a single voter
struct Voter {
    int voterID;
};

struct Candidate candidates[NUM_CANDIDATES];
struct Voter voters[MAX_VOTERS];
int voterCount = 0;

void showWelcome() {
    printf("\n==================================\n");
    printf("     ELECTRONIC VOTING SYSTEM\n");
    printf("==================================\n");
}

// Sets up the three candidates with starting values
void initializeCandidates() {
    strcpy(candidates[0].name, "Candidate A");
    strcpy(candidates[1].name, "Candidate B");
    strcpy(candidates[2].name, "Candidate C");

    for (int i = 0; i < NUM_CANDIDATES; i++) {
        candidates[i].id = i + 1;
        candidates[i].votes = 0;
    }
}

// Checks whether a given voter ID has already voted
int hasVoted(int voterID) {
    for (int i = 0; i < voterCount; i++) {
        if (voters[i].voterID == voterID) {
            return 1;
        }
    }
    return 0;
}

// Saves all voter IDs to file so records persist between runs
void saveVoters() {
    FILE *file = fopen("voters.txt", "w");
    if (file == NULL) {
        printf("Error: could not save voter records.\n");
        return;
    }
    for (int i = 0; i < voterCount; i++) {
        fprintf(file, "%d\n", voters[i].voterID);
    }
    fclose(file);
}

// Loads previously saved voter IDs from file
void loadVoters() {
    FILE *file = fopen("voters.txt", "r");
    if (file == NULL) {
        voterCount = 0;
        return;
    }
    voterCount = 0;
    while (voterCount < MAX_VOTERS &&
           fscanf(file, "%d", &voters[voterCount].voterID) == 1) {
        voterCount++;
    }
    fclose(file);
}

// Saves current vote counts to file
void saveVotes() {
    FILE *file = fopen("votes.txt", "w");
    if (file == NULL) {
        printf("Error: could not save vote records.\n");
        return;
    }
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        fprintf(file, "%d;%s;%d\n",
                candidates[i].id, candidates[i].name, candidates[i].votes);
    }
    fclose(file);
}

// Loads previously saved vote counts from file
void loadVotes() {
    FILE *file = fopen("votes.txt", "r");
    if (file == NULL) {
        initializeCandidates();
        return;
    }
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        fscanf(file, "%d;%29[^;];%d",
               &candidates[i].id, candidates[i].name, &candidates[i].votes);
    }
    fclose(file);
}

// Handles the full process of a voter casting a vote
void castVote() {
    int voterID, choice;

    printf("\nEnter your Voter ID: ");
    scanf("%d", &voterID);

    if (hasVoted(voterID)) {
        printf("You have already voted.\n");
        return;
    }

    printf("\n--- Candidates ---\n");
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%d. %s\n", candidates[i].id, candidates[i].name);
    }

    printf("Enter your choice (1-%d): ", NUM_CANDIDATES);
    scanf("%d", &choice);

    int found = 0;
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (candidates[i].id == choice) {
            candidates[i].votes++;
            printf("Vote cast for %s.\n", candidates[i].name);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Invalid choice.\n");
        return;
    }

    voters[voterCount].voterID = voterID;
    voterCount++;

    saveVoters();
    saveVotes();
}

// Displays how many votes each candidate currently has
void showVoteCount() {
    printf("\n--- Vote Count ---\n");
    int total = 0;
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        total += candidates[i].votes;
    }
    printf("Total votes cast: %d\n", total);
}

// Displays the candidate(s) currently in the lead
void showWinner() {
    int max = 0;
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (candidates[i].votes > max) {
            max = candidates[i].votes;
        }
    }

    printf("\n--- Leading Candidate ---\n");
    if (max == 0) {
        printf("No votes have been cast yet.\n");
        return;
    }
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (candidates[i].votes == max) {
            printf("%s with %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
}

int main() {
    int choice;

    initializeCandidates();
    loadVotes();
    loadVoters();
    showWelcome();

    while (1) {
        printf("\n--- Menu ---\n");
        printf("1. Cast a Vote\n");
        printf("2. Show Vote Count\n");
        printf("3. Show Leading Candidate\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: castVote(); break;
            case 2: showVoteCount(); break;
            case 3: showWinner(); break;
            case 4: printf("Goodbye!\n"); return 0;
            default: printf("Invalid choice.\n");
        }
    }

    return 0;
}