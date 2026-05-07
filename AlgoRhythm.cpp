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
        int min=seconds/60000;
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
    string getQueueFile() {
        return "users-"+ name+ "-queue.txt";
    }

    string getHistoryFile() {
        return "users-"+ name+ "-history.txt";
    }

    string getPlaylistFile() {
        return "users-"+ name+ "-playlist.txt";
    }
};

class HistoryStack {
private:
    vector<Track*> st;

public:
    void push(Track* t){
        st.push_back(t);
    }
    void clear(){
        st.clear();
    }
    void pop(){
        if(st.empty()){
            cout<<"History is empty!"<<endl;
            return;
        }
        st.pop_back();
    }

    Track* top(){
        if(st.empty()){
            return NULL;
        };
        return st.back();
    }

    bool empty(){
        return st.empty();
    }

    void display(){
        cout<<"\n=== HISTORY ===\n";
        for(int i = st.size()-1; i >= 0; i--){
            cout<<st[i]->getTitle()<<"\n";
        }
    }

    vector<Track*> getAll(){
        return st;
    }
};

class SongQueue {
private:
    vector<Track*> q;
public:
    void enqueue(Track* t){
        q.push_back(t);
    }
    void dequeue(){
        if(q.empty()){
            cout<<"Queue is empty!\n";
            return;
        }
        q.erase(q.begin());
    }
    Track* front(){
        if(q.empty()){
            return NULL;
        }
        return q.front();
    }
    bool empty(){
        return q.empty();
    }
    void display(){
        cout<<"\n=== QUEUE ===\n";
        for(int i=0; i<q.size(); i++){
            cout<<i+1<<". "<<q[i]->getTitle()<<endl;
        }
    }

    vector<Track*> getAll(){
        return q;
    }
};

struct Node {
    Track* data;
    Node* next;

    Node(Track* t){
        data=t;
        next=NULL;
    }
};

class Playlist {
private:
    Node* head;

public:
    Playlist(){
        head=NULL;
    }
    Node* getHead(){
        return head;
    }
    void add(Track* t){
        Node* n=new Node(t);

        if(!head){
            head=n;
            return;
        }

        Node* temp=head;
        while(temp->next){
            temp=temp->next;
        }
        temp->next=n;
    }

    void display(){
        cout<<"\n=== PLAYLIST ===\n";

        if(!head){
            cout<<"Empty playlist!\n";
            return;
        }

        Node* temp = head;
        int i=1;

        while(temp){
            cout<<i++<<". "<<temp->data->getTitle()<<endl;
            temp=temp->next;
        }
    }
};

struct PlaylistNode {
    string name;
    Playlist* playlist;
    PlaylistNode* next;

    PlaylistNode(string n, Playlist* p){
        name=n;
        playlist=p;
        next=NULL;
    }
};

class PlaylistHashTable {
private:
    static const int SIZE=10;

    int hashFunc(string key){
        int hash=0;
        for(char c: key){
            hash+=c;
        }
        return hash%SIZE;
    }

public:
    PlaylistNode* table[SIZE];
    PlaylistHashTable(){
        for(int i=0; i<SIZE; i++){
            table[i] = NULL;
        }
    }
        
        Playlist* get(string name){
        int idx=hashFunc(name);
        PlaylistNode* temp=table[idx];
        while(temp){
            if(temp->name==name){
                return temp->playlist;
            }
            temp=temp->next;
        }
        return NULL;
    }
        void display(){
        cout << "\n=== PLAYLISTS ===\n";
        for(int i=0; i<SIZE; i++){
            PlaylistNode* temp=table[i];

            while(temp){
                cout<<"- "<<temp->name<<endl;
                temp=temp->next;
            }
        }
    }
    void insert(string name){
        if(get(name) != NULL){
            return; 
        }
        int idx=hashFunc(name);
        Playlist* p=new Playlist();
        PlaylistNode* node = new PlaylistNode(name, p);
        if(!table[idx]){
            table[idx]=node;
        }
        else{
            PlaylistNode* temp=table[idx];
            while(temp->next){
                temp=temp->next;
            }
            temp->next=node;
        }
    }
};

SongQueue playQueue;
HistoryStack history;
PlaylistHashTable playlistTable;

void playTrack(Track* t){
    if(!t){
        return;
    }
    t->play();              
    t->display();           
    history.push(t);        
}

void playPlaylist(Playlist& p){
    Node* temp=p.getHead();
    while(temp){
        playTrack(temp->data);
        temp=temp->next;
    }
}

void createUserFile(User &u){
    ofstream file(u.filename, ios::app);
    file.close();
}

vector<Track*>tracks;

bool comparePopularity(Track* a, Track* b){
    return a->getPopularity()>b->getPopularity();
}

