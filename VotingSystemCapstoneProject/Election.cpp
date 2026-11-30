#include "Election.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <chrono>
#include "Candidates.h"
#include <algorithm>
using namespace std;
using namespace std::chrono;

//constructors

Election::Election() {
	name = "";
}

Election::Election(string name) {
	this->name = name;
}

//functions

//getters

const string& Election::getName() const {
	return name;
}

const int Election::getIssue(string name) const {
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

time_point<system_clock>& Election::getElectionOpen() {
	return electionOpen;
}

time_point<system_clock>& Election::getElectionClose() {
	return electionClose;
}

//setters

void Election::setName(string name) {
	this->name = name;
}

void Election::setElectionOpen(time_point<system_clock>& openTime) {
	electionOpen = openTime;
}

void Election::setElectionClose(time_point<system_clock>& closeTime) {
	electionClose = closeTime;
}

//additional functions

void Election::addIssue(string name) {
	//create a new issue and set its name
	Election::issue issue;
	issue.name = name;
	
	//add that issue to the list
	issues.push_back(issue);
}

void Election::addVoter(unsigned int voterID) {
	//add the new voterID to the list of voters
	voters.push_back(voterID);
	//sort the list for easier lookup
	sort(voters.begin(), voters.end());
}

void Election::addCandidateToIssue(unsigned int issueID, Candidates& candidate) {
	//first make sure that the issue exists
	if (issueID < issues.size()) {
		//then add the candidate at the specified issueID
		issues[issueID].candidates.push_back(candidate);
	}
}

void Election::removeIssue(unsigned int issueID) {
	//first make sure that the issue exists
	if (issueID < issues.size()) {
		//the remove at the specified issueID using the erase function
		issues.erase(issues.begin() + issueID);
	}
}

void Election::removeVoter(unsigned int voterID) {
	//check if the voter exists
	if (voterExists(voterID)) {
		//remove all instances of that voterID (there should only be one)
		erase(voters, voterID);
	}
}

void Election::removeCandidateFromIssue(unsigned int issueID, unsigned int candidateID) {
	//make sure that the issue exists
	if (issueID < issues.size()) {
		//make sure that the candidate exists
		if (candidateID < issues[issueID].candidates.size()) {
			//remove all instances of that candidate (there should only be one)
			erase(issues[issueID].candidates, candidateID);
		}
	}
}

bool Election::voterExists(unsigned int voterID) {
	//the list is sorted so it is safe to use a binary search
	return binary_search(voters.begin(), voters.end(), voterID);
}