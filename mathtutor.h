/*********************************************************************************
Program:     MathTutorV5
 Programmer:  Esha Nayak and Ian Mensah
 Date:        2026.12.03
 URL:         https://github.com/eshanayak13/MathTutor5.git
 Description: This header file contains all the function prototypes that the
              main function calls.
 *********************************************************************************/

#ifndef MATHTUTORV6_MATH_TUTOR_H
#define MATHTUTORV6_MATH_TUTOR_H
#include <string>
#include <vector>
using namespace std;

// function prototypes
void DisplayGameIntro();

string GetUserName();

vector<int> GenerateRandomQuestions(int mathLevel);

int GetNumericValue();

bool GiveThreeAttempts(string userName, vector<int> &currentQuestion);

void CheckForLevelChange(int &totalCorrect, int &totalIncorrect, int &mathLevel);

string YesNoQuestion(string question);

void DisplaySummaryReport(const vector<vector<int> > &allQuestions);

void SaveCurrentGame(string userName, const vector<vector<int> > &allQuestions);

void LoadPreviousGame ( string userName, const vector<vector<int> > &allQuestions);
#endif //MATHTUTORV6_MATH_TUTOR_H