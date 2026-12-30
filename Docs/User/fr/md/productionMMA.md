# Production MIDI via MMA


## Présentation

ChordV par est cabable de générer des accompagnements musicaux grâce au système MMA.

MMA est un langage permettant de produire une orchestration au format MIDI, langage  développé par le Canadien Bob van der Pel. Le projet est disponible à l'addresse [MMA](melloword.ca/mma) mais il n'est pas nécessaire de le connaître pour l'utiliser dans ChordV.

Une documentation en langue française est disponible à l'adresse https://github.com/gillesmaire/MMAGMA/tag/LastRelease

MMA utilise des Grooves qui sont des styles musicaux et des accords. Les accords sont disponibles dans chordV et la balise Style vous permet d'appeler un des nombreux styles musicaux fournis par MMA.

Vous pouvez également créer vos propres styles musicaux mais cela nécessite quelques connaissance en MMA.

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
- Si vous ne renseignez pas de balise  {style:casio/popshuffle1} un style par défaut sera utilisé. 



## Gestion MMA

Il est important de configurer ou de prendre connaissance de la configuration de MMA, ceci se fait par le menu **Outils** puis **Préférences**. 
Ensuite en cliquant sur l'onglet **Export MMA**, on va pouvoir affiner la configuraiton de MMA

À partir du fichier MMA nous allons générer automatiquement les fichiers suivants: 

- Tchao.mma : ce fichier est généré par ChordV automatiquement à partir des chansons disponibles dans l'éditeur.
- Tchao.mid : ce fichier est le fichier MIDI généré par ChordV
- Bass-9.wav, Chord-6.wav, Chord-8.wav et Drum.wav : sont les fichies Wav  convertis par ChordV. 


![Configuration des paramètres MMA ](images/ConfigGroove.png)


1. Chaque fois qu'un fichier MMA va générer un fichier Midi ou un fichier Wav il va les ranger dans une arborescence dont il faut donner le chemin ici.On choisira /home/.../Musique/MMA. Par la suite, les nombreux fichiers générés seront stockés par chanson dans ce répertoire. Si on choisit /home/gilles/Musique/MMA on trouvera dans le répertoire MMA l'ensemble des chansons qui contiendront les conversions effectuées :
2. Le répertoire où sont stockés les styles MMA généralement c'est /usr/share/mma/lib
3. Si aucun groove n'est donné pour un morceau ce groove arbitraire lui sera attribué
4. Le taux d'échantillonnage sera à choisir en correlation avec Ardour ou votre outil d'enregistrement montage. Il peut être de 44 Khz, 48 khz ou 92 Khz. Chaque fichier wav correspond à une piste en format 44Khz 48Khz ou 192Khz suivant le paramètrage effectué.
5. On peut ajouter un nouveau groove si on est expert en MMA.
6. Ajouter un clic pour au début d'une des pistes afin de permettre l'enregistrement acoustique en parallèle.
7. Si vous cochez cette case un message vous indiquera où vous pouvez récuperer les fichiers au format MIDI et WAV générés par ChordV
8. Ici vous pouvez choisir la subsitution de l'instrument par défaut défini par le groove. Attention le nom de l'instrument n'est pas tout à fait le nom MIDI mais le nom MMA. En fin de ce chapitre figure la liste de ces instruments.
9. Ici vous pouvez choisir la subsitution de l'instrument de basse par défaut défini par le groove. 
10. Sauvegarder les moifications apportées ici pour les prochaines utilisations.



## Génération des chansons.


Voici un exemple de sortie MMA d'une des chansons :


~~~mma
// Généré par Chord V
// Nom de la chanson Tchao
// Titre Tchao"

// *** IMPORTANT **** 
// Ce fichier est généré automatiquement
// Il est sonsillé de le renommer si vous le modifiez
// À la génération suivante toutes vos modifications pourraient être perdues

Groove casio:popshuffle1

