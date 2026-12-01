#pragma once
#include <string>
using namespace std;

class Candidates {
	private:
		string candidateName;
		unsigned int votes, candidateID;

	public:
		//getters
		const string& getCandidateName() const { return candidateName; }
		unsigned int getVotes() const { return votes; }
		const unsigned int getCandidateID() const { return candidateID; }

		//setters
		void setCandidateName(string candidateName) {
			Candidates::candidateName = candidateName;
		}
		void setCandidateID(unsigned int candidateID) {
			Candidates::candidateID = candidateID;
		}

		//used for when a candidate is voted for
		void incrementVotes() { ++votes; }

		//constructors
		//the candidate needs an ID to exist so that it has an identifier
		Candidates(unsigned int candidateID) {
			Candidates::candidateName = "";
			Candidates::candidateID = candidateID;
			Candidates::votes = 0;
		}
		Candidates(unsigned int candidateID, string candidateName) {
			Candidates::candidateName = candidateName;
			Candidates::candidateID = candidateID;
			Candidates::votes = 0;
		}
};