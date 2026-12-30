# L'édition d'une chanson 

![Éditer les chansons](images/EcranEdition.png)

1. Le menu édition permet d'accéder aux fonctions Fichier (ouvrir, fermer,...), à l'Édition (copier, coller,.. ), aux différentes fenêtres ou vues, aux Outils et à l'Aide.
2. Les icones permettent d'insérer les Titres de couverture, les mesures
et toutes les informations qui sont affichées sur la figure.
3. La zone de texte vous permet d'éditer texte et accords les chansons
au format chord pro.
4. Un navigateur table des matières permet de se rendre directement à
la chanson désirée
5. La partie log affiche des messages d'erreur étiquetés en rouge.
et des messages de succès étiquetés en vert.
6. Diverses informations sont afficher sur la dernière ligne de l'application.

## Menu Fichier 

Le menu Fichier permet de créer un nouvelle collection de chansons via le menu **Fichier/Ouvrir un projet**.

On peut via ce menu et par l'item **Derniers projets** retrouver les dernièrs recueils de chansons. 

Un recueil de chansons peut être sauvegardé par le menu **Fichier/Sauvegarder** ou **Fichier/Sauvegarder comme** si on veut sauvegarder le carnet de chanson dans un autre fichier.

Il est possible d'exporter le document vers un gros fichier au format texte via l'item **Exporter vers le format cho3** le résultat sera un fichier à plat contenant ce que l'on voit à l'écran. Votre fichier de travail ne sera plus un fichier binaire mais un fichier au format chord pro.
Le fichier au format chop est plus condensé et non lisible directement.
On peut importer un fichier cho3 via le menu **Importer un fichier cho3**

On peut également exporter un chanson ou toutes les chansons dans le format chop mais lisible à l'écran.

Le menu derniers projets permet d'ouvrir les derniers chansons traitées.

Les autres items des menus Edition, Fenêtre, Outils est Aide sont présentés dans les différents chapitres de ce document.

## Les boutons de sélection 

Les boutons de sélection permettent d'entrer des commandes dans l'éditeur sans avoir à 
se rappeler de leur syntaxe. 

Ils sont répartis dans différents onglets : 

- Entête de document
- Entête de chanson
- Corps de la chanson
- Information 
- Divers


Si on connaît la syntaxe des balises on peut peut les entrer au clavier en tapant par exemple  `{Title:Le temps des cerises}`. 
On peut aussi utiliser des boutons présents dans la ligne de sélection. 

La première rangée de boutons sert à  afficher les boutons de la catégorie, boutons  qui sont cliquables . Ainsi en cliquant sur l'onglet `Entête de chansons`  on fait apparaître 
les boutons relatifs à l'entête de chanson.
En cliquant sur le bouton dans la ligne suivante  :
- on insère une balse simplesi le bouton concernait une balise sans argument 
- on affiche  une boite d'entrée plus ou moins sophistiquée demandant par exemple la valeur d'une balise.

