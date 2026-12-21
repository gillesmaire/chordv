# Introduction 


## Présentation 

ChordV est un logiciel qui permet de générer un certain nombre de fichiers de sortie à partir d'un fichier  contenant les paroles et les accords des chansons.

![ChordV et ses formats de sortie](images/SchemaMMA.png )


## Les grandes fonctionalités 


ChordV permet de produire différents types de carnets de chansons, en format texte, en format texte accompagnés des accords ou en format accords seuls.

Il permet également de produire les chansons dans le format MarckDown exploitables par des générateurs de site Web tels que Hugo.

Enfin ChordV fournit deux filtres de sortie pour la production musicale de fichier MIDI l'un assez sommaire pour le logiciel JazzLab, l'autre plus élaboré pour le format MMA.


Afin de faciliter ces différentes mises en oeuvre ChordV fournit  :

- un éditeur de texte avec colorisation syntaxique et insertion de
	balises au format chord pro qui a été étendu pour rester précis sur les accords
- un gestionnaire d'accords et d'une base d'accords guitare 
    permettant d'ajouter ou d'insérer les accords qui ne figure pas dans la base de données
- quatre processeurs permettant de générer
    1. un livre contenant les paroles sans les accords ;
    2. un livre contenant  accords et paroles ;
    3. un livre contenant uniquement les grilles d'accords ;
    4. un mode défilement des paroles avec possibilité de
      synchronisation avec tout logiciel de lecture ou d'écriture
      compatible jack (la synchronisation est disponible en mode Linux
      uniquement). Ce mode est désactivé sur certaines versions du logiciel.

Pour chacun de ces modes la gestion des écran de configuration permet
de faire les réglages précis des différentes options de sortie :

- **Texte :** dans ce mode, les paroles seules apparaissent, sans 
   aucune représentation d'accord. Ceci engendre des choix de police
   de caractères, de marges, de taille de page etc..
- **Accord et textes :** dans ce mode, le texte et les accords sont affichés, avec
   les même choix que ceux précédemment évoqués.
- **Accords :** dans ce mode, les accords ne sont affichés. Il est 
   utile pour les musiciens d'accompagnement, avec
   les même choix que ceux précédemment évoqués.
- **Mémoire :** dans ce mode, un monitoring des paroles est proposé
   pour permettre le suivi des paroles. Des options de position de
   fenêtre de monitoring jusqu'au temps mort avant début du morceau
   sont proposées.

ChordV utilise le langage de balises très efficace et simple de Chord
Pro dont certaines balises sont étendues.

Voici pour mémoire un exemple de fichier chord pro :

~~~
{title:Let it be}

{subtitle: Lyrics ansd music :  Paul McCartney, John Lennon}
{Subtitle: Apple Label}
{columns:1 }
When I  [C] find myself in  [G]  times of trouble
Am Mother  [G] Mary  [F]  comes to me
[C] Speaking words of  [G] wisdom, let it  [F | C/E] be.       [Dm7][C]
And  [C] in my hour of  [G]  darkness
She is  [Am] standing  [G] right in   [F]  front of me
[C] Speaking words of  [G] wisdom, let it  [F | C/E] be.       [Dm7][C]
~~~~



## Conception du logiciel 


Le logiciel est Open source, développé en C++ avec la bibliotèqiue Qt.
Il peut être compilé sous Linux, MacOsX ou Windows.

Les sources du logiciel sont disponible sur le serveur Git à l'adresse https://github.com/gillesmaire/chordv


