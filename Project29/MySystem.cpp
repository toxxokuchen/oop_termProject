#include "MySystem.h"
// System ########################################
System::System()
{
    init();
}

void System::initObject(fstream& f, vector<vector<string>>& result) {

    string s;
    string stringParser;
    char separator1 = ',';
    char separator2a = '[';
    char separator2b = ']';
    char separator3 = '/';

    int parameterIndex = 0;

    int posBase = 0;
    int posPtr;
    int len;
    while (!f.eof()) {
        getline(f, s);
        if (s.length() > 2) {
            vector<string> info;
            while ((posPtr = s.find(separator1, posBase)) != string::npos) {
                len = posPtr - posBase;
                stringParser = s.substr(posBase, len);

                info.push_back(stringParser);

                posBase = posPtr + 1;
                posPtr = posBase;
                parameterIndex += 1;
            }

            len = posPtr - posBase;
            stringParser = s.substr(posBase, len);
            info.push_back(stringParser);
            result.push_back(info);

            posBase = 0;
            posPtr = 0;
            parameterIndex = 0;
        }
    }

}

void System::fileCheck(fstream& f) {
    if (!f.is_open()) {
        cerr << "파일 열기 실패" << endl;
        exit(1);
    }
}

void System::MainMenu()
{
    cout << "\n\t<메인 메뉴>" << endl;
    cout << "\t1) 로그인 " << endl;
    cout << "\t2) 회원가입 " << endl;
    cout << endl;
}

void System::AdminMenu()
{
    cout << "\n\t<관리자 메뉴>" << endl;
    cout << "\t1) 영화 추가 " << endl;
    cout << "\t2) 영화 삭제 " << endl;
    cout << "\t3) 회원 등급 수정 " << endl;
    cout << "\t4) 모든 영화 정보 출력 " << endl;
    cout << "\t5) 모든 회원 정보 출력 " << endl;
    cout << "\t6) 메인 메뉴로 돌아가기 " << endl;
    cout << endl;
}

void System::Menu()
{
    cout << "\n\n\t<회원 메뉴>\n\t환영합니다 " << viewerArray[loginIndex].getID() << " 님!\n" << endl;
    cout << "\t1) 회원 정보 보기 " << endl;
    cout << "\t2) 영화 대여 " << endl;
    cout << "\t3) 영화 반납 " << endl;
    cout << "\t4) 메인 메뉴로 돌아가기 " << endl;
    cout << endl;
}

const int ADMIN = 1;
const int VIEWER = 2;
int System::login()
{
    string id;
    string password;
    cout << "\t아이디를 입력하세요: ";
    cin >> id;

    cout << "\t비밀번호를 입력하세요: ";
    cin >> password;

    int loginStatus = 0;

    for (int i = 0; i < (int)viewerArray.size(); i++) {
        Viewer viewer = viewerArray[i];
        if (viewerArray[i].getID() == id && viewerArray[i].getPassword() == password) {
            if (viewer.getID() == string("admin")) {
                loginStatus = ADMIN;
                loginIndex = i;
                break;
            }
            loginStatus = VIEWER;
            loginIndex = i;
            break;
        }
    }

    return loginStatus;
}

void System::init()
{
    fstream iosMovie("movies.txt");
    fileCheck(iosMovie);

    fstream iosUser("user.txt");
    fileCheck(iosUser);

    vector<vector<string>> moviesInfo;
    vector<vector<string>> viewerInfo;

    initObject(iosMovie, moviesInfo);
    initObject(iosUser, viewerInfo);


    for (int i = 0; i < (int)moviesInfo.size(); i++) {
        vector<string>& arg = moviesInfo[i];
        Movie movie;
        movie.setTitle(arg[0]);
        movie.setReleaseYear(atoi(arg[1].c_str()));
        movie.setDirector(arg[2]);
        movie.setActor(arg[3]);
        movie.setPrice(atoi(arg[4].c_str()));
        movie.setState(arg[5][0]);

        movieArray.push_back(movie);
    }

    for (int i = 0; i < (int)viewerInfo.size(); i++) {
        vector<string>& arg = viewerInfo[i];
        Viewer viewer;
        viewer.setName(arg[0]);
        viewer.setID(arg[1]);
        viewer.setPassword(arg[2]);
        viewer.setMembership(arg[3]);
        int lentMovieList = atoi(arg[4].c_str());
        for (int k = 0; k < lentMovieList; k++) {
            viewer.lentMovie(arg[5 + k]);
        }

        viewerArray.push_back(viewer);
    }

#if 0
    for (int i = 0; i < (int)moviesInfo.size(); i++) {
        vector<string>& arg = moviesInfo[i];
        for (int j = 0; j < (int)arg.size(); j++) {
            cout << arg[j] << " ";
        }
        cout << endl;
    }
    
    cout << "/////////////////////////////" << endl << endl;

    for (int i = 0; i < (int)viewerInfo.size(); i++) {
        vector<string>& arg = viewerInfo[i];
        for (int j = 0; j < (int)arg.size(); j++) {
            cout << arg[j] << " ";
        }
        cout << endl;
    }
#endif
}