// If you change this groove, the following lines will be recalculated.
// Feel free to change the instrument names here without changing casio:popshuffle1.

Begin AllGrooves
    Bass-9 Voice AcousticBass
    Chord-6 Voice NylonGuitar
    Chord-8 Voice Piano1
    ARPEGGIO Volume 100
    BASS Volume 100
    BASS-9 Volume 100
    CHORD Volume 100
    CHORD-6 Volume 100
    CHORD-8 Volume 100
    DRUM Volume 100
    DRUM-CLOSEDHIHAT Volume 100
    DRUM-KICKDRUM1 Volume 100
    DRUM-SIDEKICK Volume 100
    SCALE Volume 100
    WALK Volume 100
End

Tempo 116
Time 4/4
// SOLO
1 Gm
2 Cm
3 D
4 Gm

MidiMark INTRO
// INTRO
1 Gm
2 Gm

MidiMark VERSE_1
// VERSE 1
ARPEGGIO Volume 100
BASS Volume 100
BASS-9 Volume 100
CHORD Volume 80
CHORD-6 Volume 80
CHORD-8 Volume 80
DRUM Volume 70
DRUM-CLOSEDHIHAT Volume 70
DRUM-KICKDRUM1 Volume 70
DRUM-SIDEKICK Volume 70
SCALE Volume 100
WALK Volume 100

7 Gm
8 Cm
9 A
10 D
11 Gm
12 Cm
13 A
14 D
15 Gm
16 Cm
17 F
18 A#
19 Gm
20 Cm
21 D
22 Gm
Groove casio:popshuffle2

MidiMark VERSE_2
// VERSE 2
ARPEGGIO Volume 100
BASS Volume 100
BASS-8 Volume 100
BASS-9 Volume 100
CHORD Volume 100
CHORD-6 Volume 100
CHORD-7 Volume 100
DRUM Volume 100
DRUM-CLOSEDHIHAT Volume 100
DRUM-KICKDRUM1 Volume 100
DRUM-OPENHIHAT Volume 100
DRUM-SNAREDRUM1 Volume 100
SCALE Volume 100
WALK Volume 100

23 Gm
24 Cm
25 A
26 D
27 Gm
28 Cm
29 A
30 D
31 Gm
32 Cm
33 F
34 A#
35 Gm
36 Cm
37 D
38 Gm

// CHORUS
39 Gm
40 Cm
41 D
42 Gm
43 Gm
44 Cm
45 D
46 Gm

Groove casio:popshuffle1

MidiMark VERSE_3
// VERSE 3
ARPEGGIO Volume 100
BASS Volume 100
BASS-9 Volume 100
CHORD Volume 90
CHORD-6 Volume 90
CHORD-8 Volume 90
DRUM Volume 85
DRUM-CLOSEDHIHAT Volume 85
DRUM-KICKDRUM1 Volume 85
DRUM-SIDEKICK Volume 85
SCALE Volume 100
WALK Volume 100

47 Gm
48 Cm
49 A
50 D
51 Gm
52 Cm
53 A
54 D
55 Gm
56 Cm
57 F
58 A#
59 Gm
60 Cm
61 D
62 Gm

// CHORUS
63 Gm
64 Cm
65 D
66 Gm
67 Gm
68 Cm
69 D
70 Gm

Groove casio:popshuffle2

MidiMark VERSE_4
// VERSE 4
ARPEGGIO Volume 100
BASS Volume 100
BASS-8 Volume 100
BASS-9 Volume 100
CHORD Volume 80
CHORD-6 Volume 80
CHORD-7 Volume 80
DRUM Volume 70
DRUM-CLOSEDHIHAT Volume 70
DRUM-KICKDRUM1 Volume 70
DRUM-OPENHIHAT Volume 70
DRUM-SNAREDRUM1 Volume 70
SCALE Volume 100
WALK Volume 100

