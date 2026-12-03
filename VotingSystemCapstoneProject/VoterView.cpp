#include <iostream>
#include <vector>
#include <chrono>
#include <sstream>
#include "Election.h"

using namespace std;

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