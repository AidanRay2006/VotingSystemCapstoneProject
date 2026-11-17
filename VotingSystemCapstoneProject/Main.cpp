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

	vector<Candidate> candidates = {{1, "John Bosch"}, {2, "Kate Higgins"}, { 3, "Karen Strassman" }, { 4, "Brian Beacock" }, 
		{ 5, "Liam O'Brian" },{ 6, "Kirk Thornton" }, { 7, "Megan Hollingshead" }, { 8, "Julie Ann Taylor" }};

	test.addCandidateToIssue(0, candidates[0]);
	test.addCandidateToIssue(0, candidates[1]);
	test.addCandidateToIssue(1, candidates[2]);
	test.addCandidateToIssue(1, candidates[3]);
	test.addCandidateToIssue(2, candidates[4]);
	test.addCandidateToIssue(2, candidates[5]);
	test.addCandidateToIssue(3, candidates[6]);
	test.addCandidateToIssue(3, candidates[7]);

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