71 Gm
72 Cm
73 A
74 D
75 Gm
76 Cm
77 A
78 D
79 Gm
80 Cm
81 F
82 A#
83 Gm
84 Cm
85 D
86 Gm

// CHORUS
87 Gm
88 Cm
89 D
90 Gm
91 Gm
92 Cm
93 D
94 Gm

Groove casio:popshuffle1

MidiMark VERSE_5
// VERSE 5
ARPEGGIO Volume 100
BASS Volume 100
BASS-9 Volume 100
CHORD Volume 100
CHORD-6 Volume 100
CHORD-8 Volume 100
DRUM Volume 100
DRUM-CLOSEDHIHAT Volume 100
DRUM-KICKDRUM1 Volume 100
DRUM-SIDEKICK Volume 100
SCALE Volume 100
WALK Volume 100

95 Gm
96 Cm
97 A
98 D
99 Gm
100 Cm
101 A
102 D
103 Gm
104 Cm
105 F
106 A#
107 Gm
108 Cm
109 D
110 Gm

// CHORUS
111 Gm
112 Cm
113 D
114 Gm
115 Gm
116 Cm
117 D
118 Gm


Groove PopShuffle1End
1 Gm


~~~

Nous remarquons plusieurs détails dans ce fichier :

- les lignes  Groove casio:popshuffle1 Groove casio:popshuffle2 indiquent que si plusieurs grooves
sont disponibles avec le même nom à l'exception du dernier chiffre, ces différents grooves seront 
appelés afin de rompre la monotonie du fichier MIDI
- Après les balises MidMark, les pourcentages des instruments sont aléatoire afin de rompre la monotonie 
du fichier MIDI. On peut aténuer ces pourcentages manuellement.
- Il est également possible de modifier de changer un ou plusieurs instruments dans un des couplets par exemple  changer un   'Chord-8 Voice Piano1' pour un instrument à cuivre.
- Le dernier groove n'est présent que si vous avez cliqué sur le bouton Générer un fichier EndOfGroove dans l'écran
de configuration de l'export MMA.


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
Là encore, la liste n'est pas tout à fait celle des insturments MIDI mais présente des petites
variations données en fin de ce chapitre.

Si vous modifiez des information pensez à renommmer votre fichier car il pourra être détruit en cas 
de nouvelle génération automatique.

- Par contre ne changez pas le groove à ce niveau car vous risquez de perdre des instruments non présents dans le nouveau groove.
- ChordV génère un fichiers MMA ainsi que des fichiers MIDI.


## Mode opératoire pour la génération MMA 

Outre la configuration des différetes options de conversion MMA, il existe deux moyens de convertir les fichiers MMA en fichiers MIDI e fichiers Wav


- La méthode globale pour faire une première génération.
- La méthde par titre plus rapide mais ne traitant qu'un seul morceau à la fois. 

C'est cette deuxième méthode que l'on choisit pour affiner une génération MMA.

### Méthode globale 


Le menu de génération global accessible par le menu **Outils** puis **Génération des fichiers MMA** permet de convertir
l'ensemble des fichiers vers un format MIDI.

Cette conversion prend un peu de temps et vous verrez la fenêtre principale afficher le message suivnt :

