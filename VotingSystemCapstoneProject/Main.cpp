#include <iostream>
#include "Candidate.h"
#include "Election.h"
using namespace std;

int main() {
	//vector of elections
	vector<Election> elections;
	//vector of administrators
	vector<unsigned int> admins;

	//an int to record the ID that the user enters
	unsigned int userID;

	//ask the user to sign in with their ID

	//check the ID against the list of admins to see if they are an administrator

	//if they are, show them the administrator view
	//this will allow them to modify an existing election or add a new election

	//if they are not an administrator, have them select an election to vote in
	//when they select an election, check that election to see if that ID is registered to vote in it

	//after they are done, return them to the initial screen
}

//to check if an ID is registered as an admin ID
bool isAdministrator(unsigned int ID) {}