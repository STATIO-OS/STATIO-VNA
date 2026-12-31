# Manuel de l’utilisateur STATIO VNA

Pour STATIO VNA 1.5.0 sur le DeepVNA 101 (matériel 3.2).

> **Combien de points ?** L’écran montre 101 points par balayage, ou 201 si vous le choisissez dans les Réglages. Par USB, un ordinateur peut demander **jusqu’à 1001 points** par balayage avec la commande `scan`. Voir la section 15.

Ce manuel vous dit quoi faire, ce que vous devez voir en le faisant et ce que cela signifie si vous voyez autre chose. Suivez une fois les sections 1 à 5. Ensuite, allez directement à la tâche dont vous avez besoin.

Si vous débutez avec les analyseurs, ou si vous utilisez le micrologiciel d’usine, lisez aussi le [Guide de terrain du DeepVNA 101](FIELD-GUIDE.md). Il couvre les mêmes tâches avec les deux micrologiciels.

Les écrans de ce manuel sont dessinés par le code d’interface du micrologiciel lui-même, dans le simulateur sur ordinateur, avec des antennes et des câbles d’exemple. La disposition est celle de votre analyseur. Vos chiffres seront différents. Les pastilles bleues numérotées ont été ajoutées pour ce manuel. Les décimales s’écrivent avec un point, comme à l’écran.

