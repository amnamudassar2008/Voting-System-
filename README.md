# Electronic Voting System

## Overview
Electronic Voting System is a console-based application written in C that simulates a simple electronic voting process. It lets voters cast a vote for one of three candidates, prevents duplicate voting by tracking voter IDs, and persists both voter records and vote counts to text files so data survives between program runs.

## Technology Used
- **Language:** C
- **Data storage:** Plain text files (`voters.txt`, `votes.txt`) via the standard C file I/O library (`stdio.h`)
- **Core libraries:** `stdio.h`, `string.h`

## Features
- **Welcome Screen** – Displays a simple banner when the program starts.
- **Candidate Initialization** – Sets up 3 candidates (Candidate A, B, C) with vote counts starting at zero.
- **Cast a Vote**
  - Prompts for a Voter ID and checks it against previously recorded voters to block duplicate voting.
  - Displays the candidate list and accepts a valid choice.
  - Increments the chosen candidate's vote count and records the voter ID.
- **Persistent Storage**
  - `saveVoters()` / `loadVoters()` — writes and reads all voter IDs to/from `voters.txt`.
  - `saveVotes()` / `loadVotes()` — writes and reads each candidate's ID, name, and vote count to/from `votes.txt`.
  - Data is automatically saved after every vote and reloaded on the next run, so results and voter history persist.
- **Show Vote Count** – Displays the current vote total for each candidate plus the overall total votes cast.
- **Show Leading Candidate** – Calculates and displays the candidate(s) currently in the lead (handles ties).
- **Menu-Driven Interface** – A loop-based menu lets the user cast votes, view results, view the leader, or exit.

## My Contribution
- Implemented the core voting logic, including candidate initialization and the duplicate-vote check (`hasVoted`)
- Built the vote casting flow (`castVote`) — collecting Voter ID, displaying candidates, validating choice, and recording votes
- Implemented the results logic — vote count display (`showVoteCount`) and leading candidate calculation (`showWinner`), including tie handling
- Built the menu-driven interface and overall program flow (`main`)
- Tested the application end-to-end
- (File save/load persistence to `voters.txt` and `votes.txt` was handled separately)

## How to Run
1. **Install prerequisites**
   - A C compiler (e.g. GCC)
2. **Compile the program**
   ```bash
   gcc voting_system.c -o voting_system
   ```
3. **Run the program**
   ```bash
   ./voting_system
   ```
4. **Use the menu**
   - Choose `1` to cast a vote (enter a Voter ID, then pick a candidate 1–3)
   - Choose `2` to view current vote counts
   - Choose `3` to view the leading candidate
   - Choose `4` to exit
   - `voters.txt` and `votes.txt` will be created automatically in the same folder to persist data between runs.
