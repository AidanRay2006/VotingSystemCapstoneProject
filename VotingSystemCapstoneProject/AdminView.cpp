#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <regex>
#include "Election.h"
#include "User.h"

// functions from VoterView.cpp
bool isUser(const unsigned int& userID, const vector<User>& users);

// functions from AdminTools.cpp
unsigned int readNumber();
void manageIssues(Election& election);
void showResults(const Election& election);

// functions below
void listElections(const vector<Election>& elections);
void createElectionForm(vector<Election>& elections);
int pickElection(const vector<Election>& elections);
void manageElection(Election& election, vector<User>& voters);
void manageVoters(Election& election, vector<User>& voters);
void listVoters(Election& election, const vector<User>& voters);
void addVoterForm(Election& election, vector<User>& voters);
void removeVoterForm(Election& election);
void renameElectionForm(Election& election);
void setTimesForm(Election& election);
bool testDateTime(time_point<system_clock>& result);
void printDateTime(const time_point<system_clock>& time);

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
void listElections(const vector<Election>& elections) {
	if (elections.size() == 0) {
		cout << "\nThere are no elections yet.\n";
		return;
	}

	cout << "\n";
	cout << "Elections: \n";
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
int pickElection(const vector<Election>& elections) {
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
void listVoters(Election& election, const vector<User>& voters) {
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
	if (!testDateTime(openTime)) {
		cout << "\nThat is not a valid date and time.";
		return;
	}

	cout << "Closing time: ";
	if (!testDateTime(closeTime)) {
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
bool testDateTime(time_point<system_clock>& result) {
	string text;
	cin >> ws;
	getline(cin, text);

	//get_time can accept a date with the time missing or extra characters after it, so check the whole format first
	if (!regex_match(text, regex("\\d{4}-\\d{2}-\\d{2} \\d{1,2}:\\d{2}\\s*"))) {
		return false;
	}

	tm date = {};
	istringstream input(text);
	input >> get_time(&date, "%Y-%m-%d %H:%M");
	if (input.fail()) {
		return false;
	}

	//mktime moves impossible dates like February 30 to the next month, and times skipped by daylight saving
	//like 2:30 on the day clocks spring forward to the next hour, so compare to catch those
	int day = date.tm_mday, month = date.tm_mon, hour = date.tm_hour, minute = date.tm_min;
	//let the computer work out daylight saving time
	date.tm_isdst = -1;
	time_t time = mktime(&date);
	if (time == -1 || date.tm_mday != day || date.tm_mon != month || date.tm_hour != hour || date.tm_min != minute) {
		return false;
	}

	result = system_clock::from_time_t(time);
	return true;
}

void printDateTime(const time_point<system_clock>& time) {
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