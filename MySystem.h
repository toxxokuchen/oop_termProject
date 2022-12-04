#pragma once
#include "pgm.h"




class MySystem
{
};

class MyInterface :MySystem {

};

class MyException :MySystem {

};

class Data :MySystem {
public:
	Data();
	virtual string getData();
};

class User :Data {
private:
	const string uid;
	string password;

public:
	User();
	string getID();
	void setPW(string pw);
	bool isPWtrue(string pw);
	string getData();
	~User();
};


class Movie :Data {
private:
	string title;
	string director;
	int releaseYear;
	vector<string> actor;
	vector<string>::iterator actorPtr;
	int price;
	vector<double> rate; private:

	void setTitle(string s);
	void setDirector(string s);
	void setReleaseYear(int i);
	void setActor(vector<string> s);
	void deleteActor(int i);
	void setPrice(int i);
	void deleteRate(int i);

	friend class Admin;
public:
	Movie();
	string getTitle();
	string getDirector();
	int getReleaseYear();
	vector<string>& getActor();
	string getActorString();
	int getPrice();
	double getAverageRate();
	void setRate(double r);
	string getData();

};

class Viewer :User {
private:
	char membership;
	vector<Movie> lentMovieList;
	vector<Movie>::iterator moviePtr;
public:
	Viewer();
	void lentMovie(Movie& mov);
	void lentList();
	//void writeReview();
	string getData();
	~Viewer();
};

const static class Admin :User {
private:

public:
	void addMovie(Movie& mov, vector<Movie>& vec);
	void deleteMovie(Movie& mov, vector<Movie>& vec);

	string getData();
};

class Review :Data {

};