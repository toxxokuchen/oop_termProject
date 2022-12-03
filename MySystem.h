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
	virtual string saveUser();
	string getData();
	~User();
};

class Viewer :User {
private:
	char membership;
	vector<Movie*> lentMovieList;
	vector<Movie*>::iterator moviePtr;
public:
	Viewer();
	void lentMovie(Movie& mov);
	void lentList();
	string saveUser();
	void writeReview();
	string getData();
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

	string saveUser();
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
		string title;
		string director;
		int releaseYear;
		vector<string> actor;
		vector<string>::iterator actorPtr;
		int price;
		vector<double> rate;

		void setTitle(string s);
		void setDirector(string s);
		void setReleaseYear(int i);
		void showActorVector(vector<string>& a);
		void setActor(int i);
		void deleteActor(int i);
		void setPrice(int i);
		void showRate(double f);
		void deleteRate(int i);

		friend class Admin;
public:
	Movie();
	string getTitle();
	string getDirector();
	int getReleaseYear();
	int getActor();
	int getPrice();
	double getAverageRate();
	void setRate();
	string saveMovie();
	string getData();
	
	~Movie();

	
};

class Review :Data {

};