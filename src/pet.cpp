#include <bits/stdc++.h>
#include <ncpp/NotCurses.hh>
#include <ncpp/Plane.hh>
#include <thread>
using namespace std;

void moveWindow(int x, int y) {
    system("swaymsg '[app_id=\"desktopPet\"] floating enable'");
    string cmd = "swaymsg '[app_id=\"desktopPet\"] move position " + to_string(x) + " " + to_string(y) + "' >/dev/null 2>&1";
    system(cmd.c_str());
}

int main() {
    int width = 300;
    int height = 300;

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

    ncpp::NotCurses nc(opts);

    ncpp::Plane *plane = nc.get_stdplane();
    notcurses_mice_enable(nc, NCMICE_ALL_EVENTS);
    while (true) {
        ncinput ni{};
        
        struct timespec ts{0, 0};
        char32_t key = nc.get(&ts, &ni);
        int mouseX=ni.x;
        int mouseY=ni.y;
        if (key == 'q') {
            return 0;
        }
        if(key==NCKEY_BUTTON1){
            if(ni.evtype == NCTYPE_RELEASE){
                
            }else{
                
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

        if (rows > 0 && cols > 0) {
            plane->putstr(rows - 1, 0, "█");
            plane->putstr(0, cols - 1, "█");
            plane->putstr(rows - 1, cols - 1, "█");
        }

        for (unsigned i = 0; i < 16 && i < cols; ++i) {
            uint64_t channels = 0;
            ncchannels_set_fg_palindex(&channels, i);
            plane->set_channels(channels);
            plane->putstr(4, i, "█");
        }

        plane->set_channels(0);

        notcurses_render(nc);

        this_thread::sleep_for(10ms);
    }
}