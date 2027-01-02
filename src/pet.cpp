#include <bits/stdc++.h>
#include <chrono>
#include <ncpp/NotCurses.hh>
#include <ncpp/Plane.hh>
#include <notcurses/notcurses.h>
#include <thread>
#include <ncpp/Visual.hh>
using ncpp::Plane;

using namespace std;
using namespace chrono;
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
    ncpp::Visual idle1((home+"/sillyDesktopPet/assets/frame0000.png").c_str());
    ncpp::Visual idle2((home+"/sillyDesktopPet/assets/frame0001.png").c_str());
    ncpp::Visual walk1R((home+"/sillyDesktopPet/assets/frame0002.png").c_str());
    ncpp::Visual walk2R((home+"/sillyDesktopPet/assets/frame0003.png").c_str());
    ncpp::Visual walk3R((home+"/sillyDesktopPet/assets/frame0004.png").c_str());
    ncpp::Visual walk4R((home+"/sillyDesktopPet/assets/frame0005.png").c_str());
    ncpp::Visual pet1((home+"/sillyDesktopPet/assets/frame0008.png").c_str());
    ncpp::Visual pet2((home+"/sillyDesktopPet/assets/frame0009.png").c_str());
    ncpp::Visual feed1((home+"/sillyDesktopPet/assets/frame0006.png").c_str());
    ncpp::Visual feed2((home+"/sillyDesktopPet/assets/frame0007.png").c_str());
    ncpp::Visual sleep1((home+"/sillyDesktopPet/assets/frame0010.png").c_str());
    ncpp::Visual sleep2((home+"/sillyDesktopPet/assets/frame0011.png").c_str());
    ncpp::Visual walk1L((home+"/sillyDesktopPet/assets/frame0012.png").c_str());
    ncpp::Visual walk2L((home+"/sillyDesktopPet/assets/frame0013.png").c_str());
    ncpp::Visual walk3L((home+"/sillyDesktopPet/assets/frame0014.png").c_str());
    ncpp::Visual walk4L((home+"/sillyDesktopPet/assets/frame0015.png").c_str());

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> walk(30, 180);
    uniform_int_distribution<int> sleepDurationGen(15, 60);
    uniform_int_distribution<int> sleepGen(10, 30);
    uniform_int_distribution<int> walkLoc(0, maxX);
    Plane *plane = nc.get_stdplane();
    ncpp::Plane spritePlane(plane, plane->get_dim_y(), plane->get_dim_x(), 0, 0);    
    ncvisual_options vopts{};
    vopts.n = spritePlane;
    vopts.blitter = NCBLIT_PIXEL;
    vopts.scaling = NCSCALE_SCALE;
    vopts.flags = 0;  
    notcurses_mice_enable(nc, NCMICE_ALL_EVENTS);
    bool lmb=false;
    auto lastIdleAnim = steady_clock::now();
    auto lastWalkAnim = steady_clock::now();
    auto lastWalk=steady_clock::now();
    auto lastPetStart=steady_clock::now();
    auto lastFeedStart=steady_clock::now();
    auto lastSleep=steady_clock::now();
    int sleepDuration;
    int walkAnim=0;
    int anim=1;
    int state=0; //0=idle 1=walk 2=pet 3=feed 4=sleep
    int walkTarget;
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
        // if(key=='p'&&state!=2){
        //     state=2;
        //     lastPetStart=steady_clock::now();
        // }
        if(key=='f'&&state!=3){
            state=3;
            lastFeedStart=steady_clock::now();
        }
        if(key=='w'&&state!=1){
            state=1;
            lastFeedStart=steady_clock::now();
            walkTarget=walkLoc(gen);
        }
        if(key=='s'&&state!=4){
            state=4;
            sleepDuration=sleepDurationGen(gen);
            lastSleep=steady_clock::now();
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

        
        if(duration_cast<milliseconds>(current - lastWalkAnim).count()>500){
            walkAnim++;
            walkAnim%=4;
            lastWalkAnim = current;
            spritePlane.erase();

        }
        if(duration_cast<milliseconds>(current - lastIdleAnim).count()>500){
            anim++;
            anim%=2;
            lastIdleAnim = current;
            spritePlane.erase();

        }
        if(duration_cast<seconds>(current - lastWalk).count()>walk(gen)&&state==0){
            state=1;
            walkTarget=walkLoc(gen);
        }
        if(duration_cast<minutes>(current - lastSleep).count()>sleepGen(gen)&&state==0){
            state=4;
            sleepDuration=sleepDurationGen(gen);
            lastSleep=steady_clock::now();
        }
        if(duration_cast<minutes>(current - lastSleep).count()>sleepDuration&&state==4){
            state=0;
            lastSleep=steady_clock::now();
        }
        if(duration_cast<milliseconds>(current - lastPetStart).count()>3000&&state==2){
            state=0;
        }
        if(duration_cast<milliseconds>(current - lastFeedStart).count()>5000&&state==3){
            state=0;
        }
        
        if(state==0){
            if(anim==0){
                idle1.blit(&vopts);
            }else{
                idle2.blit(&vopts);
            }
        }
        if(state==2){
            if(anim==0){
                pet1.blit(&vopts);
            }else{
                pet2.blit(&vopts);
            }
        }
        if(state==3){
            if(anim==0){
                feed1.blit(&vopts);
            }else{
                feed2.blit(&vopts);
            }
        }
        if(state==4){
            if(anim==0){
                sleep1.blit(&vopts);
            }else{
                sleep2.blit(&vopts);
            }
        }
        if(state==1){
            if(walkTarget>currentX){
                if(walkAnim==0){
                    walk1R.blit(&vopts);
                }else if(walkAnim==1){
                    walk2R.blit(&vopts);
                }else if(walkAnim==2){
                    walk3R.blit(&vopts);
                }else if(walkAnim==3){
                    walk4R.blit(&vopts);
                }
                currentX++;
            }
            if(walkTarget<currentX){
                if(walkAnim==0){
                    walk1L.blit(&vopts);
                }else if(walkAnim==1){
                    walk2L.blit(&vopts);
                }else if(walkAnim==2){
                    walk3L.blit(&vopts);
                }else if(walkAnim==3){
                    walk4L.blit(&vopts);
                }
                currentX--;
            }
            if(walkTarget==currentX){
                state=0;
                lastWalk=steady_clock::now();
            }
            
        }
        plane->set_channels(0);
        notcurses_render(nc);
        this_thread::sleep_for(10ms);
    }
}
