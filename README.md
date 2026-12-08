# MathTutorV6

<b>Table of Contents</b>
- [Summary](#summary)
- [Maintainers](#maintainers)
- [New Concepts Used](#new-concepts-used)
- [project files](#project-files)
- [Console Output Example](#console-output-example)

## Summary
This is the fifth iteration of the Math Tutor, an interactive math practice program for children. In this version you can still:

Enter a custom username
Read fun math facts
Answer randomized addition, subtraction, multiplication, and division questions
Get up to 3 attempts per question
Answer as many questions as you like
Level up after 3 correct questions, or down after 3 incorrect questions (never below Level 1). The counts do not need to be consecutive and reset when the level changes
View a summary report with every question, its level, the attempts used, total questions, total correct, total incorrect, and percentage correct

# New in this version
you can:
Save your game to mathtutor.txt
Load your previous game and continue from the level of your last saved question
Handle file and question generation errors without an unexplained crash

## Maintainers
@iannMensah Ian Mensah

## New Concepts Used

File input and output: ifstream and ofstream load and save question history

Exception handling: throw, try, and catch with runtime_error

Multiple source files: main.cpp, mathtutor.cpp, and the mathtutor.h header

Functions: the program is divided into smaller, reusable tasks

Pass by reference: functions update vectors, counters, and the math level directly

## project Files
main.cpp	- Controls the flow of the game

mathtutor.cpp	- Defines the game functions

mathtutor.h	- Declares the function prototypes

mathtutor.txt	- Stores the saved game (created when you save)

## Console-Output-Testing
