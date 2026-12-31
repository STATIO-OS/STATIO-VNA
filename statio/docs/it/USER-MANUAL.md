# Manuale d’uso di STATIO VNA

Per STATIO VNA 1.5.0 sul DeepVNA 101 (hardware 3.2).

> **Quanti punti?** Lo schermo mostra 101 punti per scansione, o 201 se lo si sceglie nelle Impostazioni. Via USB, un computer può chiedere **fino a 1001 punti** per scansione con il comando `scan`. Vedere la sezione 15.

Questo manuale spiega che cosa fare, che cosa si deve vedere mentre lo si fa e che cosa significa se si vede altro. Seguire una volta le sezioni da 1 a 5. Poi andare direttamente al lavoro che serve.

Chi è alle prime armi con gli analizzatori, o usa il firmware di fabbrica, legga anche la [Guida sul campo del DeepVNA 101](FIELD-GUIDE.md). Tratta gli stessi lavori con i due firmware.

Le schermate di questo manuale sono disegnate dal codice di interfaccia del firmware stesso, nel simulatore da tavolo, con antenne e cavi di esempio. La disposizione è uguale a quella dell’analizzatore. I numeri saranno diversi. I punti blu numerati sono stati aggiunti per questo manuale. I decimali sono scritti con il punto, come sullo schermo.

