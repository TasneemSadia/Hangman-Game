#include <iostream>
#include <string>
using namespace std;

// Global variables for the game
string word, category, p1_name, p2_name;
bool guessed_correctly = false; // Tracks if Player 2 has guessed the word

// Function to display the introduction and get player names
void intro(void)
{
    cout << endl;
    cout << "\t**************************************************" << endl;
    cout << "\t\t\tHANGMAN GAME" << endl;
    cout << "\t**************************************************" << endl << endl;

    cout << "Hope you guys have fun with the game!!"
         << endl << endl
         << "Instructions:"
         << endl
         << "This is a two-player game."
         << endl
         << "Player 1 will be asked to enter a word and Player 2 will have to guess the word.";

    // Get names of Player 1 and Player 2
    cout << endl << endl << "Player 1, please enter your name: ";
    getline(cin, p1_name);
    cout << endl << "Player 2, please enter your name: ";
    getline(cin, p2_name);
}

// Function for Player 1 to set up the game (enter word and category)
void player1_setup(void)
{
    system("cls"); // Clear the screen for privacy
    char choice;

    cout << endl;
    cout << "\t************************" << endl;
    cout << "\t\tPLAYER 1" << endl;
    cout << "\t************************" << endl;

    cout << "Hi, " << p1_name << " !! " << endl
         << "Do you have a word in mind for " << p2_name
         << " to guess? Think carefully!" << endl << endl;

    // Loop to ensure Player 1 can change their word if desired
    do
    {
        cout << "Enter the word you would like " << p2_name << " to guess: ";
        cin >> word; // Take input for the word
        cout << endl << "Your word has " << word.length() << " letters." << endl;

        cout << "Would you like to change the word? Enter y for yes or N for no: ";
        cin >> choice;
        choice = tolower(choice); // Normalize input to lowercase

        // Ensure valid input for yes/no choice
        while (choice != 'y' && choice != 'n')
        {
            cout << "Enter a valid choice: ";
            cin >> choice;
        }

        cout << endl;

    } while (choice == 'y'); // Repeat if Player 1 wants to change the word

    // Allow Player 1 to select a category for the word
    cout << "What category does your word fall in?" << endl
         << "a. Animal\tb. Thing\tc. Place" << endl
         << "d. Food\te. Others (provide category yourself)" << endl
         << "Enter the choice: ";

    cin >> choice;
    choice = tolower(choice);
}
// Validate category selection and process input
while (choice != 'a' && choice != 'b' && choice != 'c' && choice != 'd' && choice != 'e')
{
    cout << "Enter a valid choice: ";
    cin >> choice;
}

// Assign category based on Player 1's choice
switch (choice)
{
    case 'a':
    {
        category = "animal";
        break;
    }

    case 'b':
    {
        category = "thing";
        break;
    }

    case 'c':
    {
        category = "place";
        break;
    }

    case 'd':
    {
        category = "food";
        break;
    }

    case 'e':
    {
        cout << endl << "Enter the category: ";
        cin >> category;

        // Convert category to lowercase for consistency
        for (int i = 0; i < category.length(); i++)
        {
            category[i] = tolower(category[i]);
        }

        break;
    }
}
}

// Function for Player 2 to guess the word
void player2_setup(void)
{
    system("cls"); // Clear the screen to prepare for guessing phase

    int tries = 6; // Maximum number of attempts
    char guess;
    char array[100]; // Array to track guessed letters

    // Normalize the word to lowercase for uniform comparison
    for (int i = 0; i < word.length(); i++)
    {
        word[i] = tolower(word[i]);
    }

    // Initialize guessed letters array with asterisks
    for (int i = 0; i < word.length(); i++)
    {
        array[i] = '*';
    }

    // Loop to allow Player 2 to guess until they succeed or run out of attempts
    while (tries != 0 && !guessed_correctly)
    {
        system("cls");

        cout << "**** PLAYER 2 ****" << endl << endl;
        cout << "Hi, " << p2_name << " !! " << endl;
        cout << "You have " << tries << " tries left." << endl;
        cout << "The word is a/an " << category << "." << endl;

        // Display current state of the word with guessed letters
        cout << endl << "Word: ";
        for (int i = 0; i < word.length(); i++)
        {
            cout << array[i] << " ";
        }

        cout << endl;

        // Take Player 2's guess
        cout << "Enter your guess: ";
        cin >> guess;
        guess = tolower(guess); // Normalize guess to lowercase

        bool found = false; // Tracks if the guess is correct
        for (int i = 0; i < word.length(); i++)
        {
            if (guess == word[i])
            {
                array[i] = word[i]; // Reveal correct letters
                found = true;
            }
        }

        // Provide feedback and reduce attempts for incorrect guesses
        if (!found)
        {
            cout << "Wrong guess :(" << endl;
            tries--;
        }

        // Check if the entire word is guessed
        guessed_correctly = true;
        for (int i = 0; i < word.length(); i++)
        {
            if (array[i] == '*')
            {
                guessed_correctly = false;
                break;
            }
        }

        system("pause");
    }
}

// Function to display the result at the end of the game
void result(void)
{
    system("cls"); // Clear screen before showing results

    if (guessed_correctly)
    {
        // Player 2 guessed correctly
        cout << "Congratulations, " << p2_name << " !! You guessed the word: " << word << "!!" << endl;
        cout << p2_name << " is the WINNER!!" << endl;
        cout << "Better luck next time, " << p1_name << "!!" << endl;
    }
    else
    {
        // Player 2 failed to guess the word
        cout << "Game over! Better luck next time, " << p2_name << "!!" << endl;
        cout << "The word was: " << word << "." << endl;
        cout << p1_name << " is the WINNER!!" << endl;
    }

    system("pause");
}

// Main function to run the game
int main()
{
    intro();            // Introduction and setup
    player1_setup();    // Player 1 sets up the game
    player2_setup();    // Player 2 guesses the word
    result();           // Display the result

    return 0;
}