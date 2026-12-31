# Guide de terrain du DeepVNA 101

Ce que vous devez voir, quand vous devez le voir, et ce que cela signifie sinon.

Ce guide s’adresse à tous ceux qui ont un DeepVNA 101, avec le **micrologiciel d’usine** ou avec **STATIO VNA**. Les mesures sont les mêmes. Seules les touches changent, donc chaque tâche montre les deux.

**À propos des étapes d’usine.** Les noms des menus viennent du manuel de DeepElec et du code publié de NanoVNA-F, dont le DeepVNA 101 est issu. Ils sont donnés ici en anglais. Les versions d’usine varient : la vôtre peut nommer un élément autrement ou le placer dans un autre menu. Si une étape ne correspond pas à votre écran, suivez le manuel de DeepElec pour la touche et ce guide pour le résultat.

STATIO VNA a son propre [Manuel de l’utilisateur](USER-MANUAL.md) complet.

*Traduction du guide anglais. En cas de différence, la version anglaise fait foi. Si vous trouvez une erreur, signalez-la dans les [Issues](https://github.com/STATIO-OS/STATIO-VNA/issues).*

## Sommaire

1. [Quel micrologiciel ai-je ?](#1-quel-micrologiciel-ai-je-)
2. [Les quatre images à connaître](#2-les-quatre-images-à-connaître)
3. [S’orienter dans le micrologiciel d’usine](#3-sorienter-dans-le-micrologiciel-dusine)
4. [Avant chaque mesure](#4-avant-chaque-mesure)
5. [Étalonner, puis vérifier](#5-étalonner-puis-vérifier)
6. [Tâche : vérifier une antenne](#6-tâche--vérifier-une-antenne)
7. [Tâche : accorder une antenne](#7-tâche--accorder-une-antenne)
8. [Tâche : tester un câble coaxial](#8-tâche--tester-un-câble-coaxial)
9. [Tâche : tester une charge fictive](#9-tâche--tester-une-charge-fictive)
10. [Tâche : tester un filtre](#10-tâche--tester-un-filtre)
11. [Quand quelque chose semble faux](#11-quand-quelque-chose-semble-faux)
12. [Fiche d’antenne](#12-fiche-dantenne)
13. [Carte de poche](#13-carte-de-poche)

---

## 1. Quel micrologiciel ai-je ?

Allumez et regardez le premier écran après le démarrage.

| Vous voyez | Vous avez |
|---|---|
| Tout de suite un graphique avec plusieurs courbes | Le micrologiciel d’usine |
| Six grandes tuiles : ANTENNE, CÂBLE, BALAYAGE BANDES, ANALYSEUR, ÉTALONNER, TEST DE FILTRE | STATIO VNA |

Les deux s’installent de la même façon, et vous pouvez passer de l’un à l’autre. Pour suivre ce guide, l’un ou l’autre convient.

## 2. Les quatre images à connaître

Apprenez ces quatre images et vous saurez d’un coup d’œil si une mesure a du sens. Elles valent pour tous les analyseurs.

![Les quatre images à connaître](images/manual/known-pictures.png)

| Sur le port 1 | ROS | Affaiblissement de retour (LOGMAG) | Abaque de Smith |
|---|---|---|---|
| **Rien, ou un ouvert** | Sort par le haut | Plat à 0 dB | Un point tout à **droite** |
| **Un court-circuit** | Sort par le haut | Plat à 0 dB | Un point tout à **gauche** |
| **Une charge de 50 ohms** | Plat, très proche de 1 | Plat, très bas, souvent -35 dB ou moins | Un point au **centre** |
| **Une antenne** | Une vallée | Une encoche | Une courbe qui passe près du centre |

Deux choses en découlent :

- **Un ouvert et un court-circuit se ressemblent sur un graphique de ROS.** Seul l’abaque de Smith, ou les mots sur l’écran STATIO, les distingue.
- **Avec une longueur de câble au milieu, les points de l’ouvert et du court-circuit s’étirent en arc** le long du bord. C’est le câble, et c’est normal.

## 3. S’orienter dans le micrologiciel d’usine

### Ouvrir le menu

Appuyez sur la molette, ou touchez le côté droit du graphique. Tournez pour parcourir le menu et appuyez pour choisir, ou touchez l’élément. BACK remonte d’un niveau.

### Où se trouvent les choses

| Pour faire ceci | Cherchez dans | Éléments |
|---|---|---|
| Régler les fréquences | STIMULUS | START, STOP, CENTER, SPAN |
| Figer le balayage | STIMULUS | PAUSE SWEEP |
| Choisir ce que montre une courbe | DISPLAY, FORMAT | LOGMAG, PHASE, DELAY, SMITH, SWR et d’autres |
| Choisir S11 ou S21 pour une courbe | DISPLAY, CHANNEL | S11 REFLECT, S21 THROUGH |
| Afficher ou masquer des courbes | DISPLAY, TRACE | TRACE 0 à TRACE 3 |
| Changer l’échelle verticale | DISPLAY, SCALE | SCALE/DIV, REFERENCE POSITION |
| Afficher ou masquer des marqueurs | MARKER | SELECT MARKER, 1 à 4 |
| Zoomer sur un marqueur | MARKER | START, STOP, CENTER, SPAN, chacun avec une flèche |
| Étalonner | CAL | CALIBRATE, RESET, CORRECTION |
| Enregistrer et rappeler un étalonnage | RECALL/SAVE, ou dans CAL | SAVE 0 à 4, RECALL 0 à 4 |
| Régler l’écran tactile, changer la langue | DISPLAY ou CONFIG | TOUCH CAL, LANGSET |

FORMAT, SCALE et CHANNEL ne changent que la **courbe active**. Selon le manuel de DeepElec, c’est celle dont le nom est sur fond de couleur. Si la mauvaise ligne change, choisissez d’abord la courbe.

### Les lettres du bord gauche

Ces petites lettres sont le seul signe qu’un étalonnage est utilisé.

| Lettres | Signification |
|---|---|
| **C0** à **C4** | L’étalonnage de cet emplacement est utilisé, dans la gamme pour laquelle il a été fait |
| **c0** à **c4**, c minuscule | L’emplacement est utilisé, mais la gamme a changé. Les valeurs entre les points sont estimées. |
| **C\*** | Un étalonnage est utilisé, mais modifié ou non enregistré |
| **D R S T X** | Les corrections appliquées. D, R et S viennent de l’ouvert, du court-circuit et de la charge. T vient de la traversée, X de l’isolation. |
| **Rien** | Pas d’étalonnage. Ne vous fiez pas aux nombres. |

STATIO VNA le dit en toutes lettres en haut : ÉTAL et le nom de la gamme, ou NON ÉTAL.

### Un écran dégagé pour les antennes

L’écran de départ d’usine montre plus que nécessaire pour une antenne. Pour l’alléger :

1. DISPLAY, TRACE : éteignez toutes les courbes sauf une.
2. DISPLAY, CHANNEL : S11 REFLECT.
3. DISPLAY, FORMAT : SWR.

**Vous devez voir** une seule ligne. Si rien n’est branché, elle est en haut de l’écran.

## 4. Avant chaque mesure

| Vérifiez | Pourquoi |
|---|---|
| La radio est débranchée de la ligne | Émettre dans l’analyseur le détruit |
| Le centre de la ligne a touché un instant sa tresse | L’électricité statique peut abîmer le port 1 |
| Aucun orage n’est proche | Dans ce cas, ne branchez jamais une antenne extérieure |
| Les connecteurs sont serrés à la main. Tournez l’écrou, pas la pièce. | Un connecteur desserré est la cause la plus fréquente des mesures étranges |
| La batterie est chargée | |
| Vous savez de quelle gamme de fréquences vous avez besoin | Vous étalonnez pour cette gamme |

## 5. Étalonner, puis vérifier

**Réglez d’abord la gamme de fréquences, puis étalonnez.** Étalonnez à l’endroit où l’antenne ou le câble sera branché : au bout de votre cordon, si vous en utilisez un.

| Étape | Micrologiciel d’usine | STATIO VNA | Ce que vous devez voir |
|---|---|---|---|
| Choisir la gamme | STIMULUS, START et STOP | ÉTALONNER, choisissez une gamme | |
| Effacer l’ancien | CAL, RESET | Inutile | Usine : les lettres de gauche disparaissent |
| Commencer | CAL, CALIBRATE | Appuyez sur la gamme, ou touchez-la deux fois | STATIO avertit si la gamme ne couvre pas votre dernier balayage |
| Ouvert sur le port 1 | Attendez 3 secondes. OPEN. | Appuyez | Usine : la surbrillance passe à l’élément suivant. STATIO : il demande la pièce suivante. |
| Court-circuit sur le port 1 | Attendez 3 secondes. SHORT. | Appuyez | Pareil |
| Charge sur le port 1 | Attendez 3 secondes. LOAD. | Appuyez | Pareil. STATIO termine ici avec une coche verte. |
| Isolation, pour S21 seulement | Charge sur le port 1 et le port 2, ou port 2 vide. ISOLN. | AJOUTER ISOL. sur OUI avant de commencer | |
| Traversée, pour S21 seulement | Câble du port 1 au port 2. THRU. | AJOUTER TRAV. sur OUI avant de commencer | |
| Enregistrer | DONE, puis SAVE 0 à 4 | Automatique | Usine : des lettres apparaissent à gauche, comme C0 D R S |

Le micrologiciel d’usine accepte ce qui est sur le port, même la mauvaise pièce, sans avertir. STATIO VNA vérifie le court-circuit et la charge. **Aucun des deux ne peut vérifier l’ouvert à votre place.**

### Vérifiez à chaque fois

| Faites ceci | Vous devez voir | Sinon |
|---|---|---|
| Laissez la charge | ROS très proche de 1.00. Le point de Smith est au centre. | Refaites l’étalonnage |
| Retirez la charge | Le ROS sort par le haut. Le point saute à droite. | Refaites l’étalonnage |
| Placez le court-circuit | Le ROS sort par le haut. Le point saute à gauche. | Refaites l’étalonnage |

Si les trois sont bons, croyez l’analyseur. Si l’un est faux, ne mesurez encore rien.

## 6. Tâche : vérifier une antenne

| Étape | Micrologiciel d’usine | STATIO VNA |
|---|---|---|
| 1 | Réglez START et STOP un peu plus large que la bande. Pour 20 mètres, de 13.8 à 14.6 MHz. | ANTENNE, puis BANDE |
| 2 | Cherchez les lettres C à gauche | Cherchez ÉTAL en haut |
| 3 | Branchez l’antenne sur le port 1 | Pareil |
| 4 | Allumez un marqueur. Tournez la molette pour l’amener au point le plus bas. | Le creux est déjà marqué |
| 5 | Lisez le ROS et la fréquence au marqueur | Lisez le grand nombre et l’étiquette OK ou ÉCHEC <= |

![Tâche : vérifier une antenne](images/manual/callout-antenna.png)

*STATIO VNA. Avec le micrologiciel d’usine, vous voyez la même vallée, sans la bande teintée ni le verdict.*

### Ce que dit la forme

| Vous voyez | Cela signifie |
|---|---|
| Une vallée dans la bande, le fond sous 1.5 | Une bonne antenne, accordée où vous voulez |
| Une vallée, mais à une fréquence trop basse | L’antenne est trop longue |
| Une vallée, mais à une fréquence trop haute | L’antenne est trop courte |
| Une vallée au bon endroit, le fond au-dessus de 2 | Bonne longueur, mauvaise impédance. Vérifiez le point d’alimentation, le balun, les radians et la hauteur. |
| Une vallée très étroite | Normal pour une antenne courte ou à bobine, comme un fouet mobile |
| Plusieurs vallées | Normal pour une antenne multibande |
| Pas de vallée, ROS élevé partout | Rien de branché, une coupure, un court-circuit ou la mauvaise bande |
| Pas de vallée, ROS faible partout | Une charge fictive, ou une ligne avec tant de pertes qu’elle cache l’antenne |
| Des ondulations régulières | Une longue ligne mal adaptée au bout, ou un mauvais connecteur dans la ligne |

### Ce ROS est-il assez bon ?

| ROS | Affaiblissement de retour | Puissance réfléchie | Que faire |
|---|---|---|---|
| 1.5 ou moins | 14 dB ou plus | 4% ou moins | Arrêtez. C’est fini. |
| 2.0 | 9.5 dB | 11% | Convient à la plupart des radios |
| 3.0 | 6.0 dB | 25% | Utilisez un coupleur, ou travaillez l’antenne |
| Plus de 5 | Moins de 3.5 dB | Plus de 44% | Trouvez d’abord le défaut |

**Affaiblissement de retour : un nombre plus grand est une meilleure adaptation.** Il indique de combien la réflexion est sous le signal envoyé.

**La ligne peut vous tromper.** La perte du coaxial fait paraître le ROS meilleur côté radio qu’à l’antenne. Si une antenne semble bonne mais marche mal, testez le câble (section 8) ou mesurez au point d’alimentation.

## 7. Tâche : accorder une antenne

1. Mesurez l’antenne comme à la section 6. Notez le creux.
2. Calculez le changement, pour un fil ou un fouet simple :

   **nouvelle longueur = ancienne longueur x fréquence du creux / fréquence voulue**

3. Faites environ la moitié de ce changement. Remettez l’antenne à sa place, éloignez-vous et mesurez de nouveau.
4. Recommencez jusqu’à ce que le creux soit où vous voulez.

**Exemple.** Chaque brin d’un dipôle mesure 5.00 m. Le creux est à 14.000 MHz et vous le voulez à 14.250. La nouvelle longueur est 5.00 x 14.000 / 14.250 = 4.91 m : chaque brin doit donc perdre environ 9 cm. Coupez d’abord 4 à 5 cm sur chaque brin, puis mesurez.

Dans STATIO VNA, la vue COUPE de ANTENNE fait ce calcul pour vous.

| Vous devez voir | Sinon |
|---|---|
| Le creux **monte** quand vous raccourcissez | Vous avez mesuré avant de remettre l’antenne en place, ou cette partie ne commande pas cette bande |
| Le creux **descend** quand vous rallongez | Pareil |
| Le creux bouge à peu près comme calculé | Les bobines et le métal proche faussent le calcul. Avancez par plus petites étapes. |

Repliez le fil sur lui-même avant de le couper. Vous pouvez toujours le déplier.

## 8. Tâche : tester un câble coaxial

### Test rapide

Étalonnez, puis branchez le bout proche du câble sur le port 1. Faites ensuite ceci, tour à tour, au bout éloigné.

| Au bout éloigné | Vous devez voir | Sinon |
|---|---|---|
| Une charge de 50 ohms | ROS proche de 1 sur toute la gamme | Un mauvais connecteur, un câble abîmé ou un câble qui n’est pas en 50 ohms |
| Rien | ROS élevé. Sur l’abaque de Smith, un arc ou des cercles près du bord. | Si la courbe part en spirale vers le centre, le câble a de fortes pertes |
| Bougez chaque connecteur | La courbe ne bouge pas | Un mauvais connecteur. Refaites-le. |

### Trouver la longueur, ou une coupure, avec n’importe quel micrologiciel

Cela marche parce qu’un câble ouvert ressemble à un court-circuit à une fréquence précise.

1. Étalonnez au port 1. Commencez à la fréquence la plus basse de l’analyseur, ou à 1 MHz.
2. Branchez le câble avec le bout éloigné **ouvert**.
3. Réglez FORMAT sur SMITH. Dans STATIO VNA, c’est ANALYSEUR, FORMAT.
4. Depuis la fréquence la plus basse, cherchez le **premier** endroit où la courbe atteint l’extrémité **gauche** de l’abaque. La résistance et la réactance y sont toutes deux proches de zéro.
5. Lisez cette fréquence avec un marqueur.

**Longueur en mètres = 75 x facteur de vélocité / fréquence en MHz**

**Longueur en pieds = 246 x facteur de vélocité / fréquence en MHz**

**Exemple.** Un câble RG-58, facteur de vélocité 0.66, atteint d’abord le côté gauche à 2.70 MHz. 75 x 0.66 / 2.70 = 18.3 mètres. Si vous savez que le câble fait 30 mètres, il est coupé vers 18.

> **Pour référence seulement.** Ce sont des valeurs typiques. La vraie valeur est celle du fabricant du câble, pour la référence exacte imprimée sur la gaine. Des câbles vendus sous le même nom peuvent différer, surtout le RG-8X.

| Câble | Facteur de vélocité |
|---|---|
| RG-58, RG-213, diélectrique plein | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

### Trouver le défaut avec STATIO VNA

CÂBLE affiche la distance en bas et dessine un pic à chaque défaut.

![Trouver le défaut avec STATIO VNA](images/manual/callout-cable.png)

*Le repère 6 est un mauvais raccord à 7.4 mètres. Le repère 7 est le bout éloigné ouvert. Un bon câble ne montre que le bout éloigné.*

### Mesurer la perte

1. Laissez le bout éloigné ouvert, ou en court-circuit.
2. **Usine :** FORMAT, LOGMAG sur S11. Lisez les dB à votre fréquence et **divisez par deux**. Le signal a fait l’aller et le retour, il a donc perdu deux fois.
3. **STATIO VNA :** CÂBLE, VUE, PERTE. La division est déjà faite.

**Exemple.** S11 indique -2.2 dB à 14 MHz. La perte est de 1.1 dB.

Perte typique d’un câble en bon état, 30 mètres (100 pieds) à 14 MHz :

| Câble | Environ |
|---|---|
| RG-316 | 3 dB |
| RG-58 | 1.7 dB |
| RG-8X | 1.2 dB |
| LMR-240 | 0.9 dB |
| RG-213 | 0.8 dB |
| LMR-400 | 0.5 dB |

*Chiffres arrondis, pour se repérer. Pour accepter ou refuser un câble, utilisez la fiche technique du fabricant. La perte est plus grande aux fréquences plus élevées.*

Si vous lisez beaucoup plus que cela, le câble est mouillé, vieux, ou n’est pas ce que dit l’étiquette.

## 9. Tâche : tester une charge fictive

1. Étalonnez sur la gamme où vous allez l’utiliser.
2. Branchez la charge fictive sur le port 1.

| Vous devez voir | Sinon |
|---|---|
| Une ligne plate, ROS sous 1.2 en HF | Une vallée ou une pente signifie que la charge n’est pas bonne à cette fréquence |
| Une montée lente en VHF et UHF, souvent | Normal. N’utilisez la charge que là où le ROS reste faible. |
| STATIO affiche RÉPONSE PLATE quand le ROS est proche de 1 | Correct pour une charge fictive |

Laissez refroidir une charge fictive avant de la brancher.

## 10. Tâche : tester un filtre

1. Réglez une gamme qui couvre le filtre, avec de la place de chaque côté.
2. Étalonnez avec l’étape de traversée.
3. Reliez directement les deux câbles.
4. Placez le filtre entre eux.

| Étape | Micrologiciel d’usine | STATIO VNA |
|---|---|---|
| Afficher S21 | CHANNEL, S21 THROUGH. FORMAT, LOGMAG. | TEST DE FILTRE sur l’accueil, puis DÉBUT MHZ et FIN MHZ. Il nomme le filtre et donne ses limites. Ou bien ANALYSEUR, MESURE. |

| Quand | Vous devez voir |
|---|---|
| Câbles reliés entre eux | Une ligne plate à 0 dB |
| Filtre en place | Proche de 0 dB là où il doit laisser passer, et très bas là où il doit bloquer |

![Tâche : tester un filtre](images/manual/na-s21.png)

*Un filtre passe-bande 2 mètres sur STATIO VNA. Le haut est plat et proche de 0 dB, et les côtés tombent.*

La valeur la plus basse obtenue sans rien entre les ports est le plus bas que l’analyseur puisse voir. Un filtre qui bloque davantage ne le montrera pas.

**Ne branchez jamais un émetteur ou la sortie d’un amplificateur directement sur le port 2.**

## 11. Quand quelque chose semble faux

Commencez en haut. Arrêtez-vous au premier point qui règle le problème.

1. **Est-il figé ?** Usine : vérifiez PAUSE SWEEP. STATIO : cherchez PAUSE.
2. **Est-il étalonné pour cette gamme ?** Usine : un C majuscule et un chiffre à gauche. STATIO : ÉTAL en haut.
3. **La charge donne-t-elle environ 1 ?** Placez-la et regardez. Sinon, refaites l’étalonnage.
4. **Tous les connecteurs sont-ils serrés ?** Regardez la courbe en bougeant chacun d’eux.
5. **Est-ce la bonne gamme ?** Le creux est peut-être hors de l’écran. Balayez plus large.
6. **Est-ce le câble ?** Branchez l’antenne avec un autre.
7. **Un émetteur est-il proche ?** Les stations de radiodiffusion et les autres radios entrent dans une grande antenne et font sauter la courbe.

| Vous voyez | Cause probable |
|---|---|
| La courbe bouge quand vous touchez le coaxial | Du courant sur l’extérieur du coaxial. Ajoutez un choke au point d’alimentation. |
| La courbe a des pointes ou saute | Un signal fort tout proche, ou un connecteur desserré |
| La courbe devient irrégulière en UHF | Normal. Plus la fréquence est haute, moins l’analyseur a de signal. |
| Les deux micrologiciels diffèrent un peu entre 810 et 900 MHz | C’est prévu. Ils passent à un signal plus faible à des endroits différents. |
| Un affaiblissement de retour au-dessus de 0 dB, ou un ROS absurde | L’étalonnage est faux ou concerne une autre gamme |
| Sur l’écran d’usine, la mauvaise ligne change | Une autre courbe est active |

## 12. Fiche d’antenne

Relevez des mesures quand l’antenne est neuve et fonctionne. Le jour où elle se comporte mal, vous saurez ce qui a changé. Imprimez cette page.

| | |
|---|---|
| Station ou site | |
| Antenne | |
| Hauteur et direction | |
| Type et longueur de la ligne | |
| Date et météo | |
| Mesuré à (côté radio ou point d’alimentation) | |

| Bande | Creux, MHz | ROS au creux | ROS, bord bas | ROS, bord haut | Fichier |
|---|---|---|---|---|---|
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |

| Ligne | Mesure |
|---|---|
| Longueur mesurée | |
| Perte, et à quelle fréquence | |
| Défauts, et à quelle distance | |

<div class="card">

## 13. Carte de poche

**1. Sécurité.** Radio débranchée. Pas de statique. Pas d’orage.

**2. Étalonner.** Réglez la gamme. Ouvert, court-circuit, charge, au bout du cordon.

**3. Vérifier.**

| Sur le port | ROS | Point de Smith |
|---|---|---|
| Charge | Proche de 1 | Centre |
| Ouvert | Sort par le haut | Droite |
| Court-circuit | Sort par le haut | Gauche |

**4. Mesurer.**

| Vous voyez | Cela signifie |
|---|---|
| Creux à une fréquence trop basse | Trop longue |
| Creux à une fréquence trop haute | Trop courte |
| Bon endroit, peu profond | Point d’alimentation, balun ou radians |
| Élevé partout | Coupure, court-circuit ou mauvaise bande |
| Faible partout | Charge fictive ou ligne à pertes |

**5. Chiffres.** ROS 1.5, c’est bon. 2.0, c’est utilisable. 3.0 demande un coupleur.

**Câble, bout éloigné ouvert :** longueur en mètres = 75 x facteur de vélocité / premiers MHz au bord gauche de l’abaque de Smith. Perte = la moitié de S11 en dB.

**Étalonné ?** Usine : C et un chiffre à gauche. STATIO : ÉTAL en haut.

</div>

---

Écrit pour les propriétaires du DeepVNA 101 par Anthony "K4DIA" Pelfanio. Le DeepVNA 101 est fabriqué par DeepElec. Ceci n’est pas un document de DeepElec.
