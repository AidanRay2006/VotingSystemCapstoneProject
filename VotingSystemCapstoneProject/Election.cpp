#include "Election.h"
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <chrono>
#include "Candidate.h"
#include <algorithm>
using namespace std;
using namespace std::chrono;

//constructors

Election::Election(const unsigned int& electionID) {
	name = "";
	this->electionID = electionID;
}

Election::Election(const string& name, const unsigned int& electionID) {
	this->name = name;
	this->electionID = electionID;
}

//functions

//getters

const string& Election::getName() const {
	return name;
}

const unsigned int Election::getElectionID() const {
	return electionID;
}

const int Election::getIssue(const string& name) const {
	//there shouldn't be that many issues in a given election, so a for loop is fine for searching
	for (int i = 0; i < issues.size(); i++) {
		//if the issues name is the one being searched for
		if (issues[i].name == name) {
			//return the index of that issue
			return i;
		}
	}

	//if the issue cannot be found
	return -1;
}

const vector<Election::issue>& Election::getIssues() const {
	return issues;
}

void Election::listIssue(const Election::issue& issue) const {
	cout << issue.name << "\n\nCandidates:\n";
	for (int i = 0; i < issue.candidates.size(); i++) {
		cout << issue.candidates[i].getCandidateID() << ": " << issue.candidates[i].getCandidateName() << "\n\n";
	}
}

void Election::listIssues() const {
	for (int i = 0; i < issues.size(); i++) {
		//print issue name and candidates
		listIssue(issues[i]);
	}
}

time_point<system_clock>& Election::getElectionOpen() {
	return electionOpen;
}

time_point<system_clock>& Election::getElectionClose() {
	return electionClose;
}

//setters

void Election::setName(string& name) {
	this->name = name;
}

void Election::setElectionOpen(time_point<system_clock>& openTime) {
	electionOpen = openTime;
}

void Election::setElectionClose(time_point<system_clock>& closeTime) {
	electionClose = closeTime;
}

//additional functions

void Election::addIssue(const string& name) {
	//create a new issue and set its name
	Election::issue issue;
	issue.name = name;
	
	//add that issue to the list
	issues.push_back(issue);
}

void Election::addVoter(const unsigned int& voterID) {
	//the list is already sorted, so insert the new voterID where it belongs instead of sorting the whole list again
	voters.insert(lower_bound(voters.begin(), voters.end(), voterID), voterID);
}

void Election::addCandidateToIssue(const unsigned int& issueID, const Candidate& candidate) {
	//first make sure that the issue exists
	if (issueID < issues.size()) {
		//then add the candidate at the specified issueID
		issues[issueID].candidates.push_back(candidate);
	}
}

void Election::removeIssue(const unsigned int& issueID) {
	//first make sure that the issue exists
	if (issueID < issues.size()) {
		//the remove at the specified issueID using the erase function
		issues.erase(issues.begin() + issueID);
	}
}

void Election::removeVoter(const unsigned int& voterID) {
	//the list is sorted, so find the voterID with a binary search instead of checking every voter
	auto it = lower_bound(voters.begin(), voters.end(), voterID);
	if (it != voters.end() && *it == voterID) {
		voters.erase(it);
	}
}

void Election::removeCandidateFromIssue(const unsigned int& issueID, const unsigned int& candidateID) {
    if (issueID < issues.size()) {
        auto& candidates = issues[issueID].candidates;

        candidates.erase(
            remove_if(candidates.begin(), candidates.end(),
                [candidateID](const Candidate& candidate) {
                    return candidate.getCandidateID() == candidateID;
                }),
            candidates.end());
    }
}

bool Election::voterExists(const unsigned int& voterID) {
	//the list is sorted so it is safe to use a binary search
	return binary_search(voters.begin(), voters.end(), voterID);
}

bool Election::candidateExists(const unsigned int& candidateID, const Election::issue& issue) const {
	for (const Candidate& candidate : issue.candidates) {
		if (candidate.getCandidateID() == candidateID) {
			return true;
		}
	}

	return false;
}

bool Election::voteForCandidate(const unsigned int& issueID, const unsigned int& candidateID) {
	if (issueID >= issues.size()) {
		return false;
	}

	for (Candidate& candidate : issues[issueID].candidates) {
		if (candidate.getCandidateID() == candidateID) {
			candidate.incrementVotes();
			return true;
		}
	}

	return false;
}