*Traduction du manuel anglais. En cas de différence, la version anglaise fait foi. Si vous trouvez une erreur, signalez-la dans les [Issues](https://github.com/STATIO-OS/STATIO-VNA/issues).*

## Sommaire

1. [Découvrir l’analyseur](#1-découvrir-lanalyseur)
2. [Installer, vérifier et revenir en arrière](#2-installer-vérifier-et-revenir-en-arrière)
3. [Première mise sous tension](#3-première-mise-sous-tension)
4. [Se déplacer](#4-se-déplacer)
5. [Étalonner](#5-étalonner)
6. [Vérifier une antenne](#6-vérifier-une-antenne)
7. [Tester un câble](#7-tester-un-câble)
8. [Balayer les bandes](#8-balayer-les-bandes)
9. [Analyseur](#9-analyseur), [Test de filtre](#test-de-filtre)
10. [Enregistrer et récupérer les résultats](#10-enregistrer-et-récupérer-les-résultats)
11. [Réglages](#11-réglages)
12. [Tous les messages et quoi faire](#12-tous-les-messages-et-quoi-faire)
13. [Dépannage](#13-dépannage)
14. [Limites connues de la 1.5.0](#14-limites-connues-de-la-150)
15. [Référence](#15-référence)
16. [Carte rapide](#16-carte-rapide)

---

## 1. Découvrir l’analyseur

![Découvrir l’analyseur](../images/photo-home.jpg)

*Tenez-le ainsi : les ports à gauche, la molette à droite.*

| Élément | À quoi il sert |
|---|---|
| PORT 1 | Envoie le signal de test et écoute ce qui revient. Toutes les tâches d’antenne et de câble n’utilisent que ce port. |
| PORT 2 | Écoute ce qui traverse. Sert seulement pour S21, dans TEST DE FILTRE et dans l’Analyseur : filtres, atténuateurs, amplificateurs suivis d’une atténuation suffisante. |
| Molette | Tourner, appuyer, maintenir. Elle fait tout ce que fait l’écran tactile. |
| Écran tactile | Touchez une tuile, une ligne ou une touche. Les touches du pavé numérique répondent dès que vous les touchez. Tout le reste répond quand vous levez le doigt. |
| Interrupteur | Marche et arrêt. |
| USB-C | La charge, le disque de l’analyseur (section 2) et la console USB (section 15). |

### Protéger les ports

- **N’émettez jamais dans l’analyseur.** Débranchez d’abord la radio de la ligne.
- **Restez loin des autres émetteurs.** Une antenne proche d’une antenne en émission peut envoyer assez de puissance dans le port 1 pour l’abîmer.
- **Évacuez l’électricité statique.** Mettez un instant le conducteur central de la ligne en contact avec sa tresse avant de la brancher, surtout avec un long fil ou par temps sec et venteux.
- **Ne branchez jamais une antenne extérieure quand un orage est proche.**
- **Tournez l’écrou, pas la pièce.** Les connecteurs SMA s’usent quand la broche centrale tourne. Un serrage à la main suffit.

## 2. Installer, vérifier et revenir en arrière

### Avant de commencer

Téléchargez le micrologiciel d’usine pour le matériel 3.2 sur deepelec.com et gardez-le. C’est votre moyen de revenir en arrière. Chargez la batterie.

STATIO VNA garde ses réglages et ses étalonnages dans sa propre partie de la mémoire. Il n’écrit pas sur ceux d’usine.

### Installer ou mettre à jour

| Étape | Faites ceci | Vous devez voir |
|---|---|---|
| 1 | Téléchargez `update.bin` et `STATIO.LNG` depuis les [Releases](https://github.com/STATIO-OS/STATIO-VNA/releases). | Deux fichiers. `STATIO.LNG` est nécessaire pour utiliser l’analyseur en français. |
| 2 | Éteignez l’analyseur. Reliez l’USB-C à l’ordinateur. | Rien sur l’écran de l’analyseur. |
| 3 | Maintenez la molette enfoncée et allumez. | Un nouveau disque sur l’ordinateur. L’analyseur affiche l’écran de son chargeur, pas le démarrage normal. |
| 4 | Copiez `update.bin` et `STATIO.LNG` à la racine de ce disque. Copiez les deux à chaque mise à jour. | La copie se termine. |
| 5 | Éjectez le disque sur l’ordinateur. | Le disque disparaît. |
| 6 | Éteignez, puis rallumez. | Un écran noir un instant, le symbole STATIO environ 2.5 secondes, puis l’accueil. |
| 7 | Tournez jusqu’à SETTINGS et appuyez. Sur la ligne LANGUAGE, appuyez jusqu’à voir FRANÇAIS. | La ligne du bas indique MICROLOGICIEL, STATIO VNA 1.5.0. |

**Si aucun disque n’apparaît :** la molette n’était pas enfoncée avant la mise sous tension, ou le câble ne fait que charger. Réessayez avec un autre câble.

**Si la ligne de version affiche l’ancien numéro :** la copie n’était pas terminée avant l’arrêt. Recommencez et attendez la fin de l’éjection.

**Si l’écran reste noir plus de quelques secondes, ou affiche du bruit :** revenez au micrologiciel d’usine. Le chargeur est un programme séparé, une mise à jour n’y touche pas.

### Revenir au micrologiciel d’usine

Suivez les mêmes étapes avec les fichiers du paquet d’usine, selon ses propres instructions. Vos réglages et étalonnages d’usine devraient toujours être là. Sinon, refaites l’étalonnage.

## 3. Première mise sous tension

Voici ce que vous voyez, dans l’ordre.

| Quand | Vous voyez | Ce que cela signifie |
|---|---|---|
| Premier instant | Un écran noir | Normal. L’écran s’éclaire quand l’image de démarrage est prête. |
| Environ 2.5 s | Le symbole STATIO et "DEEPVNA 101 · HW 3.2", d’un seul coup | Démarrage. Appuyez sur la molette pour le passer. |
| Ensuite | L’accueil, avec la tuile ANTENNE en surbrillance | Prêt. |
| En haut à droite | Un point ambre et ÉTAL 0 SUR 4 GAMMES | Normal sur une nouvelle installation. Rien n’est encore étalonné. |
| Tout à droite | Une batterie et un pourcentage | Jaune sous 20 pour cent. Rouge avec le mot CHARGER sous 10 pour cent. Deux tirets signifient qu’il n’y a pas de mesure. |

![Première mise sous tension](images/manual/home-fresh.png)

*L’accueil sur une nouvelle installation. La tuile ÉTALONNER indique « Aucune gamme enregistrée ».*

Faites ces trois choses avant tout le reste :

1. Tournez la molette d’un cran. La tuile en surbrillance doit avancer d’une place vers la droite. Si elle va à gauche, ouvrez RÉGLAGES et changez SENS DE LA MOLETTE.
2. Ouvrez RÉGLAGES. Choisissez vos unités et vos couleurs.
3. Étalonnez HF TOUT, ou la gamme que vous utilisez le plus (section 5).

## 4. Se déplacer

![Se déplacer](images/manual/callout-home.png)

| Repère | Ce que c’est |
|---|---|
| 1 | **Étalonnage.** Sur l’accueil et dans ÉTALONNER, il compte les gammes enregistrées, sur un total de quatre. Sur un écran de mesure, il nomme l’étalonnage utilisé, ou affiche NON ÉTAL. |
| 2 | **La tuile en surbrillance.** C’est elle qui s’ouvre quand vous appuyez. |
| 3 | Une tuile non sélectionnée. Touchez-la pour l’ouvrir directement. |
| 4 | **REPRENDRE.** Ouvre ANTENNE sur la dernière bande utilisée. |
| 5 | **AFFICHAGE.** Chaque appui passe à la palette suivante. Depuis NUIT ou SOLEIL, le premier appui revient à la lumière normale. |
| 6 | **JOURNAL.** Les noms des fichiers enregistrés (section 10). |
| 7 | **La ligne d’aide.** Elle dit toujours ce que fait la molette à cet instant. |
| 8 | **RETOUR, ACCUEIL et PAUSE.** Touchez-les. PAUSE n’apparaît que sur les écrans de mesure. |
| 9 | **RÉGLAGES.** Toujours la dernière touche (section 11). |

### La molette

| Faites ceci | Il se passe ceci |
|---|---|
| Tourner | Déplace la surbrillance : d’abord les tuiles ou les lignes, puis les touches de droite |
| Appuyer | Ouvre ou change l’élément en surbrillance |
| Maintenir environ 1 seconde, relâcher | Retour, ou annulation |
| Maintenir environ 2.5 secondes, relâcher | Accueil |
| Double appui | Fige le balayage. Un autre double appui le relance |

Après un appui, l’analyseur attend environ un tiers de seconde, au cas où un second suivrait. Une courte pause avant qu’une touche agisse est normale. Avec BIP DES TOUCHES activé, vous entendez un bip quand vous avez maintenu assez longtemps pour le retour, puis un second bip plus grave quand c’est assez long pour l’accueil.

### Figer le balayage

Faites un double appui dans ANTENNE, TEST CÂBLE ou ANALYSEUR. Vous voyez BALAYAGE EN PAUSE, puis une étiquette orange PAUSE en haut. La mesure reste affichée pendant que vous la notez ou que vous descendez du pylône. Un nouveau double appui et vous voyez BALAYAGE EN COURS.

**Si une mesure ne change pas quand vous bougez l’antenne, cherchez d’abord l’étiquette PAUSE.**

Le balayage attend aussi pendant que le pavé numérique, la liste des bandes ou une autre fenêtre est ouverte à l’écran. C’est normal, et l’étiquette PAUSE ne s’affiche pas. Il reprend quand la fenêtre se ferme.

### Saisir un nombre

![Saisir un nombre](images/manual/keypad.png)

Toute touche qui porte un nombre ouvre ce pavé.

1. Lisez à gauche ACTUEL (la valeur utilisée) et PLAGE (ce qui est accepté).
2. Tapez les chiffres.
3. Appuyez sur une unité : **kHz** ou **MHz**, ou bien **cm**, **m** ou **ft**. La valeur est alors enregistrée. Il n’y a rien d’autre à presser.

VALIDER prend le nombre dans l’unité écrite après ACTUEL. EFF supprime un chiffre et VIDER les supprime tous. ANNULER laisse l’ancienne valeur.

Si la valeur est hors limites, vous entendez un bip grave et voyez PLAGE avec les limites. Le pavé reste ouvert pour que vous puissiez corriger.

**Pour ajuster une valeur par petites touches :** faites un double appui quand le pavé est ouvert. Une petite fenêtre s’ouvre avec la valeur et ses tailles de pas (PAS). Tournez pour la changer, double appui pour le pas suivant, appuyez pour valider, maintenez pour annuler.

### Choisir une bande

![Choisir une bande](images/manual/band-list.png)

BANDE, dans ANTENNE, ouvre cette liste. Tournez jusqu’à une bande et appuyez, ou touchez-la. À droite, ÉTAL ou NON ÉTAL s’affiche pour chaque bande : vous savez donc avant de sortir s’il faut encore étalonner.

## 5. Étalonner

L’étalonnage apprend à l’analyseur à quoi ressemblent un circuit ouvert, un court-circuit et 50 ohms au bout de votre câble. Tout ce que vous mesurez ensuite part de ce point. Sans lui, une mesure peut être très fausse et paraître quand même crédible.

### Quelle gamme choisir

| Gamme | Couvre | Pour |
|---|---|---|
| HF TOUT | 1 à 60 MHz | De 160 à 6 mètres, et la CB |
| VHF / UHF | 100 à 500 MHz | 2 m, 1.25 m, 70 cm, aviation, MURS, marine, GMRS, LoRa 433 |
| LORA / 33CM | 400 à 950 MHz | 33 cm, LoRa 868 et 915 |
| 23CM | 1200 à 1350 MHz | 23 cm |
| CETTE BANDE SEULE | La bande choisie dans ANTENNE, plus la marge balayée de chaque côté | La mesure d’antenne la plus précise sur une seule bande |
| CE BALAYAGE | Le début et la fin réglés dans ANALYSEUR | TEST CÂBLE, et tout ce qui n’entre pas dans les autres gammes |
| GAMME LIBRE | Un début et une fin que vous tapez | Toute gamme que les autres ne couvrent pas |

Chaque gamme enregistrée sert pour tout balayage qui tient à l’intérieur. Si plusieurs conviennent, l’analyseur prend la plus étroite. Vous n’avez pas à choisir.

**CETTE BANDE SEULE** suit la bande choisie dans ANTENNE. Choisissez-y d’abord la bande, puis étalonnez. La ligne indique la gamme couverte : pour 20M, de 13.830 à 14.520 MHz. Ensuite, le haut de ANTENNE affiche ÉTAL 20M. Une seule bande est gardée à la fois : la refaire sur une autre bande remplace la première.

**GAMME LIBRE** demande le début, puis la fin, puis passe directement à l’ouvert. Prenez des valeurs un peu plus larges que ce que vous allez mesurer. Une fois l’étalonnage enregistré, SUIVANT ouvre l’Analyseur sur cette gamme. GAMME LIBRE et CE BALAYAGE partagent un seul emplacement : l’un remplace l’autre.

> **Vous venez de la 1.4.3 ou d’une version plus ancienne ?** Un étalonnage CETTE BANDE SEULE fait avec une ancienne version s’arrête aux bords de la bande et ne couvre pas le balayage. Refaites-le une fois. Vos autres gammes enregistrées ne sont pas touchées par ce changement.

> **Vous venez de la 1.4.9 ou d’une version antérieure ?** Si vous avez étalonné avec AJOUTER TRAV. sur OUI, refaites cet étalonnage une fois. Les anciennes versions pouvaient afficher la perte à travers un appareil avec une erreur allant jusqu’à 1 dB environ. Les mesures d’antenne et de câble ne sont pas concernées.

### Où étalonner

Étalonnez à l’endroit où l’objet à mesurer sera branché.

- Vous mesurez une antenne à son point d’alimentation avec un cordon court : placez l’ouvert, le court-circuit et la charge au **bout éloigné du cordon**.
- Vous mesurez l’ensemble, ligne et antenne : placez-les **directement sur le port 1**, ou au bout du cordon qui va vers la ligne.

Si la pièce d’étalonnage et le câble ne s’adaptent pas, utilisez l’adaptateur femelle-femelle du kit et changez le moins de choses possible pour la mesure.

### Étape par étape

Ouvrez ÉTALONNER depuis l’accueil. Laissez AJOUTER TRAV. et AJOUTER ISOL. sur NON, sauf si vous allez mesurer S21 (voir plus bas). Puis lancez une gamme :

- **Avec la molette :** tournez jusqu’à la gamme et appuyez.
- **Avec le doigt :** touchez la gamme une fois pour la mettre en surbrillance, vérifiez que c’est la bonne, puis touchez-la encore pour commencer.

![Étape par étape](images/manual/cal-fresh.png)

| Étape | Vous voyez | Vous faites | Puis vous voyez |
|---|---|---|---|
| 1 | OUVERT, SUR LE PORT 1 | Vissez l’ouvert. Appuyez. | MESURE, puis un bip court et COURT |
| 2 | COURT, SUR LE PORT 1 | Remplacez par le court-circuit. Appuyez. | MESURE, puis un bip court et CHARGE |
| 3 | CHARGE, SUR LE PORT 1 | Remplacez par la charge de 50 ohms. Appuyez. | MESURE, puis un bip plus long et une coche verte |
| 4 | ÉTALONNAGE ENREGISTRÉ, avec la gamme et ses limites | Appuyez sur SUIVANT pour ANTENNE, ou sur AUTRE pour la gamme suivante. | La barre du haut affiche ÉTAL et le nom de la gamme |

![Étape par étape](images/manual/cal-attach-open.png)

*Étape 1. La flèche montre le port. Les trois cases du bas montrent où vous en êtes.*

![Étape par étape](images/manual/cal-done.png)

*Terminé. Sans la coche verte, rien n’a été enregistré.*

Tant que MESURE est affiché, ne touchez pas le câble. L’étalonnage est gardé dans l’analyseur, même après l’arrêt.

### Ce que signifient les dessins des pièces

![Ce que signifient les dessins des pièces](images/manual/cal-parts.png)

| Dessin | Pièce |
|---|---|
| Capuchon sombre et étroit | OUVERT |
| Capuchon clair, aussi large que le connecteur | COURT |
| Bloc sombre et haut marqué 50 | CHARGE, 50 ohms |
| Câble courbe entre les deux ports | TRAVERSÉE |

Le nom est écrit à côté de chaque dessin. Les couleurs changent avec la palette, pas les formes.

| Écran | Le dessin montre |
|---|---|
| L’analyseur vous attend | La pièce à mettre, au-dessus du port avec une flèche |
| MESURE | La pièce demandée |
| MAUVAIS ÉTALON, nom en rouge | La pièce que l’analyseur pense voir sur le port. Celle qu’il veut est indiquée après ATTENDU. |
| MAUVAIS ÉTALON, RIEN | Les ports nus. Le câble de traversée n’a pas été trouvé. |

Le dessin n’est pas une photo de votre kit. **Vérifiez le marquage sur la pièce elle-même.**

### Quand la gamme ne correspond pas

L’analyseur se souvient du dernier balayage fait sur un écran de mesure. Si la gamme choisie ne le couvre pas, il vous avertit. Vous voyez :

| Vous voyez | Quand |
|---|---|
| NE COUVRE PAS VOTRE DERNIER BALAYAGE | Au premier toucher sur la gamme |
| PAS VOTRE DERNIER BALAYAGE, et les fréquences qui sont en dehors | À l’étape 1, avant de placer l’ouvert |

![Quand la gamme ne correspond pas](images/manual/cal-warn-step.png)

*La dernière mesure était sur 20 mètres et VHF / UHF a été choisi. Cet étalonnage n’aiderait pas sur 20 mètres.*

Ce n’est qu’un avertissement. Si vous allez mesurer autre chose, continuez. Si vous vouliez étalonner pour ce que vous venez de mesurer, maintenez la molette pour annuler et choisissez une gamme qui le couvre. Après TEST CÂBLE, attendez-vous à cet avertissement sur les gammes standard, et utilisez CE BALAYAGE (section 7).

### Quand il refuse une pièce

L’analyseur compare chaque pièce aux précédentes. Si la mauvaise pièce est sur le port, il vous le dit.

![Quand il refuse une pièce](images/manual/callout-calibrate.png)

| Repère | Ce que c’est |
|---|---|
| 1 | Un dessin de la pièce qu’il pense voir sur le port |
| 2 | MAUVAIS ÉTALON, en rouge |
| 3 | Ce qu’il voit : ici OUVERT |
| 4 | Ce qu’il attendait, et quoi faire |
| 5 | La mesure brute. Utile si vous signalez un problème. |
| 6 | L’étape en cours |
| 7 | **MESURE.** Changez la pièce, puis appuyez ici pour réessayer. |
| 8 | **UTILISER.** Garde la mesure telle quelle. N’est pas proposé à l’étape CHARGE quand il voit un ouvert ou un court-circuit. |
| 9 | **REFAIRE.** Revient d’une étape. |

Un refus signifie presque toujours que l’ancienne pièce est encore en place, que la pièce est desserrée ou qu’elle est abîmée. Resserrez-la et réessayez avant de choisir UTILISER. Si votre charge est refusée à chaque fois, méfiez-vous de la charge.

La première pièce est vérifiée aussi. Un court-circuit ou une charge à l’étape OUVERT est refusé. Un port sans rien dessus ressemble presque exactement à l’ouvert : l’analyseur ne peut donc pas vous dire si vous avez oublié de le mettre. **Regardez avant d’appuyer.**

Deux autres messages peuvent apparaître ici :

- **VÉRIFIEZ LA CHARGE, PAS 50 OHMS PARTOUT.** La charge est bonne sur presque toute la gamme et mauvaise près des fréquences affichées. Resserrez-la ou essayez-en une autre. Si vous choisissez UTILISER, ne vous fiez pas aux mesures près de ces fréquences.
- **MAUVAIS ÉTALON À L'ÉTAPE 1.** La charge était en place à l’étape OUVERT. Appuyez sur la molette pour revenir et refaire cette étape.

### Vérifier que cela a marché

Faites-le à chaque fois. Cela prend dix secondes.

1. Laissez la charge en place. Appuyez sur SUIVANT. Dans ANTENNE, le grand nombre doit être très proche de 1.00, avec la note jaune RÉPONSE PLATE. Pour une charge, cette note est normale.
2. Retirez la charge. Le nombre doit passer à >10 et la note rouge PAS DE CHARGE doit apparaître.

Si la charge ne donne pas une valeur proche de 1.00, refaites l’étalonnage.

### Étalonner pour S21

Mettez AJOUTER TRAV. sur OUI avant de choisir la gamme. Vous aurez une quatrième étape, TRAVERSÉE, CÂBLE DU PORT 1 AU PORT 2 : reliez les deux ports avec les câbles et adaptateurs que vous utiliserez pour la mesure. Si vous avez une seconde charge de 50 ohms, placez-la sur le port 2 pendant l’étape CHARGE. Sinon, laissez le port 2 vide.

**AJOUTER ISOL.** sert aux mesures très faibles, par exemple pour savoir à quel point un filtre bloque. L’appareil mesure le petit signal qui fuit du port 1 au port 2 à l’intérieur et le retire de chaque mesure S21. L’activer active aussi AJOUTER TRAV., et une étape de plus, ISOLATION, suit CHARGE : mettez une charge de 50 ohms sur chaque port. Si vous n’en avez qu’une, gardez-la sur le port 1 et laissez le port 2 vide. Pour un coup d’œil rapide à un filtre, vous pouvez vous en passer.

![ISOLATION](images/manual/cal-isolation.png)

*L’étape d’isolation, avec une charge sur chaque port.*

### Quand recommencer

- Vous avez changé de cordon ou ajouté un adaptateur.
- L’analyseur est passé d’une voiture chaude au froid.
- La charge ne donne plus une valeur proche de 1.00.
- Vous avez besoin d’une fréquence qu’aucune de vos gammes enregistrées ne couvre.

## 6. Vérifier une antenne

L’écran ANTENNE répond à une question : cette antenne est-elle bonne sur cette bande ?

1. Débranchez la radio de la ligne. Branchez la ligne sur le port 1.
2. Ouvrez ANTENNE et choisissez BANDE.
3. Vérifiez que la barre du haut affiche ÉTAL et non NON ÉTAL.
4. Lisez l’étiquette en haut à droite du graphique, puis le grand nombre.

![Vérifier une antenne](images/manual/callout-antenna.png)

| Repère | Ce que c’est | Ce que vous voulez voir |
|---|---|---|
| 1 | L’étalonnage utilisé | ÉTAL et un nom de gamme |
| 2 | **ROS AU CREUX.** Le ROS le plus bas du balayage, avec un mot dessous. | BONNE ADAPTATION jusqu’à 1.5, UTILISABLE jusqu’à 2.0, ROS ÉLEVÉ au-dessus de 2.0 |
| 3 | **CREUX.** La fréquence du ROS le plus bas. | Proche de votre fréquence de trafic |
| 4 | **Z.** L’impédance au creux : résistance, puis réactance. | Proche de 50 et de +j0 |
| 5 | **BP 2:1.** La largeur de spectre sous 2:1. | Assez pour la partie de la bande que vous utilisez |
| 6 | **BORDS.** Le ROS au début et à la fin de la bande. | Sous votre limite |
| 7 | Le conseil pour votre fréquence cible | PRÊTE |
| 8 | **Le verdict** selon votre limite de ROS | OK <= 2.0 |
| 9 | Votre limite de ROS, en ligne rouge pointillée | La courbe en dessous |
| 10 | Le creux sur la courbe | |
| 11 | T, votre fréquence cible | Le creux proche de cette ligne |
| 12 | Les bords de la bande. La bande est la partie teintée entre les deux lignes en points. | |
| 13 | Les touches | |

### Lire le verdict

| Étiquette | Signification |
|---|---|
| Verte, OK <= 2.0 | Toute la bande est à votre limite ou en dessous |
| Jaune, 61% <= 2.0 | La moitié de la bande ou plus est sous votre limite |
| Rouge, 27% <= 2.0 | Moins de la moitié de la bande est sous votre limite |
| Rouge, ÉCHEC <= 2.0 | Aucune partie de la bande n’est sous votre limite |

Un excellent creux peut quand même échouer. Le grand nombre est le meilleur point du balayage. L’étiquette concerne la bande entière. Une antenne qui donne 1.06 à 14.000 MHz peut dépasser 2.0 en haut de la bande.

Si BP 2:1 commence par >, la largeur de bande sort du balayage et la vraie valeur est plus grande.

### Les graphiques

Appuyez sur VUE pour passer de l’un à l’autre.

| Vue | Ce qu’elle montre | À quoi ressemble une bonne antenne |
|---|---|---|
| SWR | Le ROS selon la fréquence. L’échelle s’agrandit seule quand le ROS est élevé. | Une vallée dans la bande, sous la ligne rouge |
| RL | L’affaiblissement de retour en dB. La ligne rouge pointillée est ROS 2:1. | Une encoche profonde, bien sous la ligne rouge |
| R+JX | Résistance et réactance, de -150 à 150 ohms | Au creux, la résistance proche de 50 et la réactance qui passe par zéro |
| SMITH | L’abaque de Smith. La partie claire de la courbe est votre bande, le cercle pointillé est ROS 2:1. | La partie claire dans le cercle pointillé |

| | |
|---|---|
| ![RL](images/manual/ant-rl.png) | ![Smith](images/manual/ant-smith.png) |
| *Vue RL. L’encoche tombe sur le creux.* | *Vue SMITH. La bande tient dans le cercle 2:1.* |

### Notes sur le graphique

| Note | Ce qu’il voit | Faites ceci |
|---|---|---|
| PAS DE CHARGE, rouge | Le port 1 est ouvert | Vérifiez le connecteur, la ligne et le point d’alimentation. Normal si rien n’est branché. |
| COURT, rouge | Le centre et la tresse se touchent | Cherchez un brin égaré dans un connecteur ou de l’eau dans la ligne. Certaines antennes sont en court-circuit en continu par conception, mais ne doivent pas y ressembler sur leur propre bande. |
| RÉPONSE PLATE, jaune | Presque le même ROS faible partout | Normal pour une charge fictive. Avec une antenne, soupçonnez une ligne à fortes pertes. |
| NON ÉTAL, jaune | Aucun étalonnage enregistré ne couvre ce balayage | Étalonnez la gamme qui contient cette bande |
| ÉTAL FAUX, rouge | Une mesure qu’aucune antenne ne peut donner | Refaites l’étalonnage en vérifiant chaque pièce |

| | |
|---|---|
| ![PAS DE CHARGE](images/manual/ant-open.png) | ![RÉPONSE PLATE](images/manual/ant-load.png) |
| *Rien de branché.* | *Une charge de 50 ohms. C’est l’image à obtenir juste après l’étalonnage.* |

### Accorder l’antenne

La dernière VUE, COUPE, traduit le creux en longueur. Réglez d’abord ceci :

- **CIBLE MHZ :** l’endroit où vous voulez le ROS le plus bas. Il doit être dans la bande.
- **LONGUEUR BRIN** ou **ÉLÉMENT :** mesurez l’élément réel, un seul brin pour un dipôle. L’analyseur part d’une simple estimation. Le conseil est calculé à partir de ce nombre : une longueur fausse donne un conseil faux.
- **ANTENNE :** DIPÔLE, VERTICALE (ou un fil coupé au bout) ou TÉLESC.. Cette touche remplace LIMITE tant que vous êtes dans cette vue.

![Accorder l’antenne](images/manual/callout-trim.png)

| Repère | Ce que c’est |
|---|---|
| 1 | La réponse : TROP LONGUE, TROP COURTE, PRÊTE ou VÉRIFIER |
| 2 | Où faire le changement. Pour un dipôle, c’est sur **chaque** brin. |
| 3 | Combien il faut pour amener le creux sur la cible |
| 4 | Le plus petit changement qui met la cible sous votre limite |
| 5 | Votre cible |
| 6 | La fenêtre verte : là où le ROS est déjà sous votre limite |
| 7 | Le creux actuel |
| 8 | Le type d’antenne |

**Avancez par petites étapes.** Faites le plus petit des changements proposés, remettez l’antenne à sa place, mesurez de nouveau et recommencez. Vous pouvez toujours couper davantage. Le conseil suppose que la fréquence suit exactement la longueur. Les bobines, le métal proche et la hauteur au-dessus du sol changent cela : les coupes suivantes peuvent donc déplacer le creux plus ou moins que la première.

S’il indique que l’adaptation demande un travail au point d’alimentation, le creux lui-même dépasse votre limite. Changer la longueur déplace le creux mais ne le rend pas plus profond.

La longueur et la cible de la bande utilisée sont gardées après l’arrêt.

## 7. Tester un câble

L’écran TEST CÂBLE fait deux tâches : trouver où un câble est défectueux et savoir combien de signal il perd.

### Trouver un défaut

1. Débranchez le bout éloigné du câble de l’antenne ou de la radio. Laissez-le ouvert.
2. Branchez le bout proche sur le port 1.
3. Ouvrez CÂBLE. Appuyez sur CÂBLE jusqu’à voir votre type de câble.
4. Appuyez sur PORTÉE et entrez une distance un peu plus grande que le câble.
5. Lisez le graphique de gauche à droite.

![Trouver un défaut](images/manual/callout-cable.png)

*18.3 mètres de RG-58 avec un mauvais raccord à 7.4 mètres. Le bout éloigné est ouvert.*

| Repère | Ce que c’est |
|---|---|
| 1 | **PIRE DÉFAUT.** La distance de la réflexion la plus forte. **Avec le bout éloigné ouvert, c’est en général la fin du câble et non un défaut.** |
| 2 | Sa force, en affaiblissement de retour. Un nombre **plus petit** est une réflexion **plus grande**. |
| 3 | Les trois réflexions les plus fortes, la plus proche d’abord |
| 4 | **RES.** Deux défauts plus rapprochés que cela n’en font qu’un à l’écran. C’est environ 1.2 pour cent de la portée. |
| 5 | Le connecteur de l’analyseur |
| 6 | Le mauvais raccord |
| 7 | Le bout éloigné, ouvert |
| 8 | La ligne des 20 dB. Un pic au-dessus mérite une vérification. |
| 9 | Les touches |

Sur un **bon** câble, vous devez voir un grand pic, à la longueur du câble, et rien au-dessus de la ligne jaune avant lui.

![Trouver un défaut](images/manual/cable-dtf.png)

*Un bon câble. F2 est le bout ouvert. F1 et F3, collés au grand pic à 37 dB, sont un effet du calcul et non des défauts. Ignorez les repères collés à un pic beaucoup plus haut.*

| Vous voyez | Ce que cela signifie |
|---|---|
| Un pic, à la bonne longueur | Le câble est bon |
| Un pic, plus court que le câble | Le câble est coupé ou en court-circuit à cette distance |
| Un pic en chemin, plus la fin | Un raccord, un connecteur, un écrasement ou de l’eau à cette distance |
| Un pic juste à zéro | Le connecteur côté analyseur |
| La fin à une mauvaise distance sur un câble que vous savez bon | Mauvais type de CÂBLE |
| Pas de fin | PORTÉE est plus court que le câble, ou quelque chose est encore branché au bout éloigné |

**Vous ne connaissez pas le type de câble ?** Mesurez un morceau de longueur connue du même câble et choisissez le type qui place la fin au bon endroit. Le type fixe le facteur de vélocité, qui convertit le temps en distance.

### Mesurer la perte

1. Laissez le bout éloigné **ouvert** ou placez-y un **court-circuit**. Rien d’autre.
2. Appuyez sur VUE jusqu’à voir PERTE.

![Mesurer la perte](images/manual/cable-loss.png)

Le grand nombre est la perte en aller simple, vers 14.2 MHz. Il devient jaune au-dessus de 1.5 dB et rouge au-dessus de 3 dB. Le graphique montre la perte de 1 à 500 MHz. Un bon câble monte en courbe régulière.

| Vous voyez | Ce que cela signifie |
|---|---|
| Une courbe lisse qui monte avec la fréquence | Normal |
| De fortes ondulations | Un connecteur ou un raccord réfléchit, ou l’étalonnage ne couvre pas ce balayage |
| Beaucoup plus de perte que la fiche technique | Câble vieux, mouillé ou d’un autre type |
| Une perte énorme avec une charge ou une antenne au bout | Ce n’est pas une mesure du câble. Le bout éloigné doit être ouvert ou en court-circuit. |

### Étalonner pour les câbles

Les gammes standard ne couvrent pas les balayages de TEST CÂBLE. Utilisez CE BALAYAGE. La seule exception est DÉFAUTS avec une très grande portée : à partir d’environ 190 mètres, HF TOUT le couvre avec tous les câbles de la liste.

1. Dans ANALYSEUR, réglez DÉBUT MHZ sur 1 MHz et FIN MHZ sur 500 MHz.
2. Ouvrez ÉTALONNER, choisissez CE BALAYAGE et faites l’ouvert, le court-circuit et la charge.

GAMME LIBRE fait la même chose sans passer par l’Analyseur : choisissez-la dans ÉTALONNER et tapez 1 MHz, puis 500 MHz.

Cela couvre PERTE, et DÉFAUTS avec une portée de 25 mètres ou plus sur tous les câbles de la liste. Les portées plus courtes balaient plus haut. Réglez FIN MHZ au moins sur la valeur de ce tableau :

| Portée | RG-58, RG-213 | RG-316 | RG-8X | LMR-240 | LMR-400 | 1/2 Heliax |
|---|---|---|---|---|---|---|
| 10 m (33 ft) | 830 | 870 | 980 | 1050 | 1070 | 1100 |
| 15 m (49 ft) | 555 | 580 | 655 | 705 | 710 | 735 |
| 25 m (82 ft) | 335 | 350 | 395 | 425 | 430 | 445 |
| 50 m (164 ft) | 170 | 180 | 200 | 215 | 215 | 225 |
| 100 m (328 ft) | 85 | 90 | 100 | 110 | 110 | 115 |

*FIN MHZ, en MHz.*

**Attendez-vous à voir NON ÉTAL ici tant que vous ne l’avez pas fait.** L’étiquette du haut suit le balayage de câble à l’écran et, aux portées habituelles, aucune gamme standard ne le couvre. Quand CE BALAYAGE le couvre, elle affiche ÉTAL CE BALAYAGE. Si elle revient à NON ÉTAL après un changement de PORTÉE, CÂBLE ou VUE, le nouveau balayage monte plus haut que votre étalonnage. L’étiquette indique ÉTAL GAMME LIBRE si vous avez tapé la gamme, ou si le début ou la fin de l’Analyseur ont changé depuis.

La distance d’un défaut reste utile sans étalonnage. La perte, non.

## 8. Balayer les bandes

L’écran BALAYAGE BANDES donne un coup d’œil sur toutes les bandes d’un groupe. Pratique pour une antenne multibande, ou pour une antenne dont vous ne savez rien.

![Balayer les bandes](images/manual/callout-scan.png)

| Repère | Ce que c’est |
|---|---|
| 1 | La bande. Appuyez sur une ligne pour l’ouvrir dans ANTENNE. |
| 2 | Une barre pour le meilleur ROS. Plus elle est longue, mieux c’est. |
| 3 | Le meilleur ROS. Vert jusqu’à 1.5, jaune jusqu’à 2.0, rouge au-delà. |
| 4 | Où il a été trouvé |
| 5 | La part de la bande sous votre limite |
| 6 | Le petit trait vertical de chaque barre est votre limite |
| 7 | Les touches : GROUPE (HF, VHF/UHF, SERVICE, LORA), RELANCER et LIMITE |

Les lignes se remplissent du haut vers le bas et un bip sonne à la fin. RELANCER affiche BALAYAGE pendant le travail. Le balayage se fait une fois puis s’arrête : appuyez donc sur RELANCER après avoir changé quelque chose.

**Lisez les deux nombres.** Le balayage regarde un peu au-delà de chaque bord de bande. Sur l’image, 60M a son meilleur ROS à 5.471 MHz, au-dessus de la bande. Le 0% à côté vous dit que la bande elle-même n’est pas utilisable.

**L’étiquette du haut.** Pendant le balayage, elle montre l’étalonnage de la bande en cours de mesure. À la fin, elle n’en montre un que si une gamme enregistrée couvre tout le groupe, comme ÉTAL HF TOUT. Les groupes VHF/UHF et SERVICE sont trop larges pour une seule gamme standard : ils finissent donc sur NON ÉTAL, même si chaque bande était étalonnée. Pour une bande, appuyez sur sa ligne et lisez l’étiquette dans ANTENNE.

## 9. Analyseur

L’écran de mesure à tout faire : n’importe quel début, n’importe quelle fin, trois marqueurs.

![Analyseur](images/manual/callout-analyzer.png)

| Repère | Ce que c’est |
|---|---|
| 1 | Ce qui est mesuré, le format, la gamme et le nombre de points |
| 2 | En SWR, la ligne pointillée est 2:1 |
| 3 | Un marqueur sur la courbe |
| 4 | Les valeurs des marqueurs. La fréquence est à droite. Celui en cours est plus clair. |
| 5 | **MESURE.** S11 ou S21 |
| 6 | **FORMAT.** LOG MAG, SWR, SMITH, PHASE ou R+JX |
| 7 | **DÉBUT MHZ** et **FIN MHZ.** Après le début, le pavé passe directement à la fin. |
| 8 | **MARQUEUR** choisit M1, M2 ou M3. **DÉPLACER** le déplace. |

### S11 : ce qui revient

| Format | Échelle | À quoi ressemble une bonne antenne |
|---|---|---|
| LOG MAG | 0 à -40 dB | Une encoche profonde. 0 dB signifie que tout est revenu. |
| SWR | 1 à 10 | Une vallée sous la ligne pointillée |
| SMITH | L’abaque, avec l’impédance, le ROS, l’affaiblissement de retour, la réflexion et la L ou C série du marqueur | Le marqueur près du centre |
| PHASE | -180 à 180 degrés | Elle tourne au passage du creux. Un saut de -180 à 180 est le bord de l’échelle, pas un défaut. |
| R+JX | Résistance et réactance, de -150 à 300 ohms. La ligne pointillée est le zéro. | Au creux, la résistance proche de 50 et la réactance qui passe par zéro |

![S11 : ce qui revient](images/manual/na-smith.png)

*SMITH. Le panneau de droite concerne le marqueur en cours. L SÉRIE ou C SÉRIE est ce qu’il faudrait compenser pour ramener la réactance à zéro.*

### S21 : ce qui passe à travers

1. Appuyez sur MESURE. Vous voyez BRANCHER L'APPAREIL ENTRE LES PORTS 1 ET 2.
2. **La gamme passe à 100 à 200 MHz.** Réglez de nouveau DÉBUT MHZ et FIN MHZ pour votre appareil.
3. Branchez l’appareil entre les ports.

![S21 : ce qui passe à travers](images/manual/na-s21.png)

*Un filtre passe-bande 2 mètres. M1 trouve seul le point le plus haut : 1.2 dB de perte à 146 MHz. Le bruit vers -70 dB de chaque côté est le plus bas que cet exemple atteigne.*

Le haut du graphique, 0 dB, signifie que rien n’est perdu. Avant de croire un nombre, reliez directement les deux câbles : la courbe doit être à 0 dB. Sinon, étalonnez avec AJOUTER TRAV. sur OUI.

Ne branchez pas la sortie d’un amplificateur sur le port 2 sans assez d’atténuation entre les deux. Au retour à S11, la gamme se place de 1 à 60 MHz.

### Marqueurs

- M1 démarre sur AUTO et suit le meilleur ROS, ou le point le plus haut en S21. M2 et M3 démarrent au quart et aux trois quarts du balayage.
- Pour en déplacer un : appuyez sur MARQUEUR pour le choisir, appuyez sur DÉPLACER, puis tournez. La valeur s’affiche dans une bande sous le graphique pour garder la courbe visible. La courbe reste figée pendant que vous tournez. Appuyez pour valider et le balayage reprend.
- Une fois déplacé, le marqueur reste sur cette fréquence. Pour remettre les trois sur AUTO, appuyez deux fois sur MESURE. Cela réinitialise aussi la gamme.

![Marqueurs](images/manual/na-marker.png)

### Au-dessus de 810 MHz

Une étiquette jaune indique la 5e harmonique. L’analyseur travaille avec un signal bien plus faible, la courbe est donc plus irrégulière. Fiez-vous à la forme et soyez prudent avec les petites différences.

DÉBUT MHZ, FIN MHZ et les marqueurs reprennent leurs valeurs de départ après l’arrêt.

### Test de filtre

Il répond à une question : que laisse passer ce filtre, et que bloque-t-il ? Ouvrez-le avec la tuile TEST DE FILTRE sur l’accueil.

1. Étalonnez une gamme qui contient le filtre, avec AJOUTER TRAV. sur OUI (section 5).
2. Branchez le filtre entre le port 1 et le port 2.
3. Réglez DÉBUT MHZ et FIN MHZ assez large pour voir ce qu’il laisse passer et ce qu’il bloque. Au départ : 1 à 60 MHz.
4. Lisez le nom du filtre, puis les chiffres en dessous.
5. Appuyez sur ZOOM pour cadrer le graphique sur le filtre. Appuyez encore pour revenir.

![Test de filtre](images/manual/filter-check.png)

*Un filtre passe-bande 2 mètres. La courbe claire est S21, ce qui passe. La courbe fine est S11, ce qui revient.*

| Valeur | Ce qu’elle indique |
|---|---|
| dB PERTE MINIMALE | La perte là où il passe le mieux. Vert jusqu’à 1 dB, jaune jusqu’à 3 dB, rouge au-delà. |
| BAS MHz, HAUT MHz, COUPURE MHz | Là où il perd 3 dB de plus qu’au meilleur point |
| LARGEUR MHz, CENTRE MHz | L’écart entre les deux limites, et le milieu |
| -20 dB À, LARGEUR 20 dB | Là où il bloque 99 pour cent de la puissance |
| À 2X COUPURE, À MI-COUPURE | De combien il a baissé au double de la coupure (passe-bas) ou à la moitié (passe-haut) |
| CREUX À, PROFONDEUR | Pour un coupe-bande : où il bloque le plus, et de combien |
| ROS AU MARQUEUR | L’adaptation vue par votre radio. Déplacez MARQUEUR pour lire une autre fréquence. |

L’appareil trouve seul si le filtre est PASSE-BAS, PASSE-HAUT, PASSE-BANDE ou COUPE-BANDE. S’il se trompe, le plus souvent parce que le balayage ne montre qu’une partie du filtre, réglez vous-même TYPE DE FILTRE.

ENREGISTRER écrit un fichier `.s2p` avec S11 et S21. L’analyseur ne mesure que dans un sens : S12 et S22 valent donc zéro dans le fichier.

## 10. Enregistrer et récupérer les résultats

ANTENNE, TEST CÂBLE et TEST DE FILTRE ont une touche ENREGISTRER. L’Analyseur n’en a pas.

1. Appuyez sur ENREGISTRER. Vous voyez ENREGISTRÉ et un nom, par exemple ENREGISTRÉ ANT-20M-004. Les résultats de câble commencent aussi par ANT, suivi du type de câble. Les caractères interdits dans un nom de fichier sont remplacés par un tiret : 1/2 HELIAX devient donc ANT-1-2-HELI-005.
2. Ouvrez JOURNAL depuis l’accueil pour voir les noms des fichiers enregistrés. La liste montre les neuf premiers. Ce n’est qu’une liste. Appuyer sur une ligne ne fait rien.

![Enregistrer et récupérer les résultats](images/manual/saved.png)

Pour copier les fichiers sur un ordinateur, faites comme pour une mise à jour : éteignez, branchez l’USB-C, maintenez la molette, allumez. Les fichiers `.s1p` sont sur le disque. Ce sont des fichiers Touchstone ordinaires, que la plupart des logiciels d’analyseur et d’antenne ouvrent, et ils contiennent le balayage complet : 101 ou 201 points de S11.

**Notez ce que vous avez mesuré.** L’analyseur ne met ni date, ni heure, ni note dans le fichier.

**Copiez-les souvent.** Chaque nouveau fichier prend le numéro qui suit le plus élevé du disque, et un enregistrement ne remplace jamais un fichier existant. Vous pouvez supprimer les fichiers de votre choix, dans n’importe quel ordre.

## 11. Réglages

![Réglages](images/manual/settings.png)

Appuyez sur une ligne pour la changer. Chaque changement est enregistré aussitôt.

| Ligne | Choix | Notes |
|---|---|---|
| LANGUE | English, Español, Deutsch, Français, 中文, 日本語, Italiano, Português | Toutes sauf l’anglais ont besoin de `STATIO.LNG` sur le disque |
| COULEURS | Field, Desert, Woodland, Navy, Urban, Daylight, Nebula, Signal | Ne change que l’apparence |
| LUMIÈRE | NORMAL, NUIT, SOLEIL | NUIT est un rouge sombre qui préserve la vision nocturne. SOLEIL est en noir sur blanc, contre l’éblouissement. |
| UNITÉS | MÈTRES, CM, MM, PIEDS | Longueurs et distances. Avec MM, TEST CÂBLE affiche des centimètres, car il ne voit pas plus fin. |
| CÂBLE PAR DÉFAUT | Sept types | Le même choix que CÂBLE dans TEST CÂBLE |
| SENS DE LA MOLETTE | NORMAL, INVERSÉ | Si la surbrillance va dans le mauvais sens |
| BIP DES TOUCHES | OUI, NON | |
| POINTS | 101, 201 | 201 montre plus de détail et chaque balayage dure deux fois plus longtemps. Le balayage des bandes utilise toujours 101. Par USB, jusqu’à 1001 (section 15). |
| LIMITE DE ROS | 1.1 à 5.0 | La limite entre réussite et échec. C’est la même sur tous les écrans. |

PAR DÉFAUT remet les couleurs, la lumière, les unités, le câble, la molette, le bip, les points et la limite à leur état de départ. La langue et les étalonnages ne changent pas.

| | |
|---|---|
| ![NUIT](images/manual/night.png) | ![SOLEIL](images/manual/sun.png) |
| *NUIT* | *SOLEIL* |

### Étalonnage tactile

À faire si l’appui tombe à côté de la touche voulue. Ouvrez les Réglages, appuyez sur TACTILE, ÉTALONNER, puis touchez le centre de chacune des quatre croix avec un stylet, ou du bout du doigt si vous n’en avez pas. Le stylet est plus précis. Touchez ensuite une cinquième croix pour vérifier. Si un appui est raté, l’écran redemande cette croix. Rien ne change tant que ce dernier appui n’est pas au bon endroit. Appuyez sur la molette pour sortir sans enregistrer. Si le tactile est très décalé, la molette permet aussi d’atteindre TACTILE, ÉTALONNER.

![Étalonnage tactile](images/manual/touch-calibration.png)

### Le panneau de droite

| Élément | Ce que c’est |
|---|---|
| **MATÉRIEL** | L’analyseur pour lequel ce micrologiciel est fait : DeepVNA 101, HW 3.2. Ce n’est pas lu dans votre appareil, donc cela ne prouve pas quelle carte vous avez. |
| **ID APPAREIL** | 24 lettres et chiffres qui appartiennent au processeur interne. Il n’y en a pas deux pareils. |

L’ID APPAREIL sert à distinguer un analyseur d’un autre quand vous demandez de l’aide. Ce **n’est pas** le numéro de série de la boîte ou de l’étiquette. Celui de l’image est inventé.

### Les deux lignes du bas

**MICROLOGICIEL** est la version en service.

**TEST MATÉRIEL**, sur la ligne du bas, est un autotest actualisé environ chaque seconde. Vous devez voir :

| Élément | Correct |
|---|---|
| CODEC | Un nombre d’environ 1000/S ou plus, et non NO DATA |
| REF, SIG | Les deux bien au-dessus de zéro |
| SI5351, AIC | OK |
| ADC | Deux nombres différents de zéro |
| LCD | NT35510 ou RM68120. Les deux sont normaux. C’est l’écran avec lequel votre appareil a été fabriqué. |

Si quelque chose ne va pas, notez la ligne entière et joignez-la quand vous signalez le problème.

## 12. Tous les messages et quoi faire

| Message | Signification | Faites ceci |
|---|---|---|
| BALAYAGE | Attend le premier balayage | Attendez. S’il reste affiché, cherchez l’étiquette PAUSE. |
| BALAYAGE EN PAUSE / BALAYAGE EN COURS | Vous avez fait un double appui | Un autre double appui inverse l’état |
| NON ÉTAL | Aucun étalonnage enregistré ne couvre ce balayage | Étalonnez une gamme qui le contient |
| NE COUVRE PAS VOTRE DERNIER BALAYAGE / PAS VOTRE DERNIER BALAYAGE | La gamme choisie ne contient pas votre dernière mesure | Prenez-en une qui la contient, ou continuez si vous allez mesurer autre chose (section 5) |
| PAS DE CHARGE | Le port 1 voit un circuit ouvert | Vérifiez les branchements |
| COURT | Le port 1 voit un court-circuit | Cherchez un brin égaré dans les connecteurs |
| RÉPONSE PLATE | ROS faible partout | Normal avec une charge fictive |
| VÉRIFIER, Pas de creux utilisable | Ouvert, court-circuit, plat, un meilleur ROS supérieur à 10 ou une mesure impossible : rien à conseiller | Vérifiez le câble, le point d’alimentation et la bande |
| COUPER, RALLONGER, RENTRER ou SORTIR et une longueur | Le changement qui amène le creux sur votre cible | Voir « Accorder l’antenne » à la section 6 |
| SANS TRAVERSÉE | TEST DE FILTRE : cette gamme a été étalonnée sans traversée, la perte n’est donc pas exacte | Étalonnez la gamme avec AJOUTER TRAV. sur OUI (section 5) |
| PAS DE SIGNAL | TEST DE FILTRE : rien ne passe du port 1 au port 2 | Branchez le filtre, ou élargissez le balayage jusqu’à la partie qu’il laisse passer |
| PAS DE COUPURE | TEST DE FILTRE : tout le balayage passe à peu près pareil | Élargissez DÉBUT MHZ et FIN MHZ. Normal avec un simple câble entre les ports. |
| ÉTAL FAUX, Valeur impossible | Une mesure qu’aucune antenne ne peut donner | Refaites l’étalonnage (section 5) |
| MAUVAIS ÉTALON, ATTENDU ... | La pièce sur le port ne semble pas être la bonne | Changez-la ou resserrez-la, puis MESURE |
| VÉRIFIEZ LA CHARGE, PAS 50 OHMS PARTOUT | La charge est mauvaise sur une partie de la gamme | Resserrez-la ou essayez-en une autre (section 5) |
| ÉTALONNAGE ANNULÉ | Vous êtes sorti avant la fin | Rien n’a été enregistré. Recommencez. |
| ÉTALONNAGE ENREGISTRÉ | Terminé | Vérifiez avec la charge (section 5) |
| ANCIENNE, REFAIRE | CE BALAYAGE a été enregistré pour une gamme qui ne couvre plus celle de l’Analyseur | Normal après un changement de DÉBUT MHZ ou FIN MHZ, ou après un arrêt. L’ancien sert encore pour les balayages qui y tiennent. |
| PLAGE et deux nombres | La valeur saisie est hors limites | Saisissez-en une dans les limites |
| BRANCHER L'APPAREIL ENTRE LES PORTS 1 ET 2 | Vous avez choisi S21 | Branchez-le et réglez DÉBUT MHZ et FIN MHZ |
| PORT 1 SEUL | Vous êtes revenu à S11 | Rien |
| AU-DESSUS DE 810 MHZ : 5E HARMONIQUE, MOINS DE SIGNAL | Un rappel | Attendez-vous à une courbe plus irrégulière |
| ENREGISTRÉ et un nom | Le fichier est dans l’analyseur | Rien |
| ÉCHEC D'ENREGISTREMENT | Le fichier n’a pas été écrit | Voir la section 13 |
| COPIEZ STATIO.LNG SUR LE DISQUE | Le fichier de langues manque | Copiez-le comme à la section 2 |
| RÉGLAGES RESTAURÉS | Vous avez appuyé sur PAR DÉFAUT | Rien |

## 13. Dépannage

| Problème | Essayez ceci, dans l’ordre |
|---|---|
| La mesure ne change pas | Cherchez l’étiquette PAUSE. Double appui. Si un pavé ou une liste est ouvert, fermez-le. |
| Toucher une gamme dans ÉTALONNER ne la lance pas | Touchez-la encore. Le premier toucher ne fait que la mettre en surbrillance. |
| Le ROS semble faux | Cherchez NON ÉTAL. Puis placez la charge : elle doit donner environ 1.00. Sinon, refaites l’étalonnage. |
| Le ROS change quand vous touchez ou bougez le câble | Resserrez les connecteurs. S’il change toujours, l’extérieur du coaxial fait partie de l’antenne. Ajoutez un choke au point d’alimentation et mesurez de nouveau. |
| Le creux est très loin de la bande | Essayez BALAYAGE BANDES, ou un balayage large dans ANALYSEUR, pour trouver où se trouve vraiment l’antenne |
| Le ROS est bon mais l’antenne n’entend rien | La perte d’une ligne longue ou mouillée rend tout ROS plus flatteur. Mesurez la perte dans TEST CÂBLE, ou mesurez au point d’alimentation. |
| La mesure saute | Un émetteur puissant tout proche peut entrer dans le port 1. Déplacez-vous ou attendez. |
| L’étalonnage refuse une pièce | Resserrez la pièce. Vérifiez que l’ancienne est retirée. Utilisez REFAIRE pour mesurer de nouveau l’ouvert. |
| ÉCHEC D'ENREGISTREMENT | Le disque est peut-être plein. Copiez les fichiers, supprimez-les et enregistrez de nouveau. |
| La langue ne change pas | Copiez `STATIO.LNG` de nouveau, éjectez le disque et redémarrez |
| Le toucher tombe à côté | Réglages, TACTILE, ÉTALONNER (section 11). En attendant, utilisez la molette. Elle fait tout. |
| La molette tourne à l’envers | RÉGLAGES, SENS DE LA MOLETTE |
| La batterie affiche deux tirets | Pas de mesure. L’analyseur fonctionne quand même. Redémarrez-le. |
| L’analyseur ne démarre pas après une mise à jour | Copiez de nouveau le fichier comme à la section 2, ou revenez au micrologiciel d’usine |

Toujours bloqué ? Ouvrez une [issue](https://github.com/STATIO-OS/STATIO-VNA/issues). Indiquez la version, la ligne TEST MATÉRIEL, ce que vous avez branché, ce que vous avez fait et ce que vous avez vu. Le plus utile est une photo de l’écran.

## 14. Limites connues de la 1.5.0

| Limite | Que faire |
|---|---|
| Les gammes standard ne couvrent pas TEST CÂBLE, sauf avec de très grandes portées | Étalonnez CE BALAYAGE (section 7) |
| À la fin d’un balayage VHF/UHF ou SERVICE, l’étiquette affiche NON ÉTAL | Ouvrez la bande dans ANTENNE et lisez l’étiquette à cet endroit |
| CETTE BANDE SEULE ne garde qu’une bande à la fois | Utilisez HF TOUT ou une autre gamme complète pour en couvrir plusieurs |
| JOURNAL montre neuf noms et aucun détail | Lisez les fichiers sur un ordinateur |
| GAMME LIBRE et CE BALAYAGE partagent un emplacement | Seul le dernier fait est conservé |
| 101 ou 201 points à l’écran | Resserrez le balayage pour voir le détail, ou lisez jusqu’à 1001 points par USB (section 15) |
| Au-dessus de 810 MHz, le signal est plus faible et les mesures sont encore comparées au micrologiciel d’usine | Prenez-les comme une indication |
| Ni les étalonnages ni les fichiers n’ont de date | Gardez une note |

## 15. Référence

### Le ROS en chiffres simples

| ROS | Affaiblissement de retour | Puissance réfléchie | En pratique |
|---|---|---|---|
| 1.0 | Plus de 40 dB | 0% | Adaptation parfaite. Seule une charge y arrive. |
| 1.2 | 20.8 dB | 0.8% | Excellent |
| 1.5 | 14.0 dB | 4% | Bon. Aucune raison de continuer à régler. |
| 2.0 | 9.5 dB | 11% | Utilisable. Certaines radios commencent à réduire la puissance vers ici. |
| 3.0 | 6.0 dB | 25% | Utilisez un coupleur ou corrigez l’antenne |
| 5.0 | 3.5 dB | 44% | Corrigez l’antenne |
| 10 | 1.7 dB | 67% | Quelque chose ne va pas |

**Affaiblissement de retour : un nombre plus grand est une meilleure adaptation.** Il indique de combien la réflexion est sous le signal envoyé. À 20 dB, très peu revient. À 2 dB, presque tout revient.

### Bandes

| Groupe | Bandes |
|---|---|
| HF | 160M 1.8 à 2.0, 80M 3.5 à 4.0, 60M 5.3305 à 5.4065, 40M 7.0 à 7.3, 30M 10.1 à 10.15, 20M 14.0 à 14.35, 17M 18.068 à 18.168, 15M 21.0 à 21.45, 12M 24.89 à 24.99, 10M 28.0 à 29.7, 6M 50 à 54 |
| VHF/UHF | 2M 144 à 148, 1.25M 222 à 225, 70CM 420 à 450, 33CM 902 à 928, 23CM 1240 à 1300 |
| SERVICE | CB 26.965 à 27.405, AIR 118 à 137, MURS 151.82 à 154.6, MARINE 156 à 162.025, GMRS 462.55 à 467.725 |
| LORA | 433.05 à 434.79, 863 à 870, 902 à 928 |

*En MHz. Ce sont des gammes de mesure, pas une autorisation d’émettre. Consultez la réglementation de votre pays.*

### Types de câble

> **Pour référence seulement.** Ce sont des valeurs typiques. La vraie valeur est celle du fabricant du câble, pour la référence exacte imprimée sur la gaine. Des câbles vendus sous le même nom peuvent différer, surtout le RG-8X.

| Type | Facteur de vélocité |
|---|---|
| RG-58, RG-213 | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

L’analyseur utilise ces mêmes valeurs pour le réglage CÂBLE. Si celle du fabricant est différente, la bonne distance est la mesure x la valeur du fabricant / la valeur de ce tableau.

### Limites

| | |
|---|---|
| Fréquence | 50 kHz à 1350 MHz |
| Points | 101 ou 201 à l’écran, jusqu’à **1001** avec la commande USB `scan` |
| Portée de TEST CÂBLE | 5 à 200 m |
| Longueur d’élément | 1 cm à 200 m |
| Étalonnages enregistrés | Six : quatre gammes, cette bande, et ce balayage ou une gamme libre |

### Console USB

Allumé normalement et relié en USB, l’analyseur répond comme un port série. Les commandes les plus utiles :

| Commande | Réponse |
|---|---|
| `version` | La version du micrologiciel |
| `info` | L’appareil et sa gamme |
| `vbat` | La batterie en millivolts |
| `scan {start Hz} {stop Hz} [points] [outmask]` | Un balayage. Additionnez les nombres d’outmask : 1 fréquence, 2 S11, 4 S21. Pour les trois, 7. Sans outmask, il balaie mais n’envoie aucune mesure. |

Par exemple, `scan 14000000 14350000 101 3` envoie 101 lignes de fréquence et de S11 pour 20 mètres.

Pour le détail le plus fin, demandez 1001 : `scan 14000000 14350000 1001 3`. Tout nombre de 1 à 1001 convient, quel que soit le réglage POINTS. L’analyseur balaie 101 points à la fois : 1001 points prennent donc environ dix fois plus de temps que 101.

### Vocabulaire

| Terme | Signification |
|---|---|
| S11 | La part du signal qui ressort par le port 1 |
| S21 | La part qui passe du port 1 au port 2 |
| ROS (SWR) | La qualité de l’adaptation. 1 est parfait. |
| Affaiblissement de retour (RL) | La même chose en dB. Plus c’est grand, mieux c’est. |
| R, X | Résistance et réactance. Ensemble, elles forment l’impédance. +j est inductif, -j est capacitif. |
| Creux | La fréquence où le ROS est le plus bas |
| Étalon | Un ouvert, un court-circuit ou une charge qui sert à étalonner |
| Traversée | Une liaison directe du port 1 au port 2 |
| Facteur de vélocité | La vitesse du signal dans le câble, comparée à la lumière |
| Harmonique | Un multiple du signal produit par l’analyseur. Il s’en sert pour atteindre des fréquences plus élevées. |

<div class="card">

## 16. Carte rapide

**Molette :** tourner pour déplacer · appuyer pour choisir · maintenir 1 s, retour · maintenir 2.5 s, accueil · double appui, figer

**Toujours**

1. Radio débranchée de la ligne. Évacuez l’électricité statique.
2. Étalonnez au bout du câble : ouvert, court-circuit, charge.
3. Vérifiez : la charge donne environ 1.00.
4. Branchez et mesurez. Cherchez ÉTAL en haut, et aucune étiquette PAUSE.

| Tâche | Ouvrez | Tout va bien si |
|---|---|---|
| Cette antenne est-elle bonne ? | ANTENNE, choisissez BANDE | Étiquette verte OK, creux proche de la cible |
| Sur quelles bandes est-elle bonne ? | BALAYAGE BANDES | Longues barres, pourcentage élevé |
| Où le câble est-il défectueux ? | CÂBLE, vue DTF, bout éloigné ouvert | Un pic, à la longueur du câble |
| Combien perd-il ? | CÂBLE, vue PERTE, bout éloigné ouvert | Une courbe lisse proche de la fiche technique |
| Le filtre fonctionne-t-il ? | TEST DE FILTRE | Proche de 0 dB là où il doit laisser passer |

| Si vous voyez | Pensez à |
|---|---|
| NON ÉTAL | Étalonner |
| PAS DE CHARGE | Pas branché, ou coupé |
| COURT | Un brin égaré ou de l’eau |
| RÉPONSE PLATE | Charge fictive, ou ligne à fortes pertes |
| PAUSE | Figé. Double appui. |

</div>

---

STATIO VNA est un logiciel libre sous GPL-3.0, basé sur NanoVNA-F de BH5HNU, avec nos remerciements à Leon Huang de DeepElec. Anthony "K4DIA" Pelfanio.
