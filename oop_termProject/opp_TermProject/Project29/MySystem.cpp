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
        cerr << "fail to open file" << endl;
        exit(1);
    }
}

void System::MainMenu()
{
    cout << "\t<Main Menu>" << endl;
    cout << "\t1) Login " << endl;
    cout << "\t2) Join membership " << endl;
    cout << endl;
}

void System::AdminMenu()
{
    cout << "\n\t<Admin Menu>" << endl;
    cout << "\t1) Add movie " << endl;
    cout << "\t2) Delete movie " << endl;
    cout << "\t3) Modify membership grade " << endl;
    cout << "\t4) Print all movie " << endl;
    cout << "\t5) Print all member " << endl;
    cout << "\t6) Move to main menu " << endl;
    cout << endl;
}

void System::Menu()
{
    cout << "\n\t<Viewer Menu> logined id: " << viewerArray[loginIndex].getID() << endl;
    cout << "\t1) View member info " << endl;
    cout << "\t2) Search movie " << endl;
    cout << "\t3) Return movie " << endl;
    cout << "\t4) Move to main menu " << endl;
    cout << endl;
}

const int ADMIN = 1;
const int VIEWER = 2;
int System::login()
{
    string id;
    string password;
    cout << "\tinput id: ";
    cin >> id;

    cout << "\tinput password: ";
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

    fstream iosReview("review.txt");
    fileCheck(iosReview);  //리뷰 파일 읽기 객체 생성

    vector<vector<string>> moviesInfo;
    vector<vector<string>> viewerInfo;
    vector<vector<string>> reviewInfo;

    initObject(iosMovie, moviesInfo);
    initObject(iosUser, viewerInfo);
    initObject(iosReview, reviewInfo);

    for (int i = 0; i < (int)reviewInfo.size(); i++) {
        vector<string>& arg = reviewInfo[i];
        Review review;

        review.setIndex(stoi(arg[0]));
        review.setMovie(arg[1]);
        review.setUser(arg[2]);
        review.setRate(stoi(arg[3]));
        review.setContent(arg[4]);

        reviewArray.push_back(review);
    }

    for (int i = 0; i < (int)moviesInfo.size(); i++) {
        vector<string>& arg = moviesInfo[i];
        Movie movie;
        movie.setTitle(arg[0]);
        movie.setReleaseYear(atoi(arg[1].c_str()));
        movie.setDirector(arg[2]);
        movie.setActor(arg[3]);
        movie.setPrice(atoi(arg[4].c_str()));
        movie.setState(arg[5][0]);
        
        int reviewList = atoi(arg[6].c_str());
        vector<int> reviewIndex = movie.getReviewIndex();
        for (int k = 0; k < reviewList; k++) {
            reviewIndex.push_back(stoi(arg[6 + k]));
        }
        movie.setReviewIndex(reviewIndex);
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

    cout << "/////////////////////////////" << endl << endl;

    for (int i = 0; i < (int)reviewInfo.size(); i++) {
        vector<string>& arg = reviewInfo[i];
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
    cout << "\tinput movie title: ";
    getline(cin, title, '\n');

    cout << "\tinput releaseYear: ";
    cin >> releaseYear;

    getchar();
    cout << "\tinput director: ";
    getline(cin, director, '\n');

    cout << "\tinput actor: ";
    getline(cin, actor, '\n');

    cout << "\tinput price: ";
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
    cout << "\tinput movie name for delete: ";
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
        cout << "\tmovie is not exist" << endl;
    }
}

void System::changeMembershipGrade()
{
    string id;
    cout << "\tinput user id: ";
    cin >> id;

    for (int i = 0; i < (int)viewerArray.size(); i++) {
        if (id == viewerArray[i].getID()) {
            char cmd = 0;
            while (!('1' <= cmd && cmd <= '3')) {
                cout << "select: ";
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
        cout << "\tmovie title: " << movieArray[i].getTitle() << endl;
        cout << "\tmovie release year: " << movieArray[i].getReleaseYear() << endl;
        cout << "\tmovie director: " << movieArray[i].getDirector() << endl;
        cout << "\tmovie actor: " << movieArray[i].getActor() << endl;
        cout << "\tmovie price: " << movieArray[i].getPrice() << endl;
        cout << "\tmovie borrowed: " << movieArray[i].getState() << endl;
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
        cout << "\tuser name: " << viewerArray[i].getName() << endl;
        cout << "\tuser id: " << viewerArray[i].getID() << endl;
        cout << "\tuser grade: " << viewerArray[i].getMembership() << endl;

        vector<string> getRentList = viewerArray[i].getRentList();

        if (getRentList.size() > 1) {
            cout << "\n\t<Rent List>" << endl;
            cout << "\t";
            for (int j = 0; j < (int)getRentList.size(); j++) {
                cout << getRentList[j] << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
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
    cout << "input search movie title " << endl;
    getchar();
    string movieTitle;
    getline(cin, movieTitle, '\n');

    int i = 0;
    for (i = 0; i < (int)movieArray.size(); i++) {
        if (movieTitle == movieArray[i].getTitle()) {
            cout << "\t|------------------------------------------|" << endl;
            cout << "\tmovie title: " << movieArray[i].getTitle() << endl;
            cout << "\tmovie release year: " << movieArray[i].getReleaseYear() << endl;
            cout << "\tmovie director: " << movieArray[i].getDirector() << endl;
            cout << "\tmovie actor: " << movieArray[i].getActor() << endl;
            cout << "\tmovie price: " << movieArray[i].getPrice() << endl;
            cout << "\tmovie borrowed: " << movieArray[i].getState() << endl;

            if (movieArray[i].getState() == 'y' || movieArray[i].getState() == 'Y') {

                cout << "\tborrow this movie? " << endl;
                string grade = viewerArray[loginIndex].getMembership();
                int price = movieArray[i].getPrice();

                if (grade == "SILVER") {
                    price = (int)(0.9 * (float)price);
                }
                else if (grade == "GOLD") {
                    price = (int)(0.8 * (float)price);
                }
                else if (grade == "VIP") {
                    price = (int)(0.7 * (float)price);
                }
                
                cout << "\tName: " << viewerArray[loginIndex].getName() << " ID: " << viewerArray[loginIndex].getID() << " Grade: " << viewerArray[loginIndex].getMembership() << " Price: " << price;
                cout << " select: Y or N: ";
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
                cout << "\tborrow is not possible" << endl;
            }
            break;
        }
    }

    if (i == (int)movieArray.size()) {
        cout << "not found movie " << endl;
    }
}


void System::returnMovie()
{
    vector<string> rentList = viewerArray[loginIndex].getRentList();

    if ((int)rentList.size() == 0) {
        cout << "\trent movie is not exist\n" << endl;
    }
    else {

        cout << "\t<Rent Movie List>" << endl << endl;
        for (int i = 0; i < (int)rentList.size(); i++) {
            cout << i << ") " << rentList[i] << endl;
        }
        cout << "\tselect rent movie (0 ~ " << rentList.size() - 1 << ")" << endl;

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
    cout << "\tinput name: ";
    string name;
    cin >> name;

    cout << "\tinput id: ";
    string id;
    cin >> id;

    cout << "\tinput password: ";
    string pwd;
    cin >> pwd;

    Viewer viewer;
    viewer.setName(name);
    viewer.setID(id);
    viewer.setPassword(pwd);
    viewer.setMembership("SILVER");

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
                        viewMemberInfo();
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

vector<int> Movie::getReviewIndex() {
    return this->reviewIndex;
}

void Movie::setReviewIndex(vector<int> v) {
    this->reviewIndex = v;
}


double Movie::getAverageRate() {
    double avg = 0;
    for (auto& v : this->getReviewIndex()) {
        // 이 곳에 시스템을 통해 리뷰 벡터를 가져오는 함수 소환할 것
        // 함수는 라인에서 첫번째(0번째 인덱스)를 읽어 인덱스를 판단하고 리뷰를 배열화한 후 전부 더해 리턴함.
    }
    return avg;
}



bool Movie::operator==(const Movie& arg)
{
    return  this->getTitle() == arg.title;
}





// Review ######################################

Review::Review() {

}

int Review::getIndex() {
    return this->index;
}

void Review::setIndex(int i) {
    this->index = i;
}

int Review::getRate() {
    return this->rate;
}

void Review::setRate(int n) {
    this->rate = n;
}

string Review::getMovie() {
    return this->movie;
}
void Review::setMovie(string s) {
    this->movie = s;
}

string Review::getUser() {
    return this->user;
}

void Review::setUser(string s) {
    this->user = s;
}

string Review::getContent() {
    return this->content;
}

void Review::setContent(string s) {
    this->content=s;
}

bool Review::operator+(const Review& arg)
{
    return  this->getRate() + arg.rate;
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
