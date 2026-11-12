#include "Election.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <chrono>
#include "Candidate.h"
using namespace std;
using namespace std::chrono;

//constructors
Election::Election() {}

Election::Election(string name) {}

//functions

//getters
const string& Election::getName() const {}

const Election::issue& Election::getIssue(int issueID) const {}

int Election::getVoter(int voterID) {}

time_point<system_clock>& Election::getElectionOpen() {}

time_point<system_clock>& Election::getElectionClose() {}

//setters
void Election::setName(string name) {}

void Election::setElectionOpen(time_point<system_clock>& openTime) {}

void Election::setElectionClose(time_point<system_clock>& closeTime) {}

//additional functions
void Election::addIssue(Election::issue& issue) {}

void Election::addVoter(unsigned int voterID) {}

void Election::addCandidateToIssue(unsigned int issueID, Candidate& candidate) {}

void Election::removeIssue(unsigned int issueID) {}

void Election::removeVoter(unsigned int voterID) {}

void Election::removeCandidateFromIssue(unsigned int issueID, unsigned int candidateID) {}