# Production MIDI via MMA


## Présentation

ChordV par est cabable de générer des accompagnements musicaux grâce au système MMA.

MMA est un langage permettant de produire une orchestration au format MIDI et ce logiciel développé par le canadien Bob van der Pel. Le projet est disponible à l'addresse [MMA](melloword.ca/mma) mais il n'est pas nécessaire de le connaître pour l'utiliser dans ChordV.

Une documentation en langue française est disponible à l'adresse https://github.com/gillesmaire/MMAGMA/tag/LastRelease

MMA utilise des Grooves et des accords. Les accords sont disponibles dans chordV et la balise Style vous permet d'appeler un des nombreux styles musicaux fournis par MMA.

Ceux qui étudieront MMA ou qui demanderont à certaines IA d'écrire leur propre groove MMA pourront les ajouter facilement au logiciel.

Avant démarrer il est important d'installer MMA.

~~~MMA
sudo apt update
sudo apt install mma
~~~

Une chanson prête à être écoutée se présentera sous la forme suivante dans l'éditeur.


~~~
{new_song}
{title: Tchao}
{subtitle: Paroles et musique : Gilles Maire}
{columns:2}
{tempo:116}
{time:4/4}
{style:casio/popshuffle1}
{start_of_solo}
[Solm][Dom]
[Ré(V)][Solm]
{end_of_solo}
[Solm]Tu as pris un ba[Dom]teau
[La(V)]Qui s'appelait Tcha[Ré(V)]o 
[Solm]Moi qui aimais navi[Dom]guer
[La(V)]Tu m'as laissé à[Ré(V)]quai
[Solm]T'as hissé la grand-[Dom]voile 
Le[Fa]cœur dans les é[La#]toiles
[Solm]Tout sourire de[Dom]hors
Tu[Ré(V)]as viré de[Solm]bord
{start_of_chorus}
[Solm][Dom]
[Ré(V)][Solm]
[Solm][Dom]
[Ré(V)][Solm]
{end_of_chorus}

Agitant mon mouchoir
Comme on dit au revoir
Esquissant ce sourire
Qui a su te séduire 
J'ai cru que ton voyage
Serait un court métrage 
Ça fait presque trois ans
Trois ans que je t'attends

C'est marrant ces marins
Qui ne regrettent rien
Qui partent au gré du vent
Le regard droit devant
Moi les soirs de tempête
Quand j'ai le coeur en miettes
Je vais je viens je vole
Cent fois le long du môle

Quand le phare d'Ouessant
La nuit claque des dents
Quand même les mouettes
Préfèrent rester muettes
La tête entre les mains
Je rêve aux lendemains 
Qui  sûr m'enchanteraient
Si tu me revenais

Les chansons de marins
Racontent qu'à partir loin
Un jour on perd sa belle
Moi je vous chante celle
Des maris des marines
Qui font la grise mine
En attendant au port
Celle qu'ils aiment encore
~~~

Quelques remarques :

- la ligne {style:casio/popshuffle1} indique que nous avons sélectionné le style MMA casio/popshuffle1
- en double cliquant sur la balise style vous trouverez tous les styles MMA disponibles
- Il faut vraiment laisser une ligne blanche en chaque couplet pour que la répétition des couplets s'opèrent.
- Si vous n'avez pas de balise {style:casio/popshuffle1} un style par défaut sera utilisé. 


## Gestion MMA

Il est important de configurer ou de prendre connaissance de la configuration de MMA, ceci se fait par le menu **Outils** puis **Préférences**. 
Ensuite en cliquant sur l'onglet **Export MMA**, on va pouvoir affiner la configuraiton de MMA


![Configuration des paramètres MMA ](images/ConfigGroove.png)



1. Chaque fois qu'un fichier MMA va générer un fichier Midi ou un fichier Wav il va les ranger dans une arborescence dont il faut donner le chemin ici .
On choisira /home/.../Musique/MMA. Par la suite, les nombreux fichiers générés seront stockés par chanson dans ce répertoire. Par exemple si on choisit /home/gilles/Musique/MMA on trouvera dans le répertoire MMA l'ensemble des chansons qui contiendront les conversions effectuées 
des fichiers : Bass-9.wav  Chord-6.wav  Chord-8.wav  Drum.wav Tchao.mid  Tchao.mma.Tous ces fichiers MIDI seront produits par ChordV. 
2. Le répertoire où sont stockés les styles MMA généralement c'est /usr/share/mma/lib
3. Si aucun groove n'est donné pour un morceau ce groove arbitraire lui sera attribué
4. Le taux d'échantillonnage sera à choisir en correlation avec Ardour ou votre outil d'enregistrement montage. Il peut être de 44 Khz, 48 khz ou 92 Khz. Chaque fichier wav correspond à une piste en format 44Khz 48Khz ou 192Khz suivant le paramètrage effectué.
5. Lors de la première utilisation vous devrez générer les fins de groove en appuyant sur ce bouton. Si vous ajoutez un nouveau groove, il faudra aussi penser à demander une génération. Les fichiers EndOfGroove sont des fins de morceaux, prévues dans chaque Groove.
6. On peut ajouter un nouveau groove si on est expert en MMA.
7. Ajouter un clic pour au début d'une des pistes afin de permettre l'enregistrement acoustique en parallèle.
8. Si vous cochez cette case un message vous indiquera où vous pouvez récuperer les fichiers au format MIDI et WAV générés par ChordV
9. Ici vous pouvez choisir la subsitution de l'instrument par défaut défini par le groove. Attention le nom de l'instrument n'est pas tout à fait le nom MIDI mais le nom MMA. En fin de ce chapitre figure la liste de ces instruments.
10. Ici vous pouvez choisir la subsitution de l'instrument de basse par défaut défini par le groove. 
11. La génération en une passe est longue et va bloquer le logiciel le temps de l'exécution. Cette génératon se déclenche par le menu Outils/Générer les fichiers MMA. Cette oération bloque l'interface qui vous demande d'attendre le temps du traiement et va générer pour chaque chanson un fichier d'extension mma dans le répertoire où sont exportées les chansons MMA.

Voici un exemple de sortie d'un des chansons :


~~~mma
// Généré par Chord V
// Nom de la chanson TangoàJehro
// Titre Tango à Jehro"

// *** IMPORTANT **** 
//  Ce fichier est généré automatiquement
// Il est consillé de le renommer si vous le modifiez
// À la génération suivante toutes vos modifications pourraient être perdues

Groove stdlib:bossanova

// If you change this groove, the following lines will be recalculated.
// Feel free to change the instrument names here without changing stdlib:bossanova.

Begin AllGrooves
    Bass Voice AcousticBass
    Chord Voice NylonGuitar
    Chord-Sus Voice ChoirAahs
    Chord-Sus Voice Strings
    Bass-Sus Voice Strings
    Arpeggio Voice JazzGuitar
    Scale Voice Strings
    Chord-Sus Voice TremoloStrings
    ARPEGGIO Volume 100
    BASS Volume 110
    BASS-SUS Volume 100
    CHORD Volume 70
    CHORD-SUS Volume 100
    DRUM Volume 110
    DRUM-CHH Volume 70
    DRUM-CLAVE Volume 110
    DRUM-KICK Volume 70
    DRUM-LOWBONGO Volume 110
    DRUM-LOWCONGA Volume 130
    DRUM-MUTECONGA Volume 130
    DRUM-OPENHICONGA Volume 110
    DRUM-SIDEKICK Volume 70
    DRUM-SNARE Volume 100
    DRUM-SNARE1 Volume 100
    DRUM-TRIANGLE Volume 100
    SCALE Volume 100
    WALK Volume 100
End

Tempo 120
Time 4/4
MidiMark INTRO
// INTRO
1 Em
2 Em

MidiMark VERSE_1
// VERSE 1

3 Em
4 Em
5 G
6 G
7 B
8 B
9 Em
10 Em
11 G
12 G
13 B
14 B
15 Em
16 Em
MidiMark VERSE_2
// VERSE 2

17 Em
18 Em
19 G
20 G
21 B
22 B
23 Em
24 Em
25 G
26 G
27 B
28 B
29 Em
30 Em

MidiMark VERSE_3
// VERSE 3

31 Em
32 Em
33 G
34 G
35 B
36 B
37 Em
38 Em
39 G
40 G
41 B
42 B
43 Em
44 Em

MidiMark VERSE_4
// VERSE 4

45 Em
46 Em
47 G
48 G
49 B
50 B
51 Em
52 Em
53 G
54 G
55 B
56 B
57 Em
58 Em

MidiMark VERSE_5
// VERSE 5

59 Em
60 Em
61 G
62 G
63 B
64 B
65 Em
66 Em
67 G
68 G
69 B
70 B
71 Em
72 Em


Groove BossaNova2End
1 Em

~~~


### Modification 


- Vous pouvez changer les instuments qui sont donnés ici ;
    Voice AcousticBass
    
~~~
    Chord Voice NylonGuitar
    Chord-Sus Voice ChoirAahs
    Chord-Sus Voice Strings
    Bass-Sus Voice Strings
    Arpeggio Voice JazzGuitar
    Scale Voice Strings
    Chord-Sus Voice TremoloStrings
~~~

En remplacer le nom d'un instrument qui ne vous vous convient pas par un instrument préféré.
La encore la liste n'est pas tout à fait celle des insturments MIDI mais présente des petites
variations données en fin de ce chapitre.

Si vous modifiez des information pensez à renommmer votre fichier car il pourra être détruit en cas 
de nouvelle génération automatique.

- Par contre ne changez pas le groove à ce niveau car vous risquez de perdre des instruments non présents dna ls groove.



