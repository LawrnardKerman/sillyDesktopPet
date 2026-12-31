# sillyDesktopPet
silly desktop pet using cpp
dependencies: notcurses
</br>![Hackatime Badge](https://hackatime.hackclub.com/api/v1/badge/U0BE9UG7BAT/repo/LawrnardKerman/sillyDesktopPet)</br>
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/ab9b7fc8-0953-4efc-a9e6-1e96b2cf8640" />

## controls:
F to feed</br>
Q to quit the program

### note: this only works with kitty and you have to use sway at the moment

you can either compile from source or just use the already compiled files</br>
compile from source:
``` 
cd ~
git clone https://github.com/LawrnardKerman/sillyDesktopPet
cd sillyDesktopPet/src
g++ main.cpp -o main && g++ pet.cpp -o pet -lnotcurses -lnotcurses++ -lnotcurses-core
cd ~/sillyDesktopPet
mv pet.desktop ~/.local/share/applications
```

if you're not compiling form source:
```
cd ~
git clone https://github.com/LawrnardKerman/sillyDesktopPet
cd ~/sillyDesktopPet
mv pet.desktop ~/.local/share/applications
```

and then open the pet application from you app launcher

