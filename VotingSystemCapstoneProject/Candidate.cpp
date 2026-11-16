#include "Candidate.h"
#include <string>
using namespace std;

//constructors

Candidate::Candidate(unsigned int candidateID) {}

Candidate::Candidate(unsigned int candidateID, string name) {}

//functions

//getters

const string& Candidate::getName() const {}

unsigned int Candidate::getVotes() {}

const unsigned int Candidate::getCandidateID() const {}

//setters

void Candidate::setName(string name) {}

void Candidate::setCandidateID(unsigned int candidateID) {}

//additional functions

void Candidate::incrementVotes() {}