En double cliquant sur un mot clé comme {cover_title:Les Jetés De l'Encre}, on voit apparaître la boite de dialogues permettant de changer le titre.

Nous allons passer en revue les différents types de boutons.


### Entête du document 

L'entête de document comprend trois boutons : 

- Titre de couverture
- Sous titre de couverture
- Version du document


Chacun de ces boutons vous présente une boite de dialogue dans laquelle vous pouvez entrer
l'information demandée et un clic OK insèra cette information dans votre document  : 

![Titre de couverture](images/TitreCouverture.png )


Le bouton Ok provoquera l'insertion de la ligne suivante dans la page de couverture de votre document : 

~~~
{cover_title:Le titre de vos recueils}
~~~

Sous titre de couverture provoquera l'insertion de la ligne : 

~~~
{cover_subtitle:Le sous-titre de vos recueils}
~~~
Quant à la version du document c'est un numéro de version qui s'il est activé viendra s'afficher de la page de couverture du document.

Pour changer la couleur de fond de la page de couverture, afficher une éventuelle image  et les polices vous devrez activer le menu fenêtre/Mode texte. Ces informations
seront les mêmes pour les carnter de paroles, de paroles et musiqes et de musiques.


Une page de couverture peut avoir un certain nombres de paramètres que nous détaillerons plus loin pour permettre un rendu de la forme suivante: 

![Exemple de couverture](images/Couverture.png)


### Entête de chansons

#### Entêtes élémentaires

Les entêtes de chansons comprennent des champs parfois élémentaires parfois plus globaux basés sur le même principe que le précédent, on trouve dans cette catégorie : 

- **Titre** : qui est le titre de la chanson
- **Sous-titre :** qui est un sous titre de chanson
- **Temps :** par défaut 4/4 qui permet d'entrer la mesure
- **Tempo :** par défaut 120 qui permet d'entrer le tempo du morceau


Ainsi que les champs :

- **colonnes** qui permettent d'afficher les textes des chansons sur plusieurs colonnes.
- **Saut de colonne** : qui permet d'afficher la suite dans la colonne suivante ou la première si on est en dépassement du nombre de colonne.
- **Saut de Page** forcera un saut de page au cas où une chanson ferait plusieurs pages et qu'on veut forcer la suite sur une fin de couplet par exemple.

Deux champs sont un peu particuliers et proposent une interface moin triviale :

- Sélection style
- Insérer une nouvelle chanson

#### Sélection style 

En cliquant sur la sélection style on obtient la fenêtre suivante qui permet d'indiquer le style musical de la chanson.
Ces styles ne sont pas des champs libres et correspondent chacun à un modèle de groove MMA, mais si on ne souhaite pas utiliser MMA on peut mettre les noms de style souhaités.


![Information](images/SelectionGroove.png)



Cette sélection est basée sur le modèle de Groove de MMA qui référence les grooves sous la forme
famille/nom où famille peut être par exemple casio et le type est polka

1. dans la partie 1 on peut cliquer sur le type de musique. 
2. dans la partie 2 on voit apparaître les différents styles de groove.
3. On peut dans la partie 3 donner une note aux grooves, notes qui sert à réperer ses grooves préférés.
4. Le type préféré permet de garder ouvert à droite la fenêtre avec son type  de groove préféré. 

L'appui sur le bouton Ok provoquera dans l'éditeur l'inscription de la ligne 

~~~
{style:stlib/ballad}
~~~

La liste des grooves est analysée à partir des fichiers de groove qui sous Linux sous situés à l'emplacement  /usr/share/mma/lib/

Nous verrons dans la partie Outils/Préférences comment on peut ajouter ses propres styles musicaux qui apparaitrons dans la rubrique **Styles-Personnels**.

#### Insérer une nouvelle chanson

Plutôt que de remplir chaque champ individuellement, on peut passer par le bouton **Insérer une nouvelle chanson**

Cela provequera l'apparition d'une seule fenêtre regroupant les principaux hamps précédemment évoquées :


![Insérer une chansons en un seul bloc](images/InsérerUneChanson.png)



### Corps de la chanson

Le corps de la chansons comprend des solos, des refrains (chorus en anglais) et des couplets (verse en anglais)

La balise verse est optionnelle, tout ce qui n'est pas entre balise est considéré comme un couplet, la ligne blanche servant de séparateur entre les couplets.
On peut mettre plusieurs solos, sachant que les solos ne sont pas répétés entre chaque couplet.
Les grilles A VOIR.

- Le bouton **Début de solo** affiche {start_of_solo} ou {sol} en notation abrégée
- Le bouton **Fin de  solo** affiche {end_of_solo} ou {eol} en notation abrégée
- Le bouton **Début de chorus** affiche {start_of_chorus} ou {soc} en notation abrégée
- Le bouton **Fin de chorus** affiche {end_of_chorus} ou {eoc} en notation abrégée
- Le bouton **Début de couplet** affiche {start_of_verse} ou {sov} en notation abrégée
- Le bouton **Fin de couplet** affiche {end_of_verse} ou {eov} en notation abrégée
- Le bouton **Début de grille** affiche {end_of_grid} ou {eog} en notation abrégée
- Le bouton **Fin de grille** affiche {end_of_grid} ou {eog} en notation abrégée



### Informations

- Le bouton **Compositeur** permet d'ajouter une balise indiquant le nom du compositeur sous la forme {composer:Nom du compositeur}
- Le bouton **Parolier** permet d'ajouter une balise indiquant le nom du parolier sous la forme {Lyricist:Nom du parolier}
- Le bouton **Arrangeur** permet d'ajouter une balise indiquant le nom de l'arrangeur sous la forme {arranger:Nom de l'arrangeur}
- Le bouton **Artiste** permet d'ajouter une balise indiquant le nom du compositeur sous la forme {composer:Nom de l'artiste}
- Le bouton **Album** permet d'ajouter une balise indiquant le nom du compositeur sous la forme {album:Nom de l'album}
- Le bouton **Droit d'auteur** permet d'ajouter une balise indiquant la licence sous la forme {copyright:Nom de la licence}
- Le bouton **Année** permet d'ajouter une balise indiquant le nom de l'année de sortie sous la forme {year:Année de sortie}
- Le bouton **Durée** permet d'ajouter une balise indiquant la durée du morceau sous la forme {duration:durée}
- Le bouton **Clé** permet d'ajouter une balise indiquant l'armature du morceau sous la forme {key:armature}


