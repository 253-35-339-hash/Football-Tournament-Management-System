#include<stdio.h>
#include<string.h>

char adminUsername[30];
char adminPassword[30];
int adminRegistered = 0;
int guestView = 0;

typedef struct
{
    int teamID;
    char teamName[100];
} Team;

Team teams[20];
int teamCount = 0;

typedef struct
{
    int tournamentID;
    char tournamentName[100];
    int year;
    char tournamentFormat[20];

    int participatingTeamIDs[20];
    int participatingTeamCount;
} Tournament;

Tournament tournaments[20];
int tournamentCount = 0;

typedef struct
{
    int matchID;
    int tournamentID;
    int team1ID;
    int team2ID;
    int team1Score;
    int team2Score;
    int completed;
    int roundNumber;
    int winnerID;
} Match;

Match matches[4000];
int matchCount = 0;

typedef struct
{
    int teamID;
    int played;
    int won;
    int drawn;
    int lost;
    int goalsFor;
    int goalsAgainst;
    int goalDifference;
    int points;
} Standing;

Standing standings[20];
int standingCount = 0;
int standingsTournamentID = -1;

typedef struct
{
    int tournamentID;
    char incomeType[50];
    float amount;
} Income;

Income incomes[200];
int incomeCount = 0;

typedef struct
{
    int tournamentID;
    char expenseType[50];
    float amount;
} Expense;

Expense expenses[200];
int expenseCount = 0;


void saveData();


void registerTeam()
{
    int id;
    int i;

    printf("\n==================== REGISTER TEAM ====================\n");

    if (teamCount >= 20)
    {
        printf("Team limit reached! Cannot register more teams.\n");
        return;
    }

    printf("Enter Team ID: ");
    scanf("%d", &id);


    //check whether the id already exists

    for (i = 0; i < teamCount; i++)
    {
        if (teams[i].teamID == id)
        {
            printf("This Team ID already exists!\n");
            return;
        }
    }

    teams[teamCount].teamID = id;

    printf("Enter Team Name: ");
    scanf(" %99[^\n]", teams[teamCount].teamName);

    teamCount++;

    printf("Team registered successfully!\n");
    saveData();
}


void viewTeams()
{
    int i;

    if (teamCount == 0)
    {
        printf("No teams registered yet!\n");
        return;
    }

    printf("\n==================== REGISTERED TEAMS ====================\n");

    for (i = 0; i < teamCount; i++)
    {
        printf("\nTeam ID: %d\n", teams[i].teamID);
        printf("Team Name: %s\n", teams[i].teamName);
    }
}


