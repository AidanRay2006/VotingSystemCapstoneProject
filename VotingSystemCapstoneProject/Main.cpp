#include <iostream>
#include "Candidates.h"
#include "Election.h"
#include "User.h"

using namespace std;

bool isUser(unsigned int userID, vector<User>& users);
void VoterView(unsigned int voterID, Election& test);
void AdminView();
void voteForm(Election& test);

int main() {
	//an int to record the ID that the user enters
	unsigned int userID, view;
	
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

	//ask the user to sign in with their ID
	cout << "Welcome ot the Secure Voting Prototype\n\nEnter your ID to access your account: ";
	cin >> userID;

	bool isCandidate = false, isAdmin = false;
	
	//check the ID against the list of admins to see if they are an administrator


	if (isUser(userID, voters)) {
		isCandidate = true;
		VoterView(userID, test);
	}
	else if (isUser(userID, admins)) {
		isAdmin = true;
		AdminView();
	}
	else {
		cout << "Not a valid ID";
	}

	//if they are not an administrator, have them select an election to vote in
	//when they select an election, check that election to see if that ID is registered to vote in it
	//if they are, have them vote for candidates issue by issue until they have voted for each issue

	//after they are done, return them to the initial screen
}

void VoterView(unsigned int voterID, Election& test) {
	unsigned int election;
	cout << "\n\nHere are your eligible elections:\n";
	if (test.voterExists(voterID)) {
		cout << test.getElectionID() << ": " << test.getName();
		cout << "\n\nWhich election would you like to vote in?\nElection: ";
		cin >> election;
		if (election == test.getElectionID()) {
			cout << "\nEnter the corresponding ID to vote for a candidate.\n\n";
			voteForm(test);
			test.removeVoter(voterID); //since they have already voted
		}

	}
	else {
		cout << "No Eligible Election";
	}
}

void AdminView() {
	cout << "\n\nAdmin View\n\n";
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

void voteForm(Election& test) {
	unsigned int vote;
	auto& issues = test.getIssues();
	for (int i = 0; i < issues.size(); i++) {
		//print issue name and candidates
		test.listIssue(issues[i]);
		
		cout << "\nVote: ";
		cin >> vote;
		while (!test.voteForCandidate(i, vote)) {
			cout << "\nThat candidate ID is not valid for this issue.\nVote: ";
			cin >> vote;
		}
		cout << "Vote recorded.\n";
	}
}