*Traduzione del manuale inglese. In caso di differenze vale la versione inglese. Per segnalare un errore usare gli [Issues](https://github.com/STATIO-OS/STATIO-VNA/issues).*

## Indice

1. [Conoscere l’analizzatore](#1-conoscere-lanalizzatore)
2. [Installare, controllare e tornare indietro](#2-installare-controllare-e-tornare-indietro)
3. [Prima accensione](#3-prima-accensione)
4. [Come muoversi](#4-come-muoversi)
5. [Calibrare](#5-calibrare)
6. [Controllare un’antenna (ANTENNA)](#6-controllare-unantenna-antenna)
7. [Prova dei cavi](#7-prova-dei-cavi)
8. [Scansione delle bande](#8-scansione-delle-bande)
9. [Analizzatore](#9-analizzatore), [Test filtro](#test-filtro)
10. [Salvare i risultati e copiarli](#10-salvare-i-risultati-e-copiarli)
11. [Impostazioni](#11-impostazioni)
12. [Tutti i messaggi e che cosa fare](#12-tutti-i-messaggi-e-che-cosa-fare)
13. [Soluzione dei problemi](#13-soluzione-dei-problemi)
14. [Limiti noti della 1.5.0](#14-limiti-noti-della-150)
15. [Riferimenti](#15-riferimenti)
16. [Scheda rapida](#16-scheda-rapida)

---

## 1. Conoscere l’analizzatore

![Conoscere l’analizzatore](../images/photo-home.jpg)

*Tenerlo così: le porte a sinistra, la manopola a destra.*

| Parte | A che cosa serve |
|---|---|
| PORTA 1 | Invia il segnale di prova e ascolta ciò che torna. Tutti i lavori su antenne e cavi usano solo questa porta. |
| PORTA 2 | Ascolta ciò che passa attraverso. Serve solo per S21, in TEST FILTRO e nell’Analizzatore: filtri, attenuatori e amplificatori con attenuazione sufficiente. |
| Manopola | Girare, premere, tenere premuto. Fa tutto quello che fa il touch screen. |
| Touch screen | Toccare un riquadro, una riga o un tasto. I tasti del tastierino rispondono appena si toccano. Tutto il resto risponde quando si alza il dito. |
| Interruttore | Accende e spegne. |
| USB-C | Ricarica, disco dell’analizzatore (sezione 2) e console USB (sezione 15). |

### Proteggere le porte

- **Non trasmettere mai verso l’analizzatore.** Prima scollegare la radio dalla linea.
- **Stare lontani da altri trasmettitori.** Un’antenna vicina a un’altra che trasmette può portare sulla porta 1 potenza sufficiente a danneggiarla.
- **Scaricare l’elettricità statica.** Prima di collegare la linea, toccare per un momento il conduttore centrale con la calza, soprattutto con un filo lungo o con tempo secco e ventoso.
- **Non collegare mai un’antenna esterna con un temporale vicino.**
- **Girare il dado, non il pezzo.** I connettori SMA si consumano quando il pin centrale gira. Basta stringere con le dita.

## 2. Installare, controllare e tornare indietro

### Prima di cominciare

Scaricare da deepelec.com il firmware di fabbrica per l’hardware 3.2 e conservarlo. È la via del ritorno. Caricare la batteria.

STATIO VNA conserva impostazioni e calibrazioni in una propria parte della memoria. Non scrive sopra quelle di fabbrica.

### Installare o aggiornare

| Passo | Che cosa fare | Che cosa si deve vedere |
|---|---|---|
| 1 | Scaricare `update.bin` e `STATIO.LNG` da [Releases](https://github.com/STATIO-OS/STATIO-VNA/releases). | Due file. `STATIO.LNG` serve per usare l’analizzatore in italiano. |
| 2 | Spegnere l’analizzatore. Collegare l’USB-C al computer. | Niente sullo schermo dell’analizzatore. |
| 3 | Tenere premuta la manopola e accendere. | Un nuovo disco sul computer. L’analizzatore mostra la schermata del caricatore, non l’avvio normale. |
| 4 | Copiare `update.bin` e `STATIO.LNG` nella cartella principale di quel disco. Copiarli entrambi a ogni aggiornamento. | La copia termina. |
| 5 | Espellere il disco dal computer. | Il disco scompare. |
| 6 | Spegnere e riaccendere. | Schermo scuro per un momento, il simbolo STATIO per circa 2.5 secondi, poi la schermata iniziale. |
| 7 | Girare fino a SETTINGS e premere. Nella riga LANGUAGE, premere finché si legge ITALIANO. | La riga in basso dice FIRMWARE, STATIO VNA 1.5.0. |

**Se non compare nessun disco:** la manopola non era premuta prima dell’accensione, oppure il cavo serve solo per la ricarica. Riprovare con un altro cavo.

**Se la riga della versione mostra il numero vecchio:** la copia non era finita quando l’analizzatore è stato spento. Ripeterla e aspettare l’espulsione del disco.

**Se lo schermo resta scuro per più di qualche secondo, o mostra disturbi:** tornare al firmware di fabbrica. Il caricatore è un programma separato e un aggiornamento non lo tocca.

### Tornare al firmware di fabbrica

Eseguire gli stessi passi con i file del pacchetto di fabbrica, seguendo le sue istruzioni. Le impostazioni e le calibrazioni di fabbrica dovrebbero esserci ancora. Se non ci sono, calibrare di nuovo.

## 3. Prima accensione

Ecco che cosa si vede, in ordine.

| Quando | Si vede | Che cosa significa |
|---|---|---|
| Primo momento | Schermo scuro | Normale. Lo schermo si illumina quando l’immagine di avvio è pronta. |
| Circa 2.5 s | Il simbolo STATIO e "DEEPVNA 101 · HW 3.2", tutto insieme | Si sta avviando. Premere la manopola per saltare. |
| Poi | La schermata iniziale, con il riquadro ANTENNA evidenziato | Pronto. |
| In alto a destra | Un punto ambra e CAL 0 DI 4 GAMME | Normale su una nuova installazione. Non c’è ancora nulla di calibrato. |
| All’estrema destra | Una batteria e una percentuale | Gialla sotto il 20 per cento. Rossa con la parola CARICARE sotto il 10 per cento. Due trattini indicano che manca la lettura. |

![Prima accensione](images/manual/home-fresh.png)

*La schermata iniziale su una nuova installazione. Il riquadro CALIBRARE dice "Nessuna gamma salvata".*

Prima di ogni altra cosa, fare questi tre passi:

1. Girare la manopola di uno scatto. Il riquadro evidenziato deve spostarsi di un posto a destra. Se va a sinistra, aprire IMPOSTAZIONI e cambiare VERSO MANOPOLA.
2. Aprire IMPOSTAZIONI. Scegliere unità e colori.
3. Calibrare HF COMPLETA, o la gamma usata più spesso (sezione 5).

## 4. Come muoversi

![Come muoversi](images/manual/callout-home.png)

| Segno | Che cos’è |
|---|---|
| 1 | **Calibrazione.** Nella schermata iniziale e in CALIBRARE conta le gamme salvate, su un totale di quattro. In una schermata di misura indica la calibrazione in uso, oppure dice NON CAL. |
| 2 | **Il riquadro evidenziato.** È quello che si apre premendo. |
| 3 | Un riquadro non selezionato. Toccarlo per aprirlo subito. |
| 4 | **RIPRENDI.** Apre ANTENNA sull’ultima banda usata. |
| 5 | **SCHERMO.** Ogni pressione passa alla tavolozza successiva. Da NOTTE o SOLE, la prima pressione torna alla luce normale. |
| 6 | **REGISTRO.** I nomi dei file salvati (sezione 10). |
| 7 | **La riga di aiuto.** Dice sempre che cosa fa la manopola in quel momento. |
| 8 | **INDIETRO, HOME e PAUSA.** Si toccano. PAUSA compare solo nelle schermate di misura. |
| 9 | **IMPOSTAZIONI.** Sempre l’ultimo tasto (sezione 11). |

### La manopola

| Azione | Risultato |
|---|---|
| Girare | Sposta l’evidenziazione: prima sui riquadri o sulle righe, poi sui tasti a destra |
| Premere | Apre o cambia l’elemento evidenziato |
| Tenere premuto circa 1 secondo e rilasciare | Indietro, o annulla |
| Tenere premuto circa 2.5 secondi e rilasciare | Schermata iniziale |
| Doppia pressione | Blocca la scansione. Un’altra doppia pressione la fa ripartire |

Dopo una pressione l’analizzatore aspetta circa un terzo di secondo, nel caso ne arrivi una seconda. Una breve pausa prima che un tasto agisca è normale. Con BIP TASTI attivo si sente un bip quando la pressione è abbastanza lunga per tornare indietro e un secondo bip, più grave, quando basta per la schermata iniziale.

### Bloccare la scansione

Fare una doppia pressione in ANTENNA, TEST CAVO o ANALIZZATORE. Si vede SCANSIONE IN PAUSA, poi un’etichetta arancione PAUSA in alto. La lettura resta ferma mentre la si annota o si scende dal traliccio. Con un’altra doppia pressione si vede SCANSIONE IN CORSO.

**Se una lettura non cambia quando si muove l’antenna, cercare prima l’etichetta PAUSA.**

La scansione aspetta anche mentre sullo schermo è aperto il tastierino, l’elenco delle bande o un altro riquadro. È normale e l’etichetta PAUSA non compare. Riparte da sola quando il riquadro si chiude.

### Inserire un numero

![Inserire un numero](images/manual/keypad.png)

Ogni tasto che contiene un numero apre questo tastierino.

1. Leggere a sinistra ORA (il valore in uso) e GAMMA (i valori ammessi).
2. Digitare le cifre.
3. Premere un’unità: **kHz** o **MHz**, oppure **cm**, **m** o **ft**. Il valore è così inserito. Non c’è altro da premere.

OK accetta il numero nell’unità scritta dopo ORA. CANC toglie una cifra e AZZERA le toglie tutte. ANNULLA lascia il valore precedente.

Se il valore è fuori dai limiti si sente un bip grave e si vede GAMMA con i limiti. Il tastierino resta aperto per correggere.

**Per ritoccare un valore poco alla volta:** fare una doppia pressione con il tastierino aperto. Si apre un piccolo riquadro con il valore e i suoi passi di PASSO. Girare per cambiarlo, doppia pressione per il passo successivo, premere per confermare, tenere premuto per annullare.

### Scegliere una banda

![Scegliere una banda](images/manual/band-list.png)

BANDA, in ANTENNA, apre questo elenco. Girare fino a una banda e premere, oppure toccarla. A destra si legge CAL o NON CAL per ogni banda, così si sa prima di uscire se occorre ancora calibrare.

## 5. Calibrare

La calibrazione insegna all’analizzatore come appaiono un aperto, un corto e 50 ohm alla fine del cavo. Tutto ciò che si misura dopo parte da quel punto. Senza calibrazione una lettura può essere molto sbagliata e sembrare comunque credibile.

### Quale gamma scegliere

| Gamma | Copre | Usarla per |
|---|---|---|
| HF COMPLETA | da 1 a 60 MHz | Da 160 a 6 metri, e CB |
| VHF / UHF | da 100 a 500 MHz | 2 m, 1.25 m, 70 cm, banda aerea, MURS, nautica, GMRS, LoRa 433 |
| LORA / 33CM | da 400 a 950 MHz | 33 cm, LoRa 868 e 915 |
| 23CM | da 1200 a 1350 MHz | 23 cm |
| SOLO QUESTA BANDA | La banda scelta in ANTENNA, più il margine misurato ai due lati | La lettura d’antenna più precisa su una sola banda |
| QUESTA SCANSIONE | L’inizio e la fine impostati in ANALIZZATORE | TEST CAVO, e tutto ciò che non rientra nelle altre gamme |
| GAMMA LIBERA | Un inizio e una fine scritti da voi | Qualsiasi gamma che le altre non coprono |

Ogni gamma salvata viene usata per tutte le scansioni che ci stanno dentro. Se ne va bene più di una, l’analizzatore prende la più stretta. Non occorre scegliere.

**SOLO QUESTA BANDA** segue la banda scelta in ANTENNA. Scegliere prima lì la banda, poi calibrare. La riga mostra la gamma che coprirà: per 20M, da 13.830 a 14.520 MHz. Dopo, in alto in ANTENNA si legge CAL 20M. Conserva una sola banda alla volta, quindi rifarla su un’altra banda sostituisce la prima.

**GAMMA LIBERA** chiede l’inizio, poi la fine, e passa subito all’aperto. Scegliere numeri un po’ più larghi di ciò che si vuole misurare. Dopo il salvataggio, AVANTI apre l’Analizzatore su quella gamma. GAMMA LIBERA e QUESTA SCANSIONE usano lo stesso posto in memoria: fare l’una sostituisce l’altra.

> **Si arriva dalla 1.4.3 o precedente?** Una calibrazione SOLO QUESTA BANDA fatta con una versione più vecchia si ferma ai bordi della banda e non copre la scansione. Rifarla una volta. Le altre gamme salvate non sono toccate da questa modifica.

> **Si aggiorna dalla 1.4.9 o precedente?** Se si è calibrato con AGGIUNGI PASSANTE su SÌ, rifare quella calibrazione una volta. Le versioni precedenti potevano mostrare la perdita attraverso un dispositivo con un errore fino a circa 1 dB. Le letture di antenne e cavi non cambiano.

### Dove calibrare

Calibrare nel punto in cui si collegherà ciò che si vuole misurare.

- Per misurare un’antenna al punto di alimentazione con un cavetto corto: mettere aperto, corto e carico all’**estremità lontana del cavetto**.
- Per misurare l’intero sistema, linea e antenna insieme: metterli **direttamente sulla porta 1**, o alla fine del cavetto che va alla linea.

Se il pezzo di calibrazione e il cavo non si accoppiano, usare l’adattatore femmina-femmina del kit e cambiare il meno possibile per la misura.

### Passo per passo

Aprire CALIBRARE dalla Home. Lasciare AGGIUNGI PASSANTE e AGGIUNGI ISOL. su NO, a meno di voler misurare S21 (vedere più avanti). Poi avviare una gamma:

- **Con la manopola:** girare fino alla gamma e premere.
- **Con il dito:** toccare la gamma una volta per evidenziarla, controllare che sia quella voluta e toccarla di nuovo per cominciare.

![Passo per passo](images/manual/cal-fresh.png)

| Passo | Si vede | Che cosa fare | Poi si vede |
|---|---|---|---|
| 1 | APERTO, SULLA PORTA 1 | Avvitare l’aperto. Premere. | MISURA IN CORSO, un bip breve e CORTO |
| 2 | CORTO, SULLA PORTA 1 | Passare al corto. Premere. | MISURA IN CORSO, un bip breve e CARICO |
| 3 | CARICO, SULLA PORTA 1 | Passare al carico da 50 ohm. Premere. | MISURA IN CORSO, un bip più lungo e un segno di spunta verde |
| 4 | CALIBRAZIONE SALVATA, con la gamma e i suoi limiti | Premere AVANTI per ANTENNA, o ALTRO per la gamma successiva. | La barra in alto ora dice CAL e il nome della gamma |

![Passo per passo](images/manual/cal-attach-open.png)

*Passo 1. La freccia indica la porta. I tre riquadri in basso mostrano a che punto si è.*

![Passo per passo](images/manual/cal-done.png)

*Finito. Se non si vede il segno di spunta verde, non è stato salvato nulla.*

Finché dice MISURA IN CORSO, non toccare il cavo. La calibrazione resta salvata nell’analizzatore anche dopo lo spegnimento.

### Che cosa significano i disegni dei pezzi

![Che cosa significano i disegni dei pezzi](images/manual/cal-parts.png)

| Disegno | Pezzo |
|---|---|
| Cappuccio scuro e stretto | APERTO |
| Cappuccio chiaro, largo quanto il connettore | CORTO |
| Blocco scuro e alto con un 50 | CARICO, 50 ohm |
| Cavo curvo fra le due porte | PASSANTE |

Il nome è scritto accanto a ogni disegno. I colori cambiano con la tavolozza, le forme no.

| Schermata | Il disegno mostra |
|---|---|
| In attesa | Il pezzo da montare, sopra la porta con una freccia |
| MISURA IN CORSO | Il pezzo richiesto |
| STANDARD ERRATO, nome in rosso | Il pezzo che secondo l’analizzatore è sulla porta. Quello che vuole è scritto dopo ATTESO. |
| STANDARD ERRATO, NULLA | Le porte vuote. Il cavo passante non è stato trovato. |

Il disegno non è una foto del proprio kit. **Controllare la scritta sul pezzo stesso.**

### Quando avvisa che la gamma non corrisponde

L’analizzatore ricorda l’ultima scansione fatta in una schermata di misura. Se la gamma scelta non la copre, avvisa:

| Si vede | Quando |
|---|---|
| NON COPRE L'ULTIMA SCANSIONE | Al primo tocco sulla gamma |
| NON È L'ULTIMA SCANSIONE, e le frequenze che restano fuori | Al passo 1, prima di montare l’aperto |

![Quando avvisa che la gamma non corrisponde](images/manual/cal-warn-step.png)

*L’ultima misura era sui 20 metri ed è stata scelta VHF / UHF. Quella calibrazione non servirebbe sui 20 metri.*

È solo un avviso. Se si sta per misurare altro, proseguire. Se si voleva calibrare per ciò che si è appena misurato, tenere premuta la manopola per annullare e scegliere una gamma che lo copra. Dopo TEST CAVO l’avviso sulle gamme standard è normale: usare QUESTA SCANSIONE (sezione 7).

### Quando rifiuta un pezzo

L’analizzatore confronta ogni pezzo con i precedenti. Se sulla porta c’è il pezzo sbagliato, lo dice.

![Quando rifiuta un pezzo](images/manual/callout-calibrate.png)

| Segno | Che cos’è |
|---|---|
| 1 | Un disegno del pezzo che secondo lui è sulla porta |
| 2 | STANDARD ERRATO, in rosso |
| 3 | Che cosa vede: qui, un aperto |
| 4 | Che cosa si aspettava e che cosa fare |
| 5 | La lettura non corretta. Utile per segnalare un problema. |
| 6 | Il passo in corso |
| 7 | **MISURA.** Cambiare il pezzo, poi premere qui per riprovare. |
| 8 | **USA COMUNQUE.** Tiene la lettura così com’è. Non viene offerto al passo CARICO quando vede un aperto o un corto. |
| 9 | **RIPETI.** Torna indietro di un passo. |

Un rifiuto significa quasi sempre che è ancora montato il pezzo precedente, che il pezzo è lento o che è danneggiato. Stringerlo e riprovare prima di scegliere USA COMUNQUE. Se il carico viene rifiutato ogni volta, sospettare del carico.

Controlla anche il primo pezzo. Un corto o un carico al passo APERTO viene rifiutato. Una porta senza nulla montato appare quasi uguale all’aperto, quindi l’analizzatore non può dire se ci si è dimenticati di montarlo. **Guardare prima di premere.**

Qui possono comparire altri due messaggi:

- **CONTROLLA IL CARICO, NON OVUNQUE 50 OHM.** Il carico va bene in quasi tutta la gamma e male vicino alle frequenze indicate. Stringerlo o provarne un altro. Se si sceglie USA COMUNQUE, non fidarsi delle letture vicino a quelle frequenze.
- **STANDARD ERRATO AL PASSO 1.** Al passo APERTO era montato il carico. Premere la manopola per tornare indietro e rifare quel passo.

### Verificare che abbia funzionato

Farlo sempre. Bastano dieci secondi.

1. Lasciare montato il carico. Premere AVANTI. In ANTENNA il numero grande deve essere molto vicino a 1.00, con l’avviso giallo RISPOSTA PIATTA. Con un carico, quell’avviso è corretto.
2. Togliere il carico. Il numero deve passare a >10 e deve comparire l’avviso rosso NESSUN CARICO.

Se il carico non dà una lettura vicina a 1.00, calibrare di nuovo.

### Calibrare per S21

Mettere AGGIUNGI PASSANTE su SÌ prima di scegliere la gamma. Si ha un quarto passo, PASSANTE, CAVO DALLA PORTA 1 ALLA 2: unire le due porte con i cavi e gli adattatori che si useranno nella prova. Se si ha un secondo carico da 50 ohm, metterlo sulla porta 2 durante il passo CARICO. Altrimenti lasciare vuota la porta 2.

**AGGIUNGI ISOL.** serve per letture molto basse, per esempio quanto blocca un filtro. Misura il piccolo segnale che passa dalla porta 1 alla porta 2 dentro l’analizzatore e lo toglie da ogni lettura S21. Attivandolo si attiva anche AGGIUNGI PASSANTE, e dopo CARICO compare un passo in più, ISOLAMENTO: mettere un carico da 50 ohm su ogni porta. Se ce n’è uno solo, lasciarlo sulla porta 1 e lasciare vuota la porta 2. Per uno sguardo veloce a un filtro si può lasciare spento.

![ISOLAMENTO](images/manual/cal-isolation.png)

*Il passo di isolamento, con un carico su ogni porta.*

### Quando rifarla

- È cambiato il cavetto o è stato aggiunto un adattatore.
- L’analizzatore è passato da un’auto calda a un campo freddo.
- Il carico non dà più una lettura vicina a 1.00.
- Serve una frequenza che nessuna gamma salvata copre.

## 6. Controllare un’antenna (ANTENNA)

Serve per rispondere a una domanda: questa antenna va bene su questa banda?

1. Scollegare la radio dalla linea. Collegare la linea alla porta 1.
2. Aprire ANTENNA e scegliere BANDA.
3. Controllare che la barra in alto dica CAL e non NON CAL.
4. Leggere l’etichetta in alto a destra nel grafico, poi il numero grande.

![Controllare un’antenna (ANTENNA)](images/manual/callout-antenna.png)

| Segno | Che cos’è | Che cosa si vuole vedere |
|---|---|---|
| 1 | La calibrazione in uso | CAL e il nome di una gamma |
| 2 | **ROS AL MINIMO.** Il ROS più basso della scansione, con una parola sotto. | BUON ADATTAMENTO fino a 1.5, UTILIZZABILE fino a 2.0, ROS ALTO sopra 2.0 |
| 3 | **MINIMO.** La frequenza del ROS più basso. | Vicino a dove si opera |
| 4 | **Z.** L’impedenza al minimo: resistenza, poi reattanza. | Vicino a 50 e +j0 |
| 5 | **BW 2:1.** Quanto spettro sta sotto 2:1. | Abbastanza per la parte di banda che si usa |
| 6 | **BORDI.** Il ROS all’inizio e alla fine della banda. | Sotto il limite |
| 7 | Il consiglio per la frequenza obiettivo | PRONTA |
| 8 | **Il verdetto,** rispetto al limite di ROS | OK <= 2.0 |
| 9 | Il limite di ROS, come linea rossa tratteggiata | La curva sotto la linea |
| 10 | Il minimo sulla curva | |
| 11 | T, la frequenza obiettivo | Il minimo vicino a questa linea |
| 12 | I bordi della banda. La banda è la parte ombreggiata fra le due linee punteggiate. | |
| 13 | I tasti | |

### Leggere il verdetto

| Etichetta | Significato |
|---|---|
| Verde, OK <= 2.0 | Tutta la banda è al limite o sotto |
| Gialla, 61% <= 2.0 | Metà della banda o più è sotto il limite |
| Rossa, 27% <= 2.0 | Meno di metà della banda è sotto il limite |
| Rossa, NO <= 2.0 | Nessuna parte della banda è sotto il limite |

Anche un minimo ottimo può non bastare. Il numero grande è il punto migliore della scansione. L’etichetta riguarda l’intera banda. Un’antenna che dà 1.06 a 14.000 MHz può superare 2.0 nella parte alta della banda.

Se BW 2:1 comincia con >, la larghezza di banda esce dalla scansione e il valore vero è più grande.

### I grafici

Premere VISTA per passare dall’uno all’altro.

| Vista | Che cosa mostra | Come appare una buona antenna |
|---|---|---|
| SWR | Il ROS secondo la frequenza. La scala cresce da sola quando il ROS è alto. | Una valle dentro la banda, sotto la linea rossa |
| RL | La perdita di ritorno in dB. La linea rossa tratteggiata è ROS 2:1. | Una tacca profonda, ben sotto la linea rossa |
| R+JX | Resistenza e reattanza, da -150 a 150 ohm | Al minimo, resistenza vicina a 50 e reattanza che passa per zero |
| SMITH | La carta di Smith. La parte chiara della curva è la banda e il cerchio tratteggiato è ROS 2:1. | La parte chiara dentro il cerchio tratteggiato |

| | |
|---|---|
| ![RL](images/manual/ant-rl.png) | ![Smith](images/manual/ant-smith.png) |
| *Vista RL. La tacca coincide con il minimo.* | *Vista SMITH. La banda sta dentro il cerchio 2:1.* |

### Avvisi sul grafico

| Avviso | Che cosa si sta guardando | Che cosa fare |
|---|---|---|
| NESSUN CARICO, rosso | La porta 1 è aperta | Controllare connettore, linea e punto di alimentazione. Normale se non c’è nulla di collegato. |
| CORTO, rosso | Il centrale e la calza si toccano | Cercare un filo della calza fuori posto in un connettore, o acqua nella linea. Alcune antenne sono un corto in continua per progetto, ma non devono apparire in corto sulla propria banda. |
| RISPOSTA PIATTA, giallo | Quasi lo stesso ROS basso dappertutto | Normale con un carico fittizio. Con un’antenna, sospettare una linea con molte perdite. |
| NON CAL, giallo | Nessuna calibrazione salvata copre questa scansione | Calibrare la gamma che contiene questa banda |
| CAL ERRATA, rosso | Una lettura che nessuna antenna può dare | Rifare la calibrazione controllando ogni pezzo |

| | |
|---|---|
| ![NESSUN CARICO](images/manual/ant-open.png) | ![RISPOSTA PIATTA](images/manual/ant-load.png) |
| *Nulla di collegato.* | *Un carico da 50 ohm. È l’immagine che si vuole vedere subito dopo la calibrazione.* |

### Regolare l’antenna

L’ultima VISTA, TAGLIO, trasforma il minimo in una lunghezza. Prima impostare:

- **OBIETTIVO MHZ:** dove si vuole il ROS più basso. Deve essere dentro la banda.
- **LUNG. BRACCIO** o **ELEMENTO:** misurare l’elemento vero; per un dipolo, un braccio. L’analizzatore parte solo da una stima. Il consiglio è calcolato con questo numero, quindi una lunghezza sbagliata dà un consiglio sbagliato.
- **ANTENNA:** DIPOLO, VERTICALE (o un filo che si taglia all’estremità) o TELESC.. In questa vista il tasto prende il posto di LIMITE.

![Regolare l’antenna](images/manual/callout-trim.png)

| Segno | Che cos’è |
|---|---|
| 1 | La risposta: TROPPO LUNGA, TROPPO CORTA, PRONTA o VERIFICARE |
| 2 | Dove fare la modifica. In un dipolo è su **ogni** braccio. |
| 3 | Quanto serve per portare il minimo sulla frequenza obiettivo |
| 4 | La modifica più piccola che porta la frequenza obiettivo sotto il limite |
| 5 | La frequenza obiettivo |
| 6 | La finestra verde: dove il ROS è già sotto il limite |
| 7 | Il minimo attuale |
| 8 | Il tipo di antenna |

**Procedere a piccoli passi.** Fare la più piccola delle modifiche proposte, rimettere l’antenna dov’era, misurare di nuovo e ripetere. Si può sempre tagliare ancora. Il consiglio suppone che la frequenza segua esattamente la lunghezza. Bobine di carico, metallo vicino e altezza dal suolo alterano questo rapporto, quindi i tagli successivi possono spostare il minimo più o meno del primo.

Se dice che l’adattamento richiede un intervento al punto di alimentazione, il minimo stesso è sopra il limite. Cambiare la lunghezza sposta il minimo ma non lo rende più profondo.

La lunghezza e la frequenza obiettivo della banda in uso restano in memoria dopo lo spegnimento.

## 7. Prova dei cavi

Due lavori: trovare dove un cavo è difettoso e sapere quanto segnale perde.

### Trovare un guasto

1. Scollegare l’estremità lontana del cavo dall’antenna o dalla radio. Lasciarla aperta.
2. Collegare l’estremità vicina alla porta 1.
3. Aprire CAVO. Premere CAVO finché mostra il tipo di cavo giusto.
4. Premere TRATTO e inserire una distanza un po’ più lunga del cavo.
5. Leggere il grafico da sinistra a destra.

![Trovare un guasto](images/manual/callout-cable.png)

*Un RG-58 di 18.3 metri con una giunzione difettosa a 7.4 metri. L’estremità lontana è aperta.*

| Segno | Che cos’è |
|---|---|
| 1 | **GUASTO PEGGIORE.** La distanza della riflessione più forte. **Con l’estremità lontana aperta, di solito è la fine del cavo e non un guasto.** |
| 2 | Quanto è forte, come perdita di ritorno. Un numero **più piccolo** è una riflessione **più grande**. |
| 3 | Le tre riflessioni più forti, dalla più vicina |
| 4 | **RES.** Due guasti più vicini di così sembrano uno solo. È circa l’1.2 per cento del tratto. |
| 5 | Il connettore sull’analizzatore |
| 6 | La giunzione difettosa |
| 7 | L’estremità lontana, aperta |
| 8 | La linea dei 20 dB. Un picco sopra questa linea merita un controllo. |
| 9 | I tasti |

Su un cavo **buono** si deve vedere un solo picco alto, alla lunghezza del cavo, e niente sopra la linea gialla prima di esso.

![Trovare un guasto](images/manual/cable-dtf.png)

*Un cavo buono. F2 è l’estremità aperta. F1 e F3, attaccati al picco grande a 37 dB, sono un effetto del calcolo e non guasti. Ignorare i segni attaccati a un picco molto più alto.*

| Si vede | Che cosa significa |
|---|---|
| Un picco alla lunghezza giusta | Il cavo è buono |
| Un picco, a una distanza minore della lunghezza del cavo | Il cavo è interrotto o in corto a quella distanza |
| Un picco a metà strada, oltre a quello finale | Una giunta, un connettore, uno schiacciamento o acqua a quella distanza |
| Un picco proprio a zero | Il connettore dal lato dell’analizzatore |
| La fine alla distanza sbagliata, su un cavo sicuramente buono | È scelto il tipo di CAVO sbagliato |
| Nessuna fine | TRATTO è più corto del cavo, o c’è ancora qualcosa collegato all’estremità lontana |

**Tipo di cavo sconosciuto?** Misurare un pezzo dello stesso cavo di lunghezza nota e scegliere il tipo che mette la fine al posto giusto. Il tipo imposta il fattore di velocità, che trasforma il tempo in distanza.

### Misurare la perdita

1. Lasciare l’estremità lontana **aperta** o metterci un **corto**. Nient’altro.
2. Premere VISTA finché dice PERDITA.

![Misurare la perdita](images/manual/cable-loss.png)

Il numero grande è la perdita in un solo senso, vicino a 14.2 MHz. Diventa giallo sopra 1.5 dB e rosso sopra 3 dB. Il grafico mostra la perdita da 1 a 500 MHz. Un cavo buono sale con una curva regolare.

| Si vede | Che cosa significa |
|---|---|
| Una curva regolare che sale con la frequenza | Normale |
| Forti ondulazioni | Un connettore o una giunta riflette, o la calibrazione non copre questa scansione |
| Molta più perdita di quella dichiarata dal produttore | Cavo vecchio, bagnato o di un altro tipo |
| Una perdita enorme con un carico o un’antenna in fondo | Non è una lettura del cavo. L’estremità lontana deve essere aperta o in corto. |

### Calibrare per i lavori sui cavi

Le gamme standard non coprono le scansioni di TEST CAVO. Usare QUESTA SCANSIONE. L’unica eccezione è GUASTI con un tratto molto lungo: da circa 190 metri in su, HF COMPLETA lo copre con qualsiasi cavo dell’elenco.

1. In ANALIZZATORE, impostare INIZIO MHZ a 1 MHz e FINE MHZ a 500 MHz.
2. Aprire CALIBRARE, scegliere QUESTA SCANSIONE ed eseguire aperto, corto e carico.

GAMMA LIBERA fa lo stesso senza passare dall’Analizzatore: sceglierla in CALIBRARE e scrivere 1 MHz, poi 500 MHz.

Questo copre PERDITA, e copre GUASTI con un tratto di 25 metri o più su qualsiasi cavo dell’elenco. Con tratti più corti la scansione sale di più. Impostare FINE MHZ almeno al valore di questa tabella:

| Tratto | RG-58, RG-213 | RG-316 | RG-8X | LMR-240 | LMR-400 | 1/2 Heliax |
|---|---|---|---|---|---|---|
| 10 m (33 ft) | 830 | 870 | 980 | 1050 | 1070 | 1100 |
| 15 m (49 ft) | 555 | 580 | 655 | 705 | 710 | 735 |
| 25 m (82 ft) | 335 | 350 | 395 | 425 | 430 | 445 |
| 50 m (164 ft) | 170 | 180 | 200 | 215 | 215 | 225 |
| 100 m (328 ft) | 85 | 90 | 100 | 110 | 110 | 115 |

*FINE MHZ, in MHz.*

**Fino ad allora qui è normale vedere NON CAL.** L’etichetta in alto segue la scansione del cavo sullo schermo e, con tratti normali, nessuna gamma standard la copre. Quando QUESTA SCANSIONE la copre, l’etichetta dice CAL QUESTA SCANSIONE. Se torna NON CAL dopo aver cambiato TRATTO, CAVO o VISTA, la nuova scansione sale più in alto della calibrazione. Indica CAL GAMMA LIBERA se la gamma è stata scritta, o se nel frattempo l’inizio o la fine dell’Analizzatore sono cambiati.

La distanza di un guasto è utile anche senza calibrazione. La perdita no.

## 8. Scansione delle bande

Uno sguardo a tutte le bande di un gruppo. Utile per un’antenna multibanda, o per un’antenna di cui non si sa nulla.

![Scansione delle bande](images/manual/callout-scan.png)

| Segno | Che cos’è |
|---|---|
| 1 | La banda. Premere una riga per aprirla in ANTENNA. |
| 2 | Una barra per il ROS migliore. Più è lunga, meglio è. |
| 3 | Il ROS migliore. Verde fino a 1.5, giallo fino a 2.0, rosso oltre. |
| 4 | Dove l’ha trovato |
| 5 | Quanta parte della banda è sotto il limite |
| 6 | La lineetta verticale su ogni barra è il limite |
| 7 | I tasti: GRUPPO (HF, VHF/UHF, SERVIZI, LORA), RIPETI e LIMITE |

Le righe si riempiono dall’alto e alla fine si sente un bip. RIPETI dice SCANSIONE mentre lavora. Fa una sola scansione e si ferma, quindi premere RIPETI dopo ogni modifica.

**Leggere entrambi i numeri.** La scansione guarda un po’ oltre i bordi di ogni banda. Nell’immagine, 60M ha il ROS migliore a 5.471 MHz, che è sopra la banda. Lo 0% accanto dice che la banda in sé non va bene.

**L’etichetta in alto.** Durante la scansione mostra la calibrazione della banda che si sta misurando. Alla fine mostra una calibrazione solo se una gamma salvata copre l’intero gruppo, come CAL HF COMPLETA. I gruppi VHF/UHF e SERVIZI sono troppo larghi per una sola gamma standard, quindi finiscono con NON CAL anche se tutte le bande erano calibrate. Per una banda, premere la sua riga e leggere l’etichetta in ANTENNA.

## 9. Analizzatore

La schermata per uso generale: qualsiasi inizio, qualsiasi fine, tre marker.

![Analizzatore](images/manual/callout-analyzer.png)

| Segno | Che cos’è |
|---|---|
| 1 | Che cosa si misura, il formato, la gamma e il numero di punti |
| 2 | In SWR, la linea tratteggiata è 2:1 |
| 3 | Un marker sulla curva |
| 4 | Le letture dei marker. La frequenza è a destra. Quello in uso è più chiaro. |
| 5 | **MISURA.** S11 o S21 |
| 6 | **FORMATO.** LOG MAG, SWR, SMITH, FASE o R+JX |
| 7 | **INIZIO MHZ** e **FINE MHZ.** Dopo l’inizio, il tastierino passa subito alla fine. |
| 8 | **MARKER** sceglie M1, M2 o M3. **SPOSTA** lo sposta. |

### S11: ciò che torna indietro

| Formato | Scala | Come appare un buon risultato |
|---|---|---|
| LOG MAG | da 0 a -40 dB | Una tacca profonda. 0 dB significa che è tornato tutto. |
| SWR | da 1 a 10 | Una valle sotto la linea tratteggiata |
| SMITH | La carta, con impedenza, ROS, perdita di ritorno, riflessione e L o C in serie del marker | Il marker vicino al centro |
| FASE | da -180 a 180 gradi | Gira passando per il minimo. Un salto da -180 a 180 è la scala che ricomincia, non un guasto. |
| R+JX | Resistenza e reattanza, da -150 a 300 ohm. La linea punteggiata è lo zero. | Al minimo, resistenza vicina a 50 e reattanza che passa per zero |

![S11: ciò che torna indietro](images/manual/na-smith.png)

*SMITH. Il pannello a destra riguarda il marker in uso. L SERIE o C SERIE è ciò che si dovrebbe compensare per portare la reattanza a zero.*

### S21: ciò che passa attraverso

1. Premere MISURA. Si vede COLLEGA IL DISPOSITIVO DALLA PORTA 1 ALLA 2.
2. **La gamma salta a 100-200 MHz.** Impostare di nuovo INIZIO MHZ e FINE MHZ per il proprio dispositivo.
3. Collegare il dispositivo fra le due porte.

![S21: ciò che passa attraverso](images/manual/na-s21.png)

*Un filtro passa banda per i 2 metri. M1 trova da solo il punto più alto: 1.2 dB di perdita a 146 MHz. Il rumore vicino a -70 dB sui due lati è il minimo a cui arriva questo esempio.*

La parte alta del grafico, 0 dB, significa che non si perde nulla. Prima di fidarsi di un numero, unire direttamente i due cavi: la curva deve stare a 0 dB. Se non ci sta, calibrare con AGGIUNGI PASSANTE su SÌ.

Non collegare l’uscita di un amplificatore alla porta 2 senza attenuazione sufficiente in mezzo. Tornando a S11, la gamma diventa da 1 a 60 MHz.

### Marker

- M1 parte in AUTO e segue il ROS migliore, o il punto più alto in S21. M2 e M3 partono a un quarto e a tre quarti della scansione.
- Per spostarne uno: premere MARKER per sceglierlo, premere SPOSTA e girare. Il valore appare in una striscia sotto il grafico, così la curva resta visibile. La curva sta ferma mentre si gira. Premere per confermare e la scansione riparte.
- Una volta spostato, il marker resta su quella frequenza. Per riportare tutti e tre in AUTO, premere MISURA due volte. Questo ripristina anche la gamma.

![Marker](images/manual/na-marker.png)

### Sopra 810 MHz

Un’etichetta gialla indica la 5ª armonica. L’analizzatore lavora con un segnale molto più debole, quindi la curva è più irregolare. Fidarsi della forma e andare cauti con le piccole differenze.

INIZIO MHZ, FINE MHZ e i marker tornano ai valori iniziali allo spegnimento.

### Test filtro

Risponde a una domanda: che cosa lascia passare questo filtro e che cosa blocca? Aprirlo con il riquadro TEST FILTRO nella Home.

1. Calibrare una gamma che contenga il filtro, con AGGIUNGI PASSANTE su SÌ (sezione 5).
2. Collegare il filtro tra la porta 1 e la porta 2.
3. Impostare INIZIO MHZ e FINE MHZ abbastanza larghi da mostrare ciò che passa e ciò che è bloccato. All’inizio sono 1 e 60 MHz.
4. Leggere il nome del filtro, poi i numeri sotto.
5. Premere ZOOM per adattare il grafico al filtro. Premere di nuovo per tornare.

![Test filtro](images/manual/filter-check.png)

*Un filtro passa banda per i 2 metri. La curva chiara è S21, ciò che passa. Quella sottile è S11, ciò che torna.*

| Lettura | Che cosa indica |
|---|---|
| dB PERDITA MINIMA | La perdita dove passa meglio. Verde fino a 1 dB, giallo fino a 3 dB, rosso oltre. |
| INFERIORE MHz, SUPERIORE MHz, TAGLIO MHz | Dove perde 3 dB più che nel punto migliore |
| LARGHEZZA MHz, CENTRO MHz | La distanza fra i due bordi e il punto di mezzo |
| -20 dB A, LARGH. 20 dB | Dove blocca il 99 per cento della potenza |
| A 2X TAGLIO, A METÀ TAGLIO | Di quanto è sceso al doppio del taglio (passa basso) o alla metà (passa alto) |
| FONDO A, PROFONDITÀ | Per un notch: dove blocca di più e di quanto |
| ROS AL MARKER | L’adattamento visto dalla radio. Con MARKER si legge qualsiasi frequenza. |

L’analizzatore capisce da solo se il filtro è PASSA BASSO, PASSA ALTO, PASSA BANDA o NOTCH. Se sbaglia, di solito perché la scansione mostra solo una parte del filtro, scegliere a mano TIPO DI FILTRO.

SALVA scrive un file `.s2p` con S11 e S21. L’analizzatore misura in una sola direzione, quindi S12 e S22 nel file sono zeri.

## 10. Salvare i risultati e copiarli

ANTENNA, TEST CAVO e TEST FILTRO hanno il tasto SALVA. L’Analizzatore no.

1. Premere SALVA. Si vede SALVATO e un nome, per esempio SALVATO ANT-20M-004. Anche i risultati dei cavi cominciano con ANT, seguito dal tipo di cavo. I caratteri non ammessi in un nome di file diventano un trattino, quindi 1/2 HELIAX si salva come ANT-1-2-HELI-005.
2. Aprire REGISTRO dalla schermata iniziale per vedere i nomi dei file salvati. L’elenco mostra i primi nove. È solo un elenco. Premere una riga non fa nulla.

![Salvare i risultati e copiarli](images/manual/saved.png)

Per copiare i file su un computer, seguire gli stessi passi di un aggiornamento: spegnere, collegare l’USB-C, tenere premuta la manopola e accendere. I file `.s1p` sono sul disco. Sono normali file Touchstone, che la maggior parte dei programmi per analizzatori e antenne sa aprire, e contengono l’intera scansione: 101 o 201 punti di S11.

**Annotare che cosa si è misurato.** L’analizzatore non mette data, ora o note nel file.

**Copiarli spesso.** Ogni nuovo file prende il numero successivo al più alto presente sul disco, e un salvataggio non sostituisce mai un file esistente. Si possono cancellare i file che si vuole, in qualsiasi ordine.

## 11. Impostazioni

![Impostazioni](images/manual/settings.png)

Premere una riga per cambiarla. Ogni modifica viene salvata subito.

| Riga | Opzioni | Note |
|---|---|---|
| LINGUA | English, Español, Deutsch, Français, 中文, 日本語, Italiano, Português | Tutte tranne l’inglese richiedono `STATIO.LNG` sul disco |
| COLORI | Field, Desert, Woodland, Navy, Urban, Daylight, Nebula, Signal | Cambia solo l’aspetto |
| LUCE | NORMALE, NOTTE, SOLE | NOTTE è rosso tenue e conserva la visione notturna. SOLE è nero su bianco, per la luce forte. |
| UNITÀ | METRI, CM, MM, PIEDI | Lunghezze e distanze. Con MM, TEST CAVO mostra i centimetri, perché non distingue di meglio. |
| CAVO PREDEFINITO | Sette tipi | È la stessa scelta di CAVO in TEST CAVO |
| VERSO MANOPOLA | NORMALE, INVERTITO | Se l’evidenziazione si muove al contrario |
| BIP TASTI | SÌ, NO | |
| PUNTI | 101, 201 | 201 dà più dettaglio e ogni scansione dura il doppio. La SCANSIONE BANDE usa sempre 101. Via USB si arriva a 1001 (sezione 15). |
| LIMITE ROS | da 1.1 a 5.0 | Il confine fra promosso e bocciato. È lo stesso limite in tutte le schermate. |

PREDEFINITI ripristina colori, luce, unità, cavo, manopola, bip, punti e limite. Non tocca la lingua né le calibrazioni.

| | |
|---|---|
| ![NOTTE](images/manual/night.png) | ![SOLE](images/manual/sun.png) |
| *NOTTE* | *SOLE* |

### Calibrazione del tocco

Da fare se il tocco cade accanto al tasto voluto. Aprire le Impostazioni, premere TOCCO, CALIBRARE e toccare il centro di ognuna delle quattro croci con un pennino, o con la punta del dito se non lo si ha. Il pennino è più preciso. Poi toccare una quinta croce per verificare. Se un tocco è fuori posto, lo schermo richiede solo quella croce. Nulla cambia finché quest’ultimo tocco non cade nel punto giusto. Premere la manopola per uscire senza salvare. Se il tocco è molto spostato, si può arrivare a TOCCO, CALIBRARE anche con la manopola.

![Calibrazione del tocco](images/manual/touch-calibration.png)

### Il pannello a destra

| Voce | Che cos’è |
|---|---|
| **HARDWARE** | L’analizzatore per cui è fatto questo firmware: DeepVNA 101, HW 3.2. Non è letto dall’apparecchio, quindi non dimostra quale scheda contiene. |
| **ID STRUMENTO** | 24 lettere e cifre che appartengono al processore interno. Non ce ne sono due uguali. |

ID STRUMENTO serve a distinguere un analizzatore da un altro quando si chiede aiuto. **Non** è il numero di serie della scatola o dell’etichetta. Quello nell’immagine è inventato.

### Le due righe in basso

**FIRMWARE** è la versione in uso.

**VERIFICA HARDWARE**, nell’ultima riga, è un autotest che si aggiorna circa una volta al secondo. Si deve vedere:

| Voce | Corretto |
|---|---|
| CODEC | Un numero intorno a 1000/S o più, e non NO DATA |
| REF, SIG | Entrambi ben sopra lo zero |
| SI5351, AIC | OK |
| ADC | Due numeri diversi da zero |
| LCD | NT35510 o RM68120. Vanno bene entrambi. È il pannello con cui è stato costruito l’apparecchio. |

Se qualcosa non va, annotare l’intera riga e includerla quando si segnala il problema.

## 12. Tutti i messaggi e che cosa fare

| Messaggio | Significato | Che cosa fare |
|---|---|---|
| SCANSIONE | Aspetta la prima scansione | Attendere. Se non scompare, cercare l’etichetta PAUSA. |
| SCANSIONE IN PAUSA / SCANSIONE IN CORSO | È stata fatta una doppia pressione | Un’altra doppia pressione lo cambia di nuovo |
| NON CAL | Nessuna calibrazione salvata copre questa scansione | Calibrare una gamma che la contenga |
| NON COPRE L'ULTIMA SCANSIONE / NON È L'ULTIMA SCANSIONE | La gamma scelta per calibrare non contiene l’ultima misura | Sceglierne una che la contenga, o proseguire se si misurerà altro (sezione 5) |
| NESSUN CARICO | La porta 1 vede un aperto | Controllare i collegamenti |
| CORTO | La porta 1 vede un corto | Cercare un filo fuori posto nei connettori |
| RISPOSTA PIATTA | ROS basso dappertutto | Normale con un carico fittizio |
| VERIFICARE, Nessun minimo utile | Aperto, corto, piatta, un ROS minimo oltre 10 o una lettura impossibile: non c’è nulla da consigliare | Controllare cavo, punto di alimentazione e banda |
| TAGLIA, ALLUNGA, RIENTRA o ESTENDI e una lunghezza | La modifica che porta il minimo sulla frequenza obiettivo | Vedere "Regolare l’antenna" nella sezione 6 |
| SENZA PASSANTE | TEST FILTRO: questa gamma è stata calibrata senza passante, quindi la perdita non è esatta | Calibrare la gamma con AGGIUNGI PASSANTE su SÌ (sezione 5) |
| NESSUN SEGNALE | TEST FILTRO: dalla porta 1 non arriva nulla alla porta 2 | Collegare il filtro, o allargare la scansione fino alla parte che lascia passare |
| NESSUN TAGLIO | TEST FILTRO: tutta la scansione passa più o meno allo stesso modo | Allargare INIZIO MHZ e FINE MHZ. Normale con solo un cavo fra le porte. |
| CAL ERRATA, Lettura impossibile | Una lettura che nessuna antenna può dare | Rifare la calibrazione (sezione 5) |
| STANDARD ERRATO, ATTESO ... | Il pezzo sulla porta non sembra quello giusto | Cambiarlo o stringerlo, poi premere MISURA |
| CONTROLLA IL CARICO, NON OVUNQUE 50 OHM | Il carico non va bene in una parte della gamma | Stringerlo o provarne un altro (sezione 5) |
| CALIBRAZIONE ANNULLATA | Si è usciti prima della fine | Non è stato salvato nulla. Ricominciare. |
| CALIBRAZIONE SALVATA | Fatto | Verificarla con il carico (sezione 5) |
| VECCHIA, RIPETI | QUESTA SCANSIONE è stata salvata per una gamma che non copre più quella di ANALIZZATORE | Normale dopo aver cambiato INIZIO MHZ o FINE MHZ, o dopo uno spegnimento. La vecchia vale ancora per le scansioni che ci stanno dentro. |
| GAMMA e due numeri | Il valore inserito è fuori dai limiti | Inserirne uno compreso fra i due |
| COLLEGA IL DISPOSITIVO DALLA PORTA 1 ALLA 2 | È stato scelto S21 | Collegarlo e impostare INIZIO MHZ e FINE MHZ |
| SOLO PORTA 1 | Si è tornati a S11 | Nulla |
| OLTRE 810 MHZ: 5ª ARMONICA, MENO SEGNALE | Un promemoria | Aspettarsi una curva più irregolare |
| SALVATO e un nome | Il file è nell’analizzatore | Nulla |
| SALVATAGGIO NON RIUSCITO | Il file non è stato scritto | Vedere la sezione 13 |
| COPIA STATIO.LNG SUL DISCO DELLO STRUMENTO | Manca il file delle lingue | Copiarlo come nella sezione 2 |
| PREDEFINITI RIPRISTINATI | È stato premuto PREDEFINITI | Nulla |

## 13. Soluzione dei problemi

| Problema | Provare in quest’ordine |
|---|---|
| La lettura non cambia | Cercare l’etichetta PAUSA. Doppia pressione. Se è aperto un tastierino o un elenco, chiuderlo. |
| Toccare una gamma in CALIBRARE non la avvia | Toccarla di nuovo. Il primo tocco la evidenzia soltanto. |
| Il ROS sembra sbagliato | Cercare NON CAL. Poi montare il carico: deve leggere vicino a 1.00. Se no, calibrare di nuovo. |
| Il ROS cambia toccando o muovendo il cavo | Stringere i connettori. Se cambia ancora, l’esterno del coassiale fa parte dell’antenna. Aggiungere un choke al punto di alimentazione e misurare di nuovo. |
| Il minimo è molto lontano dalla banda | Provare SCANSIONE BANDE, o una scansione larga in ANALIZZATORE, per trovare dov’è davvero l’antenna |
| Il ROS è buono ma l’antenna non riceve nulla | La perdita di una linea lunga o bagnata fa sembrare migliore qualsiasi ROS. Misurare la perdita in TEST CAVO, o misurare al punto di alimentazione. |
| La lettura salta | Un trasmettitore forte nelle vicinanze può entrare nella porta 1. Spostarsi o aspettare che smetta. |
| La calibrazione rifiuta un pezzo | Stringere il pezzo. Controllare di aver tolto il precedente. Usare RIPETI per rimisurare l’aperto. |
| SALVATAGGIO NON RIUSCITO | Il disco può essere pieno. Copiare i file, cancellarli e salvare di nuovo. |
| La lingua non cambia | Copiare di nuovo `STATIO.LNG`, espellere il disco e riavviare |
| Il tocco cade nel punto sbagliato | Impostazioni, TOCCO, CALIBRARE (sezione 11). Nel frattempo usare la manopola. Fa tutto. |
| La manopola va al contrario | IMPOSTAZIONI, VERSO MANOPOLA |
| La batteria mostra due trattini | Manca la lettura. L’analizzatore funziona lo stesso. Riavviarlo. |
| L’analizzatore non si avvia dopo un aggiornamento | Copiare di nuovo il file come nella sezione 2, o tornare al firmware di fabbrica |

Non funziona ancora? Aprire un [issue](https://github.com/STATIO-OS/STATIO-VNA/issues). Indicare la versione, la riga VERIFICA HARDWARE, che cosa era collegato, che cosa si è fatto e che cosa si è visto. Una foto dello schermo è l’aiuto migliore.

## 14. Limiti noti della 1.5.0

| Limite | Che cosa fare |
|---|---|
| Le gamme standard non coprono TEST CAVO, tranne con tratti molto lunghi | Calibrare QUESTA SCANSIONE (sezione 7) |
| L’etichetta alla fine di una scansione VHF/UHF o SERVIZI dice NON CAL | Aprire la banda in ANTENNA e leggere lì l’etichetta |
| SOLO QUESTA BANDA conserva una sola banda alla volta | Usare HF COMPLETA o un’altra gamma completa per coprirne diverse |
| REGISTRO mostra nove nomi e nessun dettaglio | Leggere i file su un computer |
| GAMMA LIBERA e QUESTA SCANSIONE usano lo stesso posto in memoria | Resta l’ultima fatta |
| 101 o 201 punti sullo schermo | Restringere la scansione per vedere i dettagli, o leggere fino a 1001 punti via USB (sezione 15) |
| Sopra 810 MHz c’è meno segnale, e le letture sono ancora in fase di confronto con il firmware di fabbrica | Considerarle indicative |
| Calibrazioni e file salvati non hanno data | Prendere nota |

## 15. Riferimenti

### Il ROS in parole semplici

| ROS | Perdita di ritorno | Potenza riflessa | In pratica |
|---|---|---|---|
| 1.0 | Oltre 40 dB | 0% | Adattamento perfetto. Lo dà solo un carico. |
| 1.2 | 20.8 dB | 0.8% | Ottimo |
| 1.5 | 14.0 dB | 4% | Buono. Non c’è motivo di continuare a regolare. |
| 2.0 | 9.5 dB | 11% | Utilizzabile. Alcune radio cominciano qui a ridurre la potenza. |
| 3.0 | 6.0 dB | 25% | Usare un accordatore o sistemare l’antenna |
| 5.0 | 3.5 dB | 44% | Sistemare l’antenna |
| 10 | 1.7 dB | 67% | C’è qualcosa che non va |

**Perdita di ritorno: un numero più grande è un adattamento migliore.** Dice di quanto la riflessione sta sotto il segnale inviato. Con 20 dB torna indietro pochissimo. Con 2 dB ne torna la maggior parte.

### Bande

| Gruppo | Bande |
|---|---|
| HF | 160M 1.8 - 2.0, 80M 3.5 - 4.0, 60M 5.3305 - 5.4065, 40M 7.0 - 7.3, 30M 10.1 - 10.15, 20M 14.0 - 14.35, 17M 18.068 - 18.168, 15M 21.0 - 21.45, 12M 24.89 - 24.99, 10M 28.0 - 29.7, 6M 50 - 54 |
| VHF/UHF | 2M 144 - 148, 1.25M 222 - 225, 70CM 420 - 450, 33CM 902 - 928, 23CM 1240 - 1300 |
| SERVIZI | CB 26.965 - 27.405, AIR 118 - 137, MURS 151.82 - 154.6, MARINE 156 - 162.025, GMRS 462.55 - 467.725 |
| LORA | 433.05 - 434.79, 863 - 870, 902 - 928 |

*In MHz. Sono gamme di misura, non un permesso di trasmettere. Consultare le norme del proprio paese.*

### Tipi di cavo

> **Solo come riferimento.** Sono valori tipici. Il valore vero è quello dato dal produttore del cavo per il codice esatto stampato sulla guaina. Cavi venduti con lo stesso nome possono essere diversi, soprattutto l’RG-8X.

| Tipo | Fattore di velocità |
|---|---|
| RG-58, RG-213 | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

L’analizzatore usa questi stessi valori per l’impostazione CAVO. Se il valore del produttore è diverso, la distanza corretta è la lettura x il valore del produttore / il valore di questa tabella.

### Limiti

| | |
|---|---|
| Frequenza | da 50 kHz a 1350 MHz |
| Punti | 101 o 201 sullo schermo, fino a **1001** con il comando USB `scan` |
| Tratto in TEST CAVO | da 5 a 200 m |
| Lunghezza dell’elemento | da 1 cm a 200 m |
| Calibrazioni salvate | Sei: quattro gamme, questa banda, e questa scansione o una gamma libera |

### Console USB

Con l’analizzatore acceso normalmente e l’USB collegato, risponde come porta seriale. I comandi più utili:

| Comando | Risposta |
|---|---|
| `version` | La versione del firmware |
| `info` | L’apparecchio e la sua gamma |
| `vbat` | La batteria in millivolt |
| `scan {start Hz} {stop Hz} [points] [outmask]` | Una scansione. Sommare i numeri di outmask: 1 frequenza, 2 S11, 4 S21. Per tutti e tre, usare 7. Senza outmask esegue la scansione ma non invia letture. |

Per esempio, `scan 14000000 14350000 101 3` invia 101 righe di frequenza e S11 per i 20 metri.

Per il massimo dettaglio chiederne 1001: `scan 14000000 14350000 1001 3`. Va bene ogni numero da 1 a 1001, qualunque sia il valore di PUNTI. L’analizzatore scandisce 101 punti alla volta, quindi 1001 punti richiedono circa dieci volte il tempo di 101.

### Parole

| Parola | Significato |
|---|---|
| S11 | La parte del segnale che torna fuori dalla porta 1 |
| S21 | La parte che passa dalla porta 1 alla porta 2 |
| ROS (SWR) | Quanto è buono l’adattamento. 1 è perfetto. |
| Perdita di ritorno (RL) | La stessa cosa in dB. Più è grande, meglio è. |
| R, X | Resistenza e reattanza. Insieme formano l’impedenza. +j è induttiva, -j è capacitiva. |
| Minimo | La frequenza con il ROS più basso |
| Standard (campione) | Un aperto, corto o carico usato per calibrare |
| Passante | Un collegamento diretto dalla porta 1 alla porta 2 |
| Fattore di velocità | Quanto va veloce un segnale nel cavo, rispetto alla luce |
| Armonica | Un multiplo del segnale generato dall’analizzatore. Lo usa per arrivare a frequenze più alte. |

<div class="card">

## 16. Scheda rapida

**Manopola:** girare per muoversi · premere per scegliere · tenere 1 s, indietro · tenere 2.5 s, schermata iniziale · doppia pressione, blocca

**Sempre**

1. Radio scollegata dalla linea. Scaricare la statica.
2. Calibrare alla fine del cavo: aperto, corto, carico.
3. Verificare: il carico legge vicino a 1.00.
4. Collegare e misurare. Cercare CAL in alto, e nessuna etichetta PAUSA.

| Lavoro | Aprire | Se va bene |
|---|---|---|
| Questa antenna è buona? | ANTENNA, scegliere BANDA | Etichetta verde, minimo vicino alla frequenza obiettivo |
| Su quali bande è buona? | SCANSIONE BANDE | Barre lunghe, percentuale alta |
| Dov’è il guasto nel cavo? | CAVO, vista GUASTI, estremità lontana aperta | Un picco, alla lunghezza del cavo |
| Quanto perde? | CAVO, vista PERDITA, estremità lontana aperta | Una curva regolare vicina al valore del produttore |
| Il filtro funziona? | TEST FILTRO | Vicino a 0 dB dove deve lasciar passare |

| Se si vede | Pensare a |
|---|---|
| NON CAL | Calibrare |
| NESSUN CARICO | Scollegata, o interrotta |
| CORTO | Un filo fuori posto o acqua |
| RISPOSTA PIATTA | Carico fittizio, o una linea con molte perdite |
| PAUSA | Bloccato. Doppia pressione. |

</div>

---

STATIO VNA è software libero con licenza GPL-3.0, basato su NanoVNA-F di BH5HNU, con un ringraziamento a Leon Huang di DeepElec. Anthony "K4DIA" Pelfanio.
