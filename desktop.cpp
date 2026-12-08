// Roll Call desktop host: a small Windows local server and Edge app window.
// All records and calculations live in C++; HTML only displays the results.
#include <winsock2.h>
#include <windows.h>
#include <shellapi.h>
#include <sstream>
#include <map>
#include <vector>
#include <cmath>
#define ROLL_CALL_DESKTOP
#include "main.cpp"

Student roster[MAX_STUDENTS];
double grid[MAX_STUDENTS][MAX_SESSIONS];
CorrectionRequest queueRecords[MAX_REQUESTS];
int countStudents=0, countSessions=0, countRequests=0;

// Escape strings before putting them into a JSON response.
string quote(const string &s) {
    string out="\"";
    for (unsigned char c:s) {
        if(c=='"'||c=='\\') {out+='\\';out+=c;}
        else if(c=='\n') out+="\\n";
        else if(c=='\r') out+="\\r";
        else if(c=='\t') out+="\\t";
        else if(c>=32) out+=c;
    }
    return out+'"';
}
string decode(string s) {
    string out;
    for(size_t i=0;i<s.size();i++) {
        if(s[i]=='+') out+=' ';
        else if(s[i]=='%' && i+2<s.size()) {out+=char(stoi(s.substr(i+1,2),nullptr,16));i+=2;}
        else out+=s[i];
    }
    return out;
}
map<string,string> fields(string body) {
    map<string,string> result; string part; stringstream input(body);
    while(getline(input,part,'&')) {auto p=part.find('='); if(p!=string::npos) result[decode(part.substr(0,p))]=decode(part.substr(p+1));}
    return result;
}
int number(const string &s) {size_t end; int n=stoi(s,&end);if(end!=s.size()) throw string("Enter a whole number.");return n;}
void require(bool condition,string message) {if(!condition) throw message;}
// Save through the original project's file functions and surface their warnings.
void persist() {
    ostringstream errors; auto old=cout.rdbuf(errors.rdbuf());
    saveStudents(roster,countStudents); saveAttendance(grid,countStudents,countSessions); saveRequests(queueRecords,countRequests);
    cout.rdbuf(old); if(!errors.str().empty()) throw string("Saving failed: ")+errors.str();
}
string state() {
    ostringstream out;out<<"{\"sessions\":"<<countSessions<<",\"students\":[";
    for(int i=0;i<countStudents;i++) {
        if(i)out<<',';
        out<<"{\"roll\":"<<roster[i].rollNo<<",\"name\":"<<quote(roster[i].name)<<",\"bonus\":"<<roster[i].bonusPoints
           <<",\"percentage\":"<<calculatePercentage(grid,i,countSessions)<<",\"streak\":"<<calculateStreak(grid,i,countSessions)<<"}";
    }
    out<<"],\"requests\":[";
    for(int i=0;i<countRequests;i++) {auto &r=queueRecords[i];if(i)out<<',';out<<"{\"id\":"<<i<<",\"roll\":"<<r.rollNo<<",\"session\":"<<r.sessionNum<<",\"timing\":"<<quote(r.timing)<<",\"reason\":"<<quote(r.reason)<<",\"status\":"<<quote(r.status)<<"}";}
    out<<"],\"alerts\":[";ifstream log("alerts.txt");vector<string> lines;string line;while(getline(log,line))lines.push_back(line);
    int start=lines.size()>10?int(lines.size())-10:0;for(int i=start;i<int(lines.size());i++){if(i>start)out<<',';out<<quote(lines[i]);}out<<"]}";return out.str();
}
// Each action validates inputs before updating any shared records.
string action(map<string,string> f) {
    string kind=f["action"];
    if(kind=="add") {
        int roll=number(f["roll"]);string name=f["name"];
        require(countStudents<MAX_STUDENTS,"The roster is full.");require(roll>0,"Roll number must be positive.");
        require(findStudentIndex(roster,countStudents,roll)<0,"That roll number already exists.");
        require(name.find_first_not_of(" \t\r\n")!=string::npos && name.find_first_of("\r\n")==string::npos,"Enter a name on one line.");
        roster[countStudents]={roll,name,0};for(int j=0;j<MAX_SESSIONS;j++)grid[countStudents][j]=0;countStudents++;
    } else if(kind=="attendance") {
        require(countStudents>0 && countSessions<MAX_SESSIONS,"Add students first, or check session capacity.");
        vector<double> credits;
        for(int i=0;i<countStudents;i++){string value=f["s"+to_string(i)];require(value=="1"||value=="0"||value=="0.5","Choose a status for every student.");credits.push_back(stod(value));}
        for(int i=0;i<countStudents;i++)grid[i][countSessions]=credits[i];countSessions++;
    } else if(kind=="request") {
        int roll=number(f["roll"]), session=number(f["session"]);
        require(countRequests<MAX_REQUESTS,"The request queue is full.");require(findStudentIndex(roster,countStudents,roll)>=0,"Student not found.");
        require(session>0&&session<=countSessions,"Choose a recorded session.");require(f["timing"]=="BEFORE"||f["timing"]=="AFTER","Choose request timing.");
        require(f["reason"].find_first_not_of(" \t\r\n")!=string::npos && f["reason"].find_first_of("\r\n")==string::npos,"Enter a reason on one line.");
        queueRecords[countRequests++]={roll,session,f["timing"],f["reason"],"PENDING"};
    } else if(kind=="review") {
        int id=number(f["id"]);require(id>=0&&id<countRequests,"Request not found.");auto &r=queueRecords[id];
        require(r.status=="PENDING","This request has already been reviewed.");require(f["decision"]=="APPROVED"||f["decision"]=="REJECTED","Invalid decision.");
        int i=findStudentIndex(roster,countStudents,r.rollNo);require(i>=0&&r.sessionNum>0&&r.sessionNum<=countSessions,"The referenced record no longer exists.");
        if(f["decision"]=="APPROVED")grid[i][r.sessionNum-1]=r.timing=="BEFORE"?1:0.5;r.status=f["decision"];
    } else if(kind=="bonus") {
        size_t end;double bonus=stod(f["bonus"],&end);require(end==f["bonus"].size()&&isfinite(bonus)&&bonus>=0.1&&bonus<=5,"Bonus must be between 0.1 and 5.");
        require(countSessions>0&&countStudents>0,"Record attendance first.");int order[MAX_STUDENTS];double percentages[MAX_STUDENTS];buildAttendanceRanking(grid,countStudents,countSessions,order,percentages);
        for(int i=0;i<countStudents&&i<5;i++)roster[order[i]].bonusPoints+=bonus;
    } else if(kind=="forecast") {
        int i=findStudentIndex(roster,countStudents,number(f["roll"])),skip=number(f["skip"]);
        require(i>=0&&countSessions>0,"Select a student with recorded sessions.");require(skip>=1&&skip<=500,"Enter between 1 and 500 classes.");
        double credits=calculateAttendedCredits(grid,i,countSessions);int safe=0,recovery=0;
        while(credits*100/(countSessions+safe+1)>=75)safe++;
        while((credits+recovery)*100/(countSessions+recovery)<75)recovery++;
        ostringstream out;out<<"{\"safe\":"<<safe<<",\"recovery\":"<<recovery<<",\"projected\":"<<credits*100/(countSessions+skip)<<"}";return out.str();
    } else throw string("Unknown action.");
    persist();logSimulatedAlert("Roll Call: "+kind+" saved.");return "{\"ok\":true}";
}

