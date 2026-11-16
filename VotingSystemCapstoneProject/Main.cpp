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

	//the basic election that we will be using for testing
	Election test("Test");
	test.addIssue("President");
	test.addIssue("Vice President");
	test.addIssue("Secretary");
	test.addIssue("Treasurer");

	Candidate candidate(1, "John Bosch");
	test.addCandidateToIssue(0, candidate);
	Candidate candidate(2, "Kate Higgins");
	test.addCandidateToIssue(0, candidate);

	Candidate candidate(3, "Karen Strassman");
	test.addCandidateToIssue(1, candidate);
	Candidate candidate(4, "Brian Beacock");
	test.addCandidateToIssue(1, candidate);

	Candidate candidate(5, "Liam O'Brian");
	test.addCandidateToIssue(2, candidate);
	Candidate candidate(6, "Kirk Thornton");
	test.addCandidateToIssue(2, candidate);

	Candidate candidate(7, "Megan Hollingshead");
	test.addCandidateToIssue(3, candidate);
	Candidate candidate(8, "Julie Ann Taylor");
	test.addCandidateToIssue(3, candidate);

	//ask the user to sign in with their ID

	//check the ID against the list of admins to see if they are an administrator

	//if they are, show them the administrator view
	//this will allow them to modify an existing election or add a new election

	//if they are not an administrator, have them select an election to vote in
	//when they select an election, check that election to see if that ID is registered to vote in it
	//if they are, have them vote for candidates issue by issue until they have voted for each issue

	//after they are done, return them to the initial screen
}

//to check if an ID is registered as an admin ID
bool isAdministrator(unsigned int ID) {}