void searchTeam()
{
    int id;
    int i;
    int found = 0;

    printf("\n==================== SEARCH TEAM ====================\n");

    if (teamCount == 0)
    {
        printf("No teams registered yet!\n");
        return;
    }

    printf("Enter Team ID to search: ");
    scanf("%d", &id);

    for (i = 0; i < teamCount; i++)
    {
        if (teams[i].teamID == id)
        {
            printf("\nTeam Found!\n");
            printf("Team ID: %d\n", teams[i].teamID);
            printf("Team Name: %s\n", teams[i].teamName);

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("Team not found!\n");
    }
}


void editTeam()
{
    int id;
    int i;
    int found = 0;

    printf("==================== EDIT TEAM ====================\n");

    if (teamCount == 0)
    {
        printf("No teams registered yet!\n");
        return;
    }

    printf("Enter Team ID to edit: ");
    scanf("%d", &id);

    for (i = 0; i < teamCount; i++)
    {
        if (teams[i].teamID == id)
        {
            printf("Current Team Name: %s\n", teams[i].teamName);

            printf("Enter New Team Name: ");
            scanf(" %99[^\n]", teams[i].teamName);

            printf("Team updated successfully!\n");
            saveData();

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("Team not found!\n");
    }
}


void removeTeam()
{
    int id;
    int i;
    int j;
    int k;
    int found = 0;
    int used = 0;

    printf("==================== REMOVE TEAM ====================\n");

    if (teamCount == 0)
    {
        printf("No teams registered yet!\n");
        return;
    }

    printf("Enter Team ID to remove: ");
    scanf("%d", &id);

    for (i = 0; i < teamCount; i++)
    {
        if (teams[i].teamID == id)
        {
            found = 1;

            // Check whether the team belongs to any tournament
            for (j = 0; j < tournamentCount; j++)
            {
                for (k = 0; k < tournaments[j].participatingTeamCount; k++)
                {
                    if (tournaments[j].participatingTeamIDs[k] == id)
                    {
                        used = 1;
                        break;
                    }
                }

                if (used == 1)
                {
                    break;
                }
            }

            if (used == 1)
            {
                printf("This team is participating in a tournament and cannot be removed!\n");
                return;
            }

            for (j = i; j < teamCount - 1; j++)
            {
                teams[j] = teams[j + 1];
            }

            teamCount--;

            printf("Team removed successfully!\n");
            saveData();
            break;
        }
    }

    if (found == 0)
    {
        printf("Team not found!\n");
    }
}


int selectParticipatingTeams(int tournamentIndex)
{
    int numberOfTeams;
    int teamID;
    int i, j;
    int teamFound;
    int alreadySelected;

    if (teamCount < 2)
{
    printf("At least two registered teams are required!\n");
    return 0;
}

    printf("\nHow many teams will participate? ");
    scanf("%d", &numberOfTeams);

    while (numberOfTeams < 2 || numberOfTeams > teamCount)
    {
        printf("Invalid number! Enter between 2 and %d: ", teamCount);
        scanf("%d", &numberOfTeams);
    }

    if (strcmp(tournaments[tournamentIndex].tournamentFormat, "Knockout") == 0 &&
            numberOfTeams % 2 != 0)
    {
        printf("\nTournament cannot be created! Knockout requires an even number of teams.\n");
        return 0;
    }

    for (i = 0; i < numberOfTeams; i++)
    {
        do
        {
            printf("Enter Team ID for participating team %d: ", i + 1);
            scanf("%d", &teamID);

            teamFound = 0;
            alreadySelected = 0;

            for (j = 0; j < teamCount; j++)
            {
                if (teams[j].teamID == teamID)
                {
                    teamFound = 1;
                    break;
                }
            }

            for (j = 0; j < tournaments[tournamentIndex].participatingTeamCount; j++)
            {
                if (tournaments[tournamentIndex].participatingTeamIDs[j] == teamID)
                {
                    alreadySelected = 1;
                    break;
                }
            }

            if (teamFound == 0)
            {
                printf("Team not found! Please enter a registered Team ID.\n");
            }
            else if (alreadySelected == 1)
            {
                printf("This team is already selected! Choose another team.\n");
            }

        }
        while (teamFound == 0 || alreadySelected == 1);

        tournaments[tournamentIndex].participatingTeamIDs[tournaments[tournamentIndex].participatingTeamCount] = teamID;

        tournaments[tournamentIndex].participatingTeamCount++;
    }

    printf("\nParticipating teams selected successfully!\n");

    return 1;
}


void createTournament()
{
    int id;
    int choice;
    int i;

    printf("==================== CREATE TOURNAMENT ====================\n");

    if (tournamentCount >= 20)
    {
        printf("Tournament limit reached! Cannot create more tournaments.\n");
        return;
    }

    if (teamCount < 2)
    {
        printf("At least 2 registered teams are required!\n");
        return;
    }

    printf("Enter Tournament ID: ");
    scanf("%d", &id);

    for (i = 0; i < tournamentCount; i++)
    {
        if (tournaments[i].tournamentID == id)
        {
            printf("This Tournament ID already exists!\n");
            return;
        }
    }

    tournaments[tournamentCount].tournamentID = id;

    printf("Enter Tournament Name: ");
    scanf(" %99[^\n]", tournaments[tournamentCount].tournamentName);

    printf("Enter Tournament Year: ");
    scanf("%d", &tournaments[tournamentCount].year);

    do
    {
        printf("\nSelect Tournament Format:\n");
        printf("1. Round Robin\n");
        printf("2. Knockout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            strcpy(tournaments[tournamentCount].tournamentFormat, "Round Robin");
        }
        else if (choice == 2)
        {
            strcpy(tournaments[tournamentCount].tournamentFormat, "Knockout");
        }
        else
        {
            printf("Invalid choice! Try again.\n");
        }

    }
    while (choice != 1 && choice != 2);

    tournaments[tournamentCount].participatingTeamCount = 0;

    if (selectParticipatingTeams(tournamentCount) == 0)
    {
        return;
    }

    tournamentCount++;

    printf("\nTournament created successfully!\n");

    saveData();
}


void viewTournaments()
{
    int i, j, k;

    printf("==================== VIEW TOURNAMENTS ====================\n");

    if (tournamentCount == 0)
    {
        printf("No tournaments created yet!\n");
        return;
    }

    for (i = 0; i < tournamentCount; i++)
    {
        printf("\nTournament ID: %d\n", tournaments[i].tournamentID);
        printf("Tournament Name: %s\n", tournaments[i].tournamentName);
        printf("Tournament Format: %s\n", tournaments[i].tournamentFormat);

        printf("Participating Teams:\n");

        for (j = 0; j < tournaments[i].participatingTeamCount; j++)
        {
            for (k = 0; k < teamCount; k++)
            {
                if (teams[k].teamID == tournaments[i].participatingTeamIDs[j])
                {
                    printf("- %s\n", teams[k].teamName);
                    break;
                }
            }
        }
    }
}


void editTournament()
{
    int id;
    int i;
    int found = 0;
    int choice;
    int resultFound;
    int j, k;

    printf("==================== EDIT TOURNAMENT ====================\n");

    if (tournamentCount == 0)
    {
        printf("No tournaments created yet!\n");
        return;
    }

    printf("Enter Tournament ID to edit: ");
    scanf("%d", &id);

    for (i = 0; i < tournamentCount; i++)
    {
        if (tournaments[i].tournamentID == id)
        {
            found = 1;

            // Check whether any actual match result exists
            resultFound = 0;

            for (j = 0; j < matchCount; j++)
            {
                if (matches[j].tournamentID == id &&
                        matches[j].completed == 1 &&
                        matches[j].team2ID != 0)
                {
                    resultFound = 1;
                    break;
                }
            }

            if (resultFound == 1)
            {
                printf("\nThis tournament cannot be edited because matches have already been played!\n");
                return;
            }

            printf("\nCurrent Tournament Name: %s\n",
                   tournaments[i].tournamentName);

            printf("Current Tournament Format: %s\n",
                   tournaments[i].tournamentFormat);

            printf("\nEnter New Tournament Name: ");
            scanf(" %99[^\n]", tournaments[i].tournamentName);

            do
            {
                printf("\nSelect New Tournament Format:\n");
                printf("1. Round Robin\n");
                printf("2. Knockout\n");
                printf("Enter your choice: ");
                scanf("%d", &choice);

                if (choice == 1)
                {
                    strcpy(tournaments[i].tournamentFormat, "Round Robin");
                }
                else if (choice == 2)
                {
                    strcpy(tournaments[i].tournamentFormat, "Knockout");
                }
                else
                {
                    printf("Invalid choice! Please try again.\n");
                }

            }
            while (choice != 1 && choice != 2);

            do
            {
                printf("\nDo you want to change participating teams?\n");
                printf("1. Yes\n");
                printf("2. No\n");
                printf("Enter your choice: ");
                scanf("%d", &choice);

                if (choice == 1)
                {
                    // Delete old fixtures
                    for (j = 0; j < matchCount; )
                    {
                        if (matches[j].tournamentID == id)
                        {
                            for (k = j; k < matchCount - 1; k++)
                            {
                                matches[k] = matches[k + 1];
                            }

                            matchCount--;
                        }
                        else
                        {
                            j++;
                        }
                    }

                    tournaments[i].participatingTeamCount = 0;

                    selectParticipatingTeams(i);
                }
                else if (choice != 2)
                {
                    printf("Invalid choice! Please try again.\n");
                }

            }
            while (choice != 1 && choice != 2);

            printf("\nTournament updated successfully!\n");
            saveData();
            break;
        }
    }

    if (found == 0)
    {
        printf("Tournament not found!\n");
    }
}


void deleteTournament()
{
    int id;
    int i;
    int j;
    int k;
    int found = 0;

    printf("==================== DELETE TOURNAMENT ====================\n");

    if (tournamentCount == 0)
    {
        printf("No tournaments created yet!\n");
        return;
    }

    printf("Enter Tournament ID to delete: ");
    scanf("%d", &id);

    for (i = 0; i < tournamentCount; i++)
    {
        if (tournaments[i].tournamentID == id)
        {
            found = 1;

            // Delete related matches
            for (k = 0; k < matchCount;)
            {
                if (matches[k].tournamentID == id)
                {
                    for (j = k; j < matchCount - 1; j++)
                    {
                        matches[j] = matches[j + 1];
                    }

                    matchCount--;
                }
                else
                {
                    k++;
                }
            }

            // Delete related income records
            for (k = 0; k < incomeCount;)
            {
                if (incomes[k].tournamentID == id)
                {
                    for (j = k; j < incomeCount - 1; j++)
                    {
                        incomes[j] = incomes[j + 1];
                    }

                    incomeCount--;
                }
                else
                {
                    k++;
                }
            }

            // Delete related expense records
            for (k = 0; k < expenseCount;)
            {
                if (expenses[k].tournamentID == id)
                {
                    for (j = k; j < expenseCount - 1; j++)
                    {
                        expenses[j] = expenses[j + 1];
                    }

                    expenseCount--;
                }
                else
                {
                    k++;
                }
            }

            // Delete the tournament
            for (j = i; j < tournamentCount - 1; j++)
            {
                tournaments[j] = tournaments[j + 1];
            }

            tournamentCount--;

            printf("Tournament and its related records deleted successfully!\n");

            saveData();
            break;
        }
    }

    if (found == 0)
    {
        printf("Tournament not found!\n");
    }
}


void generateFixtures()
{
    int tournamentID;
    int tournamentIndex = -1;
    int i, j;
    int neededMatches;
    int oldMatchCount;
    int numberOfTeams;
    int bracketSize;
    int byeCount;

    // Round Robin variables
    int schedule[21];
    int slots;
    int round;
    int temp;
    int k;
    int team1ID;
    int team2ID;
    int byeTeamID;

    printf("==================== GENERATE FIXTURES ====================\n");

    if (tournamentCount == 0)
    {
        printf("No tournaments created yet!\n");
        return;
    }

    printf("Enter Tournament ID: ");
    scanf("%d", &tournamentID);

    for (i = 0; i < tournamentCount; i++)
    {
        if (tournaments[i].tournamentID == tournamentID)
        {
            tournamentIndex = i;
            break;
        }
    }

    if (tournamentIndex == -1)
    {
        printf("Tournament not found!\n");
        return;
    }

    numberOfTeams = tournaments[tournamentIndex].participatingTeamCount;

    if (numberOfTeams < 2)
    {
        printf("At least 2 participating teams are required!\n");
        return;
    }

    for (i = 0; i < matchCount; i++)
    {
        if (matches[i].tournamentID == tournamentID)
        {
            printf("Fixtures have already been generated for this tournament!\n");
            return;
        }
    }

    if (strcmp(tournaments[tournamentIndex].tournamentFormat, "Round Robin") == 0)
    {
        neededMatches = numberOfTeams * (numberOfTeams - 1) / 2;
    }
    else
    {
        bracketSize = 1;

        while (bracketSize < numberOfTeams)
        {
            bracketSize = bracketSize * 2;
        }

        byeCount = bracketSize - numberOfTeams;

        neededMatches = bracketSize / 2;
    }

    if (matchCount + neededMatches > 4000)
    {
        printf("Match storage limit reached!\n");
        return;
    }

    oldMatchCount = matchCount;

    // ROUND ROBIN FIXTURES
    if (strcmp(tournaments[tournamentIndex].tournamentFormat, "Round Robin") == 0)
    {
        slots = numberOfTeams;

        if (numberOfTeams % 2 != 0)
        {
            slots++;
        }

        k = 0;

        // Arrange teams for the first matchday
        for (i = 0; i < numberOfTeams; i += 2)
        {
            schedule[k] =
                tournaments[tournamentIndex].participatingTeamIDs[i];
            k++;
        }

        // Add an empty slot for odd number of teams
        if (numberOfTeams % 2 != 0)
        {
            schedule[k] = 0;
            k++;
        }

        // Add remaining teams in reverse order
        if (numberOfTeams % 2 == 0)
        {
            i = numberOfTeams - 1;
        }
        else
        {
            i = numberOfTeams - 2;
        }

        for (; i >= 1; i -= 2)
        {
            schedule[k] =
                tournaments[tournamentIndex].participatingTeamIDs[i];
            k++;
        }

        // Generate matchdays
        for (round = 1; round < slots; round++)
        {
            for (i = 0; i < slots / 2; i++)
            {
                team1ID = schedule[i];
                team2ID = schedule[slots - 1 - i];

                if (team1ID != 0 && team2ID != 0)
                {
                    matches[matchCount].matchID = matchCount + 1;
                    matches[matchCount].tournamentID = tournamentID;
                    matches[matchCount].team1ID = team1ID;
                    matches[matchCount].team2ID = team2ID;
                    matches[matchCount].team1Score = 0;
                    matches[matchCount].team2Score = 0;
                    matches[matchCount].completed = 0;
                    matches[matchCount].roundNumber = round;
                    matches[matchCount].winnerID = 0;

                    matchCount++;
                }
            }

            // Rotate teams except the first team
            temp = schedule[slots - 1];

            for (i = slots - 1; i > 1; i--)
            {
                schedule[i] = schedule[i - 1];
            }

            schedule[1] = temp;
        }
    }

    // KNOCKOUT FIXTURES
    else
    {
        // Generate BYE entries
        for (i = 0; i < byeCount; i++)
        {
            matches[matchCount].matchID = matchCount + 1;
            matches[matchCount].tournamentID = tournamentID;

            matches[matchCount].team1ID =
                tournaments[tournamentIndex].participatingTeamIDs[i];

            matches[matchCount].team2ID = 0;

            matches[matchCount].team1Score = 0;
            matches[matchCount].team2Score = 0;
            matches[matchCount].completed = 1;
            matches[matchCount].roundNumber = 1;

            matches[matchCount].winnerID =
                tournaments[tournamentIndex].participatingTeamIDs[i];

            matchCount++;
        }

        // Generate actual first-round matches
        for (i = byeCount; i < numberOfTeams; i += 2)
        {
            matches[matchCount].matchID = matchCount + 1;
            matches[matchCount].tournamentID = tournamentID;

            matches[matchCount].team1ID =
                tournaments[tournamentIndex].participatingTeamIDs[i];

            matches[matchCount].team2ID =
                tournaments[tournamentIndex].participatingTeamIDs[i + 1];

            matches[matchCount].team1Score = 0;
            matches[matchCount].team2Score = 0;
            matches[matchCount].completed = 0;
            matches[matchCount].roundNumber = 1;
            matches[matchCount].winnerID = 0;

            matchCount++;
        }
    }

    printf("\nFixtures generated successfully!\n");

    // DISPLAY ROUND ROBIN MATCHDAYS
    if (strcmp(tournaments[tournamentIndex].tournamentFormat, "Round Robin") == 0)
    {
        for (round = 1; round < slots; round++)
        {
            printf("\nMATCHDAY %d\n", round);

            for (i = oldMatchCount; i < matchCount; i++)
            {
                if (matches[i].roundNumber == round)
                {
                    for (j = 0; j < teamCount; j++)
                    {
                        if (teams[j].teamID == matches[i].team1ID)
                        {
                            printf("%s vs ", teams[j].teamName);
                        }
                    }

                    for (j = 0; j < teamCount; j++)
                    {
                        if (teams[j].teamID == matches[i].team2ID)
                        {
                            printf("%s\n", teams[j].teamName);
                        }
                    }
                }
            }

            // Display the team resting this matchday
            byeTeamID = 0;

            if (numberOfTeams % 2 != 0)
            {
                for (i = 0; i < slots; i++)
                {
                    if (schedule[i] == 0)
                    {
                        byeTeamID = 1;
                        break;
                    }
                }

                // Find the team without a match this matchday
                for (i = 0; i < numberOfTeams; i++)
                {
                    int played = 0;

                    for (j = oldMatchCount; j < matchCount; j++)
                    {
                        if (matches[j].roundNumber == round &&
                                (matches[j].team1ID ==
                                 tournaments[tournamentIndex].participatingTeamIDs[i] ||
                                 matches[j].team2ID ==
                                 tournaments[tournamentIndex].participatingTeamIDs[i]))
                        {
                            played = 1;
                            break;
                        }
                    }

                    if (played == 0)
                    {
                        for (j = 0; j < teamCount; j++)
                        {
                            if (teams[j].teamID ==
                                    tournaments[tournamentIndex].participatingTeamIDs[i])
                            {
                                printf("%s has a BYE\n", teams[j].teamName);
                                break;
                            }
                        }
                        break;
                    }
                }
            }
        }
    }

    // DISPLAY KNOCKOUT FIXTURES
    else
    {
        for (i = oldMatchCount; i < matchCount; i++)
        {
            printf("\nMatch ID: %d\n", matches[i].matchID);

            for (j = 0; j < teamCount; j++)
            {
                if (teams[j].teamID == matches[i].team1ID)
                {
                    printf("Team 1: %s\n", teams[j].teamName);
                }

                if (teams[j].teamID == matches[i].team2ID &&
                        matches[i].team2ID != 0)
                {
                    printf("Team 2: %s\n", teams[j].teamName);
                }
            }

            if (matches[i].team2ID == 0)
            {
                printf("Team 2: BYE\n");
            }
        }
    }

    printf("\nTotal fixtures generated: %d\n", matchCount - oldMatchCount);
    saveData();
}


void generateNextKnockoutRound(int tournamentID, int currentRound)
{
    int winnerIDs[20];
    int winnerCount = 0;
    int i, j;
    int allCompleted = 1;
    int roundMatchFound = 0;
    int nextRoundExists = 0;
    int nextRound = currentRound + 1;
    int tournamentIndex = -1;

    // Check whether the next round already exists
    for (i = 0; i < matchCount; i++)
    {
        if (matches[i].tournamentID == tournamentID &&
                matches[i].roundNumber == nextRound)
        {
            nextRoundExists = 1;
            break;
        }
    }

    if (nextRoundExists == 1)
    {
        return;
    }

    // Check whether all matches in the current round are completed
    for (i = 0; i < matchCount; i++)
    {
        if (matches[i].tournamentID == tournamentID &&
                matches[i].roundNumber == currentRound)
        {
            roundMatchFound = 1;

            if (matches[i].completed == 0)
            {
                allCompleted = 0;
                break;
            }
        }
    }

    if (roundMatchFound == 0 || allCompleted == 0)
    {
        return;
    }

    // Collect winners of the completed round
    for (i = 0; i < matchCount; i++)
    {
        if (matches[i].tournamentID == tournamentID &&
                matches[i].roundNumber == currentRound &&
                matches[i].winnerID != 0)
        {
            winnerIDs[winnerCount] = matches[i].winnerID;
            winnerCount++;
        }
    }

    // Find tournament
    for (i = 0; i < tournamentCount; i++)
    {
        if (tournaments[i].tournamentID == tournamentID)
        {
            tournamentIndex = i;
            break;
        }
    }

    if (winnerCount == 1)
    {
        printf("\n==================== TOURNAMENT CHAMPION ====================\n");

        for (i = 0; i < teamCount; i++)
        {
            if (teams[i].teamID == winnerIDs[0])
            {
                printf("Congratulations! %s is the champion!\n",
                       teams[i].teamName);
                break;
            }
        }

        return;
    }

    if (winnerCount < 2)
    {
        return;
    }

    if (matchCount + (winnerCount + 1) / 2 > 4000)
    {
        printf("Match storage limit reached! Cannot generate next round.\n");
        return;
    }

    printf("\n==================== NEXT KNOCKOUT ROUND ====================\n");
    printf("Round %d fixtures:\n", nextRound);

    // Generate matches between winners
    for (i = 0; i < winnerCount; i += 2)
    {
        matches[matchCount].matchID = matchCount + 1;
        matches[matchCount].tournamentID = tournamentID;

        matches[matchCount].team1ID = winnerIDs[i];
        matches[matchCount].team1Score = 0;
        matches[matchCount].team2Score = 0;
        matches[matchCount].roundNumber = nextRound;

        if (i + 1 < winnerCount)
        {
            matches[matchCount].team2ID = winnerIDs[i + 1];
            matches[matchCount].completed = 0;
            matches[matchCount].winnerID = 0;
        }
        else
        {
            matches[matchCount].team2ID = 0;
            matches[matchCount].completed = 1;
            matches[matchCount].winnerID = winnerIDs[i];
        }

        printf("\nMatch ID: %d\n", matches[matchCount].matchID);

        for (j = 0; j < teamCount; j++)
        {
            if (teams[j].teamID == matches[matchCount].team1ID)
            {
                printf("Team 1: %s\n", teams[j].teamName);
            }

            if (teams[j].teamID == matches[matchCount].team2ID &&
                    matches[matchCount].team2ID != 0)
            {
                printf("Team 2: %s\n", teams[j].teamName);
            }
        }

        if (matches[matchCount].team2ID == 0)
        {
            printf("Team 2: BYE\n");
        }

        matchCount++;
    }

    printf("\nNext round fixtures generated successfully!\n");

    // Automatically handle a BYE-only round
    generateNextKnockoutRound(tournamentID, nextRound);
}


void recordMatchResults()
{
    int matchID;
    int matchIndex = -1;
    int i, j;
    int isKnockout = 0;
    int penaltyWinner;

    printf("==================== RECORD MATCH RESULTS ====================\n");

    if (matchCount == 0)
    {
        printf("No matches available!\n");
        return;
    }

    printf("Enter Match ID: ");
    scanf("%d", &matchID);

    for (i = 0; i < matchCount; i++)
    {
        if (matches[i].matchID == matchID)
        {
            matchIndex = i;
            break;
        }
    }

    if (matchIndex == -1)
    {
        printf("Match not found!\n");
        return;
    }

    if (matches[matchIndex].completed == 1)
    {
        printf("This match has already been completed!\n");
        return;
    }

    // Check tournament format
    for (i = 0; i < tournamentCount; i++)
    {
        if (tournaments[i].tournamentID == matches[matchIndex].tournamentID)
        {
            if (strcmp(tournaments[i].tournamentFormat, "Knockout") == 0)
            {
                isKnockout = 1;
            }

            break;
        }
    }

    printf("\nMatch ID: %d\n", matches[matchIndex].matchID);

    for (j = 0; j < teamCount; j++)
    {
        if (teams[j].teamID == matches[matchIndex].team1ID)
        {
            printf("Team 1: %s\n", teams[j].teamName);
        }

        if (teams[j].teamID == matches[matchIndex].team2ID)
        {
            printf("Team 2: %s\n", teams[j].teamName);
        }
    }

    do
    {
        printf("\nEnter Team 1 Score: ");
        scanf("%d", &matches[matchIndex].team1Score);

        printf("Enter Team 2 Score: ");
        scanf("%d", &matches[matchIndex].team2Score);

        if (matches[matchIndex].team1Score < 0 ||
                matches[matchIndex].team2Score < 0)
        {
            printf("Invalid score! Scores cannot be negative.\n");
        }

    }
    while (matches[matchIndex].team1Score < 0 ||
            matches[matchIndex].team2Score < 0);

    if (matches[matchIndex].team1Score >
            matches[matchIndex].team2Score)
    {
        matches[matchIndex].winnerID = matches[matchIndex].team1ID;
        printf("\nTeam 1 won the match!\n");
    }
    else if (matches[matchIndex].team2Score >
             matches[matchIndex].team1Score)
    {
        matches[matchIndex].winnerID = matches[matchIndex].team2ID;
        printf("\nTeam 2 won the match!\n");
    }
    else
    {
        if (isKnockout == 1)
        {
            do
            {
                printf("\nThe match is tied!\n");
                printf("Who won the penalty shootout?\n");
                printf("1. Team 1\n");
                printf("2. Team 2\n");
                printf("Enter your choice: ");
                scanf("%d", &penaltyWinner);

                if (penaltyWinner != 1 && penaltyWinner != 2)
                {
                    printf("Invalid choice! Please try again.\n");
                }

            }
            while (penaltyWinner != 1 && penaltyWinner != 2);

            if (penaltyWinner == 1)
            {
                matches[matchIndex].winnerID = matches[matchIndex].team1ID;
                printf("\nTeam 1 won the penalty shootout!\n");
            }
            else
            {
                matches[matchIndex].winnerID = matches[matchIndex].team2ID;
                printf("\nTeam 2 won the penalty shootout!\n");
            }
        }
        else
        {
            matches[matchIndex].winnerID = 0;
            printf("\nThe match ended in a draw!\n");
        }
    }

    matches[matchIndex].completed = 1;

    printf("Match result recorded successfully!\n");

    // Generate next round for Knockout tournaments
    if (isKnockout == 1)
    {
        generateNextKnockoutRound(
            matches[matchIndex].tournamentID,
            matches[matchIndex].roundNumber
        );
    }
    saveData();
}


void viewMatches()
{
    int i, j;
    int round;
    int tournamentIndex;
    int maxRound;

    printf("==================== VIEW MATCHES ====================\n");

    if (matchCount == 0)
    {
        printf("No matches generated yet!\n");
        return;
    }

    for (tournamentIndex = 0; tournamentIndex < tournamentCount;
            tournamentIndex++)
    {
        maxRound = 0;

        printf("\nTournament: %s\n",
               tournaments[tournamentIndex].tournamentName);

        if (strcmp(tournaments[tournamentIndex].tournamentFormat,
                   "Round Robin") == 0)
        {
            // Display round robin matches
            // Find the total number of matchdays

            for (i = 0; i < matchCount; i++)
            {
                if (matches[i].tournamentID ==
                        tournaments[tournamentIndex].tournamentID &&
                        matches[i].roundNumber > maxRound)
                {
                    maxRound = matches[i].roundNumber;
                }
            }

            for (round = 1; round <= maxRound; round++)
            {
                printf("\nMATCHDAY %d\n", round);

                for (i = 0; i < matchCount; i++)
                {
                    if (matches[i].tournamentID ==
                            tournaments[tournamentIndex].tournamentID &&
                            matches[i].roundNumber == round)
                    {
                        printf("Match ID: %d | ", matches[i].matchID);
                        for (j = 0; j < teamCount; j++)
                        {
                            if (teams[j].teamID == matches[i].team1ID)
                                printf("%s vs ", teams[j].teamName);
                        }

                        for (j = 0; j < teamCount; j++)
                        {
                            if (teams[j].teamID == matches[i].team2ID)
                                printf("%s", teams[j].teamName);
                        }

                        if (matches[i].completed == 1)
                        {
                            printf(" | Score: %d - %d",
                                   matches[i].team1Score,
                                   matches[i].team2Score);
                        }
                        else
                        {
                            printf(" | Upcoming");
                        }

                        printf("\n");
                    }
                }
            }
        }
        else
        {
            // Display Knockout matches
            for (i = 0; i < matchCount; i++)
            {
                if (matches[i].tournamentID ==
                        tournaments[tournamentIndex].tournamentID)
                {
                    printf("\nMatch ID: %d\n", matches[i].matchID);

                    for (j = 0; j < teamCount; j++)
                    {
                        if (teams[j].teamID == matches[i].team1ID)
                            printf("Team 1: %s\n", teams[j].teamName);

                        if (teams[j].teamID == matches[i].team2ID)
                            printf("Team 2: %s\n", teams[j].teamName);
                    }

                    if (matches[i].team2ID == 0)
                    {
                        printf("Team 2: BYE\n");
                    }

                    if (matches[i].completed == 1)
                    {
                        printf("Score: %d - %d\n",
                               matches[i].team1Score,
                               matches[i].team2Score);

                        printf("Status: Completed\n");
                    }
                    else
                    {
                        printf("Status: Upcoming\n");
                    }
                }
            }
        }

        printf("\n----------------------------------------\n");
    }
}


void calculatePoints()
{
    int tournamentID;
    int tournamentIndex = -1;
    int i, j;

    if(guestView == 0)
    {
        printf("==================== CALCULATE POINTS ====================\n");
    }

    if (tournamentCount == 0)
    {
        printf("No tournaments available!\n");
        return;
    }

    printf("Enter Tournament ID: ");
    scanf("%d", &tournamentID);

    // Find tournament
    for (i = 0; i < tournamentCount; i++)
    {
        if (tournaments[i].tournamentID == tournamentID)
        {
            tournamentIndex = i;
            break;
        }
    }

    if (tournamentIndex == -1)
    {
        printf("Tournament not found!\n");
        return;
    }

    if (strcmp(tournaments[tournamentIndex].tournamentFormat,
               "Round Robin") != 0)
    {
        printf("Points calculation is available for Round Robin tournaments only.\n");
        return;
    }

    // Initialize standings for participating teams
    standingCount = 0;

    for (i = 0; i < tournaments[tournamentIndex].participatingTeamCount; i++)
    {
        standings[i].teamID =
            tournaments[tournamentIndex].participatingTeamIDs[i];

        standings[i].played = 0;
        standings[i].won = 0;
        standings[i].drawn = 0;
        standings[i].lost = 0;
        standings[i].goalsFor = 0;
        standings[i].goalsAgainst = 0;
        standings[i].goalDifference = 0;
        standings[i].points = 0;

        standingCount++;
    }

    // Calculate points from completed matches
    for (i = 0; i < matchCount; i++)
    {
        if (matches[i].tournamentID == tournamentID &&
                matches[i].completed == 1 &&
                matches[i].team2ID != 0)
        {
            int team1Index = -1;
            int team2Index = -1;

            for (j = 0; j < standingCount; j++)
            {
                if (standings[j].teamID == matches[i].team1ID)
                    team1Index = j;

                if (standings[j].teamID == matches[i].team2ID)
                    team2Index = j;
            }

            if (team1Index == -1 || team2Index == -1)
                continue;

            standings[team1Index].played++;
            standings[team2Index].played++;

            standings[team1Index].goalsFor += matches[i].team1Score;
            standings[team1Index].goalsAgainst += matches[i].team2Score;

            standings[team2Index].goalsFor += matches[i].team2Score;
            standings[team2Index].goalsAgainst += matches[i].team1Score;

            if (matches[i].team1Score > matches[i].team2Score)
            {
                standings[team1Index].won++;
                standings[team1Index].points += 3;
                standings[team2Index].lost++;
            }
            else if (matches[i].team2Score > matches[i].team1Score)
            {
                standings[team2Index].won++;
                standings[team2Index].points += 3;
                standings[team1Index].lost++;
            }
            else
            {
                standings[team1Index].drawn++;
                standings[team2Index].drawn++;

                standings[team1Index].points++;
                standings[team2Index].points++;
            }
        }
    }

    // Calculate goal difference
    for (i = 0; i < standingCount; i++)
    {
        standings[i].goalDifference =
            standings[i].goalsFor - standings[i].goalsAgainst;
    }

    standingsTournamentID = tournamentID;
    printf("\nPoints calculated successfully!\n");
}


void sortTeams()
{
    int i, j;
    Standing temp;

    if(guestView == 0)
    {
        printf("==================== SORT TEAMS ====================\n");
    }

    if (standingCount == 0)
    {
        printf("Please calculate points first!\n");
        return;
    }

    for (i = 0; i < standingCount - 1; i++)
    {
        for (j = 0; j < standingCount - i - 1; j++)
        {
            if (standings[j].points < standings[j + 1].points ||
                    (standings[j].points == standings[j + 1].points &&
                     standings[j].goalDifference < standings[j + 1].goalDifference) ||
                    (standings[j].points == standings[j + 1].points &&
                     standings[j].goalDifference == standings[j + 1].goalDifference &&
                     standings[j].goalsFor < standings[j + 1].goalsFor))
            {
                temp = standings[j];
                standings[j] = standings[j + 1];
                standings[j + 1] = temp;
            }
        }
    }

    printf("Teams sorted successfully!\n");
}


void displayTable()
{
    int i, j;
    int teamFound;
    int tournamentID;
    int tournamentFound = 0;

    printf("==================== LEAGUE TABLE ====================\n");

    if (standingsTournamentID != -1)
    {
        tournamentID = standingsTournamentID;
    }
    else
    {
        printf("Enter Tournament ID: ");
        scanf("%d", &tournamentID);
    }

    for (i = 0; i < tournamentCount; i++)
    {
        if (tournaments[i].tournamentID == tournamentID)
        {
            tournamentFound = 1;
            break;
        }
    }

    if (tournamentFound == 0)
    {
        printf("Tournament not found!\n");
        return;
    }

    if (standingCount == 0 || standingsTournamentID != tournamentID)
    {
        printf("Standings not calculated for this tournament!\n");
        printf("Please calculate points first.\n");
        return;
    }

    printf("\nStandings for: %s\n", tournaments[i].tournamentName);

    printf("\n");
    printf("%-5s %-20s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s\n",
           "POS", "TEAM", "P", "W", "D", "L",
           "GF", "GA", "GD", "PTS");

    printf("--------------------------------------------------------------------------------\n");

    for (i = 0; i < standingCount; i++)
    {
        teamFound = 0;

        for (j = 0; j < teamCount; j++)
        {
            if (teams[j].teamID == standings[i].teamID)
            {
                printf("%-5d %-20s %-5d %-5d %-5d %-5d %-5d %-5d %-5d %-5d\n",
                       i + 1,
                       teams[j].teamName,
                       standings[i].played,
                       standings[i].won,
                       standings[i].drawn,
                       standings[i].lost,
                       standings[i].goalsFor,
                       standings[i].goalsAgainst,
                       standings[i].goalDifference,
                       standings[i].points);

                teamFound = 1;
                break;
            }
        }

        if (teamFound == 0)
        {
            printf("Team information not found!\n");
        }
    }

    printf("--------------------------------------------------------------------------------\n");
}


void incomeManagement()
{
    int tournamentID;
    int tournamentFound;
    int choice;
    int i;

    do
    {
        printf("\n==================== INCOME MANAGEMENT ====================\n");
        printf("1. Registration Fees\n");
        printf("2. Sponsorship\n");
        printf("3. Donations\n");
        printf("4. Other Income\n");
        printf("5. Back to Financial Management\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
        case 1:
        case 2:
        case 3:
        case 4:

            if (incomeCount >= 200)
            {
                printf("Income record limit reached!\n");
                break;
            }

            printf("Enter Tournament ID: ");
            scanf("%d", &tournamentID);

            tournamentFound = 0;

            for (i = 0; i < tournamentCount; i++)
            {
                if (tournaments[i].tournamentID == tournamentID)
                {
                    tournamentFound = 1;
                    break;
                }
            }

            if (tournamentFound == 0)
            {
                printf("Tournament not found!\n");
                break;
            }

            switch(choice)
            {
            case 1:
                strcpy(incomes[incomeCount].incomeType, "Registration Fees");
                break;
            case 2:
                strcpy(incomes[incomeCount].incomeType, "Sponsorship");
                break;
            case 3:
                strcpy(incomes[incomeCount].incomeType, "Donations");
                break;
            case 4:
                strcpy(incomes[incomeCount].incomeType, "Other Income");
                break;
            }

            printf("Enter Amount (Tk.): ");
            scanf("%f", &incomes[incomeCount].amount);

            if (incomes[incomeCount].amount <= 0)
            {
                printf("Invalid amount!\n");
                break;
            }

            incomes[incomeCount].tournamentID = tournamentID;
            incomeCount++;

            printf("\nIncome recorded successfully!\n");
            saveData();
            break;

        case 5:
            printf("\nReturning to Financial Management...\n");
            break;

        default:
            printf("\nInvalid choice! Please try again.\n");
        }

    }
    while(choice != 5);
}


void expenseManagement()
{
    int tournamentID;
    int tournamentFound;
    int choice;
    int i;

    do
    {
        printf("\n==================== EXPENSE MANAGEMENT ====================\n");
        printf("1. Ground Rent\n");
        printf("2. Referee Fees\n");
        printf("3. Jerseys & Equipment\n");
        printf("4. Trophies & Medals\n");
        printf("5. Refreshments\n");
        printf("6. Other Expenses\n");
        printf("7. Back to Financial Management\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:

            if (expenseCount >= 200)
            {
                printf("Expense record limit reached!\n");
                break;
            }

            printf("Enter Tournament ID: ");
            scanf("%d", &tournamentID);

            tournamentFound = 0;

            for (i = 0; i < tournamentCount; i++)
            {
                if (tournaments[i].tournamentID == tournamentID)
                {
                    tournamentFound = 1;
                    break;
                }
            }

            if (tournamentFound == 0)
            {
                printf("Tournament not found!\n");
                break;
            }

            switch(choice)
            {
            case 1:
                strcpy(expenses[expenseCount].expenseType, "Ground Rent");
                break;
            case 2:
                strcpy(expenses[expenseCount].expenseType, "Referee Fees");
                break;
            case 3:
                strcpy(expenses[expenseCount].expenseType, "Jerseys & Equipment");
                break;
            case 4:
                strcpy(expenses[expenseCount].expenseType, "Trophies & Medals");
                break;
            case 5:
                strcpy(expenses[expenseCount].expenseType, "Refreshments");
                break;
            case 6:
                strcpy(expenses[expenseCount].expenseType, "Other Expenses");
                break;
            }

            printf("Enter Amount (Tk.): ");
            scanf("%f", &expenses[expenseCount].amount);

            if (expenses[expenseCount].amount <= 0)
            {
                printf("Invalid amount!\n");
                break;
            }

            expenses[expenseCount].tournamentID = tournamentID;
            expenseCount++;

            printf("\nExpense recorded successfully!\n");
            saveData();
            break;

        case 7:
            printf("\nReturning to Financial Management...\n");
            break;

        default:
            printf("\nInvalid choice! Please try again.\n");
        }

    }
    while(choice != 7);
}


void generateFinancialReport()
{
    int tournamentID;
    int tournamentIndex = -1;
    int i;
    int incomeNumber = 0;
    int expenseNumber = 0;

    float totalIncome = 0;
    float totalExpenses = 0;
    float balance;


    printf("\n==================== FINAL FINANCIAL REPORT ====================\n");

    printf("Enter Tournament ID: ");
    scanf("%d", &tournamentID);

    // Find Tournament
    for (i = 0; i < tournamentCount; i++)
    {
        if (tournaments[i].tournamentID == tournamentID)
        {
            tournamentIndex = i;
            break;
        }
    }

    if (tournamentIndex == -1)
    {
        printf("\nTournament not found!\n");
        return;
    }

    int hasFinancialRecord = 0;

for (i = 0; i < incomeCount; i++)
{
    if (incomes[i].tournamentID == tournamentID)
    {
        hasFinancialRecord = 1;
        break;
    }
}

for (i = 0; i < expenseCount; i++)
{
    if (expenses[i].tournamentID == tournamentID)
    {
        hasFinancialRecord = 1;
        break;
    }
}

if (hasFinancialRecord == 0)
{
    printf("\nNo financial record found for this tournament.\n");
    return;
}

    printf("\nTournament: %s\n", tournaments[tournamentIndex].tournamentName);
    printf("Year: %d\n", tournaments[tournamentIndex].year);

    // Display Income
    printf("\n==================== INCOME ====================\n");

    for (i = 0; i < incomeCount; i++)
    {
        if (incomes[i].tournamentID == tournamentID)
        {
            incomeNumber++;

            printf("%d. %-25s Tk. %.2f\n",
                   incomeNumber,
                   incomes[i].incomeType,
                   incomes[i].amount);

            totalIncome += incomes[i].amount;
        }
    }

    if (incomeNumber == 0)
    {
        printf("No income records found.\n");
    }

    printf("\nTotal Income: Tk. %.2f\n", totalIncome);

    // Display Expenses
    printf("\n==================== EXPENSES ====================\n");

    for (i = 0; i < expenseCount; i++)
    {
        if (expenses[i].tournamentID == tournamentID)
        {
            expenseNumber++;

            printf("%d. %-25s Tk. %.2f\n",
                   expenseNumber,
                   expenses[i].expenseType,
                   expenses[i].amount);

            totalExpenses += expenses[i].amount;
        }
    }

    if (expenseNumber == 0)
    {
        printf("No expense records found.\n");
    }

    printf("\nTotal Expenses: Tk. %.2f\n", totalExpenses);

    // Calculate Final Balance
    balance = totalIncome - totalExpenses;

    printf("\nTotal Income:    Tk. %.2f\n", totalIncome);
    printf("Total Expenses:  Tk. %.2f\n", totalExpenses);
    printf("Final Balance:   Tk. %.2f\n", balance);

    if (balance > 0)
    {
        printf("Financial Status: SURPLUS\n");
    }
    else if (balance < 0)
    {
        printf("Financial Status: DEFICIT\n");
    }
    else
    {
        printf("Financial Status: BREAK-EVEN\n");
    }

    printf("\n==================== END OF REPORT ====================\n");
}


void saveData()
{
    FILE *fp;
    int i, j;

    // SAVE TEAMS
    fp = fopen("teams.txt", "w");

    if (fp == NULL)
    {
        printf("Error opening teams file!\n");
        return;
    }

    fprintf(fp, "%d\n", teamCount);

    for (i = 0; i < teamCount; i++)
    {
        fprintf(fp, "%d\n", teams[i].teamID);
        fprintf(fp, "%s\n", teams[i].teamName);
    }

    fclose(fp);


    // SAVE TOURNAMENTS
    fp = fopen("tournaments.txt", "w");

    if (fp == NULL)
    {
        printf("Error opening tournaments file!\n");
        return;
    }

    fprintf(fp, "%d\n", tournamentCount);

    for (i = 0; i < tournamentCount; i++)
    {
        fprintf(fp, "%d\n", tournaments[i].tournamentID);
        fprintf(fp, "%s\n", tournaments[i].tournamentName);
        fprintf(fp, "%d\n", tournaments[i].year);
        fprintf(fp, "%s\n", tournaments[i].tournamentFormat);
        fprintf(fp, "%d\n", tournaments[i].participatingTeamCount);

        for (j = 0; j < tournaments[i].participatingTeamCount; j++)
        {
            fprintf(fp, "%d\n",
                    tournaments[i].participatingTeamIDs[j]);
        }
    }

    fclose(fp);


    // SAVE MATCHES
    fp = fopen("matches.txt", "w");

    if (fp == NULL)
    {
        printf("Error opening matches file!\n");
        return;
    }

    fprintf(fp, "%d\n", matchCount);

    for (i = 0; i < matchCount; i++)
    {
        fprintf(fp, "%d %d %d %d %d %d %d %d %d\n",
                matches[i].matchID,
                matches[i].tournamentID,
                matches[i].team1ID,
                matches[i].team2ID,
                matches[i].team1Score,
                matches[i].team2Score,
                matches[i].completed,
                matches[i].roundNumber,
                matches[i].winnerID);
    }

    fclose(fp);


    // SAVE INCOME
    fp = fopen("income.txt", "w");

    if (fp == NULL)
    {
        printf("Error opening income file!\n");
        return;
    }

    fprintf(fp, "%d\n", incomeCount);

    for (i = 0; i < incomeCount; i++)
    {
        fprintf(fp, "%d\n", incomes[i].tournamentID);
        fprintf(fp, "%s\n", incomes[i].incomeType);
        fprintf(fp, "%.2f\n", incomes[i].amount);
    }

    fclose(fp);


    // SAVE EXPENSES
    fp = fopen("expenses.txt", "w");

    if (fp == NULL)
    {
        printf("Error opening expenses file!\n");
        return;
    }

    fprintf(fp, "%d\n", expenseCount);

    for (i = 0; i < expenseCount; i++)
    {
        fprintf(fp, "%d\n", expenses[i].tournamentID);
        fprintf(fp, "%s\n", expenses[i].expenseType);
        fprintf(fp, "%.2f\n", expenses[i].amount);
    }

    fclose(fp);


    // SAVE ADMIN INFORMATION
    fp = fopen("admin.txt", "w");

    if (fp == NULL)
    {
        printf("Error opening admin file!\n");
        return;
    }

    fprintf(fp, "%d\n", adminRegistered);
    fprintf(fp, "%s\n", adminUsername);
    fprintf(fp, "%s\n", adminPassword);

    fclose(fp);

    printf("\nAll data saved successfully!\n");
}


void loadData()
{
    FILE *fp;
    int i, j;
    int filesloaded = 0;

    // LOAD TEAMS
    fp = fopen("teams.txt", "r");

    if (fp != NULL)
    {
        if (fscanf(fp, "%d", &teamCount) == 1 &&
                teamCount >= 0 && teamCount <= 20)
        {
            fgetc(fp);

            for (i = 0; i < teamCount; i++)
            {
                fscanf(fp, "%d", &teams[i].teamID);
                fgetc(fp);

                fgets(teams[i].teamName, 100, fp);
                teams[i].teamName[strcspn(teams[i].teamName, "\r\n")] = '\0';
            }
        }
        else
        {
            teamCount = 0;
        }

        fclose(fp);
    }


    // LOAD TOURNAMENTS
    fp = fopen("tournaments.txt", "r");

    if (fp != NULL)
    {
        if (fscanf(fp, "%d", &tournamentCount) == 1 &&
                tournamentCount >= 0 && tournamentCount <= 20)
        {
            fgetc(fp);

            for (i = 0; i < tournamentCount; i++)
            {
                fscanf(fp, "%d", &tournaments[i].tournamentID);
                fgetc(fp);

                fgets(tournaments[i].tournamentName, 100, fp);
                tournaments[i].tournamentName[strcspn(tournaments[i].tournamentName, "\r\n")] = '\0';

                fscanf(fp, "%d", &tournaments[i].year);
                fgetc(fp);

                fgets(tournaments[i].tournamentFormat, 20, fp);
                tournaments[i].tournamentFormat[strcspn(tournaments[i].tournamentFormat, "\r\n")] = '\0';

                fscanf(fp, "%d", &tournaments[i].participatingTeamCount);
                fgetc(fp);

                if (tournaments[i].participatingTeamCount < 0 ||
                        tournaments[i].participatingTeamCount > 20)
                {
                    tournaments[i].participatingTeamCount = 0;
                    break;
                }

                for (j = 0; j < tournaments[i].participatingTeamCount; j++)
                {
                    fscanf(fp, "%d", &tournaments[i].participatingTeamIDs[j]);
                    fgetc(fp);
                }
            }
        }
        else
        {
            tournamentCount = 0;
        }

        fclose(fp);
    }


    // LOAD MATCHES
    fp = fopen("matches.txt", "r");

    if (fp != NULL)
    {
        if (fscanf(fp, "%d", &matchCount) == 1 &&
                matchCount >= 0 && matchCount <= 4000)
        {
            fgetc(fp);

            for (i = 0; i < matchCount; i++)
            {
                fscanf(fp, "%d %d %d %d %d %d %d %d %d",
                       &matches[i].matchID,
                       &matches[i].tournamentID,
                       &matches[i].team1ID,
                       &matches[i].team2ID,
                       &matches[i].team1Score,
                       &matches[i].team2Score,
                       &matches[i].completed,
                       &matches[i].roundNumber,
                       &matches[i].winnerID);
            }
        }
        else
        {
            matchCount = 0;
        }

        fclose(fp);
    }


    // LOAD INCOME
    fp = fopen("income.txt", "r");

    if (fp != NULL)
    {
        if (fscanf(fp, "%d", &incomeCount) == 1 &&
                incomeCount >= 0 && incomeCount <= 200)
        {
            fgetc(fp);

            for (i = 0; i < incomeCount; i++)
            {
                fscanf(fp, "%d", &incomes[i].tournamentID);
                fgetc(fp);

                fgets(incomes[i].incomeType, 50, fp);
                incomes[i].incomeType[strcspn(incomes[i].incomeType, "\r\n")] = '\0';

                fscanf(fp, "%f", &incomes[i].amount);
            }
        }
        else
        {
            incomeCount = 0;
        }

        fclose(fp);
    }


    // LOAD EXPENSES
    fp = fopen("expenses.txt", "r");

    if (fp != NULL)
    {
        if (fscanf(fp, "%d", &expenseCount) == 1 &&
                expenseCount >= 0 && expenseCount <= 200)
        {
            fgetc(fp);

            for (i = 0; i < expenseCount; i++)
            {
                fscanf(fp, "%d", &expenses[i].tournamentID);
                fgetc(fp);

                fgets(expenses[i].expenseType, 50, fp);
                expenses[i].expenseType[strcspn(expenses[i].expenseType, "\r\n")] = '\0';

                fscanf(fp, "%f", &expenses[i].amount);
            }
        }
        else
        {
            expenseCount = 0;
        }

        fclose(fp);
    }


    // LOAD ADMIN INFORMATION
    fp = fopen("admin.txt", "r");

    if (fp != NULL)
    {
        fscanf(fp, "%d", &adminRegistered);
        fgetc(fp);

        fgets(adminUsername, 30, fp);
        adminUsername[strcspn(adminUsername, "\r\n")] = '\0';

        fgets(adminPassword, 30, fp);
        adminPassword[strcspn(adminPassword, "\r\n")] = '\0';

        fclose(fp);
    }

    // RESET STANDINGS
    standingCount = 0;
    standingsTournamentID = -1;

    if (teamCount == 0 && tournamentCount == 0 &&
            matchCount == 0 && incomeCount == 0 &&
            expenseCount == 0 && adminRegistered == 0)
    {
        printf("\nNo saved data found. Starting a new system.\n");
    }
    else
    {
        printf("\nData loaded successfully!\n");
    }
}


void teamManagement()
{
    int choice;

    do
    {
        printf("\n============================== TEAM MANAGEMENT ==============================\n");
        printf("1. Register Team\n");
        printf("2. View All Teams\n");
        printf("3. Search Team\n");
        printf("4. Edit Team\n");
        printf("5. Remove Team\n");
        printf("6. Back to the Main Menu\n");

        printf("Enter your choice: \n");
        scanf("%d",&choice);

        switch(choice)
        {
        case 1:
            registerTeam();
            break;
        case 2:
            viewTeams();
            break;
        case 3:
            searchTeam();
            break;
        case 4:
            editTeam();
            break;
        case 5:
            removeTeam();
            break;
        case 6:
            printf("Returning to main menu....\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
    while(choice!=6);
}


void tournamentManagement()
{
    int choice;

    do
    {
        printf("\n============================== TOURNAMENT MANAGEMENT ==============================\n");
        printf("1. Create Tournament\n");
        printf("2. View Tournament Details\n");
        printf("3. Edit Tournament Details\n");
        printf("4. Delete Tournament\n");
        printf("5. Back to the Main Menu\n");

        printf("Enter your choice: \n");
        scanf("%d",&choice);

        switch(choice)
        {
        case 1:
            createTournament();
            break;
        case 2:
            viewTournaments();
            break;
        case 3:
            editTournament();
            break;
        case 4:
            deleteTournament();
            break;
        case 5:
            printf("Returning to main menu....\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
    while(choice!=5);
}


void matchManagement()
{
    int choice;

    do
    {
        printf("\n============================== MATCH MANAGEMENT ==============================\n");
        printf("1. Generate Fixtures\n");
        printf("2. Record Results\n");
        printf("3. View Matches\n");
        printf("4. Back to the Main Menu\n");

        printf("Enter your choice: \n");
        scanf("%d",&choice);

        switch(choice)
        {
        case 1:
            generateFixtures();
            break;
        case 2:
            recordMatchResults();
            break;
        case 3:
            viewMatches();
            break;
        case 4:
            printf("Returning to main menu....\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
    while(choice!=4);
}


void rankingAndStandings()
{
    int choice;

    do
    {
        printf("\n============================== RANKING & STANDINGS ==============================\n");
        printf("1. Calculate Points\n");
        printf("2. Sort Teams\n");
        printf("3. Display Table\n");
        printf("4. Back to the Main Menu\n");

        printf("Enter your choice: \n");
        scanf("%d",&choice);

        switch(choice)
        {
        case 1:
            calculatePoints();
            break;
        case 2:
            sortTeams();
            break;
        case 3:
            displayTable();
            break;
        case 4:
            printf("Returning to main menu....\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
    while(choice!=4);
}


void financialManagement()
{
    int choice;

    do
    {
        printf("\n==================== FINANCIAL MANAGEMENT ====================\n");
        printf("1. Income Management\n");
        printf("2. Expense Management\n");
        printf("3. Generate Financial Report\n");
        printf("4. Back to Admin Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
        case 1:
            incomeManagement();
            break;

        case 2:
            expenseManagement();
            break;

        case 3:
            generateFinancialReport();
            break;

        case 4:
            printf("\nReturning to Admin Menu...\n");
            break;

        default:
            printf("Invalid choice! Please try again.\n");
        }

    }
    while(choice != 4);
}


void fileManagement()
{
    int choice;

    do
    {
        printf("\n============================== FILE MANAGEMENT ==============================\n");
        printf("1. Save Data\n");
        printf("2. Load Data\n");
        printf("3. Back to the Main Menu\n");

        printf("Enter your choice: \n");
        scanf("%d",&choice);

        switch(choice)
        {
        case 1:
            saveData();
            break;
        case 2:
            loadData();
            break;
        case 3:
            printf("Returning to main menu....\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
    while(choice!=3);
}


void adminRegistration()
{
    char confirmPassword[30];

    printf("\n==================== ADMIN REGISTRATION ====================\n");

    printf("Enter Admin Username: ");
    scanf("%29s", adminUsername);

    printf("Enter Admin Password: ");
    scanf("%29s", adminPassword);

    printf("Confirm Password: ");
    scanf("%29s", confirmPassword);

    if (strcmp(adminPassword, confirmPassword) == 0)
    {
        adminRegistered = 1;
        printf("\nAdmin Registration Successful!\n");
        saveData();
    }
    else
    {
        printf("\nPasswords do not match! Registration failed.\n");
        adminUsername[0] = '\0';
        adminPassword[0] = '\0';
    }
}


int adminLogin()
{
    char username[30];
    char password[30];

    printf("\n==================== ADMIN LOGIN ====================\n");

    if (adminRegistered == 0)
    {
        printf("No admin account found! Please register first.\n");
        return 0;
    }

    printf("Enter Admin Username: ");
    scanf("%29s", username);

    printf("Enter Admin Password: ");
    scanf("%29s", password);

    if (strcmp(username, adminUsername) == 0 &&
            strcmp(password, adminPassword) == 0)
    {
        printf("\nLogin successful! Welcome, Admin.\n");
        return 1;
    }
    else
    {
        printf("\nIncorrect username or password! Access denied.\n");
        return 0;
    }
}


void adminMenu()
{
    int choice;

    do
    {
        printf("\n==================== ADMIN MENU ====================\n");
        printf("1. Team Management\n");
        printf("2. Tournament Management\n");
        printf("3. Match Management\n");
        printf("4. Ranking and Standings\n");
        printf("5. Financial Management\n");
        printf("6. File Management\n");
        printf("7. Back to Main Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
        case 1:
            teamManagement();
            break;

        case 2:
            tournamentManagement();
            break;

        case 3:
            matchManagement();
            break;

        case 4:
            rankingAndStandings();
            break;

        case 5:
            financialManagement();
            break;

        case 6:
            fileManagement();
            break;

        case 7:
            printf("\nReturning to Main Menu...\n");
            break;

        default:
            printf("Invalid choice! Please try again.\n");
        }

    }
    while(choice != 7);
}


void guestMenu()
{
    int choice;

    do
    {
        printf("\n==================== GUEST USER MENU ====================\n");
        printf("1. View Teams\n");
        printf("2. View Tournaments\n");
        printf("3. View Matches\n");
        printf("4. View Ranking and Standings\n");
        printf("5. View Financial Report\n");
        printf("6. Back to Main Menu\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
        case 1:
            viewTeams();
            break;

        case 2:
            viewTournaments();
            break;

        case 3:
            viewMatches();
            break;
        case 4:
            guestView = 1;
            calculatePoints();
            sortTeams();
            displayTable();
            guestView = 0;
            break;

        case 5:
            generateFinancialReport();
            break;

        case 6:
            printf("\nReturning to Main Menu...\n");
            break;

        default:
            printf("Invalid choice! Please try again.\n");
        }

    }
    while(choice != 6);
}


int main()
{
    loadData();

    int choice;

    do
    {
        printf("\n==================== FOOTBALL TOURNAMENT MANAGEMENT SYSTEM ====================\n");
        printf("1. Admin Registration\n");
        printf("2. Admin Login\n");
        printf("3. Guest User\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
        case 1:
            if (adminRegistered == 0)
            {
                adminRegistration();
            }
            else
            {
                printf("\nAdmin already registered!\n");
            }
            break;

        case 2:
            if (adminLogin() == 1)
            {
                adminMenu();
            }
            break;

        case 3:
            guestMenu();
            break;

        case 4:
            printf("\nThank you for using FTMS!\n");
            break;

        default:
            printf("\nInvalid choice! Please try again.\n");
        }

    }
    while(choice != 4);

    return 0;
}