### Divers 


Pour créer une nouvelle chanson, on utilise la balise **new_song**.

Le bouton **Insérer une nouvelle chanson** vous présentera une fenêtre permettant de renseigner les informations autres que les accords et les paroles : le tempo, le nom de la chanon, son auteur. Le bouton **insérer une nouvelle ajoute automatiquement la balise **new_song**.




## La partie éditeur 

La partie édition permet d'entrer dans l'éditeur de chansons, elle est composée de plusieurs zones :


1. La zone de menu permet d'accéder aux différentes fonctionnalitésde ChordV 
2. La zone de gestion des composants permet d'inclure des macros éléments dans le document.
3. La zone d'édition comprend le texte de la chanson et des balises entourées par des accolades
4. La zone Table des matières permet de lister les chansons et de positionner la zone d'édition 
sur le début d'une chansons.
3. La zone de définition avec ses onglets d'entête (Document, chanson, Corps, informtons, Divers)
permet de positionner les valeur comme par exemple {time:4/4}
5. La zone de messages permet de suivre le déroulement des tâches
6. Le menu d'informations affiches un certains nombres d'informations.


Nous pouvons voir dans la zone  d'édition que nous  disponsons de balises entourées par des accolades fermantes ou ouvrantes certaines ont une portée globale sur l'ensemble du document, d'autres une portée locale sur une chanson.

### Les entêtes de documents

Les balises Entêtes de document  concernent le livret, c'est à dire la page de couverture de chaque recueil. Chaque livret généré par ChordV possédera les attributs suivants sur la page de couverture : 

- **cover_title :** est le type principal sur la page de couverture
- **cover_subtitle :** est sous type optionnel sur la page de couverture
- **version :** est la version du document

### Les entêtes de chanson


Les entêtes de chanson sont les informations non plus relatives aux document mais à chaque chanson.
On y trouve par exemple : 

- **tempo :** qui est nombre de pulsation par minute
- **time :** qui est la signature rythmique
- **key :** est la tonalité du morceau
- **style :** est le groove c'est à dire le style du morceau par exemple ballad, tango etc...


### Autres entêtes

Dautres entêtes permettent de prévoir plusieurs colonne pour les livrets. Certaines chansons qui ont peu de pieds par vers peuvent entrer dans une page en deux ou pluiseurs colonnes.

On peut aussi déclarer un solo et une fin de solo par des balises {start_of_solo} ou {end_of_solo}
Il existe un balise important qui est {start_of_chorus} ou {end_of_chorus} qui permet de définir un refrain.

La différence entre un refrain et un chorus réside dans le fait que le refrain revient entre chaque couplet alors que le chorus n'est joué qu'une fois.

### Les accords 


#### Insérer un accord

Les accords sont affichés entre crochets par exemple [Sol] on peut aussi noter [Sol(III)] pour indiquer un sol avec un barré sur la troisième case. En fait le champs entre les parenthèses est libre et sert à différencier les noms d'accords identiques.

Une option de configuration permet de préférer la notation anglaise à savoir [G] ou [G(III)].


Il est possible mais inutile de répéter les accords sur chaque couplet. Les accords du premier couplet sont automatiquement copié dans les couplets suivants.

On peut entrer un accord dans le texte de deux façons : 

- en entrant à la main un crochet  ouvrant le nom de l'accord et un crochet fermant. 
- on peut aussi double cliquer à l'endroit d'insertion faire apparaître la fenêtre suivante : 


