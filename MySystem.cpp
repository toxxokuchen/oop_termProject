#include "MySystem.h"


class MySystem
{
};

class MyInterface :MySystem {

};

class MyException :MySystem {

};

class Data {
public:
	virtual string getData(){}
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
	string getData() {
		return uid + "," + password;
	}
	~User() {}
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
	string lentList() {
		for (moviePtr = lentMovieList.begin(); moviePtr != lentMovieList.end(); ++moviePtr) {
			cout << (*moviePtr)->getData() << endl;
		}
	}
	void writeReview();
	string getData() {
		return __super::getData() + "," + membership + "," + lentList();
	}
	~Viewer() {

	}
};

const static class Admin :User {
private:

public:
	void addMovie();
	void deleteMovie();
	void getMovie(int i);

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
	Movie() {

	}
	string getTitle() {
		return title;
	}
	string getDirector() {
		return director;
	}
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