#pragma once
#include "Election.h"
using namespace std;

//lets an admin add or remove issues and the candidates running for them
void manageIssues(Election& election);
//prints the vote totals for every candidate and the winner of each issue
void showResults(Election& election);
//reads a number and returns 0 if what was typed isn't one
unsigned int readNumber();