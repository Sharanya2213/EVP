#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
#include <ctype.h>
#include <time.h>

typedef struct candidate
{
    int id;
    char name[20];
    char party[20];
    int votes;
    char manifesto[100];
    char gender[10];
    char contact[20];
    int reg_no;

    struct candidate *next;

} *Candidate;

typedef struct voter
{
    int id;
    long aadharid;
    long panid;
    char name[20];
    char dob[20];
    char state[20];
    int hasVoted;

    struct voter *next;

} *Voter;

typedef struct voting
{
    int total_voters;
    int total_voted;
    int total_candidates;

    int lockdown;
    int started;

    Voter head_v;
    Voter tail_v;
    Candidate head_c;
    Candidate tail_c;

} *Voting;

typedef struct CandidateIds
{
    int id;
    int reg_no;
} CandidateIds;

void initializeVotingSystem(void);
Voting getVotingSystem(void);

void setLockDown(int);
int isLockedDown(void);
int hasVotingStarted(void);
void startVoting(void);
void registerCandidate(void);
CandidateIds insertCandidate(char name[], char party[], char manifesto[], char contact[], char gender[]);
void registerVoter();
int insertVoter(char name[], char dob[], char state[], long aadharid, long panid);
void finalizeVoting();

void castVote();
void mainmenu();
void votermenu();
void candidatemenu();
void adminmenu();

void viewCandidateProfiles();
void viewCandidateProfileById();

void loadVoterList();
void loadCandidateList();

Voting global;

int main()
{
    initializeVotingSystem();
    mainmenu();
    return 0;
}

void initializeVotingSystem()
{
    global = getVotingSystem();
    loadVoterList();
    loadCandidateList();
}

void loadCandidateList()
{
    char names[4][20] = {"Sanjana", "Sharanya", "Yash", "Shrinidhi"};
    char parties[4][20] = {"No Drama Party", "We Promise Party", "Chai Party", "No Tax Party"};
    char manifestos[4][100] = {
        "Better education for all",
        "Healthcare reforms",
        "Economic growth",
        "Technological advancements"};
    char contacts[4][20] = {"1234567890", "0987654321", "1122334455", "5566778899"};
    char genders[4][10] = {"Female", "Female", "Male", "Male"};

    for (int i = 0; i < 4; ++i)
    {
        insertCandidate(names[i], parties[i], manifestos[i], contacts[i], genders[i]);
    }
}

void loadVoterList()
{
    char names[5][20] = {"Aarav Sharma", "Isha Verma", "Rohan Gupta", "Priya Nair", "Karan Mehta"};
    char dobs[5][20] = {"1990-01-01", "1985-05-15", "2000-08-20", "1995-12-12", "1988-07-07"};
    char states[5][20] = {"Karnataka", "Haryana", "Kerala", "Goa", "Assam"};
    long aadharIds[5] = {12345678, 23456789, 34567890, 45678901, 56789012};
    long panIds[5] = {1234567, 2345678, 3456789, 4567890, 5678901};

    for (int i = 0; i < 5; ++i)
    {
        insertVoter(names[i], dobs[i], states[i], aadharIds[i], panIds[i]);
    }
}

void mainmenu()
{
    system("cls");
    int choice;

    while (1)
    {
        system("cls");
        fflush(stdin);
        printf("\n========================================\n");
        printf("******* Welcome to Voting Portal *******\n");
        printf("========================================\n");
        printf("Select your mode of operation:\n");
        printf("1 - Voter Mode\n");
        printf("2 - Candidate Mode\n");
        printf("3 - Admin Mode\n");
        printf("4 - Exit\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            votermenu();
            break;
        case 2:
            candidatemenu();
            break;
        case 3:
            adminmenu();
            break;
        case 4:
            printf("\nThank you for using the Voting Portal. Goodbye!\n");
            exit(0);
        default:
            printf("\nInvalid choice! Please try again.\n");
            getch();
        }
    }
}

