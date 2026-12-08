#include <iostream>  //For standard console input and output
#include <string>    //For handling strings and getline()
#include <cstdlib>   //For rand() and srand() random routines
#include <cctype>    // For lower casing string characters using tolower
#include <limits>   // for numeric_limits used in validation
#include <vector>  // for storing tracking currentQuestions and the 2D vector
#include <iomanip> //for formatting the summary columns with set w
#include <fstream>
#include <stdexcept>

using namespace std;

// define enum mathtype with valid values
enum MathType {
    MT_ADD = 1,
    MT_SUB = 2,
    MT_MUL = 3,
    MT_DIV = 4
};


// New constant variables
const int MAX_ATTEMPTS = 3;
const int LEVEL_RANGE_CHANGE = 10;
const string FILE_NAME = "mathtutor.txt";

/*********************************************************************************
 Display the Game's intro
 *********************************************************************************/
void DisplayGameIntro() {
    cout << "    _______________________________________________________________" << endl;
    cout << "             * Welcome to the Silly Simple Math Tutor! *" << endl;
    cout << "    _______________________________________________________________" << endl;
    cout << endl;

    cout << "   Fun Math Facts:" << endl;
    cout << "       - Infinity + 1 = still infinity!" << endl;
    cout << "       - 2 is the only even prime number!" << endl;
    cout << "       - Even numbers can be split into two equal whole numbers!" << endl;
    cout << "       - You cannot divide by zero!" << endl;

    cout << "    _______________________________________________________________" << endl;
    cout << endl;
    return;
}
/*********************************************************************************
 Get the user's name and welcome them to the game
 receives nothing (void)
 returns userName as a string
 *********************************************************************************/
//end of DisplayGameIntro function
string GetUserName() {
    string userName = "?";

    //Gather user info
    cout << "What is your name? ";
    getline(cin, userName);

    cout << "Welcome " << userName << " to the Silly Simple Math Tutor!" << endl;
    cout << endl;
    return userName;
}
// end of GetUserName()

/*********************************************************************************
 Ask the user if they want to continue playing and validate their input
 receives userName as a string
 returns userInput as a string ("y", "yes", "n", or "no")
 *********************************************************************************/

string YesNoQuestion(string question) {
    string userInput = "?";
    // Use a while loop to validate if they want to continue
    while (true) {
        cout << question;
        getline(cin, userInput);

        // Use a for loop to loop through the user's input
        for (size_t i = 0; i < userInput.size(); i++) {
            //use the tolower function
            userInput.at(i) = tolower(userInput.at(i));
        }
        // If the user enters y, n, yes, no break out
        if (userInput == "y" || userInput == "yes" || userInput == "n" || userInput == "no") {
            break;
        }
        // otherwise display invalid input
        cout << endl << "Invalid input, please try again..." << endl << endl;
    }
    cout << endl;
    return userInput;
} // end of AskToPlayAgain
/*********************************************************************************
 Display summary report at the end of the game
 receives a 2d vector of allQuestions
 returns void
 *********************************************************************************/
void DisplaySummaryReport(const vector<vector<int> > &allQuestions) {
    // variables to pull data out of 2D vector
    int mathLevel = 1;
    int leftNumber = 0;
    char mathSymbol = '?';
    int rightNumber = 0;
    int correctAnswer = 0;
    int attempts = 0;

    // 4 New int for performance tracking
    int totalCorrect = 0;
    int totalIncorrect = 0;



    // ================= SUMMARY REPORT =================
    cout << "============================================" << endl;
    cout << "               Summary Report               " << endl;
    cout << "============================================" << endl;
    cout << "Level          Question           Attempts  " << endl;
    cout << "-----  -------------------------  ----------" << endl;


    // Reset to calculate final report totals
    totalCorrect = 0;
    totalIncorrect = 0;

    // Loop through the vector to display all allQuestions
    for (size_t i = 0; i < allQuestions.size(); i++) {
        mathLevel = allQuestions.at(i).at(0);
        leftNumber = allQuestions.at(i).at(1);
        mathSymbol = static_cast<char>(allQuestions.at(i).at(2));
        rightNumber = allQuestions.at(i).at(3);
        correctAnswer = allQuestions.at(i).at(4);
        attempts = allQuestions.at(i).at(5);

        // Display Level and Question
        cout << "  " << setw(2) << right << mathLevel << "   "
                << setw(3) << right << leftNumber << " "
                << mathSymbol << " "
                << setw(3) << left << rightNumber << " = "
                << setw(4) << right << correctAnswer << "     ";

        // Display Attempts and incorrect
        if (attempts != 0) {
            cout << setw(4) << right << attempts << endl;
            totalCorrect++;
        } else {
            cout << "Incorrect" << endl;
            totalIncorrect++;
        }
    }
    cout << endl;
    // Display final totals and average percentage
    cout << "Total Questions: " << setw(4) << right << allQuestions.size() << endl;
    cout << "Total Correct  : " << setw(4) << right << totalCorrect << endl;
    cout << "Total Incorrect: " << setw(4) << right << totalIncorrect << endl;
    cout << "Average Correct: " << setw(3) << right << (totalCorrect * 100) / allQuestions.size() << "%" << endl;
    cout << endl;
    return;
} // end of DisplaySummaryReport

