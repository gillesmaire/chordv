# Production MIDI via MMA


## Présentation

ChordV par est cabable de générer des accompagnements musicaux grâce au système MMA.

MMA est un langage permettant de produire une orchestration au format MIDI et ce logiciel développé par le canadien Bob van der Pel. Le projet est disponible à l'addresse [MMA](melloword.ca/mma) mais il n'est pas nécessaire de le connaître pour l'utiliser dans ChordV.

Une documentation en langue française est disponible à l'adresse https://github.com/gillesmaire/MMAGMA/tag/LastRelease

MMA utilise des Grooves et des accords. Les accords sont disponibles dans chordV et la balise Style vous permet d'appeler un des nombreux styles musicaux fournis par MMA.

Ceux qui étudieront MMA ou qui demanderont à certaines IA d'écrire leur propre groove MMA pourront les ajouter facilement au logiciel.

## Paramatrage des Styles

Un style doit est défini en entête de chaque chanson, bien qu'il existe un style par défaut permettant par
exemple d'écouter une chanson et de vérifier qu'il ne manque pas de temps.

La balise Style peut être ajoutée de plusieurs façons :

- en entrant directement la balise **{style:stdlib/ballad}}** dans l'entête de la chanson. Il faut respecter la syntaxe style: et ensuite donner le répertoire du style suivi d'un / suivi du style voulu.
Sous Linux les styles sont disponibles dans le répertoire /usr/share/mma/lib/ dans lequel on trouve les
répertoire stdlib et les différents fichiers de la famille stdlib. Nous verrons qu'on peut fabriquer ses propres styles et les ranger dans le répertoire utilisateur sous Linux ~/.config/ChordV/ChordV/MMA/
- en cliquant sur le bouton **En tête de chanson** puis sur l'onglet **Style** de la barre des boutons
- enfin en cliquant dans la rubrique **Insérer une nouvelle chanson** de la rubrique **Entête de chanson**



![En cliquant sur En tête de chansons puis Style](images/SelectionGroove2.png)


1. Entête de chanson
2. Style permet de choisir  **Insérer une nouvelle chanson** présente une grille ou on peut rentrer 
les principaux champs d'une chanson dont le style.
3. Le bouton Style permet d'actionner la boite de dialogue de sélectio d'un groove.
4. À gauche les grooves ont été classé en plusieurs types permettant de retrouver plus facilement les styles par type
5. Permet de sélectionner le groove choisi.
6. Optionnellement on peu donner une note au groove pour pouvoir le resélectionner pour une autre chanson.
7. On doit valider ou annuler pour sortir de la fenêtre.

## Autres champs  fournis par l'insertion d'un nouvelle chanson

Les champs suivant peuvent être sélectionnés indifférament via le choix  global *Insérer une nouvelle chanson** ou par les sélections individuelles : 

- Titre 
- Sous-titre
- Tempo
- Temps
- Style 
- Colonne 

## Champs fournis uniquement individuellement : 

- Début et fin de refrain : les refrains seront dupliqués après chaque couplet
- Début et fin de solo : un solo  n'est pas dupliqué à chaque couplet
- Début et fin de couplet : les accords de couplet sont dupliqués autant de fois que nécessaire.





