#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

#define MAX_SIZE 3
#define NAME_SIZE 50
#define TEXT_SIZE 200
#define ACCOUNT_FILE "users.txt"
#define DETAILS_FILE "details.txt"

struct man {
    char first_name[NAME_SIZE];
    char last_name[NAME_SIZE];
    int age;
    float height;
    char likes[TEXT_SIZE];
    char occupation[TEXT_SIZE];
    float desired_height;
};

struct women {
    char first_name[NAME_SIZE];
    char last_name[NAME_SIZE];
    int age;
    float height;
    char likes[TEXT_SIZE];
    char occupation[TEXT_SIZE];
    float desired_height;
};

/* Reads a complete line, including spaces. */
void read_line(const char *prompt, char *buffer, size_t size)
{
    int ch;
    size_t len;

    printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard extra input. */
        }
    }
}

int read_int(const char *prompt)
{
    char buffer[100];
    char *end;
    long value;

    while (1) {
        read_line(prompt, buffer, sizeof(buffer));
        value = strtol(buffer, &end, 10);

        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (buffer[0] != '\0' && *end == '\0') {
            return (int)value;
        }
        printf("Please enter a valid whole number.\n");
    }
}

float read_float(const char *prompt)
{
    char buffer[100];
    char *end;
    float value;

    while (1) {
        read_line(prompt, buffer, sizeof(buffer));
        value = strtof(buffer, &end);

        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (buffer[0] != '\0' && *end == '\0') {
            return value;
        }
        printf("Please enter a valid number.\n");
    }
}


/* Compare two strings without distinguishing uppercase and lowercase letters. */
int equal_ignore_case(const char first[], const char second[])
{
    int i = 0;

    while (first[i] != '\0' && second[i] != '\0') {
        if (tolower((unsigned char)first[i]) !=
            tolower((unsigned char)second[i])) {
            return 0;
        }
        i++;
    }

    return first[i] == '\0' && second[i] == '\0';
}