![Assistant de sélection de l'accord](images/ChordSelection.png)


1. On peut sélectionner l'accord dans la liste des accords. On voit que le nom D(V) désigne l'accord de Ré barré qui est différencié du D. On peut choisir d'autres noms entre
les parenthèses par exemple on peut  définit cet accords sous la forme D(barré5).
2. L'accord représenté automatiquement sur le manche. 
3. En cliquant sur Insérer l'accord l'accord est inséré sous le curseur dans l'éditeur de texte.
4. On ferme la boite de dialogue par le bouton Fermer
5. On peut supprimer un accord qui est en double ou qu'on ne souhaite pas utiliser
6. Diverses notations sont affichées, on peut sélectionner ces champs pour faire des copier coller mais tout changement dans ces cases est inopérant.
7. On peut chercher un accord par un filtre ou trier ces accords par nom, par index dans la base de données des accords, ou par position sur le manche (frette)
8. On peut définir un nouvel accord qui ne figure pas dans la base des accords de ChordV. Si vous souhaitez enregistrer de nouveaux accords et les communiquer à l'auteur,
il pourra enrichir la base. 
9. Il est possible d'importer de nouveaux accords.


#### Définir un accord 


Le bouton de définition de l'accord présente un manche de guitare permettant de définir d'autres accords qui ne sont pas présent dans le logiciel

![Définition d'un accord](images/DéfinitionAccord.png)


Sur la manche de la guitare on peut à l'aide de la souris : 

- Sélectionner un placement de doigt sur la corde voulue. La placement sera affiché en vert
- Faire sonner la corde à vide en cliquant sur la bande noire représentant le sillet du haut. 
- Ne pas faire sonner la corde en cliquant une deuxième fois sur la sillet du haut.
- Pour déplacer la note cliquer simplement sur la case voulue. La note précédente sera déplacée, on ne peut avoir deux cordes enfoncées en même temps.

1. La zone 1 permet de sélectionner les cases comme expliqué précédemment
2. La Zone 2 est une zone copiable mais pas modifiable donnant le nom de l'accord
3. La Zone 3 est une zone copiable mais pas modifiable donnant le nom de l'accord traduit
4. Le nom de l'accord trouvé dans la base
5. La définition de l'accord en notation cases
6. Le nom de l'accord qui peut ici être ajustée manuellement
7. Ajoute l'accord dans la base. Une fois l'accord ajouté il est considéré comme approuvé et ajouté dans la base. Nous allons voir un autre mode d'importation d'accords par lot
qui afficheront des accords dans la base qui demandent à être approuvés.
8. Indique que l'accord est dans la base
9. Insique que l'accord a été validé

#### Importation d'accords

![Importations accord](images/ImportationAccords.png)


Pour ne pas avoir à copier un par un les accords que l'on souhaite importer la troisième partie de la fenêtre de définition des accords permet : 

1. De copier coller ou de créer des accords sous la syntaxe : C(III)=3 0 0 3 3 3 0
2. Le bouton importation importera tous les accord et ne les considèrera pas comme approuvé. Il faudra passer par l'onglet d'approbation d'accord pour les appouver.

**Remarque :** la notation 3 0 0 0 3 3 3 0 est bien sur 7 chiffres.

- le premier désigne un barré sur la troisième case
- les 6 autres désigent la position relative par rapport à la case du barré

### Écran d'approbation des accords


Le menu Outils/Definition de l'accord présente la fenêtre de définition de l'accord, agrémentée d'un onglet supplémentaire nommé **Approuver**. 

![Approbation des accords importés](images/ApprouverSupprimer.png)

C'est un accès plus direct pour faire défiler tous les accords et :

1. Sélectionner un accord importé et donc non encore validé
2. Supprimer l'accord
3. L'approuver


## La table des matières

La table des matières permet de se déplacer dans l'éditeur de la chanson  en cliquant sur un titre de chanson dans la partie droite de la fenêtre.


![Liste des chansons](images/tabledesmatières.png)


## Les Conversions

Le Menu Outils Conversion propose trois items de conerstion :

1. Les accords avec la ligne d'accord au dessus du texte
2. Changer la langue des accords du projet courant 
3. Transposer les accords
4. Remplacer Espace Accord Espace par [Accord]


### Les accords avec la ligne d'accord au dessus du texte

Certaines chansons disponibles sur le net sont fournies avec une ligne d'accords au dessus des paroles. Cette option
permet d'inclure les accords  dans la ligne de parole.

Afin de ne pas mettre en péril la chanson éditée, l'action se fera sur un éditeur indépendant que l'on pourra copier coller dans l'éditeur principal.

![Conversion accords au dessus du texte](images/AccordsDessusDedans.png)

Le mode opératoire est le suivant : 

1. Menu Outils/Conversion/Les accords avec la ligne d'accords au dessus du texte
2. Une interface s'affiche
3. Copier le texte de la chanson avec les accords au dessus ou appuyer sur le bouton Démonstration qui fournit une chanson de Barbara vous permettant de tester le mode opératoire.
4. Régler la langue du fichier de départ
5. Régler le symbole désignant les accords mineurs ou majeurs du fichier à convertir
6. Régler la langue du fichier destination
7. Régler le symbole désignant les accords mineurs ou majeurs du fichier destination
8. Appuyer sur le bouton convertir. Le texte est automatiquement copié dans le presse papier et peut être inséré comme un chansons dans votre éditeur par un simple CONTROL V.
9. Appuyer sur le bouton effacer pour recommencer. 


### Changer la langue des accords du projet courant

Certains préfèrent voir les accords sous la forme [Rém], d'autres sous la forme [Ré-] d'autres sous la forme [Dm] d'autres sous la forme [D-].
Cette option permet de passer sur tous le document les accords d'un des mode vers l'autre. Seuls sont concernés les accords Orgine qui seront
gransformés en accords destination et ce sur l'ensemble du document en cours.


![Conversion de la langue des accords](images/ChangerLangueAccords.png)


1. Permet de définir la lanque des accords concerné par la conversion
2. Permet de définir quel est le caractère mineur concerné par la conversion
3. Permet de définir la langue des accords à l'arrivée
4. Permet de définir le caractère mineur à l'arrivée
5. Une fois les paramètre 1,2,3 et 4 sélectionner la conversion s'effectuer
6. Permet de fermer la fenêtre


Il se peut que votre document contiennne certains accords sous la forme Lam, d'autres sous la forme A- et d'autres sous la forme Am, 
dans ce cas il faudra lancer plusieurs fois la conversion avec des réglaces successifs.


### Transposer les accords 


Il est possible de tansposer les accords, c'est à dire de changer la tonalité du morceaux en montant  ou en descendant les accords d'une chanson.
La transposition d'accord se fait par le menu Outils/Conversion/Transposition d'accords qui affiche la la boite de dialogue suivante : 

![Transposition d'accords](images/TranspositionDAccords.png)



1. On peut sélectionner  dans le nombre de demis-ton à transposer 
   - soit en modifiant la boule dans le fer à cheval 
   - soit en actionnant les flèches haut ou bas dans la ligne d'édition 
   - soit en renseignant le nombre de demi ton en nombre positifs ou négatifs
2. Par défaut la transposition se fait sur la chanson sous laquelle est positionné le curseur d'édition, mais
est possible de définir la plage de transposition :
   - seulement sur la chanson courante qui est le choix affiché par défaut
   - seulement sur l'accord courant
   - seulement sur la ligne courante 
   - sur tout le document, c'est à dire sur toutes les chansons.
3. Le bouton fermer permet de quitter la boite de dialogue sans effectuer d'opération
4. Le bouton Appliquer effectuer la transposition d'accords sur la zone sélectionnée


### Remplacer Remplacer Espace Accord Espace par [Accord]

Cette option permet de remplacer les lignes du style ;

~~~
Lam Bonjour bonjour Mi les amis 
~~~

Par

~~~
[Lam] Bonjour bonjour [Mi] les amis
~~~


Cela permet de dégrossir le travail de mise en forme d'un chansons, mais la ligne 

~~~
La chance aux chansons
~~~

Sera traduite par 

~~~
[La] chance aux chansons
~~~

C'est donc un outil approximatif qui demande une relecture attentive.


## La barre des status 

![La barre de status](images/Barrestatus.png)

La barre des status présente les informations suivantes : ￼

1. La fenêtre dans laquelle on se trouve peut être l’éditeur de texte, les définitions globales, les réglages du mode texte, les réglages du mode accord, les réglages du mode accord et texte et la gestion du monde monitoring des paroles.
2. Le nom du fichier qui apparait en vert si le fichier peut être modifié et en rouge dans le cas contraire
3. Le nom du répertoire qui apparait en vert si le répertoire peut être accessible en écriture modifié et en rouge dans le cas contraire
4. Le nombre de chansons contenues du fichier courant
5. Le nom de la chanson sélectionnée ou la chanson dont la sélection est conservée.
6. Un mode de blocage permettant de garder la chanson sélectionnée sauvegardée, ce qui peut s’avérer utile si on travaille en mode monitoring des paroles notamment dans le cas d’une séance d’enregistrements où la chanson sera enregistrée plusieurs fois.
