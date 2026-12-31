/* Library Management System - Compact (≤500 lines)
   4 Users | C++98 Compatible | Code::Blocks
   admin/admin123 | librarian/lib123 | manager/mgr123 | staff/staff123 */
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <ctime>
#include <cstdlib>
#include <cstdio>
#include <iomanip>
#include <cctype>
#include <sstream>
using namespace std;

const int MAX_B=200, MAX_M=100, MAX_I=300, MAX_U=4;
const int FINE=10, DAYS=14;

struct User { char user[30], pass[30], name[50]; bool active; };
struct Book {
    int id, year, total, avail; float price; bool active;
    char title[80], author[50], cat[30];
};
struct Member {
    int id, issued; bool active;
    char name[50], email[60], phone[20], addr[100];
};
struct Issue {
    int id, bid, mid, iday,imon,iyear, dday,dmon,dyear;
    int rday,rmon,ryear; bool returned; float fine;
};

User users[MAX_U]; Book books[MAX_B]; Member mems[MAX_M]; Issue issues[MAX_I];
int bCnt=0, mCnt=0, iCnt=0, nextB=1001, nextM=2001, nextI=3001, curUser=-1;

void cls() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void pause() { cout<<"\nPress Enter..."; cin.ignore(); cin.get(); }
void line(char c='-', int n=60) { for(int i=0;i<n;i++) cout<<c; cout<<endl; }
void header(const string& t) {
    cls(); line('=',60);
    cout<<"       LIBRARY MANAGEMENT SYSTEM\n"; line('-',60);
    cout<<"  "<<t<<endl;
    if(curUser!=-1) cout<<"  Logged: "<<users[curUser].name<<" ("<<users[curUser].user<<")\n";
    line('-',60); cout<<endl;
}
int toInt(const string& s) { return atoi(s.c_str()); }
float toF(const string& s) { return (float)atof(s.c_str()); }
string intToStr(int n) {
    stringstream ss; ss<<n; return ss.str();
}
bool digits(const string& s) {
    if(s.empty()) return false;
    for(size_t i=0;i<s.size();i++) if(!isdigit(s[i])) return false;
    return true;
}
int getInt(const string& p, int mn, int mx) {
    string in; int v;
    while(true) {
        cout<<p; getline(cin,in);
        if(digits(in)) { v=toInt(in); if(v>=mn&&v<=mx) return v; }
        cout<<"Invalid! ("<<mn<<"-"<<mx<<")\n";
    }
}
float getF(const string& p) {
    string in; float v;
    while(true) {
        cout<<p; getline(cin,in);
        bool ok=!in.empty(); int d=0;
        for(size_t i=0;i<in.size();i++) {
            if(in[i]=='.'){ if(++d>1) ok=false; }
            else if(!isdigit(in[i])) ok=false;
        }
        if(ok){ v=toF(in); if(v>=0) return v; }
        cout<<"Invalid number!\n";
    }
}
string getS(const string& p, int mx) {
    string in;
    while(true) {
        cout<<p; getline(cin,in);
        size_t s=in.find_first_not_of(" \t");
        if(s!=string::npos) in=in.substr(s);
        if(!in.empty() && (int)in.size()<=mx) return in;
        cout<<"Empty / too long (max "<<mx<<")\n";
    }
}
void getDate(int& d,int& m,int& y) {
    time_t n=time(0); tm* t=localtime(&n);
    d=t->tm_mday; m=t->tm_mon+1; y=t->tm_year+1900;
}
int daysBet(int d1,int m1,int y1, int d2,int m2,int y2) {
    return (y2*365+m2*30+d2)-(y1*365+m1*30+d1);
}

