#include <iostream>
#include <iomanip>
#include <sstream>
#include <ctime>
#include "Candidate.h"
#include "Election.h"
#include "User.h"
#include "AdminTools.h"

using namespace std;

bool isUser(unsigned int userID, vector<User>& users);
void VoterView(unsigned int voterID, Election& test);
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
void votingForm(Election& test);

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
	cout << "Welcome ot the Secure Voting Prototype\n\nEnter your ID to access your account: ";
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
			votingForm(test);
			test.removeVoter(voterID); //since they have already voted
		}

	}
	else {
		cout << "No Eligible Election";
	}
}

void AdminView(vector<Election>& elections, vector<User>& voters) {
	unsigned int choice = 0;

	cout << "\n\nAdmin View";

	//keep showing the menu until the admin logs out
	while (choice != 4) {
		cout << "\n\n1: View elections\n2: Create an election\n3: Manage an election\n4: Log out\n\nChoice: ";
		choice = readNumber();

		if (choice == 1) {
			listElections(elections);
		}
		else if (choice == 2) {
			createElectionForm(elections);
		}
		else if (choice == 3) {
			int index = pickElection(elections);
			if (index != -1) {
				manageElection(elections[index], voters);
			}
		}
		else if (choice != 4) {
			cout << "\nThat is not a valid option.";
		}
	}
}

//prints every election with the ID the admin uses to pick it
void listElections(vector<Election>& elections) {
	if (elections.size() == 0) {
		cout << "\nThere are no elections yet.\n";
		return;
	}

	cout << "\n";
	for (auto& e : elections) {
		cout << e.getElectionID() << ": " << e.getName() << "\n";
	}
}

void createElectionForm(vector<Election>& elections) {
	string name;

	cout << "\nName of the new election: ";
	//skip the leftover newline so names with spaces work
	cin >> ws;
	getline(cin, name);

	//give the new election the next ID after the highest one so no two elections share an ID
	unsigned int electionID = 1;
	for (auto& e : elections) {
		if (e.getElectionID() >= electionID) {
			electionID = e.getElectionID() + 1;
		}
	}

	elections.push_back(Election(name, electionID));
	cout << "\n" << name << " was created with the ID " << electionID << ". Choose Manage an election to add its issues and candidates.";
}

//has the admin pick an election by its ID and returns where it is in the list, or -1 if it doesn't exist
int pickElection(vector<Election>& elections) {
	listElections(elections);
	if (elections.size() == 0) {
		return -1;
	}

	cout << "\nID of the election: ";
	unsigned int electionID = readNumber();

	for (int i = 0; i < elections.size(); i++) {
		if (elections[i].getElectionID() == electionID) {
			return i;
		}
	}

	cout << "\nThere is no election with that ID.";
	return -1;
}

//the options for one election, until the admin goes back to the admin menu
void manageElection(Election& election, vector<User>& voters) {
	unsigned int choice = 0;

	while (choice != 6) {
		cout << "\n\nManaging " << election.getName() << "\n\n";
		cout << "1: Issues and candidates\n2: Results\n3: Rename\n4: Voting times\n5: Voters\n6: Back\n\nChoice: ";
		choice = readNumber();

		if (choice == 1) {
			manageIssues(election);
		}
		else if (choice == 2) {
			showResults(election);
		}
		else if (choice == 3) {
			renameElectionForm(election);
		}
		else if (choice == 4) {
			setTimesForm(election);
		}
		else if (choice == 5) {
			manageVoters(election, voters);
		}
		else if (choice != 6) {
			cout << "\nThat is not a valid option.";
		}
	}
}

//lets the admin choose which voters can vote in this election
void manageVoters(Election& election, vector<User>& voters) {
	unsigned int choice = 0;

	while (choice != 4) {
		cout << "\n\nVoters for " << election.getName() << "\n\n";
		cout << "1: View voters\n2: Add a voter\n3: Remove a voter\n4: Back\n\nChoice: ";
		choice = readNumber();

		if (choice == 1) {
			listVoters(election, voters);
		}
		else if (choice == 2) {
			addVoterForm(election, voters);
		}
		else if (choice == 3) {
			removeVoterForm(election);
		}
		else if (choice != 4) {
			cout << "\nThat is not a valid option.";
		}
	}
}

