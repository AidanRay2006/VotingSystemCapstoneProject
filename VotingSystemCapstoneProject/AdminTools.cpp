#include <iostream>
#include <string>
#include <cstdlib>
#include "Election.h"
using namespace std;

void listIssueNames(const Election& election);
void addIssueForm(Election& election);
void removeIssueForm(Election& election);
void addCandidateForm(Election& election);
void removeCandidateForm(Election& election);
int pickIssue(const Election& election);
bool candidateIDTaken(const Election& election, const unsigned int& candidateID);
void manageIssues(Election& election);
//prints the vote totals for every candidate and the winner of each issue
void showResults(const Election& election);
//reads a number and returns 0 if what was typed isn't one
unsigned int readNumber();

void manageIssues(Election& election) {
	unsigned int choice = 0;

	//keep showing the menu until the admin chooses to go back
	while (choice != 6) {
		cout << "\n\nManaging issues for " << election.getName() << "\n\n";
		cout << "1: View issues and candidates\n2: Add an issue\n3: Remove an issue\n";
		cout << "4: Add a candidate to an issue\n5: Remove a candidate from an issue\n6: Back\n\nChoice: ";
		choice = readNumber();

		if (choice == 1) {
			cout << "\n";
			election.listIssues();
		}
		else if (choice == 2) {
			addIssueForm(election);
		}
		else if (choice == 3) {
			removeIssueForm(election);
		}
		else if (choice == 4) {
			addCandidateForm(election);
		}
		else if (choice == 5) {
			removeCandidateForm(election);
		}
		else if (choice != 6) {
			cout << "\nThat is not a valid option.";
		}
	}
}

void showResults(const Election& election) {
	auto issues = election.getIssues();

	cout << "\n\nResults for " << election.getName() << "\n";

	if (issues.size() == 0) {
		cout << "\nThere are no issues in this election yet.\n";
		return;
	}

	for (int i = 0; i < issues.size(); i++) {
		auto& candidates = issues[i].candidates;
		unsigned int totalVotes = 0, mostVotes = 0;

		cout << "\n" << issues[i].name << "\n";

		if (candidates.size() == 0) {
			cout << "No candidates are running for this issue.\n";
			continue;
		}

		//print every candidate's votes while finding the total and the highest count
		for (int j = 0; j < candidates.size(); j++) {
			unsigned int votes = candidates[j].getVotes();

			cout << candidates[j].getCandidateID() << ": " << candidates[j].getCandidateName() << " - " << votes;
			cout << (votes == 1 ? " vote\n" : " votes\n");

			totalVotes += votes;
			if (votes > mostVotes) {
				mostVotes = votes;
			}
		}

		cout << "Total votes: " << totalVotes << "\n";

		if (totalVotes == 0) {
			cout << "No votes have been cast yet.\n";
			continue;
		}

		//everyone with the highest count wins, so more than one name means a tie
		string winners = "";
		int winnerCount = 0;
		for (int j = 0; j < candidates.size(); j++) {
			if (candidates[j].getVotes() == mostVotes) {
				if (winnerCount > 0) {
					winners += " and ";
				}
				winners += candidates[j].getCandidateName();
				winnerCount++;
			}
		}

		if (winnerCount == 1) {
			cout << "Winner: " << winners << "\n";
		}
		else {
			cout << "Tie between " << winners << "\n";
		}
	}
}

//prints each issue with the number the admin uses to pick it
void listIssueNames(const Election& election) {
	auto issues = election.getIssues();

	if (issues.size() == 0) {
		cout << "\nThere are no issues in this election yet.\n";
		return;
	}

	cout << "\n";
	for (int i = 0; i < issues.size(); i++) {
		cout << i + 1 << ": " << issues[i].name << "\n";
	}
}