// ========== USERS ==========
void initUsers() {
    strcpy(users[0].user,"admin"); strcpy(users[0].pass,"admin123");
    strcpy(users[0].name,"System Administrator"); users[0].active=true;
    strcpy(users[1].user,"librarian"); strcpy(users[1].pass,"lib123");
    strcpy(users[1].name,"Head Librarian"); users[1].active=true;
    strcpy(users[2].user,"manager"); strcpy(users[2].pass,"mgr123");
    strcpy(users[2].name,"Library Manager"); users[2].active=true;
    strcpy(users[3].user,"staff"); strcpy(users[3].pass,"staff123");
    strcpy(users[3].name,"Library Staff"); users[3].active=true;
}
int findUser(const string& u) {
    for(int i=0;i<MAX_U;i++) if(users[i].active && u==users[i].user) return i;
    return -1;
}
bool login() {
    header("LOGIN");
    cout<<"Users: admin | librarian | manager | staff\n"; line();
    string u,p; cout<<"Username: "; getline(cin,u);
    cout<<"Password: "; getline(cin,p);
    int idx=findUser(u);
    if(idx!=-1 && p==users[idx].pass) {
        curUser=idx; cout<<"\nWelcome "<<users[idx].name<<"!\n"; pause(); return true;
    }
    cout<<"\nWrong credentials!\n"; pause(); return false;
}
void changePass() {
    header("CHANGE PASSWORD");
    string o,n,c; cout<<"Current: "; getline(cin,o);
    if(o!=users[curUser].pass){ cout<<"Wrong!\n"; pause(); return; }
    cout<<"New: "; getline(cin,n);
    if(n.size()<4){ cout<<"Min 4 chars!\n"; pause(); return; }
    cout<<"Confirm: "; getline(cin,c);
    if(n!=c){ cout<<"Mismatch!\n"; pause(); return; }
    strncpy(users[curUser].pass,n.c_str(),29); users[curUser].pass[29]='\0';
    cout<<"Changed!\n"; pause();
}
void profile() {
    header("PROFILE");
    cout<<"User: "<<users[curUser].user<<"\nName: "<<users[curUser].name<<"\nStatus: Active\n";
    pause();
}