int WINAPI WinMain(HINSTANCE,HINSTANCE,LPSTR,int) {
    // One running copy prevents two windows from overwriting the same text files.
    HANDLE instance=CreateMutexA(nullptr,FALSE,"Local\\RollCallAttendanceDesktop");
    if(GetLastError()==ERROR_ALREADY_EXISTS){MessageBoxA(nullptr,"Roll Call is already running. Use its existing window, or end Roll Call.exe in Task Manager if that window was closed without using Exit application.","Roll Call",MB_OK);return 0;}
    // Keep data paths stable even when the executable is opened from a shortcut.
    char executable[MAX_PATH];GetModuleFileNameA(nullptr,executable,MAX_PATH);string folder=executable;folder=folder.substr(0,folder.find_last_of("\\/"));SetCurrentDirectoryA(folder.c_str());
    loadStudents(roster,countStudents);loadAttendance(grid,countStudents,countSessions);loadRequests(queueRecords,countRequests);
    WSADATA data;WSAStartup(MAKEWORD(2,2),&data);SOCKET server=socket(AF_INET,SOCK_STREAM,0);
    sockaddr_in address={};address.sin_family=AF_INET;address.sin_addr.s_addr=htonl(INADDR_LOOPBACK);address.sin_port=0;
    if(bind(server,(sockaddr*)&address,sizeof(address))!=0)return 1;int size=sizeof(address);getsockname(server,(sockaddr*)&address,&size);listen(server,8);
    string base="http://127.0.0.1:"+to_string(ntohs(address.sin_port));
    string args="--app="+base+" --window-size=1280,860";
    if((INT_PTR)ShellExecuteA(nullptr,"open","msedge.exe",args.c_str(),nullptr,SW_SHOW)<=32){MessageBoxA(nullptr,"Microsoft Edge is needed to display Roll Call.","Roll Call",MB_OK);return 1;}
    bool running=true;
    while(running) {
        SOCKET client=accept(server,nullptr,nullptr);if(client==INVALID_SOCKET)break;DWORD timeout=3000;setsockopt(client,SOL_SOCKET,SO_RCVTIMEO,(char*)&timeout,sizeof(timeout));
        string request;char buffer[8192];size_t headerEnd=string::npos,bodyLength=0;
        while(request.size()<1000000) {int n=recv(client,buffer,sizeof(buffer),0);if(n<=0)break;request.append(buffer,n);headerEnd=request.find("\r\n\r\n");if(headerEnd!=string::npos){auto p=request.find("Content-Length:");if(p!=string::npos)bodyLength=strtoul(request.c_str()+p+15,nullptr,10);if(request.size()>=headerEnd+4+bodyLength)break;}}
        string method,path;istringstream first(request);first>>method>>path;string result,type="application/json; charset=utf-8",status="200 OK";
        try {
            // Reject requests originating from other websites. The app uses same-origin fetch.
            auto origin=request.find("\r\nOrigin:");if(origin!=string::npos){auto end=request.find("\r\n",origin+2);require(request.substr(origin+10,end-origin-10)==base,"Invalid origin.");}
            if(path=="/api/state"&&method=="GET")result=state();
            else if(path=="/api/action"&&method=="POST")result=action(fields(request.substr(headerEnd+4)));
            else if(path=="/api/quit"&&method=="POST"){result="{}";running=false;}
            else {string file;if(path=="/")file="index.html";else if(path=="/style.css")file="style.css";else if(path=="/app.js")file="app.js";else throw string("Page not found.");ifstream input("ui/"+file,ios::binary);require(bool(input),"UI file missing.");result=string(istreambuf_iterator<char>(input),{});type=file=="index.html"?"text/html; charset=utf-8":file=="style.css"?"text/css":"text/javascript";}
        }catch(const string &e){status="400 Bad Request";result="{\"error\":"+quote(e)+"}";}catch(...){status="400 Bad Request";result="{\"error\":\"Please check the entered values.\"}";}
        string response="HTTP/1.1 "+status+"\r\nContent-Type: "+type+"\r\nX-Content-Type-Options: nosniff\r\nCache-Control: no-store\r\nConnection: close\r\nContent-Length: "+to_string(result.size())+"\r\n\r\n"+result;
        size_t sent=0;while(sent<response.size()){int n=send(client,response.data()+sent,int(response.size()-sent),0);if(n<=0)break;sent+=n;}closesocket(client);
    }
    closesocket(server);WSACleanup();CloseHandle(instance);return 0;
}
