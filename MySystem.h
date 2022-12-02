#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <regex>
#include <exception>
using namespace std;


class MySystem
{
};

class MyInterface :MySystem {

};

class MyException :MySystem {

};

class Data :MySystem {

};

class User :Data {
private:
	const string uid;
	string password;

public:
	User();
	string getID();
	void setPW();
	bool isPWtrue();
	virtual string saveUser();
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
	void showLentList();
	string saveUser();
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
	vector<double> rate;
	friend class Admin;
public:
	Movie(string t, string d, int rYear, int act,int p);
	string getTitle();
	string getDirector();
	int getReleaseYear();
	int getActor();
	int getPrice();
	double getAverageRate();
	void setRate();
	string saveMovie();
	
	~Movie();

	
};

class Review :Data {

};