// ========== BOOKS ==========
int findB(int id) {
    for(int i=0;i<bCnt;i++) if(books[i].id==id && books[i].active) return i;
    return -1;
}
void addBook() {
    header("ADD BOOK");
    if(bCnt>=MAX_B){ cout<<"Full!\n"; pause(); return; }
    Book b; b.id=nextB++; b.active=true;
    string t=getS("Title: ",79); strncpy(b.title,t.c_str(),79); b.title[79]='\0';
    t=getS("Author: ",49); strncpy(b.author,t.c_str(),49); b.author[49]='\0';
    t=getS("Category: ",29); strncpy(b.cat,t.c_str(),29); b.cat[29]='\0';
    b.year=getInt("Year: ",1800,2026); b.price=getF("Price: ");
    b.total=getInt("Copies: ",1,200); b.avail=b.total;
    books[bCnt++]=b; cout<<"\nAdded! ID="<<b.id<<endl; pause();
}
void showB(const Book& b, bool full=false) {
    if(full) {
        line(); cout<<"ID:"<<b.id<<" | "<<b.title<<" by "<<b.author<<endl;
        cout<<"Cat:"<<b.cat<<" Year:"<<b.year<<" Price:Rs."<<fixed<<setprecision(2)<<b.price<<endl;
        cout<<"Copies:"<<b.avail<<"/"<<b.total<<endl; line();
    } else {
        cout<<left<<setw(7)<<b.id<<setw(26)<<string(b.title).substr(0,24)
            <<setw(16)<<string(b.author).substr(0,14)
            <<setw(10)<<string(b.cat).substr(0,8)<<b.avail<<"/"<<b.total<<endl;
    }
}
void listBooks() {
    header("ALL BOOKS");
    if(!bCnt){ cout<<"None.\n"; pause(); return; }
    cout<<left<<setw(7)<<"ID"<<setw(26)<<"Title"<<setw(16)<<"Author"<<setw(10)<<"Cat"<<"Avail\n";
    line('-',65); int c=0;
    for(int i=0;i<bCnt;i++) if(books[i].active){ showB(books[i]); c++; }
    line('-',65); cout<<"Total: "<<c<<endl; pause();
}
void searchBook() {
    header("SEARCH BOOK");
    cout<<"1.ID  2.Title  3.Author\n"; int ch=getInt("Choice: ",1,3);
    if(ch==1) {
        int id=getInt("ID: ",1,999999); int idx=findB(id);
        if(idx==-1) cout<<"Not found!\n"; else showB(books[idx],true);
    } else {
        string q=getS(ch==2?"Title: ":"Author: ",40);
        for(size_t i=0;i<q.size();i++) q[i]=tolower(q[i]);
        bool f=false;
        cout<<left<<setw(7)<<"ID"<<setw(26)<<"Title"<<setw(16)<<"Author"<<setw(10)<<"Cat"<<"Avail\n";
        line('-',65);
        for(int i=0;i<bCnt;i++) {
            if(!books[i].active) continue;
            string s=(ch==2?books[i].title:books[i].author);
            for(size_t j=0;j<s.size();j++) s[j]=tolower(s[j]);
            if(s.find(q)!=string::npos){ showB(books[i]); f=true; }
        }
        if(!f) cout<<"No match.\n";
    }
    pause();
}
void updBook() {
    header("UPDATE BOOK");
    int id=getInt("ID: ",1,999999); int idx=findB(id);
    if(idx==-1){ cout<<"Not found!\n"; pause(); return; }
    showB(books[idx],true);
    cout<<"1.Title 2.Author 3.Cat 4.Year 5.Price 6.Copies 0.Cancel\n";
    int ch=getInt("Ch: ",0,6); string t;
    if(ch==1){ t=getS("New: ",79); strncpy(books[idx].title,t.c_str(),79); }
    else if(ch==2){ t=getS("New: ",49); strncpy(books[idx].author,t.c_str(),49); }
    else if(ch==3){ t=getS("New: ",29); strncpy(books[idx].cat,t.c_str(),29); }
    else if(ch==4) books[idx].year=getInt("Year: ",1800,2026);
    else if(ch==5) books[idx].price=getF("Price: ");
    else if(ch==6) {
        int nt=getInt("Total: ",1,200); int d=nt-books[idx].total;
        books[idx].total=nt; books[idx].avail+=d;
        if(books[idx].avail<0) books[idx].avail=0;
    }
    if(ch) cout<<"Updated!\n"; pause();
}
void delBook() {
    header("DELETE BOOK");
    int id=getInt("ID: ",1,999999); int idx=findB(id);
    if(idx==-1){ cout<<"Not found!\n"; pause(); return; }
    for(int i=0;i<iCnt;i++) if(issues[i].bid==id && !issues[i].returned) {
        cout<<"Currently issued!\n"; pause(); return;
    }
    showB(books[idx],true); cout<<"Confirm y/n: "; string c; getline(cin,c);
    if(c=="y"||c=="Y"){ books[idx].active=false; cout<<"Deleted.\n"; }
    else cout<<"Cancelled.\n"; pause();
}

