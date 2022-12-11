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
	double getAverageRate();
	char getState();

public:
    bool operator==(const Movie& arg);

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
	void setMembership(string memberShip);	// 등급 설정
    string getMembership();
	void lentMovie(string mov) {	// 영화 대여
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
	int loginIndex = 0;
public:
	System();
	~System();

	void init();

	void run();
	int login();

	void initObject(fstream& f, vector<vector<string>>& result);
	void fileCheck(fstream& f);

	void addMovie();	// 관리자 - 영화 추가
	void deleteMovie();	// 관리자 - 영화 삭제
	void changeMembershipGrade();	// 관리자 - 회원 등급 수정

	void viewMemberInfo();	// 모든 회원정보 보기
	void viewMyInfo();		// 내 회원정보 보기
	void changeMyinfo();		// 회원정보 수정
	void saveMemberInfo();	// user.txt에 유저 정보 추가
	void printAllMovieInfo();	// 모든 영화정보 출력
	void saveAllMovieInfo();	// movie.txt에 영화 정보 추가

	void searchMovie();	// 영화 검색(대여 기능도 여기 포함)
	void returnMovie();	// 영화 반납
	void MainMenu();	// 맨 처음 메뉴
	void Menu();	// 로그인 후 메뉴
	void AdminMenu();	// 관리자 모드

	void registerMember();	// 회원가입 유저 추가
};
#endif