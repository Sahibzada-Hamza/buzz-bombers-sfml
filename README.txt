BUZZ BOMBERS (SFML / C++)  -  works with SFML 2.x and SFML 3.x

Windows (MSYS2 UCRT64):
  g++ -std=c++17 -mconsole -o game self_code.cpp -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
  (run from this folder; the SFML .dll files must be on PATH, e.g. C:\msys64\ucrt64\bin)
Linux:
  g++ buzz.cpp -o sfml-app -lsfml-graphics -lsfml-audio -lsfml-window -lsfml-system
  ./sfml-app

Run from this folder so Textures/ Music/ "Sound Effects"/ Fonts/ are found.
Controls: LEFT/RIGHT move, SPACE spray, UP/DOWN/ENTER menu, ESC back to menu.