// ========== MEMBERS ==========
int findM(int id) {
    for(int i=0;i<mCnt;i++) if(mems[i].id==id && mems[i].active) return i;
    return -1;
}
void addMem() {
    header("ADD MEMBER");
    if(mCnt>=MAX_M){ cout<<"Limit!\n"; pause(); return; }
    Member m; m.id=nextM++; m.issued=0; m.active=true;
    string t=getS("Name: ",49); strncpy(m.name,t.c_str(),49); m.name[49]='\0';
    t=getS("Email: ",59); strncpy(m.email,t.c_str(),59); m.email[59]='\0';
    t=getS("Phone: ",19); strncpy(m.phone,t.c_str(),19); m.phone[19]='\0';
    t=getS("Address: ",99); strncpy(m.addr,t.c_str(),99); m.addr[99]='\0';
    mems[mCnt++]=m; cout<<"\nAdded! ID="<<m.id<<endl; pause();
}
void showM(const Member& m, bool full=false) {
    if(full) {
        line(); cout<<"ID:"<<m.id<<" | "<<m.name<<endl;
        cout<<"Email:"<<m.email<<" Phone:"<<m.phone<<endl;
        cout<<"Addr:"<<m.addr<<" Issued:"<<m.issued<<endl; line();
    } else {
        cout<<left<<setw(7)<<m.id<<setw(20)<<string(m.name).substr(0,18)
            <<setw(22)<<string(m.email).substr(0,20)
            <<setw(14)<<m.phone<<m.issued<<endl;
    }
}
void listMems() {
    header("ALL MEMBERS");
    if(!mCnt){ cout<<"None.\n"; pause(); return; }
    cout<<left<<setw(7)<<"ID"<<setw(20)<<"Name"<<setw(22)<<"Email"<<setw(14)<<"Phone"<<"Iss\n";
    line('-',70); int c=0;
    for(int i=0;i<mCnt;i++) if(mems[i].active){ showM(mems[i]); c++; }
    line('-',70); cout<<"Total: "<<c<<endl; pause();
}
void searchMem() {
    header("SEARCH MEMBER");
    cout<<"1.ID  2.Name\n"; int ch=getInt("Choice: ",1,2);
    if(ch==1) {
        int id=getInt("ID: ",1,999999); int idx=findM(id);
        if(idx==-1) cout<<"Not found!\n"; else showM(mems[idx],true);
    } else {
        string q=getS("Name: ",40);
        for(size_t i=0;i<q.size();i++) q[i]=tolower(q[i]);
        bool f=false;
        cout<<left<<setw(7)<<"ID"<<setw(20)<<"Name"<<setw(22)<<"Email"<<setw(14)<<"Phone"<<"Iss\n";
        line('-',70);
        for(int i=0;i<mCnt;i++) {
            if(!mems[i].active) continue;
            string n=mems[i].name;
            for(size_t j=0;j<n.size();j++) n[j]=tolower(n[j]);
            if(n.find(q)!=string::npos){ showM(mems[i]); f=true; }
        }
        if(!f) cout<<"No match.\n";
    }
    pause();
}
void updMem() {
    header("UPDATE MEMBER");
    int id=getInt("ID: ",1,999999); int idx=findM(id);
    if(idx==-1){ cout<<"Not found!\n"; pause(); return; }
    showM(mems[idx],true);
    cout<<"1.Name 2.Email 3.Phone 4.Addr 0.Cancel\n";
    int ch=getInt("Ch: ",0,4); string t;
    if(ch==1){ t=getS("New: ",49); strncpy(mems[idx].name,t.c_str(),49); }
    else if(ch==2){ t=getS("New: ",59); strncpy(mems[idx].email,t.c_str(),59); }
    else if(ch==3){ t=getS("New: ",19); strncpy(mems[idx].phone,t.c_str(),19); }
    else if(ch==4){ t=getS("New: ",99); strncpy(mems[idx].addr,t.c_str(),99); }
    if(ch) cout<<"Updated!\n"; pause();
}
void delMem() {
    header("DELETE MEMBER");
    int id=getInt("ID: ",1,999999); int idx=findM(id);
    if(idx==-1){ cout<<"Not found!\n"; pause(); return; }
    for(int i=0;i<iCnt;i++) if(issues[i].mid==id && !issues[i].returned) {
        cout<<"Has issued books!\n"; pause(); return;
    }
    showM(mems[idx],true); cout<<"Confirm y/n: "; string c; getline(cin,c);
    if(c=="y"||c=="Y"){ mems[idx].active=false; cout<<"Deleted.\n"; }
    else cout<<"Cancelled.\n"; pause();
}

