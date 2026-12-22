#include <bits/stdc++.h>
#include <ncurses.h>
#include <thread>
using namespace std;
void moveWindow(int x, int y ){
    system("swaymsg '[app_id=\"desktopPet\"] floating enable'");
    string cmd = "swaymsg '[app_id=\"desktopPet\"] move position "+ to_string(x) + " " + to_string(y) + "'>/dev/null 2>&1";
    system(cmd.c_str());

}
int main(){
    int width=300;
    int height=300;
    //system("swaymsg '[app_id=\"desktopPet\"] floating enable; resize set 150 150; border none'");//
    system(("swaymsg '[app_id=\"desktopPet\"] floating enable; resize set " + to_string(width) + " " + to_string(height) + "; border none'").c_str());
    cout<<"input display width"<<endl;
    int x; cin>>x;
    cout<<endl<<"input display height"<<endl;
    int y; cin>>y;
    this_thread::sleep_for(200ms);
    int maxY=y-(width)-30;
    int maxX=x-(height);
    int currentX=maxX, currentY=maxY;
    setlocale(LC_ALL, "");
    initscr();
    start_color();
    use_default_colors();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    curs_set(0);
    clear();
    init_pair(0, 0, -1);
    init_pair(1,1 , -1);
    init_pair(2,2 , -1);
    init_pair(3,3 , -1);
    init_pair(4,4 , -1);
    init_pair(5,5 , -1);
    init_pair(6,6 , -1);
    init_pair(7,7 , -1);
    init_pair(8,8 , -1);
    init_pair(9,9 , -1);
    init_pair(10,10 , -1);
    init_pair(11,11 , -1);
    init_pair(12,12 , -1);
    init_pair(13,13 , -1);
    init_pair(14,14 , -1);
    init_pair(15,15 , -1);
    while(true){
        int in=getch();
        if(in=='q'||in==27){
            break;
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
        for(int i=0; i<16; i++){
            move(2, i);
            attron(COLOR_PAIR(i));
            printw("█");
            attroff(COLOR_PAIR(i));

        }
        this_thread::sleep_for(10ms);

    }
    endwin();
    return 0;

}