#include<bits/stdc++.h>

using namespace std;
void run(const std::string& command) {
    std::string shellCmd = "setsid kitty --class desktopPet -o background_opacity=0 -o font_size=7 '";
    shellCmd += command;
    shellCmd += "' >/dev/null 2>&1 &";
    std::system(shellCmd.c_str());
}

int main(){
    run((string)getenv("HOME")+"/sillyDesktopPet/src/./pet");
    return 0;
}