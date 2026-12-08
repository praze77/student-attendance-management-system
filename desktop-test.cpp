// Run in an empty temporary folder so tests never touch classroom records.
#include "desktop.cpp"
#include <cassert>
int main() {
    action({{"action","add"},{"roll","101"},{"name","Test Student"}});
    assert(countStudents==1);
    bool rejected=false;try{action({{"action","add"},{"roll","101"},{"name","Duplicate"}});}catch(...){rejected=true;}assert(rejected&&countStudents==1);
    action({{"action","attendance"},{"s0","1"}});
    action({{"action","attendance"},{"s0","0.5"}});
    assert(calculatePercentage(grid,0,countSessions)==75 && calculateStreak(grid,0,countSessions)==0);
    action({{"action","request"},{"roll","101"},{"session","2"},{"timing","BEFORE"},{"reason","Correction"}});
    action({{"action","review"},{"id","0"},{"decision","APPROVED"}});
    assert(calculateStreak(grid,0,countSessions)==2);
    action({{"action","bonus"},{"bonus","1"}});assert(roster[0].bonusPoints==1);
    string forecast=action({{"action","forecast"},{"roll","101"},{"skip","1"}});assert(forecast.find("66.6667")!=string::npos);
    loadStudents(roster,countStudents);loadAttendance(grid,countStudents,countSessions);loadRequests(queueRecords,countRequests);
    assert(countStudents==1&&countSessions==2&&countRequests==1&&grid[0][1]==1);
    cout<<"PASS: validation, attendance, streaks, corrections, bonus, forecast and persistence\n";
}
