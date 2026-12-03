#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <chrono>
#include "Candidate.h"
using namespace std;
using namespace std::chrono;

class Election {
	private:
		//the issues that will be voted on
		struct issue {
			//what the issue is called
			string name;
			//the candidates that are running for the issue
			vector<Candidate> candidates;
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
		const int getIssue(const string& name) const;
		const vector<issue>& getIssues() const;
		void listIssue(const issue& issue) const;
		void listIssues() const;
		time_point<system_clock>& getElectionOpen();
		time_point<system_clock>& getElectionClose();

		//setters
		void setName(string& name);
		void setElectionOpen(time_point<system_clock>& openTime);
		void setElectionClose(time_point<system_clock>& closeTime);

		//add an issue to the election
		void addIssue(const string& name);
		//add a voter that can participate in the election via ID
		void addVoter(const unsigned int& voterID);
		//add a candidate to an issue
		void addCandidateToIssue(const unsigned int& issueID, const Candidate& candidate);
		//remove an issue entirely using an ID
		void removeIssue(const unsigned int& issueID);
		//remove a voter using an ID
		void removeVoter(const unsigned int& voterID);
		//remove a candidate from an issue
		void removeCandidateFromIssue(const unsigned int& issueID, const unsigned int& candidateID);
		//determine if a voterID is in this election
		bool voterExists(const unsigned int& voterID);
		bool candidateExists(const unsigned int& candidateID, const issue& issue) const;
		bool voteForCandidate(const unsigned int& issueID, const unsigned int& candidateID);

		//constructors
		Election(const unsigned int& electionID);
		Election(const string& name, const unsigned int& electionID);
};