// ========== ISSUE / RETURN ==========
void issueBook() {
    header("ISSUE BOOK");
    if(iCnt>=MAX_I){ cout<<"Limit!\n"; pause(); return; }
    int bid=getInt("Book ID: ",1,999999); int bi=findB(bid);
    if(bi==-1){ cout<<"Book not found!\n"; pause(); return; }
    if(books[bi].avail<=0){ cout<<"No copies!\n"; pause(); return; }
    int mid=getInt("Member ID: ",1,999999); int mi=findM(mid);
    if(mi==-1){ cout<<"Member not found!\n"; pause(); return; }
    if(mems[mi].issued>=5){ cout<<"Already 5 books!\n"; pause(); return; }
    Issue ir; ir.id=nextI++; ir.bid=bid; ir.mid=mid;
    ir.returned=false; ir.fine=0; ir.rday=ir.rmon=ir.ryear=0;
    getDate(ir.iday,ir.imon,ir.iyear);
    ir.dday=ir.iday+DAYS; ir.dmon=ir.imon; ir.dyear=ir.iyear;
    while(ir.dday>30){ ir.dday-=30; ir.dmon++; if(ir.dmon>12){ir.dmon=1;ir.dyear++;} }
    issues[iCnt++]=ir; books[bi].avail--; mems[mi].issued++;
    cout<<"\nIssued! ID="<<ir.id<<"\nBook: "<<books[bi].title<<" | Member: "<<mems[mi].name
        <<"\nDue: "<<ir.dday<<"/"<<ir.dmon<<"/"<<ir.dyear<<endl; pause();
}
void returnBook() {
    header("RETURN BOOK");
    int iid=getInt("Issue ID: ",1,999999); int ii=-1;
    for(int i=0;i<iCnt;i++) if(issues[i].id==iid && !issues[i].returned){ ii=i; break; }
    if(ii==-1){ cout<<"Not found!\n"; pause(); return; }
    int bi=findB(issues[ii].bid), mi=findM(issues[ii].mid);
    getDate(issues[ii].rday,issues[ii].rmon,issues[ii].ryear);
    int ov=daysBet(issues[ii].dday,issues[ii].dmon,issues[ii].dyear,
                   issues[ii].rday,issues[ii].rmon,issues[ii].ryear);
    issues[ii].fine=(ov>0)?ov*FINE:0; issues[ii].returned=true;
    if(bi!=-1) books[bi].avail++; if(mi!=-1) mems[mi].issued--;
    cout<<"\nReturned!\n";
    if(bi!=-1) cout<<"Book: "<<books[bi].title<<endl;
    if(mi!=-1) cout<<"Member: "<<mems[mi].name<<endl;
    if(issues[ii].fine>0) cout<<"OVERDUE! Fine Rs."<<fixed<<setprecision(2)<<issues[ii].fine<<endl;
    else cout<<"On time. No fine.\n"; pause();
}
void listIssued() {
    header("CURRENTLY ISSUED");
    bool f=false;
    cout<<left<<setw(9)<<"IssID"<<setw(8)<<"BkID"<<setw(24)<<"Title"<<setw(8)<<"MemID"
        <<setw(16)<<"Member"<<"Due\n"; line('-',80);
    for(int i=0;i<iCnt;i++) {
        if(issues[i].returned) continue;
        int b=findB(issues[i].bid), m=findM(issues[i].mid);
        cout<<left<<setw(9)<<issues[i].id<<setw(8)<<issues[i].bid
            <<setw(24)<<(b!=-1?string(books[b].title).substr(0,22):"N/A")
            <<setw(8)<<issues[i].mid
            <<setw(16)<<(m!=-1?string(mems[m].name).substr(0,14):"N/A")
            <<issues[i].dday<<"/"<<issues[i].dmon<<"/"<<issues[i].dyear<<endl;
        f=true;
    }
    if(!f) cout<<"None.\n"; pause();
}
void listOverdue() {
    header("OVERDUE");
    int td,tm,ty; getDate(td,tm,ty); bool f=false;
    cout<<left<<setw(9)<<"IssID"<<setw(24)<<"Title"<<setw(16)<<"Member"
        <<setw(12)<<"Due"<<"Days Fine\n"; line('-',75);
    for(int i=0;i<iCnt;i++) {
        if(issues[i].returned) continue;
        int ov=daysBet(issues[i].dday,issues[i].dmon,issues[i].dyear,td,tm,ty);
        if(ov<=0) continue;
        int b=findB(issues[i].bid), m=findM(issues[i].mid);
        string due = intToStr(issues[i].dday)+"/"+intToStr(issues[i].dmon)+"/"+intToStr(issues[i].dyear);
        cout<<left<<setw(9)<<issues[i].id
            <<setw(24)<<(b!=-1?string(books[b].title).substr(0,22):"N/A")
            <<setw(16)<<(m!=-1?string(mems[m].name).substr(0,14):"N/A")
            <<setw(12)<<due
            <<setw(5)<<ov<<"Rs."<<(ov*FINE)<<endl;
        f=true;
    }
    if(!f) cout<<"None.\n"; pause();
}

