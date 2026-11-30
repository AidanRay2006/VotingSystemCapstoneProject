#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <chrono>
#include "Candidates.h"
using namespace std;
using namespace std::chrono;

class Election {
	private:
		//the issues that will be voted on
		struct issue {
			//what the issue is called
			string name;
			//the candidates that are running for the issue
			vector<Candidates> candidates;
		};

		unsigned int electionID;
		//name of the election
		string name;
		//a list of the issues that will be voted on
		vector<issue> issues;
		//this is a hash table of voter IDs that can vote in this election
		vector<unsigned int> voters;
		//the time that the election will open
		time_point<system_clock> electionOpen;
		//the time that the election will close
		time_point<system_clock> electionClose;

	public:
		//getters
		const unsigned int getElectionID() const;
		const string& getName() const;
		const int getIssue(string name) const;
		const vector<issue> getIssues() const;
		void listIssue(const issue& issue) const;
		void listIssues() const;
		time_point<system_clock>& getElectionOpen();
		time_point<system_clock>& getElectionClose();

		//setters
		void setName(string name);
		void setElectionOpen(time_point<system_clock>& openTime);
		void setElectionClose(time_point<system_clock>& closeTime);

		//add an issue to the election
		void addIssue(string name);
		//add a voter that can participate in the election via ID
		void addVoter(unsigned int voterID);
		//add a candidate to an issue
		void addCandidateToIssue(unsigned int issueID, Candidates& candidate);
		//remove an issue entirely using an ID
		void removeIssue(unsigned int issueID);
		//remove a voter using an ID
		void removeVoter(unsigned int voterID);
		//remove a candidate from an issue
		void removeCandidateFromIssue(unsigned int issueID, unsigned int candidateID);
		//determine if a voterID is in this election
		bool voterExists(unsigned int voterID);
		bool candidateExists(unsigned int candidateID, const issue& issue) const;
		bool voteForCandidate(unsigned int issueID, unsigned int candidateID);

		//constructors
		Election(unsigned int electionID);
		Election(string name, unsigned int electionID);
};