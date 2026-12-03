#include <iostream>
#include <vector>
#include <chrono>
#include "Candidate.h"
#include "Election.h"
#include "User.h"

using namespace std;

bool isUser(unsigned int userID, vector<User>& users);
void VoterView(unsigned int voterID, Election& test);
void votingForm(Election& test);
void AdminView(vector<Election>& elections, vector<User>& voters);
void listElections(vector<Election>& elections);
void createElectionForm(vector<Election>& elections);
int pickElection(vector<Election>& elections);
void manageElection(Election& election, vector<User>& voters);
void manageVoters(Election& election, vector<User>& voters);
void listVoters(Election& election, vector<User>& voters);
void addVoterForm(Election& election, vector<User>& voters);
void removeVoterForm(Election& election);
void renameElectionForm(Election& election);
void setTimesForm(Election& election);
bool readDateTime(time_point<system_clock>& result);
void printDateTime(time_point<system_clock>& time);

int main() {
	//an int to record the ID that the user enters
	unsigned int userID;
	
	//vector of elections
	vector<Election> elections;

	//the basic election that we will be using for testing
	Election test("Test", 1);
	
	//Preset list positions up for election
	test.addIssue("President");
	test.addIssue("Vice President");
	test.addIssue("Secretary");
	test.addIssue("Treasurer");

	//vector of users
	vector<User> admins = { { 301, "Corin", 0 },{ 302, "Aidan", 0 },{ 303, "Mats", 0 },{ 304, "Murilo", 0 } }; //admins
		
	vector<User> voters = { { 201, "Liam", 1 }, { 202, "Noah", 1 }, { 203, "Ethan", 1 }, { 204, "Mason", 1 }, { 205, "Logan", 1 }, // voters
		{ 206, "Owen", 1 }, { 207, "Lucas", 1 }, { 208, "Caleb", 1 }, { 209, "Wyatt", 1 }, { 210, "Isaac", 1 } };

	for (auto& v : voters) {
		test.addVoter(v.getUserID());
	}

	//Preset list of candidates
	vector<Candidate> candidates = {{101, "John Bosch"}, {102, "Kate Higgins"}, {103, "Karen Strassman" }, {104, "Brian Beacock" }, 
		{105, "Liam O'Brian" }, {106, "Kirk Thornton" }, {107, "Megan Hollingshead" }, {108, "Julie Ann Taylor" }};

	test.addCandidateToIssue(0, candidates[0]);
	test.addCandidateToIssue(0, candidates[1]);
	test.addCandidateToIssue(1, candidates[2]);
	test.addCandidateToIssue(1, candidates[3]);
	test.addCandidateToIssue(2, candidates[4]);
	test.addCandidateToIssue(2, candidates[5]);
	test.addCandidateToIssue(3, candidates[6]);
	test.addCandidateToIssue(3, candidates[7]);

	//add the test election to the list so voters and admins both work on the same copy
	elections.push_back(test);

	//ask the user to sign in with their ID
	cout << "Welcome to the Secure Voting Prototype\n\nEnter your ID to access your account: ";
	cin >> userID;

	bool isCandidate = false, isAdmin = false;
	
	//check the ID against the list of admins to see if they are an administrator


	if (isUser(userID, voters)) {
		isCandidate = true;
		VoterView(userID, elections[0]);
	}
	else if (isUser(userID, admins)) {
		isAdmin = true;
		AdminView(elections, voters);
	}
	else {
		cout << "Not a valid ID";
	}
}

//to check if a userID is registered
bool isUser(unsigned int userID, vector<User>& users) {
	for (auto& u : users) {
		if (userID == u.getUserID()) {
			return true;
		}
	}
	return false;
}