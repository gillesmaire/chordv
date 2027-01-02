# Production des livrets au format PDF

## Présentation 

ChordV permet à partir des chansons préparées dans l'éditeur de générer des documents au format PDF.
Trois types de documents sont disponibles :

- Les textes des chansons pour ceux qui n'ont pas besoin d'informations musicales
- Les textes des chansons agrémentés des accords de guitare pour ceux qui souhaitent apprendre les chansons
- Les accords de guitare pour les accompagnateurs.

L'éditeur de texte comprend des informations qui seront utiles pour chacun des livrets et également pour la production musicale, cela signifie qu'il n'est pas obligatoire de remplir toutes les informations si l'on souhaitent juste éditer des carnets de chant mais qu'il est important de remplir le maximum de chanmps pour 
ceux qui souhaitent produire des accompagnements sonores.

Pour l'édition des carnets de chant, avec ou sans les accords ou même sans les paroles pour les grilles d'accord, 
la solution retenue est : 

- de permettre une configuration de base commune dans la présentation comprenant la tailles, le type et la couleur
des polices de caractères pour chaque type de  livrets
- de pouvoir modifier la configuration pour changer certains paramètres.

Ainsi on permet d'établir une charte graphique commune pour l'ensemble des carnets de textes seuls ou de carnets avec accords et pour chaque carnet, par exemple par auteur, de pouvoir faire varier unniquement la couleur de couverture et la photo de l'auteur des chansons par exemple.

Ce double niveau de paramétrage permet de gérer des collections homogènes.

## Paramétrages et édition de livrets sans accords


### La définition des livrets  de parole 

Via le menu Outils/Préférences on peut sélectionner l'onglet Carnets de chant pour voir apparaître l'écran
de définition des paramètres par défaut du mode carnet de chant on dispose de la fenêtre suivante :



![Éditer les chansons](images/ParametrageLivretsParoles.png)



#### Champ taille de la page 


1. Largeur de la page permet de définir la largeur de la page et l'unité métrique de cette dimension qui est  ici 210 mm.
2. Hauteur de la page permet de définir la hauteur de la page et l'unité métrique de cette dimension qui est  ici 297 mm.
3. Permet de choisir la taille de la page en dimension A4 A5 A3 etc. Ce choix modifie automatiquement les 
valeurs des deux champs précédents. 
4. Le champs à l'italienne permet de positionner l'écriture sur la page en mode portrait ou à l'italienne si le bouton est coché.


#### Les marges 

5. permet de choisir la taille des marges horizontales gauche dans l'unité métrique voulue
6. permet de choisir la taile de la marge verticale haut dans l'unité métrique voulue


#### Les polices

7. police de caractères utilisée pour les paroles des chansons 
8. police de caractères utilisée pour les titres des chansons
9. police de caractères utilisée pour les sous-titres des chansons
10. police de caractères utilisée pour les commentaires
11. police de caractères utilisée pour les commentaires en italique
12. police de caractères utilisée pour les commentaires en boîte

Chaque bouton ![](images/BoutonPolice.png) en regard d'une police permet de définir précisément les divers 
attributs propres à chaque police :

1. La famille de polices
2. La graisse de la police
3. La taille de la police
4. Utilisation de caractères soulignés ou barrés
5. Couleur de la police de caractères 
6. Couleur du fond
7. Validation


![Choix d'une police](images/ChoixDesPolices.png)


#### La numérotation des pages


13. La numérotation des pages pa défaut est au centre mais peut être à droite ou à gauche
14. Le style de numérotation peut être 
    - 1 
    - -1- 
    - 1/50
    - <<1>>
15. La distance du numéro par rapport au pied de page est par défaut à 10 mm mais peut être modifiée
16. Police des numéro de page est la police choisie pour les numéros de page.

#### Topologie de la page 

17. Le mode recto verso peut être : 
    - Recto
    - Recto-verso 
    - Recto-verso avec début de chanson toujours sur la page de droite des livrets
18. La couleur du papier permet de définir la couleur de fond des pages
19. Force le nombre de colonnes permet de laisser les choix faits dans les chansons où en fonction de la longueur
des vers on peut caser ou pas plusieurs colonnes par page. On peut également forcer le nombre de colonne par page 
de façon arbitraire


### La zone contenu

La zone contenu désigne principalement le mode de fabrication est obtenue en cliquant sur le deuxième onglet appelé **Contenu** à côté de l'onglet **Document**
Il permet de gérer : 

- la couverture du livret
- la table des matière
- divers autres réglages globaux 



![Zone de contenu](images/SelectionTocCouv.png)



#### Couverture

1. On peut activer ou  désactiver la couverture pour en choisir une sur mesure
2. On peut choisir la police de caractères de la couverture qui permettra de choisir tous les paramètres inhérants aux polices de caractères mais également la couleur de la police de titre ainsi que la couleur de la page, ce qui permet une page de couleur
3. Le titre peut être positionné à 1/4, 1/2 ou 1/8  de la page de couverture. Ce titre est le titre qui a été donné par la balise {cover_title:xxxx}
4. Image permet de sélectionner une image à positionner sur la couverture, le premier bouton contenant le caractère - permet de supprimer l'image
5. Le deuxième bouton avec trois points permet de sélectionner une image sur le disque de votre ordinateur

#### Table des matières

6. L'espacement interligne peut être déterminé entre les différentes valeurs données dans la liste correspondante
7. La marge de la table des matière peut être définie
8. Le nombre de colonnes permettent de positionner la table des matières sur une ou plusieurs colonnes
9. Police de la table des matière permet de positionner la police de la table des matières
10. Caractères epsace permet de selectionner les caractères entre le titre et le numéro de page il peut être
     - des points
     - des traits
     - des caractères blancs
11. La table des matière peut être placée avant les pages de chanson ou à la fin du livret ou être omise. 


#### Divers

12. Nom du fichier de sortie permet de différencier les sortie texte pur, texte et accords ou uniquement accord. Par défaut le nom text est donné au mode texte.
13. Espacement vertical du texte permet de comprimer la table des matières
14. On peut limite le nombre de sous titre afin d'éviter la multiplication des informations en début de chaque chanson
15. Année, compositeur, Arriste et paroler peuvent être supprimés ou gardés
16. L'ouverture en plein écran permet un affichage maximal
17. Titre en majuscule la police des titre est forcée en majuscule