void votermenu()
{
    system("cls");
    int choice;

    while (1)
    {
        system("cls");
        fflush(stdin);
        printf("\n========================================\n");
        printf("********* Welcome to Voter Mode ********\n");
        printf("========================================\n");
        printf("1 - Register\n");
        printf("2 - Cast Vote\n");
        printf("3 - View Candidates\n");
        printf("4 - Exit to Main Menu\n");
        printf("========================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            registerVoter();
            break;
        case 2:
            castVote();
            break;
        case 3:
            viewCandidateProfiles();
            break;
        case 4:
            printf("\nReturning to Main Menu...\n");
            getch();
            return;
        default:
            printf("\nInvalid choice! Please try again.\n");
            getch();
        }
    }
}

void candidatemenu()
{
    system("cls");
    int choice;

    while (1)
    {
        system("cls");
        fflush(stdin);
        printf("\n============================================\n");
        printf("******* Welcome to Candidate Mode **********\n");
        printf("============================================\n");
        printf("1 - Register\n");
        printf("2 - View / Edit Profile\n");
        printf("3 - Exit to Main Menu\n");
        printf("============================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            registerCandidate();
            break;
        case 2:
            viewCandidateProfileById();
            break;
        case 3:
            printf("\nReturning to Main Menu...\n");
            getch();
            return;
        default:
            printf("\nInvalid choice! Please try again.\n");
            getch();
        }
    }
}

void adminmenu()
{
    system("cls");
    char password[20];
    const char correct_password[] = "1234";
    int choice;

    printf("\n============================================\n");
    printf("************** Admin Login *****************\n");
    printf("============================================\n");
    printf("Enter the password: ");
    scanf("%s", password);

    if (strcmp(password, correct_password) != 0)
    {
        printf("\nIncorrect password! Access denied.\n");
        getch();
        return;
    }

    while (1)
    {
        system("cls");
        fflush(stdin);
        printf("\n============================================\n");
        printf("********** Welcome to Admin Mode ***********\n");
        printf("============================================\n");
        printf("1 - Lock/Unlock Voting\n");
        printf("2 - Start Voting\n");
        printf("3 - Finalize Voting\n");
        printf("4 - Exit to Main Menu\n");
        printf("============================================\n");
        printf("Enter your choice: ");

        fflush(stdin);
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            setLockDown(!global->lockdown);
            break;
        case 2:
            startVoting();
            break;
        case 3:
            finalizeVoting();
            break;
        case 4:
            printf("\nReturning to Main Menu...\n");
            getch();
            return;
        default:
            printf("\nInvalid choice! Please try again.\n");
            getch();
        }
    }
}

void castVote()
{
    if (isLockedDown() || !hasVotingStarted())
        return;

    int voter_id, candidate_id;
    Voter voter = global->head_v;
    Candidate candidate = global->head_c;

    system("cls");

    printf("Welcome to Voting!\nEnter your Voter ID: ");
    scanf("%d", &voter_id);

    while (voter && voter->id != voter_id)
        voter = voter->next;

    if (!voter || voter->hasVoted)
    {
        printf(!voter ? "Invalid Voter ID.\n" : "You have already cast your vote.\n");
        getch();
        return;
    }

    printf("\nCandidates List:\n===========================================\n");
    while (candidate)
    {
        printf("ID: %d | Name: %s | Party: %s\n", candidate->id, candidate->name, candidate->party);
        candidate = candidate->next;
    }
    printf("===========================================\n");

    printf("\nEnter Candidate ID to vote for: ");
    scanf("%d", &candidate_id);
    candidate = global->head_c;

    while (candidate && candidate->id != candidate_id)
        candidate = candidate->next;

    if (candidate)
    {
        candidate->votes++;
        voter->hasVoted = 1;
        global->total_voted++;
        printf("Thank you! Your vote has been successfully cast.\n");
    }
    else
    {
        printf("Invalid Candidate ID.\n");
    }
    getch();
}