//prints every registered voter who can vote in this election
void listVoters(Election& election, vector<User>& voters) {
	int count = 0;

	cout << "\n";
	for (auto& v : voters) {
		if (election.voterExists(v.getUserID())) {
			cout << v.getUserID() << ": " << v.getUserName() << "\n";
			count++;
		}
	}

	//the voter view removes voters once they vote, so they won't show here after voting
	if (count == 0) {
		cout << "No one can vote in this election right now.\n";
	}
}

void addVoterForm(Election& election, vector<User>& voters) {
	cout << "\nID of the voter to add: ";
	unsigned int voterID = readNumber();

	//only registered voters can be added, not admins or IDs that don't exist
	if (!isUser(voterID, voters)) {
		cout << "\nThere is no voter with that ID.";
		return;
	}

	if (election.voterExists(voterID)) {
		cout << "\nThat voter can already vote in this election.";
		return;
	}

	election.addVoter(voterID);
	cout << "\nVoter " << voterID << " can now vote in " << election.getName() << ".";
}

void removeVoterForm(Election& election) {
	cout << "\nID of the voter to remove: ";
	unsigned int voterID = readNumber();

	if (!election.voterExists(voterID)) {
		cout << "\nThat voter isn't in this election.";
		return;
	}

	election.removeVoter(voterID);
	cout << "\nVoter " << voterID << " was removed from " << election.getName() << ".";
}

void renameElectionForm(Election& election) {
	string name;

	cout << "\nNew name for " << election.getName() << ": ";
	cin >> ws;
	getline(cin, name);

	election.setName(name);
	cout << "\nThe election was renamed to " << name << ".";
}

void setTimesForm(Election& election) {
	cout << "\nOpens: ";
	printDateTime(election.getElectionOpen());
	cout << "\nCloses: ";
	printDateTime(election.getElectionClose());

	time_point<system_clock> openTime, closeTime;

	cout << "\n\nEnter the new times as YYYY-MM-DD HH:MM (for example 2026-12-05 09:00)\nOpening time: ";
	if (!readDateTime(openTime)) {
		cout << "\nThat is not a valid date and time.";
		return;
	}

	cout << "Closing time: ";
	if (!readDateTime(closeTime)) {
		cout << "\nThat is not a valid date and time.";
		return;
	}

	if (closeTime <= openTime) {
		cout << "\nThe closing time has to be after the opening time.";
		return;
	}

	election.setElectionOpen(openTime);
	election.setElectionClose(closeTime);

	cout << "\nVoting is now open from ";
	printDateTime(openTime);
	cout << " to ";
	printDateTime(closeTime);
	cout << ".";
}

//reads a date and time typed as YYYY-MM-DD HH:MM, returns false if it isn't a real one
bool readDateTime(time_point<system_clock>& result) {
	string text;
	cin >> ws;
	getline(cin, text);

	tm date = {};
	istringstream input(text);
	input >> get_time(&date, "%Y-%m-%d %H:%M");
	if (input.fail()) {
		return false;
	}

	//mktime moves impossible dates like February 30 to the next month, so compare to catch those
	int day = date.tm_mday, month = date.tm_mon;
	//let the computer work out daylight saving time
	date.tm_isdst = -1;
	time_t time = mktime(&date);
	if (time == -1 || date.tm_mday != day || date.tm_mon != month) {
		return false;
	}

	result = system_clock::from_time_t(time);
	return true;
}

void printDateTime(time_point<system_clock>& time) {
	//elections start without times, which is the very start of the clock
	if (time.time_since_epoch().count() == 0) {
		cout << "not set";
		return;
	}

	time_t seconds = system_clock::to_time_t(time);
	tm date;

	//Visual Studio blocks localtime for safety, so use the safe version each system has
#ifdef _WIN32
	localtime_s(&date, &seconds);
#else
	localtime_r(&seconds, &date);
#endif

	cout << put_time(&date, "%Y-%m-%d %H:%M");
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

void votingForm(Election& test) {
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