void addIssueForm(Election& election) {
	string name;

	cout << "\nName of the new issue: ";
	//skip the leftover newline so names with spaces like "Vice President" work
	cin >> ws;
	getline(cin, name);

	//two issues with the same name would make getIssue ambiguous
	if (election.getIssue(name) != -1) {
		cout << "\nThere is already an issue called " << name << ".";
		return;
	}

	election.addIssue(name);
	cout << "\n" << name << " was added.";
}

void removeIssueForm(Election& election) {
	auto issues = election.getIssues();
	int issueID = pickIssue(election);

	if (issueID == -1) {
		return;
	}

	election.removeIssue(issueID);
	cout << "\n" << issues[issueID].name << " was removed.";
}

void addCandidateForm(Election& election) {
	auto issues = election.getIssues();
	int issueID = pickIssue(election);

	if (issueID == -1) {
		return;
	}

	cout << "\nID of the new candidate: ";
	unsigned int candidateID = readNumber();

	//0 is what readNumber returns for bad input, so it can't be used as an ID
	if (candidateID == 0) {
		cout << "\nThat is not a valid candidate ID.";
		return;
	}

	//votes are cast by ID, so two candidates can't share one
	if (candidateIDTaken(election, candidateID)) {
		cout << "\nA candidate with the ID " << candidateID << " already exists in this election.";
		return;
	}

	string name;
	cout << "Name of the new candidate: ";
	cin >> ws;
	getline(cin, name);

	Candidate candidate(candidateID, name);
	election.addCandidateToIssue(issueID, candidate);
	cout << "\n" << name << " was added to " << issues[issueID].name << ".";
}

void removeCandidateForm(Election& election) {
	auto issues = election.getIssues();
	int issueID = pickIssue(election);

	if (issueID == -1) {
		return;
	}

	//show the candidates running for that issue along with their IDs
	cout << "\n";
	election.listIssue(issues[issueID]);

	cout << "ID of the candidate to remove: ";
	unsigned int candidateID = readNumber();

	if (!election.candidateExists(candidateID, issues[issueID])) {
		cout << "\nThere is no candidate with that ID in " << issues[issueID].name << ".";
		return;
	}

	election.removeCandidateFromIssue(issueID, candidateID);
	cout << "\nCandidate " << candidateID << " was removed from " << issues[issueID].name << ".";
}

//has the admin pick an issue from the list and returns its index, or -1 if they didn't pick a valid one
int pickIssue(const Election& election) {
	auto issues = election.getIssues();

	listIssueNames(election);
	if (issues.size() == 0) {
		return -1;
	}

	cout << "\nNumber of the issue: ";
	unsigned int number = readNumber();

	if (number < 1 || number > issues.size()) {
		cout << "\nThat is not a valid issue number.";
		return -1;
	}

	//the list starts at 1 for the admin, but the issues start at 0
	return number - 1;
}

//checks every issue in the election for a candidate with this ID
bool candidateIDTaken(const Election& election, const unsigned int& candidateID) {
	auto issues = election.getIssues();

	for (int i = 0; i < issues.size(); i++) {
		if (election.candidateExists(candidateID, issues[i])) {
			return true;
		}
	}

	return false;
}

//reads a number and returns 0 if the admin typed something that isn't one
unsigned int readNumber() {
	string text;

	//skip leftover newlines, then read the whole line so nothing extra is left for the next prompt
	cin >> ws;
	getline(cin, text);

	//if input has ended (Ctrl+D or Ctrl+Z) nothing more can ever be typed, so close instead of looping forever
	if (!cin) {
		cout << "\n\nNo more input, closing the program.\n";
		exit(0);
	}

	//ignore spaces typed after the number
	while (text.size() > 0 && (text.back() == ' ' || text.back() == '\t' || text.back() == '\r')) {
		text.pop_back();
	}

	//only accept digits, and at most 9 of them so the number fits in an unsigned int
	if (text.size() == 0 || text.size() > 9) {
		return 0;
	}
	for (char c : text) {
		if (c < '0' || c > '9') {
			return 0;
		}
	}

	return stoul(text);
}