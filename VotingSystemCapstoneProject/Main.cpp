#include <iostream>
#include "Candidates.h"
#include "Election.h"
#include "User.h"
using namespace std;

bool isUserf(unsigned int userID, vector<Candidates> candidates);
void CandidateView();
void AdminView();

int main() {
	//an int to record the ID that the user enters
	unsigned int userID, view;
	
	//vector of elections
	vector<Election> elections;
	//vector of administrators
	vector<User> users = { { 301, "Corin" },{ 302, "Aidan" },{ 303, "Mats" },{ 304, "Murilo" } };

	//the basic election that we will be using for testing
	Election test("Test");
	
	//Preset list positions up for election
	test.addIssue("President");
	test.addIssue("Vice President");
	test.addIssue("Secretary");
	test.addIssue("Treasurer");

	//Preset list of candidates
	vector<Candidates> candidates = {{101, "John Bosch"}, {102, "Kate Higgins"}, {103, "Karen Strassman" }, {104, "Brian Beacock" }, 
		{105, "Liam O'Brian" }, {106, "Kirk Thornton" }, {107, "Megan Hollingshead" }, {108, "Julie Ann Taylor" }};


	test.addCandidateToIssue(0, candidates[0]);
	test.addCandidateToIssue(0, candidates[1]);
	test.addCandidateToIssue(1, candidates[2]);
	test.addCandidateToIssue(1, candidates[3]);
	test.addCandidateToIssue(2, candidates[4]);
	test.addCandidateToIssue(2, candidates[5]);
	test.addCandidateToIssue(3, candidates[6]);
	test.addCandidateToIssue(3, candidates[7]);

	//determine desired view mode
	cout << "Welcome to the Voting System Prototype\n0: Admin View\n1: Voter View\n\nEnter Number: ";
	cin >> view;
	
	//ask the user to sign in with their ID
	cout << "Enter your ID to access your account: ";
	cin >> userID;

	bool isCandidate = false, isAdmin = false;
	
	//check the ID against the list of admins to see if they are an administrator
	if (isUser(userID, users)) {
		isCandidate = true;
		CandidateView();
	}
	else {
		isAdmin = isUser(userID, users);
		AdminView();
	}

	//if they are not an administrator, have them select an election to vote in
	//when they select an election, check that election to see if that ID is registered to vote in it
	//if they are, have them vote for candidates issue by issue until they have voted for each issue

	//after they are done, return them to the initial screen
}

void CandidateView() {
	cout << "\n\nCandidate View\n\n";
}

void AdminView() {
	cout << "\n\nAdmin View\n\n";
}

//to check if a userID is registered
bool isUser(unsigned int userID, vector<User> users) {
	for (auto& u : users) {
		if (u.getUserID() == userID) {
			return true;
		}
	}
	return false;
}
