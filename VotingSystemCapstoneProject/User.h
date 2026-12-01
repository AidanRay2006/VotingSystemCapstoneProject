#pragma once
#include <string>
using namespace std;

class User {
private:
	string userName;
	// for type, 0 = admin, 1 = voter
	unsigned int type, userID;
public:
	//getters
	const string& getUserName() const { return userName; }
	const unsigned int getType() { return type; }
	const unsigned int getUserID() const { return userID; }

	//setters
	void setUserName(string userName) {
		User::userName = userName;
	}

	//constructors
	//the user needs an ID to exist and a type so that it has an identifier
	User(unsigned int userID, unsigned int type) {
		User::userName = "";
		User::userID = userID;
		User::type = type;
	}
	User(unsigned int userID, string userName, unsigned int type) {
		User::userName = userName;
		User::userID = userID;
		User::type = type;
	}
};