#include <bits/stdc++.h>
#include <ncurses.h>
#include <thread>
using namespace std;
void moveWindow(int x, int y ){
    system("swaymsg '[app_id=\"desktopPet\"] floating enable'");
    string cmd = "swaymsg '[app_id=\"desktopPet\"] move position "+ std::to_string(x) + " " + std::to_string(y) + "'";
    system(cmd.c_str());

}
int main(){
    system("swaymsg '[app_id=\"desktopPet\"] floating enable; resize set 150 150; border none'");
    cout<<"input display width"<<endl;
    int x; cin>>x;
    cout<<endl<<"input display height"<<endl;
    int y; cin>>y;
    this_thread::sleep_for(200ms);
    int maxY=y-150-30;
    int maxX=x-150;
    int currentX=maxX, currentY=maxY;
    setlocale(LC_ALL, "");
    initscr();
    start_color();
    use_default_colors();
    noecho();
    cbreak();
    curs_set(0);
    clear();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(1, COLOR_RED, COLOR_BLACK);

    bool flag=true;
    while(true){
        if(currentX>maxX){
            flag=true;
        }else if(currentX<0){
            flag=false;
        }
        if(flag){
            currentX--;
        }else{
            currentX++;
        }
        moveWindow(currentX, currentY);
        refresh();
        move(0,0);
        printw("L: %d", LINES);
        move(1, 0);
        printw("C: %d", COLS);
        move(LINES-1, 0);
        printw("█");
        move(0, COLS-1);
        printw("█");
        move(LINES-1, COLS-1);
        printw("█");
        this_thread::sleep_for(10ms);

    }
}