#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

class Track{
private:
    int duration;
    string title;
    string by;
    int id;
    string genre;
    int count;
public:
    Track(int d, string t, string b, int i, string g, int c):duration(d), title(t), by(b), id(i), genre(g), count(c){}
    virtual void display()=0;
    virtual void play(){
        count++;
    }
    string formatDuration(int seconds){
        int min=seconds/60000;
        int sec=seconds%60;
        return to_string(min)+":"+to_string(sec);
    }
    string getDuration(){
        return formatDuration(duration);
    }
    string getTitle(){
        return title;
    }
    string getBy(){
        return by;
    }
    int getId(){
        return id;
    }
    string getGenre(){
        return genre;
    }
    int getCount(){
        return count;
    }
    virtual ~Track(){}
};

class Song: public Track{
    string album;
public: 
    Song(int d, string t, string b, int i, string g, int c, string a):Track(d, t, b, i, g, c), album(a){}
    string getAlbum(){
        return album;
    }
    void display() override{
        cout<<"Now playing: "<<endl;
        cout<<getTitle()<<endl;
        cout<<"Album: "<<getAlbum()<<endl;
        cout<<"Artist: "<<getBy()<<endl;
        cout<<"Duration: "<<getDuration()<<endl;
    }
};

class Podcast: public Track{
    string show;
public: 
    Podcast(int d, string t, string b, int i, string g, int c, string s):Track(d, t, b, i, g, c), show(s){}
    string getShow(){
        return show;
    }
    void display() override{
        cout<<"Now playing: "<<endl;
        cout<<getTitle()<<" on "<<getShow()<<" by "<<getBy()<<endl;
        cout<<getDuration();
    }
};

class User{
public:
    string name;
    string filename;
    User(string n){
        name=n;
        filename="users-"+n+".txt";
    }
};

void createUserFile(User &u){
    ofstream file(u.filename, ios::app);
    file.close();
}

vector<Track*>tracks;

int safeStoi(string s){
    try{
        if(s.empty()){
            return 0;
        }
        return stoi(s);
    } 
    catch(...){
        return 0;
    }
}

float safeStof(string s){
    try{
        if(s.empty()){
            return 0.0f;
        }
        return stof(s);
    } 
    catch(...){
        return 0.0f;
    }
}

void loadFromFile(vector<Track*>& tracks) {
    ifstream file("tracks_clean.txt");
    if(!file.is_open()){
        cout<<"Error opening file!\n";
        return;
    }
    string line;
    while(getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string temp;
        string id, title, artist, genre, album;
        int popularity, duration;
        float danceability, energy, acousticness, tempo;
        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, artist, '|');
        getline(ss, temp, '|'); 
        popularity=safeStoi(temp);
        getline(ss, genre, '|');
        getline(ss, album, '|');
        getline(ss, temp, '|'); 
        danceability=safeStof(temp);
        getline(ss, temp, '|'); 
        energy=stof(temp);
        getline(ss, temp, '|'); 
        acousticness=safeStof(temp);
        getline(ss, temp, '|'); 
        tempo=stof(temp);
        getline(ss, temp, '|'); 
        duration=safeStoi(temp);
        int intID=safeStoi(id);
        tracks.push_back(
            new Song(
                duration,
                title,
                artist,
                intID,
                genre,
                popularity, 
                album
            )
        );
    }
    file.close();
}

bool userExists(string username){
    ifstream file("users-auth.txt");
    string u,p;
    while(file>>u>>p){
        if(u==username){
            return true;
        }
    }
    return false;
}

bool checkPassword(string username,string password){
    ifstream file("users-auth.txt");
    string u, p;
    while(file>>u>>p){
        if(u==username){
            return p==password;
        }
    }
    return false;
}

bool login(string username,string password){
    if(!userExists(username)){
        cout<<"User does not exist!\n";
        return false;
    }
    if(checkPassword(username,password)){
        cout<<"Login successful!\n";
        return true;
    }
    cout<<"Wrong password!\n";
    return false;
}

void createAccount(){
    string u,p;
    cout<<"=== CREATE ACCOUNT ===\n";
    cout<<"Username:";
    cin>>u;
    if(userExists(u)){
        cout<<"User already exists!\n";
        return;
    }
    cout<<"Password:";
    cin>>p;
    ofstream file("users-auth.txt",ios::app);
    file<<u<<" "<<p<<"\n";
    file.close();
    cout<<"Account created successfully!\n";
}

void mainMenu(string username){
    int ch;
    while(true){
        cout<<"\nHello "<<username<<" welcome to AlgoRhythm\n";
        cout<<"---------------------------\n";
        cout<<"1.Play most recent song\n";
        cout<<"2.Add song to queue\n";
        cout<<"3.Create playlist\n";
        cout<<"4.Add song to playlist\n";
        cout<<"5.Play playlist\n";
        cout<<"6.Account details (coming soon)\n";
        cout<<"7.Exit\n";
        cout<<"Enter choice: ";
        cin>>ch;
        switch(ch){
            case 1:
                cout<<"Playing most recent song...\n";
                // TODO: user history logic
                break;
            case 2:
                cout<<"Adding song to queue...\n";
                // TODO: queue (Level 3)
                break;
            case 3:
                cout<<"Creating playlist...\n";
                // TODO: playlist creation
                break;
            case 4:
                cout<<"Adding song to playlist...\n";
                // TODO: playlist insert
                break;
            case 5:
                cout<<"Playing playlist...\n";
                // TODO: playlist traversal
                break;
            case 6:
                cout<<"Account details coming soon...\n";
                // future: graphs/maps
                break;
            case 7:
                cout<<"Exiting AlgoRhythm...\n";
                return;
            default:
                cout<<"Invalid choice\n";
        }
    }
}

void authMenu(){
    int ch;
    while(true){
        cout<<"\n=== AUTH MENU ===\n";
        cout<<"1.Login\n2.Create Account\n3.Exit\n";
        cout<<"Enter choice: ";
        cin>>ch;
        if(ch==1){
            string u,p;
            int attempts=3;
            cout<<"Username: ";
            cin>>u;
            if(!userExists(u)){
                cout<<"No user found!\n";
                continue;
            }
            while(attempts--){
                cout<<"Password: ";
                cin>>p;
                if(checkPassword(u,p)){
                    cout<<"Login successful!\n";
                    User currentUser(u);
                    createUserFile(currentUser);
                    mainMenu(currentUser.name);
                    return;
                }
                cout<<"Wrong password! Attempts left:"<<attempts<<"\n";
            }
            cout<<"Account locked!\n";
        }
        else if(ch==2){
            createAccount();
        }
        else if(ch==3){
            exit(0);
        }
    }
}

int main(){
    authMenu();
    loadFromFile(tracks);
    for(auto t:tracks){
        delete t;
    }
    tracks.clear();
    return 0;
}