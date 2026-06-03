# Rise Of Baihu
Jeu de 3ème et dernière année à Objectif 3D, réalisé en collaboration entre les campus de Montpellier et d'Angoulême.
Jeu d’aventure et de parcours nerveux à la troisième personne, développé sur Unreal Engine 5.
Jouable clavier souris ou manette

## Présentation rapide
-  Genre: aventure,parcours
-  Joueurs: 1
-  Moteur: Unreal Engine 5.6.1 (C++ et Blueprint)
Le joueur contrôle Baihu, le tigre blanc, bête divine gardienne de l’ouest dans la mythologie chinoise.  
Le joueur doit apprendre à contrôler tout autant les mouvements du tigre que les différents éléments et spécificités de la map pour mener à bien son épreuve, pourchasser et attraper toutes ses cibles.

[▶ Watch the demo](https://youtu.be/SaooB-a-Br0)
[![presentation](https://img.youtube.com/vi/SaooB-a-Br0/maxresdefault.jpg)](https://youtu.be/SaooB-a-Br0)

## Équipe
- 17 Graphistes  
- 8 Programmeurs

## Ce que j'ai développé
### 3C (Personnage joueur)
- Mise en place du personnage et de ses inputs
- Déplacement avec un système de vitesse à trois paliers — marche, course et sprint — avec des transitions fluides grâce à une accélération et décélération personnalisées
- **Dash**
- **Agility** : bullet-time ralentissant l'action pour mieux réagir
- **Propulsion** : saut propulsant le joueur à grande hauteur, avec une légère sustentation pour observer la zone environnante
- **Stomp** : plaquage au sol
- **Crouch / Slide** : glissade au sol permettant de passer sous les obstacles en conservant la vitesse du joueur — se transforme en simple accroupissement si la vitesse est insuffisante.
- **Shield** : bouclier absorbant les attaques ennemies
- Expérimentation de collisions personnalisées pour coller à la silhouette du personnage (tigre bipède), afin de réduire les artefacts visuels liés à la capsule de collision standard

### GPE  (Game Play Elements)
- **Healing Lantern** : lanterne de soin qui soigne le joueur lorsqu'un effet visuel (FX) l'atteint
- **Tree Quest** : participation à l'ajustement du comportement de la caméra lors des changements de gravité du joueur, sur un système inspiré de Mario Galaxy où l'axe de gravité s'adapte à la surface d'un arbre
