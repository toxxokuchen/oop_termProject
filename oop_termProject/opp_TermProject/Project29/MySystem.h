#ifndef _SYSTEM_H
#define _SYSTEM_H
#include "pgm.h"

class User {
public:
	string name;
	string uid;
	string password;

public:
    User();
    User(string name, string uid, string password);

    string getID();
    void setID(string id);
    string getName();
    void setName(string name);
    string getPassword();
    void setPassword(string pw);
    bool isPWCorrect(string pw);

    string getMemberData();
    ~User();
};

class Movie
{
private:
	string title;
	string director;
	int releaseYear;
    string actor;
	int price;
	char state;
	vector<int> reviewIndex; //리뷰를 파일에서 불러오는 인덱스.

public:
	void setTitle(string s);
	void setDirector(string s);
	void setReleaseYear(int i);
	void setActor(string s);
	void deleteActor(int i);
	void setPrice(int i);
    void setState(char state);
	

public:
	Movie();
	string getTitle();
	string getDirector();
	int getReleaseYear();
    string getActor();
	int getPrice();
	char getState();
	vector<int> getReviewIndex();
	void setReviewIndex(vector<int>v);

	double getAverageRate(); //리뷰 관련 함수들

public:
    bool operator==(const Movie& arg);

};

class Review { //리뷰 클래스
	int index; //순서
	int rate; //평점
	string movie; //영화 제목
	string user; //리뷰 작성자
	string content; //리뷰 내용
public:
	Review();//생성자
	
	int getIndex();
	void setIndex(int i);
	int getRate(); //접근자와 설정자
	void setRate(int n);
	string getMovie();
	void setMovie(string s);
	string getUser();
	void setUser(string s);
	string getContent();
	void setContent(string s);
	bool operator+(const Review& arg);
};

class Viewer :public User 
{
private:
	string membership;
	vector<string> lentMovieList;
public:
	Viewer() {

	}
	Viewer(string name, string uid, string password, string membership);
	void setMembership(string memberShip);
    string getMembership();
	void lentMovie(string mov) {
		lentMovieList.push_back(mov);
	}

    void eraseRentMovie(int idx)
    {
        lentMovieList.erase(lentMovieList.begin() + idx);
    }

	vector<string> getRentList();

	~Viewer() {

	}
};

class Admin :public User {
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
		return __super::getMemberData() + ",";
	}
};

class System {

private:
	vector<Movie> movieArray;
	vector<Viewer> viewerArray;
	vector<Review> reviewArray;
	int loginIndex = 0;
public:
	System();
	~System();

	void init();

	void run();
	int login();

	void initObject(fstream& f, vector<vector<string>>& result);
	void fileCheck(fstream& f);

	void addMovie();
	void deleteMovie();
	void changeMembershipGrade();

	void viewMemberInfo();
	void saveMemberInfo();
	void printAllMovieInfo();
	void saveAllMovieInfo();


	void searchMovie();
	void returnMovie();
	void MainMenu();
	void Menu();
	void AdminMenu();

	void registerMember();
};
#endif