// ========== STATS + FILE ==========
void stats() {
    header("STATISTICS");
    int ab=0,tc=0,ac=0; float val=0;
    for(int i=0;i<bCnt;i++) if(books[i].active) {
        ab++; tc+=books[i].total; ac+=books[i].avail; val+=books[i].price*books[i].total;
    }
    int am=0; for(int i=0;i<mCnt;i++) if(mems[i].active) am++;
    int ci=0; float tf=0;
    for(int i=0;i<iCnt;i++) { if(!issues[i].returned) ci++; else tf+=issues[i].fine; }
    cout<<"Titles: "<<ab<<" | Copies: "<<tc<<" | Avail: "<<ac<<endl;
    cout<<"Value: Rs."<<fixed<<setprecision(2)<<val<<endl;
    cout<<"Members: "<<am<<" | Issues: "<<iCnt<<" | Current: "<<ci<<endl;
    cout<<"Fine Collected: Rs."<<fixed<<setprecision(2)<<tf<<endl; pause();
}
void save() {
    ofstream uf("users.dat",ios::binary);
    if(uf){ for(int i=0;i<MAX_U;i++) uf.write((char*)&users[i],sizeof(User)); uf.close(); }
    ofstream bf("books.dat",ios::binary);
    if(bf){ bf.write((char*)&bCnt,sizeof(int)); bf.write((char*)&nextB,sizeof(int));
            for(int i=0;i<bCnt;i++) bf.write((char*)&books[i],sizeof(Book)); bf.close(); }
    ofstream mf("members.dat",ios::binary);
    if(mf){ mf.write((char*)&mCnt,sizeof(int)); mf.write((char*)&nextM,sizeof(int));
            for(int i=0;i<mCnt;i++) mf.write((char*)&mems[i],sizeof(Member)); mf.close(); }
    ofstream iff("issues.dat",ios::binary);
    if(iff){ iff.write((char*)&iCnt,sizeof(int)); iff.write((char*)&nextI,sizeof(int));
             for(int i=0;i<iCnt;i++) iff.write((char*)&issues[i],sizeof(Issue)); iff.close(); }
}
void load() {
    ifstream uf("users.dat",ios::binary);
    if(uf){ for(int i=0;i<MAX_U;i++) uf.read((char*)&users[i],sizeof(User)); uf.close(); }
    else initUsers();
    ifstream bf("books.dat",ios::binary);
    if(bf){ bf.read((char*)&bCnt,sizeof(int)); bf.read((char*)&nextB,sizeof(int));
            for(int i=0;i<bCnt;i++) bf.read((char*)&books[i],sizeof(Book)); bf.close(); }
    ifstream mf("members.dat",ios::binary);
    if(mf){ mf.read((char*)&mCnt,sizeof(int)); mf.read((char*)&nextM,sizeof(int));
            for(int i=0;i<mCnt;i++) mf.read((char*)&mems[i],sizeof(Member)); mf.close(); }
    ifstream iff("issues.dat",ios::binary);
    if(iff){ iff.read((char*)&iCnt,sizeof(int)); iff.read((char*)&nextI,sizeof(int));
             for(int i=0;i<iCnt;i++) iff.read((char*)&issues[i],sizeof(Issue)); iff.close(); }
}
void sample() {
    if(bCnt>0){ cout<<"Data exists.\n"; pause(); return; }
    const char* t[]={"The Great Gatsby","To Kill a Mockingbird","1984","Pride and Prejudice",
                     "The Hobbit","Harry Potter","The Alchemist","Rich Dad Poor Dad",
                     "Atomic Habits","Deep Work"};
    const char* a[]={"F. Scott Fitzgerald","Harper Lee","George Orwell","Jane Austen",
                     "J.R.R. Tolkien","J.K. Rowling","Paulo Coelho","Robert Kiyosaki",
                     "James Clear","Cal Newport"};
    const char* c[]={"Fiction","Fiction","Fiction","Fiction","Fantasy","Fantasy",
                     "Fiction","Self-Help","Self-Help","Self-Help"};
    for(int i=0;i<10;i++) {
        Book b; b.id=nextB++; b.active=true;
        strncpy(b.title,t[i],79); strncpy(b.author,a[i],49); strncpy(b.cat,c[i],29);
        b.year=1925+i*8; b.price=300+i*50; b.total=3+(i%4); b.avail=b.total;
        books[bCnt++]=b;
    }
    const char* n[]={"Ali Khan","Sara Ahmed","Usman Malik","Fatima Noor","Bilal Hassan"};
    for(int i=0;i<5;i++) {
        Member m; m.id=nextM++; m.issued=0; m.active=true;
        strncpy(m.name,n[i],49); strcpy(m.email,"user@email.com");
        strcpy(m.phone,"03001234567"); strcpy(m.addr,"Lahore, Pakistan");
        mems[mCnt++]=m;
    }
    cout<<"Sample loaded (10 books + 5 members).\n"; pause();
}

