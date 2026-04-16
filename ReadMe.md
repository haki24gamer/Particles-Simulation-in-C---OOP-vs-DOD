1. Installer le compilateur et Raylib (via MSYS2)

C'est la méthode la plus simple car elle gère tout (compilateur + bibliothèque) en quelques lignes.

    Téléchargez et installez MSYS2 ici : msys2.org (cliquez sur le bouton "Installer").

    Une fois installé, lancez le terminal nommé "MSYS2 UCRT64" (cherchez-le dans votre menu Démarrer).

    Dans ce terminal, copiez et collez cette commande pour mettre à jour la base de données :
    code Bash

pacman -Syu

Ensuite, installez le compilateur (GCC) et Raylib avec cette commande :
code Bash

    pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib

    (Appuyez sur 'Y' ou Entrée quand on vous le demande).

2. Configurer le "PATH" (pour utiliser g++ n'importe où)

Pour que Windows reconnaisse la commande g++ dans votre terminal habituel (PowerShell ou CMD) :

    Appuyez sur la touche Windows, tapez "Variables d'environnement" et cliquez sur "Modifier les variables d'environnement système".

    Cliquez sur le bouton Variables d'environnement.

    Dans la liste du bas (Variables système), trouvez Path, sélectionnez-le et cliquez sur Modifier.

    Cliquez sur Nouveau et ajoutez le chemin suivant :
    C:\msys64\ucrt64\bin

    Cliquez sur OK partout pour fermer.

3. Compiler le projet sur Windows

Maintenant, ouvrez un terminal (PowerShell ou CMD) dans le dossier de votre projet et utilisez cette commande :
code Powershell

# Commande de compilation Windows (les librairies système sont différentes de Linux)
g++ main.cpp -o simulation.exe -lraylib -lopengl32 -lgdi32 -lwinmm -O3

4. Alternative "Sans Installation" (w64devkit)

Si vous ne voulez pas installer MSYS2 (par exemple sur un PC de lycée/université), vous pouvez utiliser une version portable :

    Téléchargez w64devkit : Lien GitHub (Prenez le fichier .zip).

    Téléchargez Raylib pour Windows (MinGW) : Lien GitHub Raylib (Prenez raylib-x.x_win64_mingw-w64.zip).

    Décompressez tout dans le même dossier que votre main.cpp.

    Compilez en pointant vers les dossiers locaux :
    code Powershell

    g++ main.cpp -o simulation.exe -I./raylib/include -L./raylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm -O3

Résumé des dépendances pour le README :

    Compilateur : GCC (MinGW-w64 / MSYS2)

    Bibliothèques graphiques : Raylib 5.0+

    Librairies système Windows : opengl32, gdi32, winmm (incluses par défaut avec le compilateur).