Voting getVotingSystem()
{
    Voting votingSystem = (Voting)malloc(sizeof(struct voting));
    votingSystem->total_voted = 0;
    votingSystem->total_voters = 0;
    votingSystem->total_candidates = 0;
    votingSystem->lockdown = 0;
    votingSystem->head_c = NULL;
    votingSystem->tail_c = NULL;
    votingSystem->head_v = NULL;
    votingSystem->tail_v = NULL;
    votingSystem->started = 0;
    return votingSystem;
}

int isValidContact(char *contact)
{
    for (int i = 0; contact[i] != '\0'; i++)
    {
        if (!isdigit(contact[i]))
            return 0;
    }
    return 1;
}

int isValidGender(char *gender)
{
    if (strcasecmp(gender, "Male") == 0 || strcasecmp(gender, "Female") == 0 || strcasecmp(gender, "Other") == 0)
        return 1;
    return 0;
}

void registerCandidate()
{
    char name[20], party[20], manifesto[100], contact[20], gender[10];
    ;
    system("cls");

    if (global->started)
    {
        printf("===========================================\n");
        printf("   The voting process has already started  \n");
        printf("   Cannot register now...                  \n");
        printf("===========================================\n");
        getch();
    }
    else
    {

        printf("===========================================\n");
        printf("**** Welcome to Canditate Registration ****\n");
        printf("===========================================\n");
        printf("Enter your Name:\n");
        scanf("%s", name);
        printf("Enter your Party:\n");
        scanf("%s", party);
        printf("Enter your Manifesto:\n");
        scanf(" %[^\n]%*c", manifesto);
        while (1)
        {
            printf("Enter your Contact Number:\n");
            scanf("%s", contact);
            if (isValidContact(contact))
                break;
            printf("Invalid contact number. Please enter only numeric digits.\n");
        }

        while (1)
        {
            printf("Enter your Gender (Male/Female/Other):\n");
            scanf("%s", gender);
            if (isValidGender(gender))
                break;
            printf("Invalid gender. Please enter Male, Female, or Other.\n");
        }
        printf("\n       Processing Registration...                 \n");
        CandidateIds ids = insertCandidate(name, party, manifesto, contact, gender);
        Sleep(1000);
        printf("\n===========================================\n");
        printf("********* Registered Successfully *********\n");
        printf("          Candidate ID: %d               \n", ids.id);
        printf("          Registration ID: %d            \n", ids.reg_no);
        printf("===========================================\n");
        printf("Remember your register Number to view your profile!!!");
        getch();
    }
}

CandidateIds insertCandidate(char name[], char party[], char manifesto[], char contact[], char gender[])
{
    srand(time(NULL));
    int randomId = rand();
    Candidate new = (Candidate)malloc(sizeof(struct candidate));
    static int id = 100;
    new->id = id++;
    new->next = NULL;
    new->reg_no = randomId;
    strcpy(new->name, name);
    strcpy(new->party, party);
    strcpy(new->manifesto, manifesto);
    strcpy(new->contact, contact);
    strcpy(new->gender, gender);
    new->votes = 0;

    if (global->head_c != NULL)
    {
        global->tail_c->next = new;
        global->tail_c = new;
    }
    else
    {
        global->tail_c = new;
        global->head_c = new;
    }
    CandidateIds ids;
    ids.id = new->id;
    ids.reg_no = new->reg_no;
    return ids;
}

void viewCandidateProfiles()
{
    system("cls");

    if (global->head_c == NULL)
    {
        printf("No candidates available.\n");
        getch();
        return;
    }

    printf("Candidate Profiles:\n");
    printf("--------------------------------------------------\n");

    Candidate temp = global->head_c;
    while (temp != NULL)
    {
        printf("Candidate ID: %d\n", temp->id);
        printf("Name        : %s\n", temp->name);
        printf("Party       : %s\n", temp->party);
        printf("Manifesto   : %s\n", temp->manifesto);
        printf("Gender      : %s\n", temp->gender);
        printf("Contact     : %s\n", temp->contact);
        printf("--------------------------------------------------\n");

        temp = temp->next;
    }

    printf("Press any key to return to the menu...\n");
    getch();
}