int username_exists(const char username[])
{
    FILE *file;
    char saved_username[NAME_SIZE];
    char saved_password[NAME_SIZE];

    file = fopen(ACCOUNT_FILE, "r");
    if (file == NULL) {
        return 0;
    }

    while (fscanf(file, "%49s %49s", saved_username, saved_password) == 2) {
        if (equal_ignore_case(username, saved_username)) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

void register_user(void)
{
    char username[NAME_SIZE];
    char password[NAME_SIZE];
    char confirm_password[NAME_SIZE];
    FILE *file;

    printf("\n========== USER REGISTRATION ==========\n");
    read_line("Create username (no spaces): ", username, sizeof(username));

    if (username[0] == '\0' || strchr(username, ' ') != NULL ||
        strchr(username, '\t') != NULL) {
        printf("Username cannot be empty or contain spaces.\n");
        return;
    }

    if (username_exists(username)) {
        printf("That username already exists. Please choose another.\n");
        return;
    }

    read_line("Create password (no spaces): ", password, sizeof(password));
    if (password[0] == '\0' || strchr(password, ' ') != NULL ||
        strchr(password, '\t') != NULL) {
        printf("Password cannot be empty or contain spaces.\n");
        return;
    }

    read_line("Confirm password: ", confirm_password, sizeof(confirm_password));

    if (strcmp(password, confirm_password) != 0) {
        printf("Passwords do not match. Registration was not completed.\n");
        return;
    }

    file = fopen(ACCOUNT_FILE, "a");
    if (file == NULL) {
        printf("Could not open %s. Check the project folder permissions.\n",
               ACCOUNT_FILE);
        return;
    }

    fprintf(file, "%s %s\n", username, password);
    fclose(file);

    printf("Registration successful! You can now log in.\n");
}

int login_user(void)
{
    FILE *file;
    char username[NAME_SIZE];
    char password[NAME_SIZE];
    char saved_username[NAME_SIZE];
    char saved_password[NAME_SIZE];

    printf("\n========== USER LOGIN ==========\n");
    read_line("Enter username: ", username, sizeof(username));
    read_line("Enter password: ", password, sizeof(password));

    file = fopen(ACCOUNT_FILE, "r");
    if (file == NULL) {
        printf("No registered accounts found. Please register first.\n");
        return 0;
    }

    while (fscanf(file, "%49s %49s", saved_username, saved_password) == 2) {
        if (equal_ignore_case(username, saved_username) &&
            equal_ignore_case(password, saved_password)) {
            fclose(file);
            printf("\nLogin successful! Welcome, %s.\n", username);
            return 1;
        }
    }

    fclose(file);
    printf("Invalid username or password.\n");
    return 0;
}

int authentication(void)
{
    int choice;

    while (1) {
        printf("\n========== DATING PLATFORM ==========\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");

        choice = read_int("Enter your choice: ");

        switch (choice) {
            case 1:
                register_user();
                break;
            case 2:
                if (login_user()) {
                    return 1;
                }
                break;
            case 3:
                printf("Thank you for visiting!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

void read_boy(struct man *person, int number)
{
    char prompt[100];

    printf("\n========== MAN %d ==========\n", number);
    read_line("Enter first name: ", person->first_name, sizeof(person->first_name));
    read_line("Enter last name: ", person->last_name, sizeof(person->last_name));
    person->age = read_int("Enter age: ");
    person->height = read_float("Enter height in centimeters: ");
    read_line("Enter likes: ", person->likes, sizeof(person->likes));
    read_line("Enter occupation: ", person->occupation, sizeof(person->occupation));
    person->desired_height = read_float("Enter desired soulmate height in centimeters: ");
    (void)prompt;
}

void read_girl(struct women *person, int number)
{
    printf("\n========== WOMAN %d ==========\n", number);
    read_line("Enter first name: ", person->first_name, sizeof(person->first_name));
    read_line("Enter last name: ", person->last_name, sizeof(person->last_name));
    person->age = read_int("Enter age: ");
    person->height = read_float("Enter height in centimeters: ");
    read_line("Enter likes: ", person->likes, sizeof(person->likes));
    read_line("Enter occupation: ", person->occupation, sizeof(person->occupation));
    person->desired_height = read_float("Enter desired soulmate height in centimeters: ");
}

void print_boys(const struct man boys[], int count)
{
    int i;
    for (i = 0; i < count; i++) {
        printf("\nMan %d\n", i + 1);
        printf("Name: %s %s\n", boys[i].first_name, boys[i].last_name);
        printf("Age: %d\n", boys[i].age);
        printf("Height: %.2f cm\n", boys[i].height);
        printf("Likes: %s\n", boys[i].likes);
        printf("Occupation: %s\n", boys[i].occupation);
        printf("Desired soulmate height: %.2f cm\n", boys[i].desired_height);
    }
}

void print_girls(const struct women girls[], int count)
{
    int i;
    for (i = 0; i < count; i++) {
        printf("\nWoman %d\n", i + 1);
        printf("Name: %s %s\n", girls[i].first_name, girls[i].last_name);
        printf("Age: %d\n", girls[i].age);
        printf("Height: %.2f cm\n", girls[i].height);
        printf("Likes: %s\n", girls[i].likes);
        printf("Occupation: %s\n", girls[i].occupation);
        printf("Desired soulmate height: %.2f cm\n", girls[i].desired_height);
    }
}

void save_details(const struct man boys[], int boy_count,
                  const struct women girls[], int girl_count)
{
    FILE *file = fopen(DETAILS_FILE, "w");
    int i;

    if (file == NULL) {
        printf("Could not save details to %s.\n", DETAILS_FILE);
        return;
    }

    fprintf(file, "BOYS' INFORMATION\n\n");
    for (i = 0; i < boy_count; i++) {
        fprintf(file, "Boy %d\n", i + 1);
        fprintf(file, "Name: %s %s\nAge: %d\nHeight: %.2f cm\nLikes: %s\n"
                      "Occupation: %s\nDesired height: %.2f cm\n\n",
                boys[i].first_name, boys[i].last_name, boys[i].age,
                boys[i].height, boys[i].likes, boys[i].occupation,
                boys[i].desired_height);
    }

    fprintf(file, "WOMEN'S INFORMATION\n\n");
    for (i = 0; i < girl_count; i++) {
        fprintf(file, "Woman %d\n", i + 1);
        fprintf(file, "Name: %s %s\nAge: %d\nHeight: %.2f cm\nLikes: %s\n"
                      "Occupation: %s\nDesired height: %.2f cm\n\n",
                girls[i].first_name, girls[i].last_name, girls[i].age,
                girls[i].height, girls[i].likes, girls[i].occupation,
                girls[i].desired_height);
    }

    fprintf(file, "Thank you for using the Dating Platform.\n");
    fclose(file);
    printf("Details saved in %s.\n", DETAILS_FILE);
}

int love_calculator(int age1, int age2, float height1, float height2)
{
    int age_difference = abs(age1 - age2);
    float height_difference = (height1 > height2)
                              ? height1 - height2 : height2 - height1;

    /* A simple project demonstration score, not a real compatibility measure. */
    return 100 - (age_difference * 5) - ((int)(height_difference / 10.0f) * 2);
}

void show_matches(const struct man boys[], int boy_count,
                  const struct women girls[], int girl_count)
{
    int i, j;
    int found = 0;

    printf("\n========== MATCH RESULTS ==========\n");

    for (i = 0; i < boy_count; i++) {
        for (j = 0; j < girl_count; j++) {
            if (boys[i].desired_height == girls[j].height &&
                girls[j].desired_height == boys[i].height) {
                int score = love_calculator(boys[i].age, girls[j].age,
                                            boys[i].height, girls[j].height);
                printf("%s and %s are a height-preference match!\n",
                       boys[i].first_name, girls[j].first_name);
                printf("Demo love score: %d\n", score);
                found = 1;
            }
        }
    }

    if (!found) {
        printf("No mutual height-preference matches found.\n");
    }
}

void search_delete_boy(struct man boys[], int *count)
{
    char name[NAME_SIZE];
    int i, j;

    if (*count == 0) {
        printf("There are no boys to search.\n");
        return;
    }

    read_line("Enter the first name of the boy to delete: ", name, sizeof(name));

    for (i = 0; i < *count; i++) {
        if (equal_ignore_case(boys[i].first_name, name)) {
            printf("Found: %s %s\n", boys[i].first_name, boys[i].last_name);
            for (j = i; j < *count - 1; j++) {
                boys[j] = boys[j + 1];
            }
            (*count)--;
            printf("Boy deleted successfully.\n");
            return;
        }
    }

    printf("Boy not found.\n");
}

void search_delete_girl(struct women girls[], int *count)
{
    char name[NAME_SIZE];
    int i, j;

    if (*count == 0) {
        printf("There are no women to search.\n");
        return;
    }

    read_line("Enter the first name of the woman to delete: ", name, sizeof(name));

    for (i = 0; i < *count; i++) {
        if (equal_ignore_case(girls[i].first_name, name)) {
            printf("Found: %s %s\n", girls[i].first_name, girls[i].last_name);
            for (j = i; j < *count - 1; j++) {
                girls[j] = girls[j + 1];
            }
            (*count)--;
            printf("Woman deleted successfully.\n");
            return;
        }
    }

    printf("Woman not found.\n");
}

void add_new_boy(struct man boys[], int *count)
{
    if (*count >= MAX_SIZE) {
        printf("Cannot add another boy. Maximum capacity is %d.\n", MAX_SIZE);
        return;
    }

    printf("\nEnter details of the new boy:\n");
    read_boy(&boys[*count], *count + 1);
    (*count)++;
    printf("New boy added successfully.\n");
}

void add_new_girl(struct women girls[], int *count)
{
    if (*count >= MAX_SIZE) {
        printf("Cannot add another woman. Maximum capacity is %d.\n", MAX_SIZE);
        return;
    }

    printf("\nEnter details of the new woman:\n");
    read_girl(&girls[*count], *count + 1);
    (*count)++;
    printf("New woman added successfully.\n");
}

int main(void)
{
    struct man boys[MAX_SIZE];
    struct women girls[MAX_SIZE];
    int boy_count = MAX_SIZE;
    int girl_count = MAX_SIZE;
    int choice;
    int i;

    if (!authentication()) {
        return 0;
    }

    printf("\n========== ENTER BOYS' INFORMATION ==========\n");
    for (i = 0; i < boy_count; i++) {
        read_boy(&boys[i], i + 1);
    }

    printf("\n========== ENTER WOMEN'S INFORMATION ==========\n");
    for (i = 0; i < girl_count; i++) {
        read_girl(&girls[i], i + 1);
    }

    printf("\n========== ENTERED INFORMATION ==========\n");
    print_boys(boys, boy_count);
    print_girls(girls, girl_count);

    save_details(boys, boy_count, girls, girl_count);
    show_matches(boys, boy_count, girls, girl_count);

    while (1) {
        printf("\n========== MANAGE DATING PLATFORM ==========\n");
        printf("1. Search and delete a boy, then optionally add a boy\n");
        printf("2. Search and delete a woman, then optionally add a woman\n");
        printf("3. Display all profiles\n");
        printf("4. Save details\n");
        printf("5. Show matches again\n");
        printf("6. Logout and exit\n");

        choice = read_int("Enter your choice: ");

        switch (choice) {
            case 1:
                search_delete_boy(boys, &boy_count);
                if (boy_count < MAX_SIZE) {
                    int add_choice = read_int("Add a new boy? (1 = Yes, 0 = No): ");
                    if (add_choice == 1) {
                        add_new_boy(boys, &boy_count);
                    }
                }
                break;

            case 2:
                search_delete_girl(girls, &girl_count);
                if (girl_count < MAX_SIZE) {
                    int add_choice = read_int("Add a new woman? (1 = Yes, 0 = No): ");
                    if (add_choice == 1) {
                        add_new_girl(girls, &girl_count);
                    }
                }
                break;

            case 3:
                printf("\n--- Boys ---\n");
                print_boys(boys, boy_count);
                printf("\n--- Women ---\n");
                print_girls(girls, girl_count);
                break;

            case 4:
                save_details(boys, boy_count, girls, girl_count);
                break;

            case 5:
                show_matches(boys, boy_count, girls, girl_count);
                break;

            case 6:
                save_details(boys, boy_count, girls, girl_count);
                printf("Logged out. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}
