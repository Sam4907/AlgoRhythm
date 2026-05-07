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
    int popularity;
    int playCount;
public:
    Track(int d, string t, string b, int i, string g, int c):duration(d), title(t), by(b), id(i), genre(g), popularity(c), playCount(0){}
    virtual void display()=0;
    virtual void play(){
        playCount++;
    }
    string formatDuration(int seconds){
        int min=seconds/60;
        int sec=seconds%60;
        if(sec<10){
            return to_string(min)+":0"+to_string(sec);
        }
        return to_string(min)+":"+to_string(sec);
    }
    string getDuration(){
        return formatDuration(duration);
    }
    int getDurationSeconds(){
        return duration;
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
    int getPopularity(){
        return popularity;
    }
    int getPlayCount(){
        return playCount;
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

bool comparePopularity(Track* a, Track* b){
    return a->getPopularity() > b->getPopularity();
}

void merge(vector<Track*>& arr, int left, int mid, int right){
    int n1=mid-left+1;
    int n2=right-mid;
    vector<Track*> L(n1);
    vector<Track*> R(n2);
    for(int i=0;i<n1;i++)
        L[i]=arr[left+i];
    for(int j=0;j<n2;j++)
        R[j]=arr[mid+1+j];
    int i=0;
    int j=0;
    int k=left;
    while(i<n1 && j<n2){
        if(comparePopularity(L[i],R[j])){
            arr[k]=L[i];
            i++;
        }
        else{
            arr[k]=R[j];
            j++;
        }
        k++;
    }
    while(i<n1){
        arr[k]=L[i];
        i++;
        k++;
    }
    while(j<n2){
        arr[k]=R[j];
        j++;
        k++;
    }
}

void mergeSort(vector<Track*>& arr, int left, int right){
    if(left>=right){
        return;
    }
    int mid=left+(right-left)/2;
    mergeSort(arr,left,mid);
    mergeSort(arr,mid+1,right);
    merge(arr,left,mid,right);
}

void showTrendingSongs(vector<Track*>& tracks){
    if(tracks.empty()){
        cout<<"No songs loaded!\n";
        return;
    }
    mergeSort(tracks, 0, tracks.size()-1);
    cout<<"\n=== Trending Songs ===\n";
    for(int i=0;i<10 && i<tracks.size();i++){
        cout<<i+1<<". "
            <<tracks[i]->getTitle()
            <<" by "
            <<tracks[i]->getBy()
            <<" | Popularity: "
            <<tracks[i]->getPopularity()
            <<endl;
    }
}

void searchSong(vector<Track*>& tracks){
    string name;
    cin.ignore();
    cout<<"Enter song title: ";
    getline(cin,name);
    bool found=false;
    for(auto t:tracks){
        if(t->getTitle()==name){
            cout<<"\nSong found!\n";
            t->display();
            found=true;
            break;
        }
    }
    if(!found){
        cout<<"Song not found!\n";
    }
}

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

void loadFromFile(vector<Track*>& tracks){
    ifstream file("tracks_clean.txt");
    if(!file.is_open()){
        cout<<"Error opening file!\n";
        return;
    }
    string line;
    while(getline(file,line)){
        if(line.empty())
            continue;
        stringstream ss(line);
        string id;
        string title;
        string artist;
        string genre;
        string album;
        string temp;
        int popularity;
        int duration;
        float danceability;
        float energy;
        float acousticness;
        float tempo;
        getline(ss,id,'|');
        getline(ss,title,'|');
        getline(ss,artist,'|');
        getline(ss,genre,'|');
        getline(ss,temp,'|');
        popularity=safeStoi(temp);
        getline(ss,album,'|');
        getline(ss,temp,'|');
        danceability=safeStof(temp);
        getline(ss,temp,'|');
        energy=safeStof(temp);
        getline(ss,temp,'|');
        acousticness=safeStof(temp);
        getline(ss,temp,'|');
        tempo=safeStof(temp);
        getline(ss,temp,'|');
        duration=safeStoi(temp);
        tracks.push_back(
            new Song(
                duration,
                title,
                artist,
                tracks.size()+1,
                genre,
                popularity,
                album
            )
        );
    }

    file.close();

    cout<<"Loaded "<<tracks.size()<<" tracks.\n";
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
        cout<<"6.Sort songs\n";
        cout<<"7.Search song\n";
        cout<<"8.Account details\n";
        cout<<"9.Exit\n";
        cout<<"Enter choice: ";
        cin>>ch;
        switch(ch){
            case 1:
                cout<<"Playing most recent song...\n";
                // TODO: user history logic
                break;
            case 2:
                cout<<"Adding song to queue...\n";
                // TODO: queue 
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
                showTrendingSongs(tracks);
                break;
            case 7:
                searchSong(tracks);
                break;
            case 8:
                cout<<"Account details coming soon...\n";
                break;
            case 9:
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
    loadFromFile(tracks);
    authMenu();
    for(auto t: tracks){
        delete t;
    }
    tracks.clear();
    return 0;
}