void editCandidateProfile(Candidate temp)
{
    if (global->started)
    {
        printf("===========================================\n");
        printf("             Voting has started!           \n");
        printf("             Cannot edit...                \n");
        printf("===========================================\n");

        return;
    }

    int field;
    printf("==================================================\n");
    printf("****** Which field would you like to edit? ******\n");
    printf("==================================================\n");
    printf("1 - Name\n");
    printf("2 - Party\n");
    printf("3 - Manifesto\n");
    printf("4 - Gender\n");
    printf("5 - Contact\n");
    printf("6 - Return to Menu\n");
    printf("Enter your choice: ");
    scanf("%d", &field);

    switch (field)
    {
    case 1:
        printf("Enter new Name: ");
        scanf("%s", temp->name);
        printf("Name updated successfully!\n");
        break;
    case 2:
        printf("Enter new Party: ");
        scanf("%s", temp->party);
        printf("Party updated successfully!\n");
        break;
    case 3:
        printf("Enter new Manifesto: ");
        scanf(" %[^\n]%*c", temp->manifesto);
        printf("Manifesto updated successfully!\n");
        break;
    case 4:
        while (1)
        {
            printf("Enter new Gender (Male/Female/Other): ");
            scanf("%s", temp->gender);
            if (isValidGender(temp->gender))
            {
                printf("Gender updated successfully!\n");
                break;
            }
            printf("Invalid gender. Please enter Male, Female, or Other.\n");
        }
        break;
    case 5:
        while (1)
        {
            printf("Enter new Contact Number: ");
            scanf("%s", temp->contact);
            if (isValidContact(temp->contact))
            {
                printf("Contact updated successfully!\n");
                break;
            }
            printf("Invalid contact number. Please enter only numeric digits.\n");
        }
        break;
    case 6:
        printf("Returning to menu...\n");
        break;
    default:
        printf("Invalid choice. Returning to menu...\n");
        break;
    }
    Sleep(1000);
    printf("\n===========================================\n");
    printf("********* Edited Successfully *********\n");
    printf("===========================================\n");
}

void viewCandidateProfileById()
{
    system("cls");
    int registerNo;
    printf("Enter your Register No. to view or edit your profile:\n");
    scanf("%d", &registerNo);

    Candidate temp = global->head_c;
    int found = 0;

    while (temp != NULL)
    {
        if (temp->reg_no == registerNo)
        {
            found = 1;
            printf("Candidate Profile:\n");
            printf("--------------------------------------------------\n");
            printf("Candidate ID: %d\n", temp->id);
            printf("Register no : %d\n", temp->reg_no);
            printf("Name        : %s\n", temp->name);
            printf("Party       : %s\n", temp->party);
            printf("Manifesto   : %s\n", temp->manifesto);
            printf("Gender      : %s\n", temp->gender);
            printf("Contact     : %s\n", temp->contact);
            printf("Votes       : %d\n", temp->votes);
            printf("--------------------------------------------------\n");

            char edit[5];
            printf("Do you want to edit your profile? ( Yes or No): ");
            scanf("%s", edit);
            while (strcasecmp(edit, "yes") != 0 && strcasecmp(edit, "no") != 0)
            {
                printf("Enter a valid choice:\n ");
                scanf("%s", edit);
            }

            if (strcasecmp(edit, "yes") == 0)
            {
                editCandidateProfile(temp);
            }
            break;
        }
        temp = temp->next;
    }

    if (!found)
    {
        printf("No candidate found with ID %d\n", registerNo);
    }

    printf("Press any key to return to the menu...\n");
    getch();
}

void setLockDown(int value)
{
    global->lockdown = value;
    system("cls");
    printf("===========================================\n");
    if (value)
        printf("                Polling Locked             \n");
    else
        printf("               Polling Unlocked            \n");
    printf("===========================================\n");

    printf("Continue...\n");
    getch();
}

int isLockedDown()
{
    if (global->lockdown)
    {
        system("cls");
        printf("===========================================\n");
        printf("   Voting System is currently on Lockdown  \n");
        printf("      Please wait until further notice     \n");
        printf("===========================================\n");
        getch();
        return 1;
    }
    return 0;
}

