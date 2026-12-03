#pragma once
#include <string>
using namespace std;

class Candidate {
	private:
		string candidateName;
		unsigned int votes, candidateID;

	public:
		//getters
		const string& getCandidateName() const { return candidateName; }
		// const unsigned int getVotes() const { return votes; }
		const unsigned int getCandidateID() const { return candidateID; }

		//setters
		//void setCandidateName(const string& candidateName) { Candidate::candidateName = candidateName; }

		//used for when a candidate is voted for
		void incrementVotes() { ++votes; }

		//constructors
		//the candidate needs an ID to exist so that it has an identifier
		Candidate(const unsigned int& candidateID) {
			Candidate::candidateName = "";
			Candidate::candidateID = candidateID;
			Candidate::votes = 0;
		}
		Candidate(const unsigned int& candidateID, const string& candidateName) {
			Candidate::candidateName = candidateName;
			Candidate::candidateID = candidateID;
			Candidate::votes = 0;
		}
};