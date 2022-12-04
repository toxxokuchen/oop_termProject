#pragma once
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
	Data(){}
	virtual string getData(){}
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
	vector<double>::iterator ratePtr;

	void setTitle(string s) {
		this->title = s;
	}
	void setDirector(string s) {
		this->director = s;
	}
	void setReleaseYear(int i) {
		this->releaseYear = i;
	}
	void setActor(vector<string> s) {
		this->actor = s;
	}
	void deleteActor(int i) {
		this->actor.erase(actor.begin() + i);
	}
	void setPrice(int i) {
		this->price = i;
	}
	void deleteRate(int i) {
		this->rate.erase(rate.begin() + i);
	}
	friend class Admin;

public:
	Movie() {
		actorPtr = actor.begin();
		ratePtr = rate.begin();
	}
	string getTitle() {
		return title;
	}
	string getDirector() {
		return director;
	}
	int getReleaseYear() {
		return releaseYear;
	}
	vector<string>& getActor() {
		return actor;
	}
	string getActorString() {
		string s = "";
		for (actorPtr = actor.begin(); actorPtr != actor.end(); ++actorPtr) {
			s += *actorPtr + "/";
		}
		return s;
	}
	int getPrice() {
		return price;
	}
	double getAverageRate() {
		double sum = 0;
		for (ratePtr = rate.begin(); ratePtr != rate.end(); ++ratePtr) {
			sum += *ratePtr;
		}
		return sum;
	}
	void setRate(double r) {
		rate.push_back(r);
	}
	string getData() {
		return (__super::getData()) + ',' + title + ',' + director + ',' + ("" + releaseYear) + ',' + getActorString() + ',' + ("" + price) + ',' + '\n';
	}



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
	void setPW(string pw) { //비밀번호 설정
		this->password = pw;
	}
	bool isPWtrue(string pw) { //입력한 비밀번호가 참인지 거짓인지 리턴
		return (password == pw);
	}
	string getData() { //파일출력용 문자열 생성
		return uid + "," + password;
	}
	~User() {}
};

class Viewer :User {
private:
	char membership; //멤버쉽
	vector<Movie*> lentMovieList;
	vector<Movie*>::iterator moviePtr; //빌린 영화를 참조형으로 저장하는 벡터와 반복자.
public:
	Viewer() {
		moviePtr = lentMovieList.begin();
	}
	void lentMovie(Movie& mov) {
		lentMovieList.push_back(&mov);
	}
	string lentList() {
		for (moviePtr = lentMovieList.begin(); moviePtr != lentMovieList.end(); ++moviePtr) {
			cout << (*moviePtr)->getData() << endl;
		}
	}
	//void writeReview();
	string getData() {
		return __super::getData() + "," + membership + "," + lentList();
	}
	~Viewer() {

	}
};

const static class Admin :User {
private:

public:
	void addMovie(Movie& mov, vector<Movie>& vec) {
		vec.push_back(mov);
	}
	void deleteMovie(Movie& mov, vector<Movie>& vec) {
		vector<Movie>::iterator i = vec.begin();
		vec.erase(find(vec.begin(), vec.end(), mov));
	}

	string getData() {
		return __super::getData() + ",";
	}
};

class Review :Data {

};