int hasVotingStarted()
{
    if (!global->started)
    {
        system("cls");
        printf("===========================================\n");
        printf("*********** Voting hasn't begun ***********\n");
        printf("      Please wait until further notice     \n");
        printf("===========================================\n");
        getch();
        return 0;
    }
    return 1;
}

void startVoting()
{
    if (!global->started)
    {
        system("cls");
        global->started = 1;
        printf("===========================================\n");
        printf("************ Voting has begun! ************\n");
        printf("===========================================\n");

        getch();
    }
}

void registerVoter()
{
    char name[20], dob[20], state[20];
    long aadharid, panid;
    system("cls");

    if (global->started)
    {
        printf("===========================================\n");
        printf("   The voting process has already started  \n");
        printf("        Voter registration is closed       \n");
        printf("===========================================\n");

        getch();
    }
    else
    {
        printf("===========================================\n");
        printf("****** Welcome to Voter Registration ******\n");
        printf("===========================================\n");
        printf("Enter your Name:\n");
        scanf("%s", name);
        printf("Enter your Date of Birth (DD-MM-YYYY):\n");
        scanf("%s", dob);
        printf("Enter your State:\n");
        scanf("%s", state);
        printf("Enter your Aadhar ID:\n");
        scanf("%ld", &aadharid);
        printf("Enter your PAN ID:\n");
        scanf("%ld", &panid);

        int id = insertVoter(name, dob, state, aadharid, panid);

        Sleep(1000);
        printf("\n===========================================\n");
        printf("********* Registered Successfully *********\n");
        printf("            Your Voter ID: %d            \n", id);
        printf("===========================================\n");
        getch();
    }
}

int insertVoter(char name[], char dob[], char state[], long aadharid, long panid)
{
    static int id = 100;
    Voter newVoter = (Voter)malloc(sizeof(struct voter));

    newVoter->next = NULL;
    newVoter->id = id++;
    strcpy(newVoter->name, name);
    strcpy(newVoter->dob, dob);
    strcpy(newVoter->state, state);
    newVoter->aadharid = aadharid;
    newVoter->panid = panid;
    newVoter->hasVoted = 0;

    if (global->head_v != NULL)
    {
        global->tail_v->next = newVoter;
        global->tail_v = newVoter;
    }
    else
    {
        global->head_v = newVoter;
        global->tail_v = newVoter;
    }
    global->total_voters++;
    return newVoter->id;
}

void finalizeVoting()
{
    system("cls");
    if (!global->started)
    {
        printf("===========================================\n");
        printf("         Voting has not started yet        \n");
        printf("    Please wait for the process to begin   \n");
        printf("===========================================\n");

        getch();
        return;
    }

    printf("Finalizing Voting Process...\n");
    Sleep(2000);

    Candidate winner = global->head_c;
    Candidate temp = global->head_c;

    if (!winner)
    {
        printf("No candidates were registered.\n");
        getch();
        exit(0);
        return;
    }

    while (temp)
    {
        if (temp->votes > winner->votes)
        {
            winner = temp;
        }
        temp = temp->next;
    }

    float turnout = 0.0;
    if (global->total_voters != 0)
    {
        turnout = ((float)global->total_voted / global->total_voters) * 100;
    }

    printf("\nThe voting process has concluded.\n");
    printf("-------------------------------------------\n");
    printf("         Voter Turnout Statistics          \n");
    printf("-------------------------------------------\n");
    printf("       Total Registered Voters: %d\n", global->total_voters);
    printf("       Total Votes Cast: %d\n", global->total_voted);
    printf("       Voter Turnout: %.2f%%\n", turnout);
    printf("-------------------------------------------\n");

    printf("\n===========================================\n");
    printf("                   Winner                  \n");
    printf("===========================================\n");
    printf("            Candidate ID: %d               \n", winner->id);
    printf("            Name: %s                       \n", winner->name);
    printf("            Party: %s                      \n", winner->party);
    printf("            Votes Received: %d             \n", winner->votes);
    printf("===========================================\n");
    getch();
    exit(0);
}
