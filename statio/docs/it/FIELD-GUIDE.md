# Guida sul campo del DeepVNA 101

Che cosa si deve vedere, quando lo si deve vedere e che cosa significa se non lo si vede.

Questa guida è per chiunque abbia un DeepVNA 101, con il **firmware di fabbrica** o con **STATIO VNA**. Le misure sono le stesse. Cambiano solo i pulsanti, quindi ogni lavoro mostra entrambi.

**Sui passi con il firmware di fabbrica.** I nomi dei menu vengono dal manuale di DeepElec e dal codice pubblicato di NanoVNA-F, da cui è nato il DeepVNA 101. Qui sono dati in inglese. Le versioni di fabbrica variano, quindi la propria può usare un altro nome o avere la voce in un altro menu. Se qualcosa non corrisponde allo schermo, seguire il manuale di DeepElec per il pulsante e questa guida per il risultato.

STATIO VNA ha un proprio [Manuale d’uso](USER-MANUAL.md) completo.

*Traduzione della guida inglese. In caso di differenze vale la versione inglese. Per segnalare un errore usare gli [Issues](https://github.com/STATIO-OS/STATIO-VNA/issues).*

## Indice

1. [Quale firmware è installato?](#1-quale-firmware-è-installato)
2. [Le quattro immagini da conoscere](#2-le-quattro-immagini-da-conoscere)
3. [Orientarsi nel firmware di fabbrica](#3-orientarsi-nel-firmware-di-fabbrica)
4. [Prima di ogni misura](#4-prima-di-ogni-misura)
5. [Calibrare e verificare](#5-calibrare-e-verificare)
6. [Lavoro: controllare un’antenna](#6-lavoro-controllare-unantenna)
7. [Lavoro: regolare un’antenna](#7-lavoro-regolare-unantenna)
8. [Lavoro: provare un cavo coassiale](#8-lavoro-provare-un-cavo-coassiale)
9. [Lavoro: provare un carico fittizio](#9-lavoro-provare-un-carico-fittizio)
10. [Lavoro: provare un filtro](#10-lavoro-provare-un-filtro)
11. [Quando qualcosa non torna](#11-quando-qualcosa-non-torna)
12. [Registro dell’antenna](#12-registro-dellantenna)
13. [Scheda tascabile](#13-scheda-tascabile)

---

## 1. Quale firmware è installato?

Accendere e guardare la prima schermata dopo l’avvio.

| Si vede | È installato |
|---|---|
| Subito un grafico con più curve | Firmware di fabbrica |
| Sei riquadri grandi: ANTENNA, CAVO, SCANSIONE BANDE, ANALIZZATORE, CALIBRARE, TEST FILTRO | STATIO VNA |

Si installano nello stesso modo e si può passare dall’uno all’altro. Per seguire questa guida vanno bene entrambi.

## 2. Le quattro immagini da conoscere

Imparando queste quattro si capisce a colpo d’occhio se una lettura ha senso. Valgono per qualsiasi analizzatore.

![Le quattro immagini da conoscere](images/manual/known-pictures.png)

| Sulla porta 1 | ROS | Perdita di ritorno (LOGMAG) | Carta di Smith |
|---|---|---|---|
| **Nulla, o un aperto** | Esce in alto | Piatta a 0 dB | Un punto all’estrema **destra** |
| **Un corto** | Esce in alto | Piatta a 0 dB | Un punto all’estrema **sinistra** |
| **Un carico da 50 ohm** | Piatto, molto vicino a 1 | Piatta, molto in basso, spesso -35 dB o meno | Un punto al **centro** |
| **Un’antenna** | Una valle | Una tacca | Una curva che passa vicino al centro |

Se ne ricavano due cose:

- **Un aperto e un corto sono uguali in un grafico di ROS.** Li distinguono solo la carta di Smith, o le parole sullo schermo di STATIO.
- **Con un tratto di cavo in mezzo, i punti dell’aperto e del corto si allungano in un arco** lungo il bordo esterno. È il cavo, ed è normale.

## 3. Orientarsi nel firmware di fabbrica

### Aprire il menu

Premere la manopola, o toccare il lato destro del grafico. Girare la manopola per muoversi nel menu e premere per scegliere, oppure toccare la voce. BACK sale di un livello.

### Dove si trova ogni cosa

| Per fare questo | Cercare in | Voci |
|---|---|---|
| Impostare le frequenze | STIMULUS | START, STOP, CENTER, SPAN |
| Bloccare la scansione | STIMULUS | PAUSE SWEEP |
| Scegliere che cosa mostra una curva | DISPLAY, FORMAT | LOGMAG, PHASE, DELAY, SMITH, SWR e altri |
| Scegliere S11 o S21 per una curva | DISPLAY, CHANNEL | S11 REFLECT, S21 THROUGH |
| Mostrare o nascondere curve | DISPLAY, TRACE | da TRACE 0 a TRACE 3 |
| Cambiare la scala verticale | DISPLAY, SCALE | SCALE/DIV, REFERENCE POSITION |
| Mostrare o nascondere marker | MARKER | SELECT MARKER, da 1 a 4 |
| Ingrandire intorno a un marker | MARKER | START, STOP, CENTER, SPAN, ognuno con una freccia |
| Calibrare | CAL | CALIBRATE, RESET, CORRECTION |
| Salvare e richiamare una calibrazione | RECALL/SAVE, o dentro CAL | da SAVE 0 a 4, da RECALL 0 a 4 |
| Correggere il touch screen, cambiare lingua | DISPLAY o CONFIG | TOUCH CAL, LANGSET |

FORMAT, SCALE e CHANNEL cambiano solo la **curva attiva**. Nel manuale di DeepElec la curva attiva è quella con il nome su sfondo colorato. Se cambia la linea sbagliata, scegliere prima la curva.

### Le lettere sul bordo sinistro

Queste piccole lettere sono l’unico segno che una calibrazione è in uso.

| Lettere | Significato |
|---|---|
| da **C0** a **C4** | È in uso la calibrazione di quella posizione, sulla gamma per cui è stata fatta |
| da **c0** a **c4**, con la c minuscola | La posizione è in uso, ma la gamma è cambiata. I valori fra i punti sono stimati. |
| **C\*** | Una calibrazione è in uso, ma modificata o non salvata |
| **D R S T X** | Le correzioni applicate. D, R e S vengono da aperto, corto e carico. T viene dal passante e X dall’isolamento. |
| **Nulla** | Nessuna calibrazione. Non fidarsi dei numeri. |

STATIO VNA lo dice a parole in alto: CAL e il nome della gamma, oppure NON CAL.

### Una schermata pulita per le antenne

La schermata iniziale di fabbrica mostra più di quanto serve per un’antenna. Per semplificarla:

1. DISPLAY, TRACE: spegnere tutte le curve tranne una.
2. DISPLAY, CHANNEL: S11 REFLECT.
3. DISPLAY, FORMAT: SWR.

**Si deve vedere** una sola linea. Senza nulla di collegato, sta nella parte alta dello schermo.

## 4. Prima di ogni misura

| Controllare | Perché |
|---|---|
| La radio è scollegata dalla linea | Trasmettere verso l’analizzatore lo distrugge |
| Il centrale della linea è stato messo a contatto con la calza per un momento | La statica può danneggiare la porta 1 |
| Non ci sono temporali vicini | In quel caso mai collegare un’antenna esterna |
| I connettori sono stretti con le dita. Girare il dado, non il pezzo. | I connettori lenti sono la causa più comune di letture strane |
| La batteria è carica | |
| Si sa quale gamma di frequenze serve | Si calibra per quella gamma |

## 5. Calibrare e verificare

**Prima impostare la gamma di frequenze, poi calibrare.** Calibrare nel punto in cui si collegherà l’antenna o il cavo: alla fine del cavetto, se se ne usa uno.

| Passo | Firmware di fabbrica | STATIO VNA | Che cosa si deve vedere |
|---|---|---|---|
| Scegliere la gamma | STIMULUS, START e STOP | CALIBRARE, scegliere una gamma | |
| Cancellare la vecchia | CAL, RESET | Non serve | Fabbrica: le lettere a sinistra scompaiono |
| Cominciare | CAL, CALIBRATE | Premere sulla gamma, o toccarla due volte | STATIO avvisa se la gamma non copre l’ultima scansione |
| Aperto sulla porta 1 | Aspettare 3 secondi. OPEN. | Premere | Fabbrica: l’evidenziazione passa alla voce seguente. STATIO: chiede il pezzo seguente. |
| Corto sulla porta 1 | Aspettare 3 secondi. SHORT. | Premere | Lo stesso |
| Carico sulla porta 1 | Aspettare 3 secondi. LOAD. | Premere | Lo stesso. STATIO finisce qui con un segno di spunta verde. |
| Isolamento, solo per S21 | Carico sulla porta 1 e sulla porta 2, o porta 2 vuota. ISOLN. | AGGIUNGI ISOL. su SÌ prima di iniziare | |
| Passante, solo per S21 | Cavo dalla porta 1 alla porta 2. THRU. | AGGIUNGI PASSANTE su SÌ prima di cominciare | |
| Salvare | DONE, poi da SAVE 0 a 4 | Automatico | Fabbrica: a sinistra compaiono lettere come C0 D R S |

Il firmware di fabbrica accetta qualsiasi cosa sia sulla porta, anche il pezzo sbagliato, e non avvisa. STATIO VNA controlla il corto e il carico. **Nessuno dei due può controllare l’aperto.**

### Verificare ogni volta

| Che cosa fare | Si deve vedere | Se no |
|---|---|---|
| Lasciare montato il carico | ROS molto vicino a 1.00. Il punto di Smith è al centro. | Calibrare di nuovo |
| Togliere il carico | Il ROS esce in alto. Il punto salta a destra. | Calibrare di nuovo |
| Montare il corto | Il ROS esce in alto. Il punto salta a sinistra. | Calibrare di nuovo |

Se tutti e tre sono giusti, ci si può fidare dell’analizzatore. Se uno è sbagliato, non misurare ancora nulla.

## 6. Lavoro: controllare un’antenna

| Passo | Firmware di fabbrica | STATIO VNA |
|---|---|---|
| 1 | Impostare START e STOP un po’ più larghi della banda. Per i 20 metri, da 13.8 a 14.6 MHz. | ANTENNA, poi BANDA |
| 2 | Cercare le lettere C a sinistra | Cercare CAL in alto |
| 3 | Collegare l’antenna alla porta 1 | Lo stesso |
| 4 | Accendere un marker. Girare la manopola per portarlo nel punto più basso. | Il minimo è già segnato |
| 5 | Leggere ROS e frequenza sul marker | Leggere il numero grande e l’etichetta colorata |

![Lavoro: controllare un’antenna](images/manual/callout-antenna.png)

*STATIO VNA. Con il firmware di fabbrica si vede la stessa valle, senza l’ombreggiatura della banda né il verdetto.*

### Che cosa dice la forma

| Si vede | Significa |
|---|---|
| Una valle dentro la banda, con il fondo sotto 1.5 | Una buona antenna, accordata dove serve |
| Una valle, ma a una frequenza troppo bassa | L’antenna è troppo lunga |
| Una valle, ma a una frequenza troppo alta | L’antenna è troppo corta |
| Una valle al posto giusto, con il fondo sopra 2 | Lunghezza giusta, impedenza sbagliata. Controllare punto di alimentazione, balun, radiali e altezza. |
| Una valle molto stretta | Normale in un’antenna corta o caricata, come uno stilo veicolare |
| Più valli | Normale in un’antenna multibanda |
| Nessuna valle, ROS alto dappertutto | Nulla di collegato, un’interruzione, un corto o la banda sbagliata |
| Nessuna valle, ROS basso dappertutto | Un carico fittizio, o una linea con tante perdite da nascondere l’antenna |
| Ondulazioni regolari sulla curva | Una linea lunga con un disadattamento in fondo, o un connettore difettoso nella linea |

### Questo ROS va bene?

| ROS | Perdita di ritorno | Potenza riflessa | Che cosa fare |
|---|---|---|---|
| 1.5 o meno | 14 dB o più | 4% o meno | Fermarsi. È fatta. |
| 2.0 | 9.5 dB | 11% | Va bene per la maggior parte delle radio |
| 3.0 | 6.0 dB | 25% | Usare un accordatore, o lavorare sull’antenna |
| Oltre 5 | Meno di 3.5 dB | Oltre il 44% | Trovare prima il guasto |

**Perdita di ritorno: un numero più grande è un adattamento migliore.** Dice di quanto la riflessione sta sotto il segnale inviato.

**La linea può ingannare.** La perdita del coassiale fa sembrare il ROS dal lato della radio migliore di quello all’antenna. Se un’antenna sembra buona ma non funziona, provare il cavo (sezione 8) o misurare al punto di alimentazione.

## 7. Lavoro: regolare un’antenna

1. Misurare l’antenna come nella sezione 6. Annotare il minimo.
2. Calcolare la modifica, per un filo o uno stilo semplice:

   **lunghezza nuova = lunghezza vecchia x frequenza del minimo / frequenza desiderata**

3. Fare circa metà di quella modifica. Rimettere l’antenna dov’era, allontanarsi e misurare di nuovo.
4. Ripetere finché il minimo è dove serve.

**Esempio.** Ogni braccio di un dipolo è lungo 5.00 m. Il minimo è a 14.000 MHz e lo si vuole a 14.250. La lunghezza nuova è 5.00 x 14.000 / 14.250 = 4.91 m, quindi ogni braccio è troppo lungo di circa 9 cm. Tagliare prima 4 o 5 cm da ogni braccio e misurare.

In STATIO VNA, la vista TAGLIO di ANTENNA fa questo calcolo da sola.

| Si deve vedere | Se no |
|---|---|
| Il minimo **sale** accorciando | Si è misurato prima di rimettere l’antenna al suo posto, o quella parte non riguarda questa banda |
| Il minimo **scende** allungando | Lo stesso |
| Il minimo si sposta più o meno quanto calcolato | Bobine di carico e metallo vicino alterano il calcolo. Procedere a passi più piccoli. |

Ripiegare il filo su se stesso prima di tagliarlo. Si può sempre riaprire.

## 8. Lavoro: provare un cavo coassiale

### Prova rapida

Calibrare, poi collegare l’estremità vicina del cavo alla porta 1. All’estremità lontana fare, uno alla volta:

| All’estremità lontana | Si deve vedere | Se no |
|---|---|---|
| Un carico da 50 ohm | ROS vicino a 1 su tutta la gamma | Un connettore difettoso, un cavo danneggiato o un cavo che non è da 50 ohm |
| Nulla | ROS alto. Sulla carta di Smith, un arco o cerchi vicino al bordo esterno. | Se la curva va a spirale verso il centro, il cavo ha molte perdite |
| Muovere ogni connettore | La curva non si muove | Un connettore difettoso. Rifarlo. |

### Trovare la lunghezza, o un’interruzione, con qualsiasi firmware

Funziona perché un cavo aperto appare come un corto a una frequenza precisa.

1. Calibrare sulla porta 1. Cominciare dalla frequenza più bassa dell’analizzatore, o da 1 MHz.
2. Collegare il cavo con l’estremità lontana **aperta**.
3. Mettere FORMAT su SMITH. In STATIO VNA è ANALIZZATORE, FORMATO.
4. Partendo dalla frequenza più bassa, trovare il **primo** punto in cui la curva arriva all’estrema **sinistra** della carta. Lì resistenza e reattanza sono entrambe vicine a zero.
5. Leggere quella frequenza con un marker.

**Lunghezza in metri = 75 x fattore di velocità / frequenza in MHz**

**Lunghezza in piedi = 246 x fattore di velocità / frequenza in MHz**

**Esempio.** Un cavo RG-58, fattore di velocità 0.66, arriva per la prima volta a sinistra a 2.70 MHz. 75 x 0.66 / 2.70 = 18.3 metri. Se si sa che il cavo è lungo 30 metri, è interrotto intorno ai 18.

> **Solo come riferimento.** Sono valori tipici. Il valore vero è quello dato dal produttore del cavo per il codice esatto stampato sulla guaina. Cavi venduti con lo stesso nome possono essere diversi, soprattutto l’RG-8X.

| Cable | Fattore di velocità |
|---|---|
| RG-58, RG-213, dielettrico solido | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

### Trovare il guasto con STATIO VNA

CAVO mostra la distanza in basso e disegna un picco a ogni guasto.

![Trovare il guasto con STATIO VNA](images/manual/callout-cable.png)

*Il segno 6 è una giunzione difettosa a 7.4 metri. Il segno 7 è l’estremità lontana aperta. Un cavo buono mostra solo l’estremità lontana.*

### Misurare la perdita

1. Lasciare l’estremità lontana aperta, o in corto.
2. **Fabbrica:** FORMAT, LOGMAG su S11. Leggere i dB alla propria frequenza e **dividerli per due**. Il segnale è andato in fondo al cavo ed è tornato, quindi ha perso due volte.
3. **STATIO VNA:** CAVO, VISTA, PERDITA. È già diviso.

**Esempio.** S11 legge -2.2 dB a 14 MHz. La perdita è di 1.1 dB.

Perdita tipica di un cavo in buono stato, 30 metri (100 piedi) a 14 MHz:

| Cable | Circa |
|---|---|
| RG-316 | 3 dB |
| RG-58 | 1.7 dB |
| RG-8X | 1.2 dB |
| LMR-240 | 0.9 dB |
| RG-213 | 0.8 dB |
| LMR-400 | 0.5 dB |

*Cifre approssimative per orientarsi. Usare la scheda tecnica del produttore per accettare o scartare un cavo. La perdita è maggiore a frequenze più alte.*

Se si legge molto di più, il cavo è bagnato, vecchio o non è quello che dice l’etichetta.

## 9. Lavoro: provare un carico fittizio

1. Calibrare sulla gamma in cui lo si userà.
2. Collegare il carico fittizio alla porta 1.

| Si deve vedere | Se no |
|---|---|
| Una linea piatta, ROS sotto 1.2 in HF | Una valle o una pendenza significa che il carico non è buono a quella frequenza |
| Spesso sale piano in VHF e UHF | Normale. Usare il carico solo dove resta basso. |
| STATIO dice RISPOSTA PIATTA quando il ROS è vicino a 1 | Corretto per un carico fittizio |

Lasciare raffreddare il carico fittizio prima di collegarlo.

## 10. Lavoro: provare un filtro

1. Impostare una gamma che copra il filtro, con spazio ai due lati.
2. Calibrare con il passo passante.
3. Unire direttamente i due cavi.
4. Mettere il filtro fra i due.

| Passo | Firmware di fabbrica | STATIO VNA |
|---|---|---|
| Vedere S21 | CHANNEL, S21 THROUGH. FORMAT, LOGMAG. | TEST FILTRO nella Home, poi INIZIO MHZ e FINE MHZ. Dà il tipo di filtro e i suoi bordi. Oppure ANALIZZATORE, MISURA. |

| Quando | Si deve vedere |
|---|---|
| Cavi uniti fra loro | Una linea piatta a 0 dB |
| Filtro al suo posto | Vicino a 0 dB dove deve lasciar passare, e molto in basso dove deve bloccare |

![Lavoro: provare un filtro](images/manual/na-s21.png)

*Un filtro passa banda per i 2 metri in STATIO VNA. La parte alta è piatta e vicina a 0 dB, e i lati scendono.*

La lettura più profonda che si ottiene senza nulla fra le porte è il minimo che l’analizzatore può vedere. Un filtro che blocca di più non lo mostrerà.

**Non collegare mai un trasmettitore o l’uscita di un amplificatore direttamente alla porta 2.**

## 11. Quando qualcosa non torna

Cominciare dall’alto. Fermarsi al primo punto che risolve.

1. **È bloccato?** Fabbrica: controllare PAUSE SWEEP. STATIO: cercare PAUSA.
2. **È calibrato per questa gamma?** Fabbrica: una C maiuscola e un numero a sinistra. STATIO: CAL in alto.
3. **Il carico legge vicino a 1?** Montarlo e guardare. Se no, calibrare di nuovo.
4. **Tutti i connettori sono stretti?** Guardare la curva mentre si muove ciascuno.
5. **La gamma è giusta?** Il minimo può essere fuori dallo schermo. Fare una scansione più larga.
6. **È il cavo?** Collegare l’antenna con un altro.
7. **C’è un trasmettitore vicino?** Stazioni di radiodiffusione e altre radio entrano in un’antenna grande e fanno saltare la curva.

| Si vede | Causa più probabile |
|---|---|
| La curva si muove toccando il coassiale | Corrente sull’esterno del coassiale. Aggiungere un choke al punto di alimentazione. |
| La curva ha punte o salta | Un segnale forte vicino, o un connettore lento |
| La curva diventa irregolare in UHF | Normale. Più si sale, meno segnale ha l’analizzatore. |
| I due firmware differiscono un po’ fra 810 e 900 MHz | Previsto. Passano a un segnale più debole in punti diversi. |
| Perdita di ritorno sopra 0 dB, o un ROS senza senso | La calibrazione è sbagliata o è di un’altra gamma |
| Sullo schermo di fabbrica cambia la linea sbagliata | È attiva un’altra curva |

## 12. Registro dell’antenna

Prendere le letture quando l’antenna è nuova e funziona. La prossima volta che dà problemi si saprà che cosa è cambiato. Stampare questa pagina.

| | |
|---|---|
| Stazione o luogo | |
| Antenna | |
| Altezza e direzione | |
| Tipo e lunghezza della linea | |
| Data e tempo atmosferico | |
| Misurato a (lato radio o punto di alimentazione) | |

| Banda | Minimo, MHz | ROS al minimo | ROS, bordo basso | ROS, bordo alto | File |
|---|---|---|---|---|---|
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |

| Linea | Lettura |
|---|---|
| Lunghezza misurata | |
| Perdita, e a quale frequenza | |
| Guasti, e a quale distanza | |

<div class="card">

## 13. Scheda tascabile

**1. Sicurezza.** Radio scollegata. Niente statica. Niente temporali.

**2. Calibrare.** Impostare la gamma. Aperto, corto, carico, alla fine del cavetto.

**3. Verificare.**

| Sulla porta | ROS | Punto di Smith |
|---|---|---|
| Carico | Vicino a 1 | Centro |
| Aperto | Esce in alto | Destra |
| Corto | Esce in alto | Sinistra |

**4. Misurare.**

| Si vede | Significa |
|---|---|
| Minimo a frequenza troppo bassa | Troppo lunga |
| Minimo a frequenza troppo alta | Troppo corta |
| Al posto giusto, poco profondo | Punto di alimentazione, balun o radiali |
| Alto dappertutto | Interruzione, corto o banda sbagliata |
| Basso dappertutto | Carico fittizio o linea con perdite |

**5. Numeri.** ROS 1.5 è buono. 2.0 è utilizzabile. 3.0 richiede un accordatore.

**Cavo, estremità lontana aperta:** lunghezza in metri = 75 x fattore di velocità / primi MHz sul lato sinistro della carta di Smith. Perdita = metà di S11 in dB.

**È calibrato?** Fabbrica: C e un numero a sinistra. STATIO: CAL in alto.

</div>

---

Scritta per i proprietari del DeepVNA 101 da Anthony "K4DIA" Pelfanio. Il DeepVNA 101 è prodotto da DeepElec. Questo non è un documento di DeepElec.