void merge(vector<Track*>& arr, int left, int mid, int right){
    int n1=mid-left+1;
    int n2=right-mid;
    vector<Track*> L(n1);
    vector<Track*> R(n2);
    for(int i=0; i<n1; i++)
        L[i]=arr[left+i];
    for(int j=0; j<n2; j++)
        R[j]=arr[mid+1+j];
    int i=0;
    int j=0;
    int k=left;
    while(i<n1&&j<n2){
        if(comparePopularity(L[i], R[j])){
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
        cout<<"No songs loaded!"<<endl;
        return;
    }
    mergeSort(tracks, 0, tracks.size()-1);
    cout<<"\n=== Trending Songs ===\n";
    for(int i=0; i<10&&i<tracks.size(); i++){
        cout<<i+1<<". "<<tracks[i]->getTitle()<<" by "<<tracks[i]->getBy()<<" | Popularity: "<<tracks[i]->getPopularity()<<endl;
    }
}

vector<int> buildLPS(string pattern){
    int n=pattern.size();
    vector<int> lps(n, 0);

    int len=0;
    int i=1;

    while(i<n){
        if(pattern[i]==pattern[len]){
            len++;
            lps[i]=len;
            i++;
        }
        else{
            if(len!=0){
                len=lps[len-1];
            }
            else{
                lps[i]=0;
                i++;
            }
        }
    }
    return lps;
}

bool kmpSearch(string text, string pattern){
    int n=text.size();
    int m=pattern.size();

    vector<int> lps=buildLPS(pattern);
    int i=0;
    int j=0; 

    while(i<n){
        if(tolower(text[i])==tolower(pattern[j])){
            i++;
            j++;
        }
        if(j == m){
            return true; 
        }
        else if(i<n&&tolower(text[i])!=tolower(pattern[j])){
            if(j!=0){
                j=lps[j - 1];
            }
            else{
                i++;
            }
        }
    }
    return false;
}

void searchSong(vector<Track*>& tracks){
    string pattern;
    cin.ignore();
    cout<<"Enter keyword: ";
    getline(cin, pattern);
    bool found=false;
    cout<<"\n=== SEARCH RESULTS ===\n";
    for(auto t : tracks){
        if(t->getTitle()==pattern){
            t->display();
            cout << "-------------------\n";
            found = true;
        }
    }
    if(!found){
        for(auto t : tracks){
            if(kmpSearch(t->getTitle(), pattern)){
                t->display();
                cout<<"-------------------"<<endl;
                found=true;
            }
        }
    }
    if(!found){
        cout<<"No matching songs found!"<<endl;
    }
}

void saveQueue(User &u){
    ofstream file(u.getQueueFile());

    vector<Track*> data=playQueue.getAll();

    for(auto t: data){
        file<<t->getTitle()<<endl;
    }
}

void loadQueue(User &u){
    ifstream file(u.getQueueFile());
    string title;

    while(getline(file, title)){
        for(auto t: tracks){
            if(t->getTitle()==title){
                playQueue.enqueue(t);
                break;
            }
        }
    }
}

void saveHistory(User &u){
    ofstream file(u.getHistoryFile());

    vector<Track*> data=history.getAll();

    for(auto t: data){
        file<<t->getTitle()<<endl;
    }
}

void loadHistory(User &u){
    ifstream file(u.getHistoryFile());
    string title;

    while(getline(file, title)){
        for(auto t: tracks){
            if(t->getTitle()==title){
                history.push(t);
                break;
            }
        }
    }
}

void loadPlaylist(User &u){
    ifstream file(u.getPlaylistFile());
    string line;

    Playlist* current=NULL;

    while(getline(file, line)){
        if(line.find("playlist:")==0){
            string name=line.substr(9);
            playlistTable.insert(name);
            current=playlistTable.get(name);
        }
        else if(!line.empty()&&current){
            for(auto t: tracks){
                if(t->getTitle()==line){
                    current->add(t);
                    break;
                }
            }
        }
    }
}

void savePlaylist(User &u){
    ofstream file(u.getPlaylistFile());

    for(int i=0; i<10; i++){
        PlaylistNode* temp=playlistTable.table[i];

        while(temp){
            file<<"playlist:"<<temp->name<<endl;

            Node* n=temp->playlist->getHead();
            while(n){
                file<<n->data->getTitle()<<endl;
                n=n->next;
            }
            temp=temp->next;
        }
    }
}

void clearHistoryFile(User &u){
    ofstream file(u.getHistoryFile(), ios::trunc);
    file.close();
}

Track* getMostPlayedFromHistory(vector<Track*>& historyData){
    if(historyData.empty()){
        return NULL;
    }

    Track* best=NULL;
    int maxCount=0;

    for(int i=0; i<historyData.size(); i++){
        int count=0;

        for(int j=0; j<historyData.size(); j++){
            if(historyData[i]==historyData[j]){
                count++;
            }
        }
        if(count>maxCount){
            maxCount=count;
            best=historyData[i];
        }
    }
    return best;
}

void showAccount(User &u){
    cout<<"\n=== ACCOUNT DETAILS ===\n";
    cout<<"Username: "<< u.name<<"\n";
    cout<<"\n--- Current Queue ---\n";
    vector<Track*> q=playQueue.getAll();
    if(q.empty()){
        cout << "Queue is empty\n";
    } 
    else{
        for(int i=0; i<q.size(); i++){
            cout<<i+1<< ". "<<q[i]->getTitle()<<endl;
        }
    }
    cout<<"\n--- Most Played ---\n";
    vector<Track*> h=history.getAll();
    Track* best=getMostPlayedFromHistory(h);
    if(!best){
        cout<<"No history yet"<<endl;
    } 
    else{
        cout<<best->getTitle()<<endl;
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

string toLowerStr(string s){
    for(char &c: s){
        c=tolower(c);
    }
    return s;
}

void mainMenu(User &user){
    int ch;
    while(true){
        cout<<"\nHello "<<user.name<<" welcome to AlgoRhythm\n";
        cout<<"---------------------------\n";
        cout<<"1. Play most recent song\n";
        cout<<"2. Play queue\n";
        cout<<"3. Add song to queue\n";
        cout<<"4. Create playlist\n";
        cout<<"5. Add song to playlist\n";
        cout<<"6. Play playlist\n";
        cout<<"7. View Trending Songs\n";
        cout<<"8. Search song\n";
        cout<<"9. Account details\n";
        cout<<"10. View Playlist\n";
        cout<<"11. View History\n";
        cout<<"12. Clear History\n";
        cout<<"13. Exit\n";
        cout<<"Enter choice: ";
        cin>>ch;
        switch(ch){
            case 1:
            {
                Track* t=history.top();
                if(!t){
                    cout<<"No history available!"<<endl;
                    break;
                }
                playTrack(t);
            }
            break;

            case 2:{
                if(playQueue.empty()){
                    cout<<"Queue is empty!\n";
                    break;
                }
                cout<<"Playing from queue...\n";
                Track* t=playQueue.front();
                playTrack(t);
                saveHistory(user);   
                playQueue.dequeue();
                break;
            }

            case 3:
            {
                cin.ignore();
                string name;
                cout<<"Enter song name (or keyword): ";
                getline(cin, name);
                bool found=false;
                for(auto t: tracks){
                    if(toLowerStr(t->getTitle())==toLowerStr(name)){
                        playQueue.enqueue(t);
                        cout<<"Added to queue!"<<endl;        
                        found=true;
                        break;
                    }
                }
                if(!found){
                    for(auto t: tracks){
                        if(kmpSearch(t->getTitle(), name)){
                            playQueue.enqueue(t);
                            cout<<"Added to queue!"<<endl;
                            found=true;
                            break;
                        }
                    }
                }
                if(!found){
                    cout<<"No matching songs found!"<<endl;
                }
            }
            break;

            case 4:
            {
                cin.ignore();
                string name;
                cout << "Enter playlist name: ";
                getline(cin, name);
                if(playlistTable.get(name)!=NULL){
                    cout<<"Playlist already exists!"<<endl;
                } 
                else{
                    playlistTable.insert(name);
                    cout<<"Playlist created!"<<endl;
                }
            }
            break;

            case 5:
            {
                cin.ignore();
                string pname;
                cout << "Enter playlist name: ";
                getline(cin, pname);
                Playlist* p=playlistTable.get(pname);
                if(!p){
                    cout<<"Playlist not found!"<<endl;
                    break;
                }
                string song;
                cout << "Enter song name (or keyword): ";
                getline(cin, song);
                bool found=false;
                for(auto t: tracks){
                    if(kmpSearch(t->getTitle(), song)){
                        p->add(t);
                        cout<<"Added to playlist!"<<endl;
                        found=true;
                        break;
                    }
                }
                if(!found){
                    cout<<"Song not found!"<<endl;
                }
            }
            break;

            case 6:
            {
                cin.ignore();
                string name;
                cout<<"Enter playlist name: ";
                getline(cin, name);
                Playlist* p=playlistTable.get(name);
                if(!p){
                    cout << "Playlist not found!\n";
                } 
                else if(p->getHead()==NULL){
                    cout << "Playlist is empty!\n";
                } 
                else{
                    cout<<"Playing playlist: "<<name<<endl;
                    playPlaylist(*p);
                }
            }
            break;

            case 7:
                showTrendingSongs(tracks);
                break;

            case 8:
                searchSong(tracks);
                break;

            case 9:
                showAccount(user);
                break;

            case 10:
            {
                cin.ignore();
                string name;
                cout<<"Enter playlist name: ";
                getline(cin, name);
                Playlist* p = playlistTable.get(name);
                if(!p){
                    cout<<"Playlist not found!"<<endl;
                } 
                else{
                    p->display();
                }
            }
            break;

            case 11:
                history.display();
                break;

            case 12:
            {
                history.clear();
                clearHistoryFile(user);
                cout << "History cleared permanently!\n";
            }
            break;

            case 13:
                cout<<"Exiting AlgoRhythm..."<<endl;
                saveQueue(user);
                saveHistory(user);
                savePlaylist(user);
                return;

            default:
                cout<<"Invalid choice"<<endl;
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
                    loadQueue(currentUser);
                    loadHistory(currentUser);
                    loadPlaylist(currentUser);
                    mainMenu(currentUser);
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
