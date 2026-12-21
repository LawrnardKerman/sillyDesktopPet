#include <bits/stdc++.h>
using namespace std;
void move(int x, int y ){
    string cmd = "swaymsg '[app_id=\"desktopPet\"] floating enable, move position "+ std::to_string(x) + " " + std::to_string(y) + "' >/dev/null 2>&1";
    system(cmd.c_str());

}
int main(){
    system("swaymsg '[app_id=\"desktopPet\"] floating enable' >/dev/null 2>&1");
    while(true){
        cout<<"test"<<endl;
    }
}