BuildMMAGrooves - utilitaire indépendant Qt 6 / SQLite

Fichiers :
  BuildMMAGrooves.cpp
  BuildMMAGrooves.pro

1. Créer une copie de la base ChordV (ne pas lancer le programme sur la base de travail pour le premier essai) :
   cp -a ~/.config/ChordV/Chord.db ~/.config/ChordV/Chord-test.db

2. Ouvrir BuildMMAGrooves.pro dans Qt Creator et sélectionner un kit Qt 6 avec le module Qt SQL.
   Compiler le projet.

3. Depuis un terminal, lancer l'exécutable en lui passant la copie de la base :
   ./BuildMMAGrooves /home/gilles/.config/ChordV/Chord-test.db

   Le deuxième argument facultatif permet de préciser le répertoire de la bibliothèque MMA :
   ./BuildMMAGrooves /home/gilles/.config/ChordV/Chord-test.db /usr/share/mma/lib

Le programme vérifie avant toute modification que la bibliothèque stdlib a été parcourue et que
stdlib:Ballad a été trouvé. Si cette vérification échoue, la base n'est pas modifiée.

Le programme reconstruit MMAGrooves dans une transaction SQLite. Il conserve les lignes dont
la bibliothèque n'existe pas dans l'arborescence MMA parcourue (notamment les grooves personnels).
Il attribue des Id explicites à partir de 1.

Après le test, vérifier dans SQLite :
   SELECT COUNT(*) FROM MMAGrooves WHERE Library = 'stdlib';

   SELECT Name, Family, Variant, Ending
   FROM MMAGrooves
   WHERE Name COLLATE NOCASE IN ('stdlib:Ballad', 'stdlib:Ballad1');

Ne recopier le résultat dans Chord.db qu'après avoir examiné le bilan et validé les données.