/*********************************************************************************
 Validate and get a numeric integer answer from the user
 receives nothing (void)
 returns userAnswer as an int
 *********************************************************************************/
int GetNumericValue() {
    int userAnswer = 0;
    while (!(cin >> userAnswer)) {
        cin.clear(); // Clear the cin error flag
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!" << endl;
        cout << "Please enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return userAnswer;
} //end of GetNumericValue
/*********************************************************************************
 Give the user up to 3 attempts to answer the current math question
 receives userName as a string and currentQuestions vector by reference
 returns true if answered correctly, otherwise false (bool)
 *********************************************************************************/

bool GiveThreeAttempts(string userName, vector<int> &currentQuestions) {
    int userAnswer = 0;

    bool isCorrect = false;


    // pull the questions data out of the vector

    int mathLevel = currentQuestions.at(0);

    int leftNumber = currentQuestions.at(1);

    char mathSymbol = static_cast<char>(currentQuestions.at(2));

    int rightNumber = currentQuestions.at(3);

    int correctAnswer = currentQuestions.at(4);



    // // Use a for loop giving the user 3 attempts

    for (int i = 1; i <= MAX_ATTEMPTS; i++) {
        // inform the user what level they are on

        cout << "[Level #" << mathLevel << "] " << userName << ", what does "

                << leftNumber << mathSymbol << rightNumber << " = ";


        // Replace the while loop to validate numeric input with function

        userAnswer = GetNumericValue();


        // checking of the answer is correct

        if (userAnswer == correctAnswer) {
            currentQuestions.push_back(i); // record which attempt got right

            cout << "Congrats! That was the correct answer!" << endl << endl;
            isCorrect = true;

            break; //break out of the attempts loop
        } else {
            if (i == MAX_ATTEMPTS) {
                currentQuestions.push_back(0); // record 0 for an incorrect question

                cout << "Sorry, you are out of attempts." << endl;

                cout << "The correct answer is " << correctAnswer << "." << endl << endl;
            } else {
                cout << "Bummer, that was incorrect." << endl;

                cout << "You have " << (MAX_ATTEMPTS - i) << " attempt(s) left." << endl;
            } //end of last attempt
        }
    }

    return isCorrect;
} //end of three attempts

/*********************************************************************************
 Generate a random math question based on the current math level
 receives mathLevel as an int
 returns currentQuestion data as a vector<int>
 *********************************************************************************/

vector<int> GenerateRandomQuestions(int mathLevel) {
    string userName = "";

    int leftNumber = 0;

    int rightNumber = 0;

    int userAnswer = 0;

    MathType mathType;

    char mathSymbol = '?';

    int correctAnswer = 0;

    int temp = 0;


    int totalIncorrect = 0;

    int levelRange = mathLevel * LEVEL_RANGE_CHANGE;

    // convert mathType from int to enum

    mathType = static_cast<MathType>(rand() % 4 + 1);


    // change how left and right numbers are generated based on levelRange

    // Generate random values

    leftNumber = rand() % levelRange + 1;

    rightNumber = rand() % levelRange + 1;


    // Switch statements

    switch (mathType) {
        case MT_ADD: //Addition

            correctAnswer = leftNumber + rightNumber;

            mathSymbol = '+';

            break;

        case MT_SUB: //Subtraction

            if (leftNumber < rightNumber) {
                temp = leftNumber;

                leftNumber = rightNumber;

                rightNumber = temp;
            }

            correctAnswer = leftNumber - rightNumber;

            mathSymbol = '-';

            break;

        case MT_MUL: //Multiplication

            correctAnswer = leftNumber * rightNumber;

            mathSymbol = '*';

            break;

        case MT_DIV: //Division

            correctAnswer = leftNumber;

            leftNumber *= rightNumber;

            mathSymbol = '/';

            break;

        default: //Error statements

            cout << "Invalid question type: " << mathType << endl;

            cout << "Program ended with an error -1" << endl;

            cout << "Please report this error to Debbie Johnson." << endl;
            throw runtime_error ("Invalid Math Type: " + (static_cast<int>(mathType)));
            exit(-1); //end the program
    }

    // return a vector with the current question's data
    return {mathLevel, leftNumber, mathSymbol, rightNumber, correctAnswer};

    // end of GiveThreeAttempts function
}

/*********************************************************************************
 Check if the user has leveled up or down based on consecutive answers
 Params: totalCorrect, totalIncorrect, and mathLevel
 Returns: void
 *********************************************************************************/
void CheckForLevelChange(int &totalCorrect, int &totalIncorrect, int &mathLevel) {
    int levelRange = mathLevel * LEVEL_RANGE_CHANGE;

    // Leveling up and down logic block
    if (totalCorrect == 3) {
        mathLevel++;
        totalCorrect = 0;
        totalIncorrect = 0;
        levelRange = mathLevel * LEVEL_RANGE_CHANGE;

        // Tell the user they are leveling up
        cout << "WooHoo - Leveling you UP to " << mathLevel << endl;
        cout << "The numbers are now between 1 and " << levelRange << endl << endl;
    } else if (totalIncorrect == 3 && mathLevel > 1) {
        mathLevel--;
        totalCorrect = 0;
        totalIncorrect = 0;
        levelRange = mathLevel * LEVEL_RANGE_CHANGE;

        // Tell the user they are leveling down
        cout << "BooHoo - Leveling you DOWN to " << mathLevel << endl;
        cout << "The numbers are now between 1 and " << levelRange << endl << endl;
    }

    return;
} // end of CheckForLevelChange function

void SaveCurrentGame(string userName, const vector<vector<int> > &allQuestions) {
    string userInput;
    ofstream outFS;

    userInput = YesNoQuestion (userName + " Do you want to save the current game?");
    if (userInput == "n") {
        cout << " Save game was cancelled. " << endl;
        return;
    }
    cout << "Saving game please wait!" << endl;
    outFS.open("mathtutor.txt");
    if (!outFS.is_open()) {
        throw runtime_error("Could not open file" + FILE_NAME + "for writing");

    }for (int i = 0; i < allQuestions.size(); i++) {
        outFS << allQuestions.at(i).at(0) << " "
        << allQuestions.at(i).at(1) << " "
        << allQuestions.at(i).at(2) << " "
        << allQuestions.at(i).at(3) << " "
        << allQuestions.at(i).at(4) << " "
        << allQuestions.at(i).at(5) << " " << endl;
    }
    outFS.close();
    cout << allQuestions.size() << " question(s) saved to " << FILE_NAME << "."<< endl << endl;
    return;
}
    int LoadPreviousGame(string userName, vector<vector<int> > &allQuestions) {
        string userInput;
        ifstream inFS;

        int mathLevel = 1;
        int leftNumber = 0;
        int rightNumber = 0;
        int correctAnswer = 0;
        int mathSymbol = '?';
        int attempts = 0;

        inFS.open(FILE_NAME);

        if (!inFS.is_open()) {
            cout << "It looks like you never played the game before, " << userName << "." << endl;
            cout<< "Good luck!" << endl << endl;
            return 1;
        }

        userInput = YesNoQuestion (userName + " Do you want to load your previous game?");

    if (userInput == "n" || userInput == "no") {
        cout << "You cancelled the load." << endl <<endl;
        return 1;
    }
    cout <<"Loading previous game, please wait...." << endl;

    while (inFS >> mathLevel >> leftNumber >> mathSymbol >> rightNumber>> correctAnswer>> attempts) {
        allQuestions.push_back({mathLevel, leftNumber, mathSymbol, rightNumber, correctAnswer, attempts});
    }
   if (!inFS.eof()) {
       throw runtime_error( " Something went wrong with reading the " + FILE_NAME + "file." );
   }
    inFS.close();
    cout << allQuestions.size() << " question(s) loaded from" << FILE_NAME<< "." << endl << endl;
    return mathLevel;
    }