![Écran d'attente sur conversion globale](images/Patientez.png)

Note cette génération produit uniquement les fichiers MMA dans le répertoire prévu à cet effet. 
Les fichiers MMA Sont rangés par chanson suivant une arborescence du style : 

~~~
~/Musique/MMA/chanson1/chanson1.mma
~~~

### Méthode unitaire

La méthode unitaire produits des fichiers beaucoup plus exploitables que les simples fichers MMA pour accéder aux 
différentes génération il suffit de cliquer avec le bouton droit de la souris dans la table des matières en regard
de la chanson que vous souhaitez générer. 

Le clic droit provoque l'apparition du menu suivant : 

![Menu d'actions élémentaires](images/ActionsElementaires.png)


Chacun des item de ce menu va permettre d'effectuer des tâches plus précises que celle explicitée dans le paragraphe précédent.

### Construit un fichier MMA pour ce morceau 

Cette action est rigoureusement identique à la production de fichiers MMA de la méthode globale sauf qu'elle ne concerne
que le fichier MMA courant.

La génération va remplacer le fichier MMA précédemment généré.

### Faire une copie de cette chanson MMA

Cette action va générer un fichier de sauvegarde comprenant le nom de la chanson suivi non plus de l'extension mma mais de l'extention sav. Ce fichier sav ne sera pas écrasé par une génération future qu'elle soit globale ou élémentaire. 

### Éditer le fichier MMA 

Cette action va afficher le fichier MMA que vous pouvez modifier sous certaines conditions.


![Menu d'édition du fichier de groove](images/EditiondeGroove.png)

Vous pouvez changer ici le fichier MMA généré. 

Par exemple changer l'instrument de la ligne 

~~~mma
Chord-8 Voice Piano1 
~~~

Vous pouvez aussi modifier des volumes manuellement ou changer des noms de Groove manuellement.

1. Changer un instrument qui ne vous plaît pas en renseignant son nom MMA.
2. Modifier des volumes.
3. L'écran de recherche vous permet de localiser un mot clé.
4. Sensible à la casse vous permet de différencier les majuscules des minuscules dans la recherche par mot clé.
5. Chercher cherche plus loin que le curseur
6. précédent cherche avant le curseur
8. Vous pouvez sauvegarder le groove sous un autre nom
9. Vous pouvezsauvegarder le groove sous son nom actuel

### Jouer arrêter la chanson 


Cette action permet de lancer la conversion du fichier MMA en fichier MIDI et d'en écouter le résultat
Si vous êtes en train d'écouter le morceau un deuxième clic provquera l'arrêt de l'écoute


### Convertion en Wav

Cette acction va convertir le fichier MIDI en Wav avec le taux d'échantillonnage défini dans les paramètres globaux.
Chaque piste du fichier MMA provoquera un fichier Mono compatible par exemple avec Ardour. 

Sur certain DAW vous aurez plus intérêt à utiliser des fichiers au format Wav sur d'autres les fichiers MIDI seront
plus intéressants.


## Rappel sur la liste des instruments 


Les instruments ne sont pas exactement les instruments MIDI en MMA voici la table des instruments MIDI et MMA. 
Il convient de prendre l'orthographe MMA.

| Catégorie    | N° | Nom anglais         |    Nom MMA        |
|:-------------|:---|--------------------:|:------------------|
| Pianos       |  1	| AcousticGrandPiano  | Piano1            |
| Pianos       |  2	| BrightAcousticPiano | Piano2            |
| Pianos       |  3	|Electric Grand Piano | Piano3            |
| Pianos       |  4	| Honky-tonkPiano     | Honky-TonkPiano   |
| Pianos       |  5	| ElectricPiano1      | RhodesPiano       |
| Pianos       |  6	| ElectricPiano2      | EPiano            |
| Pianos       |  7 | Harpsichord	      | HarpsiChord       |
| Pianos       |  8 | Clavinet	          | Clavinet          |
| Percussions  |  9 | Celesta             | Celesta           |
| Percussions  | 10 | Glockenspiel        | Glockenspiel      |
| Percussions  | 11 | MusicBox            | MusicBox          |
| Percussions  | 12 | Vibraphone          | Vibraphone        |
| Percussions  | 13 | Marimba             | Marimba           |
| Percussions  | 14 | Xylophone           | Xylophone         |
| Percussions  | 15 | TubularBells        | TubularBells      |
| Percussions  | 16 | Dulcimer            | Santur            |
| Orgues       | 17 | DrawbarOrgan        | Organ1            |
| Orgues       | 18 | PercussiveOrgan     | Organ2            |
| Orgues       | 19 | RockOrgan           | Organ3            |
| Orgues       | 20 | ChurchOrgan         | ChurchOrgan       |
| Orgues       | 21 | ReedOrgan           | ReedOrgan         |
| Orgues       | 22 | Accordion           | Accordion         |
| Orgues       | 23 | Harmonica           | Harmonica         |
| Orgues       | 24 | TangoAccordion      | Bandoneon         |
| Guitares     | 25 |AcousticGuitar(nylon)| NylonGuitar       |
| Guitares     | 26 |AcousticGuitar(steel)| SteelGuitar       |
| Guitares     | 27 |ElectricGuitar(jazz) | JazzGuitar        |
| Guitares     | 28 |ElectricGuitar(clean | CleanGuitar       |
| Guitares     | 29 |ElectricGuitar(muted)| MutedGuitar       |
| Guitares     | 30 | OverdrivenGuitar    | OverDriveGuitar   |
| Guitares     | 31 | DistortionGuitar    | DistortionGuitar  |
| Guitares     | 32 | GuitarHarmonics     | GuitarHarmonics   |
| Basses       | 33 | AcousticBass        | AcousticBass      |
| Basses       | 34 | ElectricBass(finger)| FingeredBass      |
| Basses       | 35 | ElectricBass(pick)  | PickedBass        |
| Basses       | 36 | Fretless(Bass)      | FretlessBass      |
| Basses       | 37 | SlapBbass1          | SlapBass1         |
| Basses       | 38 | SlapBass2           | SlapBass2         |
| Basses       | 39 | SynthBass1          | SynthBass1        |
| Basses       | 40 | SynthBass2          | SynthBass2        |
| Cordes       | 41 | Violin              | Violin            |
| Cordes       | 42 | Viola               | Viola             |
| Cordes       | 44 | Contrabass          | ContraBass        |
| Cordes       | 45 | TremoloStrings      | TremoloStrings    |
| Cordes       | 46 | PizzicatoStrings    | PizzicatoStrings  |
| Cordes       | 47 | OrchestralHarp      | OrchestralHarp    |
| Cordes       | 48 | Timpani             | Timpani           |
| Ensembles    | 49 | StringEnsemble1     | Strings           |
| Ensembles    | 50 | StringEnsemble2     | SlowStrings       |
| Ensembles    | 51 | SynthStrings1       | SynthStrings1     |
| Ensembles    | 52 | SynthStrings2       | SynthStrings2     |
| Ensembles    | 53 | ChoirAahs           | ChoirAahs         |
| Ensembles    | 54 | VoiceOohs           | VoiceOohs         |
| Ensembles    | 55 | SynthVoice          | SynthVox          |
| Ensembles    | 56 | OrchestraHit        | OrchestraHit      |
| Cuivres      | 57 | Trumpet             | Trumpet           |
| Cuivres      | 58 | Trombone            | Trombone          |
| Cuivres      | 59 | Tuba                | Tuba              |
| Cuivres      | 60 | MutedTrumpet        | MutedTrumpet      |
| Cuivres      | 61 | FrenchHorn          | FrenchHorn        |
| Cuivres      | 62 | BrassSection        | BrassSection      |
| Cuivres      | 63 | SynthBrass 1        | SynthBrass1       |
| Cuivres      | 64 | SynthBrass 2        | SynthBrass2       |
| Bois / anches| 65 | SopranoSax          | SopranoSax        |
| Bois / anches| 66 | AltoSax             | AltoSax           |
| Bois / anches| 67 | TenorSax            | TenorSax          |
| Bois / anches| 68 | BaritoneSax         | BaritoneSax       |
| Bois / anches| 69 | Oboe                | Oboe              |
| Bois / anches| 70 | EnglishHorn         | EnglishHorn       |
| Bois / anches| 71 | Bassoon             | Bassoon           |
| Bois / anches| 72 | Clarinet            | Clarinet          |
| Flûtes       | 73 | Piccolo             | Piccolo           |
| Flûtes       | 74 | Flute               | Flute             |
| Flûtes       | 75 | Recorder            | Recorder          |
| Flûtes       | 76 | PanFlute            | PanFlute          |
| Flûtes       | 77 | BlownBottle         | BottleBlow        |
| Flûtes       | 78 | Shakuhachi          | Shakuhachi        |
| Flûtes       | 79 | Whistle             | Whistle           |
| Flûtes       | 80 | Ocarina             | Ocarina           |
| Leads synthé | 81 | Lead1(Square)       | SquareWave        |
| Leads synthé | 82 | Lead2(Sawtooth      | SawWave           |
| Leads synthé | 83 | Lead3(Calliope)     | SynCalliope       |
| Leads synthé | 84 | Lead4(Chiff)        | ChifferLead       |
| Leads synthé | 85 | Lead5(Charang)      | Charang           |
| Leads synthé | 86 | Lead6(Voice)        | SoloVoice         |
| Leads synthé | 87 | Lead7(Fifths)       | 5thSawWave        |
| Leads synthé | 88 | Lead8(Bass+Lead)    | Bass&Lead         |
| Pads         | 89 | Pad1(neage)         | Fantasia          |
| Pads         | 90 | Pad2(warm)          | WwarmPad          |
| Pads         | 91 | Pad3(polysynth)     | PolySynth         |
| Pads         | 92 | Pad4(choir)         | SpaceVoice        |
| Pads         | 93 | Pad5(bowed)         | BowedGlass        |
| Pads         | 94 | Pad6(metallic)      | MetalPad          |
| Pads         | 95 | Pad7(halo)          | HaloPad           |
| Pads         | 96 | Pad8(sweep)         | SweepPad          |
| FX           | 97 | FX1(rain)           | IceRain           |
| FX           | 98 | FX2(soundtrack)     | SoundTrack        |
| FX           | 99 | FX3(crystal)        | Crystal           |
| FX           |100 | FX4(atmosphere)     | Atmosphere        |
| FX           |101 | FX5(brightness)     | Brightness        |
| FX           |102 | FX6(goblins)        | Goblins           |
| FX           |103 | FX7(echoes)         | EchoDrops         |
| FX           |104 | FX8(sci-fi)         | StarTheme         |
| Ethniques    |105 | Sitar               | Sitar             |
| Ethniques    |106 | Banjo               | Banjo             |
| Ethniques    |107 | Shamisen            | Shamisen          |
| Ethniques    |108 | Koto                | Koto              |
| Ethniques    |109 | Kalimba             | Kalimba           |
| Ethniques    |110 | Bagpipe             | BagPipe           |
| Ethniques    |111 | Fiddle              | Fiddle            |
| Ethniques    |112 | Shanai              | Shanai            |
| Percu./FX    |113 | TinkleBell          | TinkleBell        |
| Percu./FX    |114 | Agogo               | AgogoBells        |
| Percu./FX    |115 | SteelDrums          | SteelDrums        |
| Percu./FX    |116 | Woodblock           | WoodBlock         |
| Percu./FX    |117 | TaikoDrum           | TaikoDrum         |
| Percu./FX    |118 | MelodicTom          | MelodicTom1       |
| Percu./FX    |119 | SynthDrum           | SynthDrum         |
| Percu./FX    |120 | ReverseCymbal       | ReverseCymbal     |
| Bruitages    |121 | GuitarFretNoise     | GuitarFretNoise   |
| Bruitages    |122 | BreathNoise         | BreathNoise       |
| Bruitages    |123 | Seashore            | SeaShore          |
| Bruitages    |124 | BirdTweet           | BirdTweet         |
| Bruitages    |125 | TelephoneRing       | TelephoneRing     |
| Bruitages    |126 | Helicopter          | HelicopterBlade   |
| Bruitages    |127 | Applause            | AApplause/Noise   |
| Bruitages    |128 | Gunshot             | GunShot           |