void System::addMovie()
{
    string title;
    string releaseYear;
    string director;
    string actor;
    string price;

    getchar();
    cout << "\t영화 제목: ";
    getline(cin, title, '\n');

    cout << "\t개봉년도: ";
    cin >> releaseYear;

    getchar();
    cout << "\t감독: ";
    getline(cin, director, '\n');

    cout << "\t주연 배우: ";
    getline(cin, actor, '\n');

    cout << "\t가격: ";
    cin >> price;

    Movie movie;
    movie.setTitle(title);
    movie.setReleaseYear(atoi(releaseYear.c_str()));
    movie.setDirector(director);
    movie.setActor(actor);
    movie.setPrice(atoi(price.c_str()));
    movie.setState('Y');

    movieArray.push_back(movie);
    saveAllMovieInfo();
}

void System::deleteMovie()
{
    string movieName;
    cout << "\t삭제할 영화 제목을 입력하세요: ";
    cin >> movieName;


    int i = 0;
    for (; i < (int)movieArray.size(); i++) {
        if (movieName == movieArray[i].getTitle()) {
            break;
        }
    }

    if (i != (int)movieArray.size()) {
        movieArray.erase(movieArray.begin() + i);
        printAllMovieInfo();
        saveAllMovieInfo();
    }
    else {
        cout << "\t해당 영화가 존재하지 않습니다." << endl;
    }
}

void System::changeMembershipGrade()
{
    string id;
    cout << "\t등급을 바꿀 유저의 아이디를 입력하세요: ";
    cin >> id;

    for (int i = 0; i < (int)viewerArray.size(); i++) {
        if (id == viewerArray[i].getID()) {
            char cmd = 0;
            while (!('1' <= cmd && cmd <= '3')) {
                cout << "등급: ";
                cout << "1) VIP 2) GOLD 3) SILVER\n";
                cin >> cmd;
            }

            if (cmd == '1') {
                viewerArray[i].setMembership("VIP");
            }
            else if (cmd == '2') {
                viewerArray[i].setMembership("GOLD");
            }
            else if (cmd == '3') {
                viewerArray[i].setMembership("SILVER");
            }

            viewMemberInfo();
            saveMemberInfo();
            break;
        }
    }
}

void System::printAllMovieInfo()
{
    for (int i = 0; i < (int)movieArray.size(); i++) {
        cout << "\t|------------------------------------------|" << endl;
        cout << "\t영화 제목: " << movieArray[i].getTitle() << endl;
        cout << "\t개봉년도: " << movieArray[i].getReleaseYear() << endl;
        cout << "\t감독: " << movieArray[i].getDirector() << endl;
        cout << "\t주연 배우: " << movieArray[i].getActor() << endl;
        cout << "\t가격: " << movieArray[i].getPrice() << endl;
        cout << "\t대여 상태: " << movieArray[i].getState() << endl;
        cout << endl;
    }

}


void System::saveAllMovieInfo()
{
    ofstream ofs("movies.txt");
    for (int j = 0; j < (int)movieArray.size(); j++) {
        ofs << movieArray[j].getTitle() << ',' << movieArray[j].getReleaseYear() << ',' << movieArray[j].getDirector() << ',' << movieArray[j].getActor() << ',' << movieArray[j].getPrice() << ',' << movieArray[j].getState() << endl;
    }
    ofs.close();
}


