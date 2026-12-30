# Installation 


## Avant propos

On peut compiler chordV à condition de savoir le faire ou utiliser des versions installables fournies 
par des distributions linux. 



## Installation à partir des sources 



ChordV est aujourd'hui disponible en version 3. Il fonctionne sur les environnements suivants :

- Linux 
- Windows 
- MacosX

On peut trouver les sources à l'adresse https://github.com/gillesmaire/chordv


~~~bash
git clone https://github.com/gillesmaire/chordv 
cd chordv/src
~~~

Pour préparer la  compilation sous Linux Debian ou Ubuntu lancer la commande

~~~
sudo apt install build-essential git pkg-config qt6-base-dev qt6-multimedia-dev libqt6sql6-sqlite
~~~

Pour compiler 

~~~
qmake6
make 
./install.sh
~~~

Pour fabriquer un paquet debian il faut mettre à jours les fichiers du répertoire debian et lancer la commande 

~~~
dpkg-buildpackage -us -uc -b
~~~

Mais cela nécessite des mises à jours des fichiers présents dans le répertoire Debian



## Installation par installateur


- Sous Linux : en attente d'un volontaire 
- Sous MacOSx : en attente d'un volontaire
- sous Windows : en attention d'un volontaire



