# sillyDesktopPet
it walks around your desktop, sleeps, and you can feed it</br>
dependencies: notcurses
</br>![Hackatime Badge](https://hackatime.hackclub.com/api/v1/badge/U0BE9UG7BAT/repo/LawrnardKerman/sillyDesktopPet)</br>
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/ab9b7fc8-0953-4efc-a9e6-1e96b2cf8640" />

## controls:
F to feed</br>
Q to quit the program

### note: this only works with kitty and you have to use sway at the moment, I've only tested it on Arch

you can either compile from source or just use the already compiled files</br>
if you're not compiling form source:
```
cd ~
git clone https://github.com/LawrnardKerman/sillyDesktopPet
cd ~/sillyDesktopPet
mv pet.desktop ~/.local/share/applications
```
compile from source:
``` 
cd ~
git clone https://github.com/LawrnardKerman/sillyDesktopPet
cd sillyDesktopPet/src
g++ main.cpp -o main && g++ pet.cpp -o pet -lnotcurses -lnotcurses++ -lnotcurses-core
cd ~/sillyDesktopPet
mv pet.desktop ~/.local/share/applications
```


and then open the pet application from you app launcher
## AI Disclosure
Gemini was used to help with notcurses


<img width="439" height="277" alt="image" src="https://github.com/user-attachments/assets/afded2e2-48af-4a13-a430-2005075c58a1" />
<img width="397" height="435" alt="image" src="https://github.com/user-attachments/assets/686ad7cf-6c1f-4bf1-9ce4-f6c54c78fbf0" />
<img width="430" height="453" alt="image" src="https://github.com/user-attachments/assets/ecc9b998-219f-4b9a-a350-8d5513abba89" />

