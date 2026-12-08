/*
*Program: MathTutor V4
*Author: Esha
*Date: 11/9/2026
*Course Section: 10 am
*Version: 4
*URL: https://github.com/eshanayak13/MathTutor5.git
*
*Description:
*This program is an interactive Math Tutor for children.
*It asks for the user's name, generates a random math problem
*(addition, subtraction, multiplication, or division), checks
*the user's answer, displays user's feedback
*/
#include <iostream>  //For standard console input and output
#include <string>    //For handling strings and getline()
#include <cstdlib>   //For rand() and srand() random routines
#include <ctime>     //For time() to seed the random generator
#include <cctype>    // For lower casing string characters using tolower
#include <vector>  // for storing tracking currentQuestions and the 2D vector
#include <iomanip> //for formatting the summary columns with set w

#include "mathtutor.h" // all the prototypes for the functions

using namespace std;


int main() {
    // used to store all the Questions
    vector<vector<int> > allQuestions;
    string userName = "?";
    string userInput = "?";

    int totalCorrect = 0;
    int totalIncorrect = 0;
    int mathLevel = 1;

    bool isCorrect = false;
    srand(time(0));
    DisplayGameIntro();
    userName = GetUserName();

    try {
        mathLevel = LoadPreviousGame(userName, allQuestions);
    } catch (const runtime_error &e) {
        cout << endl;
        cout << e.what() << endl;
    }
    do {
        vector<int> currentQuestions;
        try {
            currentQuestions = GenerateRandomQuestions(mathLevel);
        } catch (const runtime_error &except) {
            cout << endl;
            cout << except.what() << endl;
            return -1;
        }
        isCorrect = GiveThreeAttempts(userName, currentQuestions);

        // used for leveling up and down

        if (isCorrect) {
            totalCorrect++;
        } else {
            totalIncorrect++;
        }
        CheckForLevelChange(totalCorrect, totalIncorrect, mathLevel);

        //save the current question
        allQuestions.push_back(currentQuestions);
        userInput = YesNoQuestion (userName + " Do you want to continue?");
    } while (userInput == "yes" || userInput == "y");
    DisplaySummaryReport(allQuestions);


    // ending line
    cout << "Keep calm and do math!" << endl;

    try {
        SaveCurrentGame(userName, allQuestions);
    } catch (const runtime_error &e) {
        cout << endl;
        cout << e.what() << endl;

    return 0;
}

}
//end of main
//
// program Header and Math facts