// ========== MENUS ==========
void bookMenu() {
    int ch;
    do {
        header("BOOKS"); cout<<"1.Add 2.List 3.Search 4.Update 5.Delete 0.Back\n";
        ch=getInt("Choice: ",0,5);
        if(ch==1) addBook(); else if(ch==2) listBooks(); else if(ch==3) searchBook();
        else if(ch==4) updBook(); else if(ch==5) delBook();
    } while(ch);
}
void memMenu() {
    int ch;
    do {
        header("MEMBERS"); cout<<"1.Add 2.List 3.Search 4.Update 5.Delete 0.Back\n";
        ch=getInt("Choice: ",0,5);
        if(ch==1) addMem(); else if(ch==2) listMems(); else if(ch==3) searchMem();
        else if(ch==4) updMem(); else if(ch==5) delMem();
    } while(ch);
}
void issMenu() {
    int ch;
    do {
        header("ISSUE/RETURN"); cout<<"1.Issue 2.Return 3.List 4.Overdue 0.Back\n";
        ch=getInt("Choice: ",0,4);
        if(ch==1) issueBook(); else if(ch==2) returnBook();
        else if(ch==3) listIssued(); else if(ch==4) listOverdue();
    } while(ch);
}
void mainMenu() {
    int ch;
    do {
        header("MAIN MENU");
        cout<<"1.Books  2.Members  3.Issue/Return  4.Stats\n"
            <<"5.Change Pass  6.Profile  7.Save  8.Sample  0.Logout\n";
        ch=getInt("Choice: ",0,8);
        if(ch==1) bookMenu(); else if(ch==2) memMenu(); else if(ch==3) issMenu();
        else if(ch==4) stats(); else if(ch==5) changePass(); else if(ch==6) profile();
        else if(ch==7){ save(); cout<<"Saved!\n"; pause(); }
        else if(ch==8) sample();
        else if(ch==0){ save(); cout<<"\nLogged out. Data saved. Bye!\n"; curUser=-1; }
    } while(ch);
}
int main() {
    initUsers(); load();
    int att=0;
    while(att<5) {
        if(login()){ mainMenu(); break; }
        att++; if(att<5){ cout<<"Left: "<<(5-att)<<endl; pause(); }
    }
    if(att>=5) cout<<"Too many attempts. Exit.\n";
    return 0;
}
