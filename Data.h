#pragma once
#include "pgm.h"

class Data {
public:
	virtual string getData();
};

class User :Data {
private:
	const string uid;
	string password;

public:
	User() {

	}
	string getID() {
		return uid;
	}
	void setPW(string pw) {
		password = pw;
	}
	bool isPWtrue(string pw) {
		return (password == pw);
		return (password == pw);
	}
	string getData();
	~User(){}
};

class Viewer :User {
private:
	char membership;
	vector<Movie*> lentMovieList;
	vector<Movie*>::iterator moviePtr;
public:
	Viewer() {

	}
	void lentMovie(Movie& mov) {
		lentMovieList.push_back(&mov);
	}
	string LentList() {
		for (moviePtr = lentMovieList.begin(); moviePtr != lentMovieList.end(); ++moviePtr) {
			cout << (*moviePtr)->getData() << endl;
		}
	}
	string getData();
	void writeReview();
	~Viewer();
};

const static class Admin :User {
private:

public:
	void addMovie();
	void deleteMovie();
	void getMovie(int i);

	void setTitle();
	void setDirector();
	void setReleaseYear();
	void showActorVector();
	void setActor(int i);
	void deleteActor(int i);
	void setPrice();
	void showRate();
	void deleteRate(int i);

	string getData();
};

class Movie :Data {
private:
	string title;
	string director;
	int releaseYear;
	vector<string> actor;
	vector<string>::iterator actorPtr;
	int price;
	vector<double> rate;
	friend class Admin;
public:
	Movie(string t, string d, int rYear, int act, int p);
	string getTitle();
	string getDirector();
	int getReleaseYear();
	int getActor();
	int getPrice();
	double getAverageRate();
	void setRate();
	string getData();

	~Movie();


};

class Review :Data {

};