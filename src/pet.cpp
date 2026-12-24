#include <bits/stdc++.h>
#include <ncpp/NotCurses.hh>
#include <ncpp/Plane.hh>
#include <notcurses/notcurses.h>
#include <thread>
#include <ncpp/Visual.hh>
using ncpp::Plane;

using namespace std;

void moveWindow(int x, int y) {
    system("swaymsg '[app_id=\"desktopPet\"] floating enable'");
    string cmd = "swaymsg '[app_id=\"desktopPet\"] move position " + to_string(x) + " " + to_string(y) + "' >/dev/null 2>&1";
    system(cmd.c_str());
}

int main() {
    int width = 300;
    int height = 300;
    int mouseX=0;
    int mouseY=0;
    int dragStartX=0,dragStartY=0;
    int winStartX=0,winStartY=0;
    system(("swaymsg '[app_id=\"desktopPet\"] floating enable; resize set " + to_string(width) + " " + to_string(height) + "; border none'").c_str());

    cout << "input display width" << endl;
    int x;
    cin >> x;
    cout << endl << "input display height" << endl;
    int y;
    cin >> y;

    this_thread::sleep_for(200ms);

    int maxY = y - width - 30;
    int maxX = x - height;
    int currentX = maxX, currentY = maxY;

    setlocale(LC_ALL, "");

    notcurses_options opts{};
    opts.flags = NCOPTION_SUPPRESS_BANNERS;
    string home = getenv("HOME");
    ncpp::NotCurses nc(opts);
    ncpp::Visual idle1((home+"/sillyDesktopPet/assets/idle1.png").c_str());
    ncpp::Visual idle2((home+"/sillyDesktopPet/assets/idle2.png").c_str());
    ncpp::Visual walk1((home+"/sillyDesktopPet/assets/walk1.png").c_str());
    ncpp::Visual walk2((home+"/sillyDesktopPet/assets/walk2.png").c_str());
    ncpp::Visual walk3((home+"/sillyDesktopPet/assets/walk3.png").c_str());
    ncpp::Visual walk4((home+"/sillyDesktopPet/assets/walk4.png").c_str());
    ncpp::Visual pet1((home+"/sillyDesktopPet/assets/pet1.png").c_str());
    ncpp::Visual pet2((home+"/sillyDesktopPet/assets/pet2.png").c_str());
    ncpp::Visual feed1((home+"/sillyDesktopPet/assets/feed1.png").c_str());
    ncpp::Visual feed2((home+"/sillyDesktopPet/assets/feed2.png").c_str());
    ncpp::Visual sleep1((home+"/sillyDesktopPet/assets/sleep1.png").c_str());
    ncpp::Visual sleep2((home+"/sillyDesktopPet/assets/sleep2.png").c_str());


    Plane *plane = nc.get_stdplane();
    ncpp::Plane spritePlane(plane, plane->get_dim_y(), plane->get_dim_x(), 0, 0);    
    ncvisual_options vopts{};
    vopts.n = spritePlane;
    vopts.blitter = NCBLIT_PIXEL;
    vopts.scaling = NCSCALE_SCALE;
    vopts.flags = 0;  
    notcurses_mice_enable(nc, NCMICE_ALL_EVENTS);
    bool lmb=false;
    auto lastIdleAnim = chrono::steady_clock::now();
    int idleAnim=1;
    while (true) {
        auto current = chrono::steady_clock::now();
        ncinput ni{};
        
        struct timespec ts{0, 0};
        char32_t key = nc.get(&ts, &ni);
        if(ni.x!=0){
            mouseX=ni.x;
        }
        if(ni.y!=0){
            mouseY=ni.y;
        }
        if (key == 'q') {
            return 0;
        }
        if(ni.id==NCKEY_BUTTON1){
            if(ni.evtype == NCTYPE_PRESS){
                lmb=1;
            }else{
                lmb=0;
                
            }
        }
      
        
        moveWindow(currentX, currentY);

        plane->erase();
        plane->set_channels(0);

        unsigned rows = 0, cols = 0;
        plane->get_dim(&rows, &cols);

        plane->putstr(0, 0, ("L: " + to_string(rows)).c_str());
        plane->putstr(1, 0, ("C: " + to_string(cols)).c_str());
        plane->putstr(2,0, (to_string(mouseX).c_str()));
        plane->putstr(3,0, (to_string(mouseY).c_str()));
        plane->putstr(4,0, (to_string(chrono::duration_cast<chrono::milliseconds>(current - lastIdleAnim).count()).c_str()));
        plane->putstr(5,0, (to_string(idleAnim).c_str()));

        if (rows > 0 && cols > 0) {
            plane->putstr(rows - 1, 0, "█");
            plane->putstr(0, cols - 1, "█");
            plane->putstr(rows - 1, cols - 1, "█");
        }
        if(chrono::duration_cast<chrono::milliseconds>(current - lastIdleAnim).count()>500){
            idleAnim++;
            idleAnim%=2;
            lastIdleAnim = current;
            spritePlane.erase();

        }
        if(idleAnim==0){
            idle1.blit(&vopts);
        }else{
            idle2.blit(&vopts);
        }
        
        plane->set_channels(0);
        notcurses_render(nc);
        this_thread::sleep_for(10ms);
    }
}