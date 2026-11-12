#pragma once
#include <string>
using namespace std;

class Candidate {
	private:
		string name;
		unsigned int votes, candidateID;

	public:
		//getters
		const string& getName() const {}
		unsigned int getVotes() {}
		const unsigned int getCandidateID() const {}

		//setters
		void setName(string name) {}
		void setCandidateID(unsigned int candidateID) {}

		//used for when a candidate is voted for
		void incrementVotes() {}

		//constructors
		//the candidate needs an ID to exist so that it has an identifier
		Candidate(unsigned int candidateID) {}
		Candidate(unsigned int candidateID, string name) {}
};