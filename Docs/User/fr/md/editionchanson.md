# L'édition d'une chanson 

![Éditer les chansons](images/EcranEdition.png )

1. Le menu édition permet d'accéder aux fonctions rechercher remplacer
et de zoomer la police de caractères. En regard les items du menu vous
disposez de raccourcis clavier.
2. Les icones permettent d'insérer les Titres de couverture, les mesures
et toutes les informations qui sont surlignées en violet sur la figure.
3. La zone de texte vous permet d'éditer texte et accords les chansons
au format chord pro
4. La partie log affiche des messages d'erreur étiquetés en rouge
et des messages de succès étiquetés en vert.
5. Quand vous sélectionner un accord, en actionnant la molette de la
souris vers le haut ou le bas vous montez ou descendez la durée d'un
accord. Ainsi on passe du [Do#x2] au [Do#] puis au [Do:2] en tournant
la molette vers soi.
6. Un navigateur table des matières permet de se rendre directement à
la chanson désirée

## Menu Fichier 

Le menu Fichier permet de créer un nouvelle collection de chansons via le menu **Fichier/Ouvrir un projet**.

On peut via se menu et par l'item **Derniers projets** retrouver les dernièrs recueils de chansons. 

Un recueil de chansons peut être sauvegardé par le menu **Fichier/Sauvegarder** ou **Fichier/Sauvegarder comme** si on veut sauvegarder le carnet de chanson dans un autre fichier.

Il est possible d'exporter le document vers un gros fichier au format texte via l'item **Exporter vers le format cho3** le résultat sera un fichier à plat contenant ce que l'on voit à l'écran. 
Sinon le fichier au format chop est plus condensé. 
On peut importer un fichier cho3 via le menu **Importer un fichier cho3**

On peut également exporter un chanson ou toutes les chansons dans le format chop mais lisible à l'écran.

Le menu derniers projets permet d'ouvrir les derniers ensemble de chansons, traités.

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

### Entête du document 

L'entête de document comprend trois boutons : 

- Titre de couverture
- Sous titre de couverture
- Version du document


Chacun de ces boutons vous présente une boite de dialogue dans laquelle vous pouvez entrer
l'information demandée et un clic OK insèra cette information dans votre document  : 

![Titre de couverture](images/TitreCouverture.png )



Le bouton Ok provoquera dans votre document la ligne suivante : 

~~~
{cover_title:Les jetés de l'Encre}
~~~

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
Ces styles ne sont pas des champs libres et correspondent chacun à un modèle de groove MMA. 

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

Si vous ajouter vos groove par la suite il vous faudra les ajouter dans ce même répertoire.


#### Insérer une nouvelle chanson

Plutôt que de remplir chaque champ individuellement, on peut passer par le bouton **Insérer une nouvelle chanson**

Cela provequera l'apparition d'une seule fenêtre regroupant les principaux hamps précédemment évoquées :


![Insérer une chansons en un seul bloc](images/InsérerUneChanson.png)



### Corps de la chanson

Dnaas le corps de la chansons :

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




Pour créer une nouvelle chanson, le bouton insérer une nouvelle chanson vous présentera une fenêtre permettant de renseigner les informations autres que les accords et les paroles : le tempo, le nom de la chanon son auteur.




## La partie éditeur 

La partie édition permet d'entrer dans l'éditeur de chansons elle est 



1. La zone de menu permet d'accéder aux différentes fonctionnalitésde ChordV 
2. La zone de gesion des composants permet d'inclure des macros éléments dans le document.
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

Les accords sont donnés entre crochets par exemple [Sol] on peut aussi noter [solo(III)] pour indiquer un sol avec un baré sur la troisième case. En fait le champt entre les parenthèses est libre et sert à différencier les noms d'accords identiques.

Vous verrons dans le chapitre concernant les accords comment créer de nouveaux accords et comment monter ou déscendre la tonalité d'un morceau. 


## La table ds matières

La table des matières permet de se déplacer ans l'éditeur de la chanson  en cliquant sur un titre de chanson dans la partie droite de la fenêtre.


![Liste des chansons](images/tabledesmatières.png)


## La barre des status 

![La barre de status](images/Barrestatus.png)

La barre des status présente les informations suivantes : ￼

1. La fenêtre dans laquelle on se trouve peut être l’éditeur de texte, les définitions globales, les réglages du mode texte, les réglages du mode accord, les réglages du mode accord et texte et la gestion du monde monitoring des paroles.
2. Le nom du fichier qui apparait en vert si le fichier peut être modifié et en rouge dans le cas contraire
3. Le nom du répertoire qui apparait en vert si le répertoire peut être accessible en écriture modifié et en rouge dans le cas contraire
4. Le nombre de chansons contenues du fichier courant
5. Le nom de la chanson sélectionnée ou la chanson dont la sélection est conservée.
6. Un mode de blocage permettant de garder la chanson sélectionnée sauvegardée, ce qui peut s’avérer utile si on travaille en mode monitoring des paroles notamment dans le cas d’une séance d’enregistrements où la chanson sera enregistrée plusieurs fois.