void System::viewMemberInfo()
{
    for (int i = 0; i < (int)viewerArray.size(); i++) {
        cout << "\t|------------------------------------------|" << endl;
        cout << "\t회원 이름: " << viewerArray[i].getName() << endl;
        cout << "\t아이디: " << viewerArray[i].getID() << endl;
        cout << "\t등급: " << viewerArray[i].getMembership() << endl;

        vector<string> getRentList = viewerArray[i].getRentList();

        if (getRentList.size() > 1) {
            cout << "\n\t<대여 목록>" << endl;
            cout << "\t";
            for (int j = 0; j < (int)getRentList.size(); j++) {
                cout << getRentList[j] << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
}

void System::viewMyInfo()
{
    for (int i = 0; i < (int)viewerArray.size(); i++) {
        if (viewerArray[loginIndex].getName() == viewerArray[i].getName()) {
            cout << "\t|------------------------------------------|" << endl;
            cout << "\t회원 이름: " << viewerArray[i].getName() << endl;
            cout << "\t아이디: " << viewerArray[i].getID() << endl;
            cout << "\t등급: " << viewerArray[i].getMembership() << endl;

            vector<string> getRentList = viewerArray[i].getRentList();

            if (getRentList.size() > 1) {
                cout << "\n\t<대여 목록>" << endl;
                cout << "\t";
                for (int j = 0; j < (int)getRentList.size(); j++) {
                    cout << getRentList[j] << " ";
                }
                cout << endl;
            }
            cout << endl;
        }
    }
    cout << "\t회원 정보를 수정하시겠습니까?(Y/N) " << endl;
    char cmd;
    cin >> cmd;

    if (cmd == 'y' || cmd == 'Y') {
        changeMyinfo();
    }
}

void System::changeMyinfo()  // 회원정보 수정 -> 구현 미완성
{
    ofstream ofs("user.txt");
    for (int i = 0; i < (int)viewerArray.size(); i++) {
        if (viewerArray[loginIndex].getName() == viewerArray[i].getName()) {
            cout << "\t이름을 입력하세요: ";
            string name;
            cin >> name;

            cout << "\t아이디를 입력하세요: ";
            string id;
            cin >> id;

            cout << "\t비밀번호를 입력하세요: ";
            string pwd;
            cin >> pwd;

            Viewer viewer;
            viewer.setName(name);
            viewer.setID(id);
            viewer.setPassword(pwd);

            saveMemberInfo();
        }
    }
    ofs.close();
}

void System::saveMemberInfo()
{
    ofstream ofs("user.txt");
    for (int j = 0; j < (int)viewerArray.size(); j++) {
        ofs << viewerArray[j].getName() << ',' << viewerArray[j].getID() << ',' << viewerArray[j].getPassword() << ',' << viewerArray[j].getMembership() << ',' << viewerArray[j].getRentList().size();

        vector<string> rentList = viewerArray[j].getRentList();
        for (int k = 0; k < (int)viewerArray[j].getRentList().size(); k++) {
            ofs << ',' << rentList[k];
        }
        ofs << endl;

    }

    ofs.close();
}

void System::searchMovie()
{
    printAllMovieInfo();
    cout << "검색할 영화 제목을 입력하세요 " << endl;
    getchar();
    string movieTitle;
    getline(cin, movieTitle, '\n');

    int i = 0;
    for (i = 0; i < (int)movieArray.size(); i++) {
        if (movieTitle == movieArray[i].getTitle()) {
            cout << "\t|------------------------------------------|" << endl;
            cout << "\t영화 제목: " << movieArray[i].getTitle() << endl;
            cout << "\t개봉년도: " << movieArray[i].getReleaseYear() << endl;
            cout << "\t감독: " << movieArray[i].getDirector() << endl;
            cout << "\t주연 배우: " << movieArray[i].getActor() << endl;
            cout << "\t가격: " << movieArray[i].getPrice() << endl;
            cout << "\t대여 상태: " << movieArray[i].getState() << endl;

            if (movieArray[i].getState() == 'y' || movieArray[i].getState() == 'Y') {

                string grade = viewerArray[loginIndex].getMembership();
                int price = movieArray[i].getPrice();

                // silver - 할인률 없음, gold - 10% 할인, vip - 30%할인
                if (grade == "SILVER") {
                    price = (int)(1 * (float)price);
                }
                else if (grade == "GOLD") {
                    price = (int)(0.9 * (float)price);
                }
                else if (grade == "VIP") {
                    price = (int)(0.7 * (float)price);
                }
                
                cout << "\n\t이름: " << viewerArray[loginIndex].getName() << " ID: " << viewerArray[loginIndex].getID() << endl;
                if (grade == "SILVER")
                    cout << "\t" << viewerArray[loginIndex].getMembership() << " 등급\n" << "\t가격: " << price;
                else if (grade == "GOLD")
                    cout << "\t" << viewerArray[loginIndex].getMembership() << " 등급 혜택이 적용되었습니다 - 할인률 10%\n" << "\t가격: " << price << endl;
                else if (grade == "VIP")
                    cout << "\t" << viewerArray[loginIndex].getMembership() << " 등급 혜택이 적용되었습니다 - 할인률 30%\n" << "\t가격: " << price << endl;

                cout << "\n이 영화를 대여하시겠습니까?(Y/N) " << endl;

                char cmd;
                cin >> cmd;

                if (cmd == 'y' || cmd == 'Y') {
                    viewerArray[loginIndex].lentMovie(movieArray[i].getTitle());
                    saveMemberInfo();
                    movieArray[i].setState('N');
                    printAllMovieInfo();
                    saveAllMovieInfo();
                }
            }
            else {
                cout << "\t이미 대여가 된 영화입니다." << endl;
            }
            break;
        }
    }

    if (i == (int)movieArray.size()) {
        cout << "해당 영화를 찾을 수 없습니다. " << endl;
    }
}

void System::returnMovie()
{
    vector<string> rentList = viewerArray[loginIndex].getRentList();

    if ((int)rentList.size() == 0) {
        cout << "\t대여한 영화가 없습니다." << endl;
    }
    else {

        cout << "\t<대여 영화 목록>" << endl << endl;
        for (int i = 0; i < (int)rentList.size(); i++) {
            cout << i << ") " << rentList[i] << endl;
        }
        cout << "\t반납할 영화 번호를 입력하세요 (0 ~ " << rentList.size() - 1 << ")" << endl;

        int rentIndex = 0;
        cin >> rentIndex;

        int i = 0;
        for (i = 0; i < (int)movieArray.size(); i++) {
            if (movieArray[i].getTitle() == rentList[rentIndex]) {
                movieArray[i].setState('Y');
                viewerArray[loginIndex].eraseRentMovie(rentIndex);
                saveMemberInfo();
                printAllMovieInfo();
                saveAllMovieInfo();
                break;
            }
        }
    }
}

void System::registerMember()
{
    cout << "\t이름을 입력하세요: ";
    string name;
    cin >> name;

    cout << "\t아이디를 입력하세요: ";
    string id;
    cin >> id;

    cout << "\t비밀번호를 입력하세요: ";
    string pwd;
    cin >> pwd;

    Viewer viewer;
    viewer.setName(name);
    viewer.setID(id);
    viewer.setPassword(pwd);
    viewer.setMembership("SILVER");  // 기본 등급 -> SILVER

    viewerArray.push_back(viewer);
    saveMemberInfo();
}

void System::run()
{
    int loginStatus = 0;
    while (true)
    {
        MainMenu();
        char mainCmd = 0;
        cin >> mainCmd;

        if (mainCmd == '1') {
            loginStatus = login();
            if (loginStatus == ADMIN) {
                while (true) {
                    AdminMenu();
                    char adminCmd = 0;
                    cin >> adminCmd;

                    if (adminCmd == '1') {
                        addMovie();
                    }
                    else if (adminCmd == '2') {
                        deleteMovie();
                    }
                    else if (adminCmd == '3') {
                        changeMembershipGrade();
                    }
                    else if (adminCmd == '4') {
                        printAllMovieInfo();
                    }
                    else if (adminCmd == '5') {
                        viewMemberInfo();
                    }
                    else if (adminCmd == '6') {
                        break;
                    }
                }
            }
            else if (loginStatus == VIEWER) {
                while (true) {
                    Menu();
                    char viewerCmd = 0;
                    cin >> viewerCmd;

                    if (viewerCmd == '1') {
                        viewMyInfo();
                    }
                    else if (viewerCmd == '2') {
                        searchMovie();
                    }
                    else if (viewerCmd == '3') {
                        returnMovie();
                    }
                    else if (viewerCmd == '4') {
                        break;
                    }
                }
            }
        }
        else if (mainCmd == '2') {
            registerMember();
        }
    }

}

System::~System()
{

}

// Movie ########################################
Movie::Movie() 
{

}

string Movie::getTitle()
{
    return title;
}

void Movie::setTitle(string s)
{
    this->title = s;
}

string Movie::getDirector()
{
    return director;
}

void Movie::setDirector(string s)
{
    this->director = s;
}

int Movie::getReleaseYear()
{
    return releaseYear;
}

void Movie::setReleaseYear(int i)
{
    this->releaseYear = i;
}

string Movie::getActor()
{
    return actor;
}

void Movie::setActor(string s)
{
    this->actor = s;
}
void Movie::deleteActor(int i)
{
    this->actor.erase(actor.begin() + i);
}

int Movie::getPrice()
{
    return price;
}
void Movie::setPrice(int i)
{
    this->price = i;
}

void Movie::setState(char state)
{
    this->state = state;
}

char Movie::getState()
{
    return this->state;
}

bool Movie::operator==(const Movie& arg)
{
    return  this->getTitle() == arg.title;
}
// User ########################################
User::User() 
{

}

User::User(string name, string uid, string password)
{
    this->name = name;
    this->uid = uid;
    this->password = password;
}

void User::setID(string id)
{
    this->uid = id;
}

void User::setName(string name)
{
    this->name = name;
}

string User::getName()
{
    return name;
}

string User::getPassword()
{
    return password;
}
string User::getID()
{
	return uid;
}

void User::setPassword(string pw) 
{
	this->password = pw;
}

bool User::isPWCorrect(string pw) 
{
    return true;
}

string User::getMemberData() 
{
	return uid + "," + password;
}

User::~User() {}

// Viewer ########################################
Viewer::Viewer(string name, string uid, string password, string membership) :User(name, uid, password)
{
    this->membership = membership;
}

void Viewer::setMembership(string memberShip)
{
    this->membership = memberShip;
}

string Viewer::getMembership()
{
    return this->membership;
}

vector<string> Viewer::getRentList()
{
    return lentMovieList;
}
