#include "pgm.h"


void initObject(fstream& f) {

	string s;
	string stringParser; //문자열을 잘라 객체가 받아들일 수 있는 형태로.
	char separator1 = ',';
	char separator2a = '[';
	char separator2b = ']';
	char separator3 = '/';
	//문자열 파싱을 위한 구분자. 
	//세퍼레이터1은 각 항목, 세퍼레이터2의 a, b는 배우 목록과 같이 한 항목에 여럿이 존재할 수 있는 것을 받기 위함


	int parameterIndex = 0; //객체 생성 시 각 항목에 적합한 인수를 넣기 위한 인덱스

	//예시::
	//영화제목,발매년도,감독,[주연배우],가격 순서
	//인덱스 0번 영화제목
	//인덱스 1번 발매년도
	//인덱스 3번 감독
	//인덱스 4번 주연배우 목록
	//인덱스 5번 가격

	int posBase = 0; //문자열 파싱을 위한 시작 인덱스
	int posPtr; //읽기를 위해 유동적으로 변동되는 인덱스
	int len; //문자열 길이 저장용 변수

	while (!f.eof()) {///users.txt 파일의 끝까지 반복
		getline(f, s);//한줄씩 얻어와 s에 저장;

		while ((posPtr = s.find(separator1, posBase)) != string::npos) { //s 내에서 파싱을 진행하는 루프.
			len = posPtr - posBase; //문자열의 길이는 현재까지 읽기 완료한 문자열 인덱스(posBase)부터 현재 가리키는 문자열 인덱스(posPtr)까지
			stringParser = s.substr(posBase, len); //객체에 파싱한 문자열 내용을 저장하기 위해 변수의 형태로 저장한다.
			cout << parameterIndex << ": " << stringParser << endl;

			posBase = posPtr + 1;
			posPtr = posBase;
			parameterIndex += 1;
		}
		posBase = 0;
		posPtr = 0;
		parameterIndex = 0;
	}

}
//파일을 읽어 객체 초기화 
void fileCheck(fstream& f) {
	cerr << "파일 오픈 실패" << endl;
	exit(1);
} 
//파일 오류체크 


int main() {

	fstream iosMovie("movies.txt");
	fileCheck(iosMovie);				//영화 파일 입출력 객체 생성

	fstream iosUser{ "users.txt" };
	fileCheck(iosUser);
	//유저 파일 입출력 객체 생성

	/*
	vector<User> userArray; //파일 데이터를 읽어올 벡터 생성
	vector<Movie> movieArray;
	*/

	initObject(iosMovie);
	initObject(iosUser);


	/*
	cout << "\n계속하려면 아무거나 누르시오" << endl;
	cin >> readerString;
	*/

	return 0;
}