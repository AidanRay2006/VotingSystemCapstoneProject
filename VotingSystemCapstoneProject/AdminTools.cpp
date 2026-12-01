#include "AdminTools.h"
#include <iostream>
#include <string>
using namespace std;

void listIssueNames(Election& election);
void addIssueForm(Election& election);
void removeIssueForm(Election& election);
unsigned int readNumber();

void manageIssues(Election& election) {
	unsigned int choice = 0;

	//keep showing the menu until the admin chooses to go back
	while (choice != 4) {
		cout << "\n\nManaging issues for " << election.getName() << "\n\n";
		cout << "1: View issues and candidates\n2: Add an issue\n3: Remove an issue\n4: Back\n\nChoice: ";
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
		else if (choice != 4) {
			cout << "\nThat is not a valid option.";
		}
	}
}

void showResults(Election& election) {
	//placeholder so the admin menu can call this until it is implemented
	cout << "\n\nComing soon\n\n";
}

//prints each issue with the number the admin uses to pick it
void listIssueNames(Election& election) {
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

	listIssueNames(election);
	if (issues.size() == 0) {
		return;
	}

	cout << "\nNumber of the issue to remove: ";
	unsigned int number = readNumber();

	if (number < 1 || number > issues.size()) {
		cout << "\nThat is not a valid issue number.";
		return;
	}

	//the list starts at 1 for the admin, but the issues start at 0
	election.removeIssue(number - 1);
	cout << "\n" << issues[number - 1].name << " was removed.";
}

//reads a number and returns 0 if the admin typed something that isn't one
unsigned int readNumber() {
	unsigned int number;

	if (!(cin >> number)) {
		//clear the error so cin keeps working, and throw away what was typed
		cin.clear();
		cin.ignore(1000, '\n');
		return 0;
	}

	return number;
}