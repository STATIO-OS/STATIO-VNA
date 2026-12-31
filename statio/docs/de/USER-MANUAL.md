# STATIO VNA Benutzerhandbuch

Für STATIO VNA 1.5.0 auf dem DeepVNA 101 (Hardware 3.2).

> **Wie viele Punkte?** Der Bildschirm zeigt 101 Punkte je Sweep, oder 201, wenn Sie das in den Einstellungen wählen. Über USB kann ein Computer mit dem Befehl `scan` **bis zu 1001 Punkte** je Sweep abrufen. Siehe Abschnitt 15.

Dieses Handbuch sagt Ihnen, was zu tun ist, was Sie dabei sehen sollten und was es bedeutet, wenn Sie etwas anderes sehen. Arbeiten Sie die Abschnitte 1 bis 5 einmal durch. Danach gehen Sie direkt zu der Aufgabe, die Sie brauchen.

Wenn Analysatoren für Sie neu sind oder Sie die Werksfirmware nutzen, lesen Sie auch den [DeepVNA 101 Praxisleitfaden](FIELD-GUIDE.md). Er behandelt dieselben Aufgaben mit beiden Firmwares.

Die Bildschirme in diesem Handbuch zeichnet der Oberflächencode der Firmware selbst, im Simulator am PC und mit Beispielantennen und Beispielkabeln. Der Aufbau entspricht Ihrem Gerät. Ihre Zahlen werden anders sein. Die blauen Nummern wurden für dieses Handbuch ergänzt. Dezimalzahlen stehen mit Punkt, wie auf dem Bildschirm.

*Übersetzung des englischen Handbuchs. Bei Abweichungen gilt die englische Fassung. Wenn Sie einen Fehler finden, melden Sie ihn bitte unter [Issues](https://github.com/STATIO-OS/STATIO-VNA/issues).*

## Inhalt

1. [Das Gerät kennenlernen](#1-das-gerät-kennenlernen)
2. [Installieren, prüfen und zurückgehen](#2-installieren-prüfen-und-zurückgehen)
3. [Erstes Einschalten](#3-erstes-einschalten)
4. [Die Bedienung](#4-die-bedienung)
5. [Kalibrieren](#5-kalibrieren)
6. [Antennentest](#6-antennentest)
7. [Kabeltest](#7-kabeltest)
8. [Bandscan](#8-bandscan)
9. [Analyse](#9-analyse), [Filtertest](#filtertest)
10. [Ergebnisse speichern und kopieren](#10-ergebnisse-speichern-und-kopieren)
11. [Einstellungen](#11-einstellungen)
12. [Alle Meldungen und was zu tun ist](#12-alle-meldungen-und-was-zu-tun-ist)
13. [Fehlersuche](#13-fehlersuche)
14. [Bekannte Grenzen in 1.5.0](#14-bekannte-grenzen-in-150)
15. [Nachschlagen](#15-nachschlagen)
16. [Kurzkarte](#16-kurzkarte)

---

## 1. Das Gerät kennenlernen

![Das Gerät kennenlernen](../images/photo-home.jpg)

*So halten Sie es: Ports links, Drehknopf rechts.*

| Teil | Wofür es da ist |
|---|---|
| PORT 1 | Sendet das Testsignal und hört, was zurückkommt. Alle Antennen- und Kabelaufgaben nutzen nur diesen Port. |
| PORT 2 | Empfängt, was hindurchkommt. Wird nur für S21 gebraucht, im FILTERTEST und in der ANALYSE: Filter, Dämpfungsglieder und Verstärker mit genügend Dämpfung. |
| Drehknopf | Drehen, drücken, halten. Er kann alles, was der Touchscreen kann. |
| Touchscreen | Tippen Sie auf eine Kachel, eine Zeile oder eine Taste. Die Tasten des Ziffernfelds reagieren, sobald Sie sie berühren. Alles andere reagiert, wenn Sie den Finger heben. |
| Schalter | Ein und aus. |
| USB-C | Laden, das Laufwerk des Geräts (Abschnitt 2) und die USB-Konsole (Abschnitt 15). |

### Die Ports schützen

- **Niemals in den Analysator senden.** Trennen Sie zuerst das Funkgerät von der Leitung.
- **Abstand zu anderen Sendern halten.** Eine Antenne neben einer sendenden Antenne kann genug Leistung in Port 1 bringen, um ihn zu beschädigen.
- **Statische Ladung ableiten.** Verbinden Sie kurz den Innenleiter der Leitung mit dem Schirm, bevor Sie sie anschließen, vor allem bei einem langen Draht oder bei trockenem, windigem Wetter.
- **Nie eine Außenantenne anschließen, wenn ein Gewitter in der Nähe ist.**
- **Die Mutter drehen, nicht das Teil.** SMA-Stecker verschleißen, wenn sich der Mittelstift dreht. Handfest genügt.

## 2. Installieren, prüfen und zurückgehen

### Bevor Sie anfangen

Laden Sie die Werksfirmware für Hardware 3.2 von deepelec.com herunter und bewahren Sie sie auf. Sie ist Ihr Weg zurück. Laden Sie den Akku.

STATIO VNA hält seine Einstellungen und Kalibrierungen in einem eigenen Teil des Speichers. Die des Werks werden nicht überschrieben.

### Installieren oder aktualisieren

| Schritt | Das tun Sie | Das sollten Sie sehen |
|---|---|---|
| 1 | Laden Sie `update.bin` und `STATIO.LNG` von [Releases](https://github.com/STATIO-OS/STATIO-VNA/releases). | Zwei Dateien. `STATIO.LNG` brauchen Sie, damit das Gerät Deutsch anzeigt. |
| 2 | Schalten Sie das Gerät aus. Verbinden Sie USB-C mit dem Computer. | Nichts auf dem Bildschirm des Geräts. |
| 3 | Halten Sie den Drehknopf gedrückt und schalten Sie ein. | Ein neues Laufwerk am Computer. Das Gerät zeigt den Bildschirm des Laders, nicht den normalen Start. |
| 4 | Kopieren Sie `update.bin` und `STATIO.LNG` in die oberste Ebene dieses Laufwerks. Kopieren Sie bei jedem Update beide. | Der Kopiervorgang wird fertig. |
| 5 | Werfen Sie das Laufwerk am Computer aus. | Das Laufwerk verschwindet. |
| 6 | Aus- und wieder einschalten. | Kurz ein dunkler Bildschirm, etwa 2.5 Sekunden das STATIO-Zeichen, dann der Startbildschirm. |
| 7 | Drehen Sie auf SETTINGS und drücken Sie. Drücken Sie in der Zeile LANGUAGE, bis dort DEUTSCH steht. | Die unterste Zeile lautet FIRMWARE, STATIO VNA 1.5.0. |

**Wenn kein Laufwerk erscheint:** Der Knopf war beim Einschalten noch nicht gedrückt, oder das Kabel kann nur laden. Versuchen Sie es mit einem anderen Kabel noch einmal.

**Wenn die Versionszeile die alte Nummer zeigt:** Der Kopiervorgang war beim Ausschalten noch nicht fertig. Wiederholen Sie ihn und warten Sie das Auswerfen ab.

**Wenn der Bildschirm länger als ein paar Sekunden dunkel bleibt oder Rauschen zeigt:** Gehen Sie zurück zur Werksfirmware. Der Lader ist ein eigenes Programm und wird von einem Update nicht berührt.

### Zurück zur Werksfirmware

Führen Sie dieselben Schritte mit den Dateien aus dem Werkspaket aus, so wie es dessen Anleitung beschreibt. Ihre Werkseinstellungen und Kalibrierungen sollten noch da sein. Falls nicht, kalibrieren Sie neu.

## 3. Erstes Einschalten

Das sehen Sie, der Reihe nach.

| Wann | Sie sehen | Was es bedeutet |
|---|---|---|
| Erster Moment | Einen dunklen Bildschirm | Normal. Der Bildschirm leuchtet auf, sobald das Startbild fertig ist. |
| Etwa 2.5 s | Das STATIO-Zeichen und "DEEPVNA 101 · HW 3.2", alles auf einmal | Das Gerät startet. Drücken Sie den Knopf, um es zu überspringen. |
| Dann | Den Startbildschirm, die Kachel ANTENNE ist hervorgehoben | Bereit. |
| Oben rechts | Einen gelben Punkt und KAL 0 VON 4 BEREICHEN | Normal nach einer Neuinstallation. Noch ist nichts kalibriert. |
| Ganz rechts | Einen Akku und eine Prozentzahl | Gelb unter 20 Prozent. Rot mit dem Wort LADEN unter 10 Prozent. Zwei Striche bedeuten, dass kein Messwert vorliegt. |

![Erstes Einschalten](images/manual/home-fresh.png)

*Startbildschirm nach einer Neuinstallation. Auf der Kachel KALIBRIEREN steht "Keine Bereiche gespeichert".*

Tun Sie diese drei Dinge vor allem anderen:

1. Drehen Sie den Knopf um eine Raste. Die hervorgehobene Kachel sollte um einen Platz nach rechts wandern. Wandert sie nach links, öffnen Sie EINSTELLUNGEN und ändern Sie KNOPFRICHTUNG.
2. Öffnen Sie EINSTELLUNGEN. Wählen Sie Einheiten und Farben.
3. Kalibrieren Sie HF GESAMT oder den Bereich, den Sie am meisten nutzen (Abschnitt 5).

## 4. Die Bedienung

![Die Bedienung](images/manual/callout-home.png)

| Nr. | Was es ist |
|---|---|
| 1 | **Kalibrierung.** Auf dem Startbildschirm und unter KALIBRIEREN zählt sie die gespeicherten Bereiche, von insgesamt vier. Auf einem Messbildschirm nennt sie die benutzte Kalibrierung oder zeigt OHNE KAL. |
| 2 | **Die hervorgehobene Kachel.** Sie öffnet sich, wenn Sie drücken. |
| 3 | Eine nicht gewählte Kachel. Tippen Sie darauf, um sie direkt zu öffnen. |
| 4 | **WEITER.** Öffnet den ANTENNENTEST auf dem zuletzt benutzten Band. |
| 5 | **ANZEIGE.** Jeder Druck schaltet zur nächsten Farbpalette. Aus NACHT oder SONNE führt der erste Druck zurück zum normalen Licht. |
| 6 | **PROTOKOLL.** Die Namen der gespeicherten Dateien (Abschnitt 10). |
| 7 | **Die Hinweiszeile.** Sie sagt immer, was der Knopf gerade tut. |
| 8 | **ZURÜCK, START und HALT.** Tippen Sie darauf. HALT erscheint nur auf den Messbildschirmen. |
| 9 | **EINSTELLUNGEN.** Immer die letzte Taste (Abschnitt 11). |

### Der Drehknopf

| Das tun Sie | Das geschieht |
|---|---|
| Drehen | Bewegt die Markierung: zuerst durch Kacheln oder Zeilen, dann durch die Tasten rechts |
| Drücken | Öffnet oder ändert den markierten Eintrag |
| Etwa 1 Sekunde halten, loslassen | Zurück oder Abbruch |
| Etwa 2.5 Sekunden halten, loslassen | Startbildschirm |
| Doppelt drücken | Hält den Sweep an. Noch einmal doppelt drücken, und er läuft weiter |

Nach einem Druck wartet das Gerät etwa eine Drittelsekunde, ob ein zweiter folgt. Eine kurze Pause, bevor eine Taste wirkt, ist normal. Ist TASTENTON eingeschaltet, hören Sie einen Ton, wenn Sie lange genug für Zurück gehalten haben, und einen zweiten, tieferen, wenn es für den Startbildschirm reicht.

### Den Sweep anhalten

Drücken Sie im ANTENNENTEST, im KABELTEST oder in der ANALYSE doppelt. Sie sehen SWEEP ANGEHALTEN und dann oben ein orangefarbenes Feld HALT. Der Messwert bleibt stehen, während Sie ihn notieren oder vom Mast steigen. Drücken Sie noch einmal doppelt, und Sie sehen SWEEP LÄUFT.

**Wenn sich ein Messwert nicht ändert, obwohl Sie die Antenne bewegen, suchen Sie zuerst nach dem Feld HALT.**

Der Sweep wartet auch, solange das Ziffernfeld, die Bandliste oder ein anderes Fenster offen ist. Das ist normal, und das Feld HALT erscheint dabei nicht. Er läuft weiter, wenn das Fenster geschlossen wird.

### Eine Zahl eingeben

![Eine Zahl eingeben](images/manual/keypad.png)

Jede Taste, auf der eine Zahl steht, öffnet dieses Ziffernfeld.

1. Lesen Sie links JETZT (der aktuelle Wert) und BEREICH (was zulässig ist).
2. Tippen Sie die Ziffern.
3. Drücken Sie eine Einheit: **kHz** oder **MHz**, oder **cm**, **m** oder **ft**. Damit ist der Wert eingegeben. Mehr müssen Sie nicht drücken.

OK übernimmt die Zahl in der Einheit, die hinter JETZT steht. LÖSCH entfernt eine Ziffer, LEEREN entfernt alle. ABBRUCH lässt den alten Wert stehen.

Liegt der Wert außerhalb des Bereichs, hören Sie einen tiefen Ton und sehen BEREICH mit den Grenzen. Das Ziffernfeld bleibt offen, damit Sie ihn korrigieren können.

**Einen Wert in kleinen Schritten ändern:** Drücken Sie doppelt, während das Ziffernfeld offen ist. Ein kleines Fenster mit dem Wert und den Schrittweiten (SCHRITT) öffnet sich. Drehen ändert den Wert, doppelt drücken wählt die nächste Schrittweite, drücken übernimmt, halten bricht ab.

### Ein Band wählen

![Ein Band wählen](images/manual/band-list.png)

BAND im ANTENNENTEST öffnet diese Liste. Drehen Sie auf ein Band und drücken Sie, oder tippen Sie darauf. Rechts steht bei jedem Band KAL oder OHNE KAL. So sehen Sie noch vor dem Hinausgehen, ob Sie kalibrieren müssen.

## 5. Kalibrieren

Die Kalibrierung zeigt dem Gerät, wie offen, Kurzschluss und 50 Ohm am Ende Ihres Kabels aussehen. Alles, was Sie danach messen, geht von diesem Punkt aus. Ohne sie kann ein Messwert völlig falsch sein und trotzdem glaubhaft aussehen.

### Welchen Bereich wählen

| Bereich | Deckt ab | Wofür |
|---|---|---|
| HF GESAMT | 1 bis 60 MHz | 160 bis 6 Meter und CB |
| VHF / UHF | 100 bis 500 MHz | 2 m, 1.25 m, 70 cm, Flugfunk, MURS, Seefunk, GMRS, LoRa 433 |
| LORA / 33CM | 400 bis 950 MHz | 33 cm, LoRa 868 und 915 |
| 23CM | 1200 bis 1350 MHz | 23 cm |
| NUR DIESES BAND | Das im ANTENNENTEST gewählte Band und den Rand, den er auf jeder Seite mitmisst | Die genaueste Antennenmessung auf einem Band |
| DIESER SWEEP | Start und Stopp der ANALYSE | KABELTEST und alles, wofür die anderen Bereiche nicht passen |
| EIGENER BEREICH | Start und Stopp, die Sie eintippen | Jeder Bereich, zu dem die anderen nicht passen |

Jeder gespeicherte Bereich gilt für jeden Sweep, der ganz hineinpasst. Passen mehrere, nimmt das Gerät den schmalsten. Sie müssen nichts auswählen.

**NUR DIESES BAND** richtet sich nach dem im ANTENNENTEST gewählten Band. Wählen Sie dort zuerst das Band und kalibrieren Sie dann. Die Zeile zeigt den Bereich, den sie abdeckt: für 20M sind es 13.830 bis 14.520 MHz. Danach steht oben im ANTENNENTEST KAL 20M. Es wird immer nur ein Band gespeichert, ein anderes Band ersetzt also das erste.

**EIGENER BEREICH** fragt nach dem Start, dann nach dem Stopp und geht direkt zum Offen-Standard. Wählen Sie die Zahlen etwas weiter als das, was Sie messen wollen. Nach dem Speichern öffnet WEITER die ANALYSE in diesem Bereich. EIGENER BEREICH und DIESER SWEEP teilen sich einen Speicherplatz: Das eine ersetzt das andere.

> **Sie kommen von 1.4.3 oder älter?** Eine Kalibrierung NUR DIESES BAND aus einer älteren Version endet an den Bandgrenzen und deckt den Sweep nicht ab. Wiederholen Sie sie einmal. Ihre anderen gespeicherten Bereiche sind von dieser Änderung nicht betroffen.

> **Update von 1.4.9 oder älter?** Wenn Sie mit DURCHGANG auf JA kalibriert haben, wiederholen Sie diese Kalibrierung einmal. Ältere Versionen konnten den Verlust durch ein Gerät um bis zu etwa 1 dB falsch anzeigen. Antennen- und Kabelwerte sind nicht betroffen.

### Wo kalibrieren

Kalibrieren Sie an der Stelle, an der der Prüfling angeschlossen wird.

- Sie messen eine Antenne am Speisepunkt über ein kurzes Kabel: Schrauben Sie offen, Kurzschluss und Last auf das **ferne Ende des kurzen Kabels**.
- Sie messen die ganze Anlage, Leitung und Antenne zusammen: Schrauben Sie sie **direkt auf Port 1** oder auf das Ende des kurzen Kabels, das zur Leitung führt.

Passen Kalibrierteil und Kabel nicht zusammen, nehmen Sie den Adapter Buchse auf Buchse aus dem Satz und ändern Sie für die Messung so wenig wie möglich.

### Schritt für Schritt

Öffnen Sie KALIBRIEREN auf dem Startbildschirm. Lassen Sie DURCHGANG und MIT ISOLATION auf NEIN, außer Sie wollen S21 messen (siehe unten). Dann starten Sie einen Bereich:

- **Mit dem Knopf:** Drehen Sie auf den Bereich und drücken Sie.
- **Mit dem Finger:** Tippen Sie einmal auf den Bereich, um ihn zu markieren, prüfen Sie, ob es der richtige ist, und tippen Sie noch einmal, um zu starten.

![Schritt für Schritt](images/manual/cal-fresh.png)

| Schritt | Sie sehen | Sie tun | Dann sehen Sie |
|---|---|---|---|
| 1 | OFFEN, AN PORT 1 | Offen-Standard aufschrauben. Drücken. | MESSUNG, dann ein kurzer Ton und KURZ |
| 2 | KURZ, AN PORT 1 | Gegen den Kurzschluss tauschen. Drücken. | MESSUNG, dann ein kurzer Ton und LAST |
| 3 | LAST, AN PORT 1 | Gegen die 50-Ohm-Last tauschen. Drücken. | MESSUNG, dann ein längerer Ton und ein grüner Haken |
| 4 | KALIBRIERUNG GESPEICHERT, mit dem Bereich und seinen Grenzen | Drücken Sie WEITER für den ANTENNENTEST oder WEITERER für den nächsten Bereich. | Oben steht jetzt KAL und der Name des Bereichs |

![Schritt für Schritt](images/manual/cal-attach-open.png)

*Schritt 1. Der Pfeil zeigt den Port. Die drei Felder unten zeigen, wie weit Sie sind.*

![Schritt für Schritt](images/manual/cal-done.png)

*Fertig. Ohne den grünen Haken wurde nichts gespeichert.*

Solange MESSUNG angezeigt wird, lassen Sie die Hände vom Kabel. Eine Kalibrierung bleibt im Gerät gespeichert, auch nach dem Ausschalten.

### Was die Bilder der Teile bedeuten

![Was die Bilder der Teile bedeuten](images/manual/cal-parts.png)

| Bild | Teil |
|---|---|
| Schmale dunkle Kappe | OFFEN |
| Helle Kappe, so breit wie der Anschluss | KURZ |
| Hoher dunkler Block mit einer 50 | LAST, 50 Ohm |
| Gebogenes Kabel zwischen den beiden Ports | DURCHGANG |

Der Name steht neben jedem Bild. Die Farben ändern sich mit der Palette, die Formen nicht.

| Bildschirm | Das Bild zeigt |
|---|---|
| Das Gerät wartet auf Sie | Das Teil, das Sie aufschrauben sollen, über dem Port mit einem Pfeil |
| MESSUNG | Das Teil, das verlangt wurde |
| FALSCHER STANDARD, Name in Rot | Das Teil, das das Gerät am Port vermutet. Das gewünschte steht hinter ERWARTET. |
| FALSCHER STANDARD, NICHTS | Leere Ports. Das Durchgangskabel wurde nicht gefunden. |

Das Bild ist kein Foto Ihres Zubehörs. **Prüfen Sie die Beschriftung auf dem Teil selbst.**

### Wenn der Bereich nicht passt

Das Gerät merkt sich den letzten Sweep auf einem Messbildschirm. Deckt der gewählte Bereich ihn nicht ab, werden Sie gewarnt. Sie sehen:

| Sie sehen | Wann |
|---|---|
| DECKT IHREN LETZTEN SWEEP NICHT AB | Beim ersten Tippen auf den Bereich |
| NICHT IHR LETZTER SWEEP und die Frequenzen, die außerhalb liegen | Bei Schritt 1, bevor Sie den Offen-Standard aufschrauben |

![Wenn der Bereich nicht passt](images/manual/cal-warn-step.png)

*Zuletzt wurden 20 Meter gemessen, gewählt wurde VHF / UHF. Diese Kalibrierung würde auf 20 Metern nichts nützen.*

Das ist nur eine Warnung. Wollen Sie gleich etwas anderes messen, machen Sie weiter. Wollten Sie für das eben Gemessene kalibrieren, halten Sie den Knopf zum Abbrechen und wählen Sie einen Bereich, der es abdeckt. Nach dem KABELTEST kommt die Warnung bei den normalen Bereichen. Nehmen Sie dann DIESER SWEEP (Abschnitt 7).

### Wenn ein Teil abgelehnt wird

Das Gerät vergleicht jedes Teil mit den vorherigen. Sitzt das falsche Teil am Port, sagt es Ihnen das.

![Wenn ein Teil abgelehnt wird](images/manual/callout-calibrate.png)

| Nr. | Was es ist |
|---|---|
| 1 | Ein Bild des Teils, das es am Port vermutet |
| 2 | FALSCHER STANDARD, in Rot |
| 3 | Was es sieht: hier OFFEN |
| 4 | Was es erwartet hat und was zu tun ist |
| 5 | Der unkorrigierte Messwert. Nützlich, wenn Sie ein Problem melden. |
| 6 | Der aktuelle Schritt |
| 7 | **MESSUNG.** Tauschen Sie das Teil und drücken Sie hier, um es noch einmal zu versuchen. |
| 8 | **TROTZDEM.** Behält den Messwert, wie er ist. Wird beim Schritt LAST nicht angeboten, wenn dort OFFEN oder KURZ erkannt wird. |
| 9 | **WIEDERHOLEN.** Geht einen Schritt zurück. |

Eine Ablehnung heißt fast immer, dass noch das alte Teil sitzt, das Teil locker ist oder beschädigt ist. Ziehen Sie es fest und versuchen Sie es erneut, bevor Sie TROTZDEM wählen. Wird Ihre Last jedes Mal abgelehnt, liegt es wohl an der Last.

Auch das erste Teil wird geprüft. Ein Kurzschluss oder eine Last beim Schritt OFFEN wird abgelehnt. Ein leerer Port sieht fast genauso aus wie der Offen-Standard. Das Gerät kann Ihnen also nicht sagen, ob Sie ihn vergessen haben. **Sehen Sie nach, bevor Sie drücken.**

Hier können zwei weitere Meldungen erscheinen:

- **LAST PRÜFEN, NICHT ÜBERALL 50 OHM.** Die Last ist im größten Teil des Bereichs gut und weicht nahe den angezeigten Frequenzen ab. Ziehen Sie sie fest oder nehmen Sie eine andere. Wenn Sie TROTZDEM wählen, verlassen Sie sich nahe diesen Frequenzen nicht auf die Werte.
- **FALSCHER STANDARD IN SCHRITT 1.** Beim Schritt OFFEN war die Last aufgeschraubt. Drücken Sie den Drehknopf, um zurückzugehen und den Schritt zu wiederholen.

### Prüfen, ob es geklappt hat

Tun Sie das jedes Mal. Es dauert zehn Sekunden.

1. Lassen Sie die Last aufgeschraubt. Drücken Sie WEITER. Im ANTENNENTEST sollte die große Zahl sehr nahe bei 1.00 liegen, mit dem gelben Hinweis FLACHER VERLAUF. Bei einer Last ist dieser Hinweis richtig.
2. Nehmen Sie die Last ab. Die Zahl sollte auf >10 gehen, und der rote Hinweis KEINE LAST sollte erscheinen.

Zeigt die Last keinen Wert nahe 1.00, kalibrieren Sie neu.

### Kalibrieren für S21

Stellen Sie DURCHGANG auf JA, bevor Sie den Bereich wählen. Sie bekommen einen vierten Schritt, DURCHGANG, KABEL PORT 1 ZU PORT 2: Verbinden Sie die beiden Ports mit den Kabeln und Adaptern, die Sie bei der Messung verwenden. Haben Sie eine zweite 50-Ohm-Last, schrauben Sie sie beim Schritt LAST auf Port 2. Sonst lassen Sie Port 2 frei.

**MIT ISOLATION** ist für sehr tiefe Messwerte gedacht, etwa wie gut ein Filter sperrt. Das Gerät misst das kleine Signal, das innen von Port 1 zu Port 2 durchsickert, und zieht es von jedem S21-Wert ab. Beim Einschalten geht auch DURCHGANG an, und nach LAST folgt ein weiterer Schritt, ISOLATION: Setzen Sie auf jeden Port eine 50-Ohm-Last. Haben Sie nur eine, bleibt sie an Port 1 und Port 2 bleibt frei. Für einen schnellen Blick auf ein Filter können Sie es weglassen.

![ISOLATION](images/manual/cal-isolation.png)

*Der Isolationsschritt mit einer Last an jedem Port.*

### Wann neu kalibrieren

- Sie haben das kurze Kabel gewechselt oder einen Adapter ergänzt.
- Das Gerät kam aus einem warmen Auto in die Kälte.
- Die Last zeigt keinen Wert nahe 1.00 mehr.
- Sie brauchen eine Frequenz, die keiner Ihrer gespeicherten Bereiche abdeckt.

## 6. Antennentest

Er beantwortet eine Frage: Ist diese Antenne auf diesem Band gut?

1. Trennen Sie das Funkgerät von der Leitung. Schließen Sie die Leitung an Port 1 an.
2. Öffnen Sie ANTENNE und wählen Sie BAND.
3. Prüfen Sie, dass oben KAL steht und nicht OHNE KAL.
4. Lesen Sie das Feld rechts oben über der Kurve, dann die große Zahl.

![Antennentest](images/manual/callout-antenna.png)

| Nr. | Was es ist | Was Sie sehen wollen |
|---|---|---|
| 1 | Die benutzte Kalibrierung | KAL und den Namen eines Bereichs |
| 2 | **SWR AM DIP.** Das niedrigste SWR im Sweep, mit einem Wort darunter. | GUTE ANPASSUNG bis 1.5, BRAUCHBAR bis 2.0, HOHES SWR über 2.0 |
| 3 | **DIP.** Die Frequenz des niedrigsten SWR. | Nahe an Ihrer Arbeitsfrequenz |
| 4 | **Z.** Die Impedanz am Dip: erst Wirkwiderstand, dann Blindwiderstand. | Nahe 50 und +j0 |
| 5 | **BB 2:1.** Wie viel Spektrum unter 2:1 liegt. | Genug für den Teil des Bandes, den Sie nutzen |
| 6 | **RÄNDER.** Das SWR am unteren und oberen Bandende. | Unter Ihrem Limit |
| 7 | Der Rat für Ihre Zielfrequenz | BEREIT |
| 8 | **Das Urteil** nach Ihrem SWR-Limit | OK <= 2.0 |
| 9 | Ihr SWR-Limit als rote gestrichelte Linie | Die Kurve darunter |
| 10 | Der Dip auf der Kurve | |
| 11 | T, Ihre Zielfrequenz | Der Dip nahe an dieser Linie |
| 12 | Die Bandgrenzen. Das Band ist der getönte Teil zwischen den beiden gepunkteten Linien. | |
| 13 | Die Tasten | |

### Das Urteil lesen

| Feld | Bedeutung |
|---|---|
| Grün, OK <= 2.0 | Das ganze Band liegt an oder unter Ihrem Limit |
| Gelb, 61% <= 2.0 | Die Hälfte des Bandes oder mehr liegt unter Ihrem Limit |
| Rot, 27% <= 2.0 | Weniger als die Hälfte des Bandes liegt unter Ihrem Limit |
| Rot, FEHLER <= 2.0 | Kein Teil des Bandes liegt unter Ihrem Limit |

Auch ein hervorragender Dip kann durchfallen. Die große Zahl ist der beste Punkt des Sweeps. Das Feld steht für das ganze Band. Eine Antenne mit 1.06 bei 14.000 MHz kann am oberen Bandende über 2.0 liegen.

Beginnt BB 2:1 mit >, reicht die Bandbreite über den Sweep hinaus und der wahre Wert ist größer.

### Die Kurven

Drücken Sie ANSICHT, um weiterzuschalten.

| Ansicht | Was sie zeigt | So sieht eine gute aus |
|---|---|---|
| SWR | SWR über der Frequenz. Bei hohem SWR wächst die Skala von selbst. | Ein Tal im Band, unter der roten Linie |
| RL | Rückflussdämpfung in dB. Die rote gestrichelte Linie ist SWR 2:1. | Eine tiefe Kerbe, weit unter der roten Linie |
| R+JX | Wirk- und Blindwiderstand, -150 bis 150 Ohm | Am Dip der Wirkwiderstand nahe 50 und der Blindwiderstand beim Nulldurchgang |
| SMITH | Das Smith-Diagramm. Der helle Teil der Kurve ist Ihr Band, der gestrichelte Kreis ist SWR 2:1. | Der helle Teil im gestrichelten Kreis |

| | |
|---|---|
| ![RL](images/manual/ant-rl.png) | ![Smith](images/manual/ant-smith.png) |
| *Ansicht RL. Die Kerbe liegt am Dip.* | *Ansicht SMITH. Das Band liegt im 2:1-Kreis.* |

### Hinweise auf der Kurve

| Hinweis | Was das Gerät sieht | Das tun Sie |
|---|---|---|
| KEINE LAST, rot | Port 1 ist offen | Prüfen Sie Stecker, Leitung und Speisepunkt. Normal, wenn nichts angeschlossen ist. |
| KURZ, rot | Innenleiter und Schirm berühren sich | Suchen Sie nach einer losen Litze im Stecker oder Wasser in der Leitung. Manche Antennen sind für Gleichstrom absichtlich ein Kurzschluss, sollten auf ihrem eigenen Band aber nicht so aussehen. |
| FLACHER VERLAUF, gelb | Fast überall dasselbe niedrige SWR | Normal bei einer Kunstlast. Bei einer Antenne deutet es auf eine sehr verlustreiche Leitung hin. |
| OHNE KAL, gelb | Keine gespeicherte Kalibrierung deckt diesen Sweep ab | Kalibrieren Sie den Bereich, in dem dieses Band liegt |
| KAL FALSCH, rot | Ein Messwert, den keine Antenne liefern kann | Kalibrieren Sie neu und prüfen Sie dabei jedes Teil |

| | |
|---|---|
| ![KEINE LAST](images/manual/ant-open.png) | ![FLACHER VERLAUF](images/manual/ant-load.png) |
| *Nichts angeschlossen.* | *Eine 50-Ohm-Last. Dieses Bild wollen Sie direkt nach dem Kalibrieren sehen.* |

### Die Antenne abgleichen

Die letzte Einstellung von ANSICHT, KÜRZEN, rechnet den Dip in eine Länge um. Stellen Sie zuerst dies ein:

- **ZIEL MHZ:** wo Sie das niedrigste SWR haben wollen. Der Wert muss im Band liegen.
- **SCHENKELLÄNGE** oder **ELEMENT:** Messen Sie das echte Element, bei einem Dipol einen Schenkel. Das Gerät beginnt nur mit einer Schätzung. Der Rat wird aus dieser Zahl berechnet, eine falsche Länge gibt also einen falschen Rat.
- **ANTENNE:** DIPOL, VERTIKAL (oder ein Draht, der am Ende gekürzt wird) oder TELESKOP. Diese Taste ersetzt LIMIT, solange Sie in dieser Ansicht sind.

![Die Antenne abgleichen](images/manual/callout-trim.png)

| Nr. | Was es ist |
|---|---|
| 1 | Die Antwort: ZU LANG, ZU KURZ, BEREIT oder PRÜFEN |
| 2 | Wo Sie ändern. Beim Dipol ist es an **jedem** Schenkel. |
| 3 | Wie viel nötig ist, um den Dip auf das Ziel zu bringen |
| 4 | Die kleinste Änderung, mit der das Ziel unter Ihr Limit kommt |
| 5 | Ihr Ziel |
| 6 | Das grüne Fenster: wo das SWR jetzt unter Ihrem Limit liegt |
| 7 | Der jetzige Dip |
| 8 | Der Antennentyp |

**Gehen Sie in kleinen Schritten vor.** Nehmen Sie die kleinere der angebotenen Änderungen, bringen Sie die Antenne wieder an ihren Platz, messen Sie neu und wiederholen Sie es. Mehr abschneiden können Sie immer. Der Rat nimmt an, dass die Frequenz genau der Länge folgt. Verlängerungsspulen, Metall in der Nähe und die Höhe über Grund ändern das, spätere Schnitte können den Dip also mehr oder weniger verschieben als der erste.

Heißt es, die Anpassung brauche Arbeit am Speisepunkt, liegt der Dip selbst über Ihrem Limit. Eine andere Länge verschiebt den Dip, macht ihn aber nicht tiefer.

Länge und Ziel des aktuellen Bandes bleiben nach dem Ausschalten erhalten.

## 7. Kabeltest

Zwei Aufgaben: herausfinden, wo ein Kabel defekt ist, und wie viel Signal es verliert.

### Einen Fehler finden

1. Nehmen Sie das ferne Kabelende von der Antenne oder vom Funkgerät ab. Lassen Sie es offen.
2. Schließen Sie das nahe Ende an Port 1 an.
3. Öffnen Sie KABEL. Drücken Sie KABEL, bis Ihr Kabeltyp dort steht.
4. Drücken Sie SPANNE und geben Sie eine Entfernung ein, die etwas größer als das Kabel ist.
5. Lesen Sie die Kurve von links nach rechts.

![Einen Fehler finden](images/manual/callout-cable.png)

*18.3 Meter RG-58 mit einer schlechten Verbindung bei 7.4 Metern. Das ferne Ende ist offen.*

| Nr. | Was es ist |
|---|---|
| 1 | **GRÖSSTER FEHLER.** Die Entfernung zur stärksten Reflexion. **Bei offenem fernem Ende ist das meist das Kabelende und kein Fehler.** |
| 2 | Wie stark sie ist, als Rückflussdämpfung. Eine **kleinere** Zahl ist eine **größere** Reflexion. |
| 3 | Die drei stärksten Reflexionen, die nächste zuerst |
| 4 | **RES.** Zwei Fehler, die enger beieinander liegen, sehen wie einer aus. Es sind etwa 1.2 Prozent der Spanne. |
| 5 | Der Stecker am Gerät |
| 6 | Die schlechte Verbindung |
| 7 | Das ferne Ende, offen |
| 8 | Die 20-dB-Linie. Eine Spitze darüber sollten Sie sich ansehen. |
| 9 | Die Tasten |

Bei einem **guten** Kabel sollten Sie eine hohe Spitze bei der Kabellänge sehen und davor nichts über der gelben Linie.

![Einen Fehler finden](images/manual/cable-dtf.png)

*Ein gutes Kabel. F2 ist das offene Ende. F1 und F3, direkt neben der großen Spitze bei 37 dB, entstehen durch die Rechnung und sind keine Fehler. Beachten Sie Marken direkt neben einer viel höheren Spitze nicht.*

| Sie sehen | Was es bedeutet |
|---|---|
| Eine Spitze bei der richtigen Länge | Das Kabel ist in Ordnung |
| Eine Spitze, kürzer als das Kabel | Das Kabel ist in dieser Entfernung unterbrochen oder kurzgeschlossen |
| Eine Spitze unterwegs, dazu das Ende | Eine Verbindung, ein Stecker, eine Quetschung oder Wasser in dieser Entfernung |
| Eine Spitze genau bei null | Der Stecker auf der Geräteseite |
| Das Ende bei der falschen Entfernung, obwohl das Kabel sicher gut ist | Falscher Typ bei KABEL |
| Kein Ende | SPANNE ist kürzer als das Kabel, oder am fernen Ende ist noch etwas angeschlossen |

**Sie kennen den Kabeltyp nicht?** Messen Sie ein Stück bekannter Länge desselben Kabels und wählen Sie den Typ, bei dem das Ende an der richtigen Stelle liegt. Der Typ legt den Verkürzungsfaktor fest, der aus Zeit eine Entfernung macht.

### Die Dämpfung messen

1. Lassen Sie das ferne Ende **offen** oder schrauben Sie einen **Kurzschluss** auf. Nichts anderes.
2. Drücken Sie ANSICHT, bis DÄMPFUNG dort steht.

![Die Dämpfung messen](images/manual/cable-loss.png)

Die große Zahl ist die einfache Dämpfung nahe 14.2 MHz. Über 1.5 dB wird sie gelb, über 3 dB rot. Die Kurve zeigt die Dämpfung von 1 bis 500 MHz. Bei einem guten Kabel steigt sie gleichmäßig an.

| Sie sehen | Was es bedeutet |
|---|---|
| Eine glatte Kurve, die mit der Frequenz steigt | Normal |
| Starke Welligkeit | Ein Stecker oder eine Verbindung reflektiert, oder die Kalibrierung deckt diesen Sweep nicht ab |
| Viel mehr Dämpfung als im Datenblatt | Altes, nasses oder anderes Kabel |
| Eine riesige Dämpfung mit Last oder Antenne am Ende | Kein Messwert des Kabels. Das ferne Ende muss offen oder kurzgeschlossen sein. |

### Kalibrieren für Kabelmessungen

Die normalen Bereiche decken die Sweeps im KABELTEST nicht ab. Nehmen Sie DIESER SWEEP. Die einzige Ausnahme ist FEHLER mit sehr großer Spanne: Ab etwa 190 Metern deckt HF GESAMT jedes Kabel der Liste ab.

1. Stellen Sie in der ANALYSE START MHZ auf 1 MHz und STOPP MHZ auf 500 MHz.
2. Öffnen Sie KALIBRIEREN, wählen Sie DIESER SWEEP und messen Sie offen, Kurzschluss und Last.

EIGENER BEREICH macht dasselbe ohne den Umweg über die ANALYSE: In KALIBRIEREN wählen und 1 MHz, dann 500 MHz eintippen.

Das deckt DÄMPFUNG ab, und FEHLER bei einer Spanne ab 25 Metern für jedes Kabel der Liste. Kürzere Spannen messen höher hinauf. Stellen Sie STOPP MHZ mindestens auf den Wert in dieser Tabelle:

| Spanne | RG-58, RG-213 | RG-316 | RG-8X | LMR-240 | LMR-400 | 1/2 Heliax |
|---|---|---|---|---|---|---|
| 10 m (33 ft) | 830 | 870 | 980 | 1050 | 1070 | 1100 |
| 15 m (49 ft) | 555 | 580 | 655 | 705 | 710 | 735 |
| 25 m (82 ft) | 335 | 350 | 395 | 425 | 430 | 445 |
| 50 m (164 ft) | 170 | 180 | 200 | 215 | 215 | 225 |
| 100 m (328 ft) | 85 | 90 | 100 | 110 | 110 | 115 |

*STOPP MHZ, in MHz.*

**Bis dahin steht hier OHNE KAL, und das ist richtig so.** Die Anzeige oben richtet sich nach dem Kabel-Sweep auf dem Bildschirm, und bei üblichen Spannen deckt ihn kein normaler Bereich ab. Deckt DIESER SWEEP ihn ab, steht dort KAL DIESER SWEEP. Springt sie wieder auf OHNE KAL, nachdem Sie SPANNE, KABEL oder ANSICHT geändert haben, reicht der neue Sweep höher als Ihre Kalibrierung. Dort steht KAL EIGENER BEREICH, wenn Sie den Bereich eingetippt haben oder wenn sich Start oder Stopp in der ANALYSE seitdem geändert hat.

Die Entfernung zu einem Fehler ist auch ohne Kalibrierung brauchbar. Die Dämpfung nicht.

## 8. Bandscan

Ein Blick auf alle Bänder einer Gruppe. Gut für eine Mehrbandantenne oder eine Antenne, über die Sie nichts wissen.

![Bandscan](images/manual/callout-scan.png)

| Nr. | Was es ist |
|---|---|
| 1 | Das Band. Drücken Sie auf eine Zeile, um es im ANTENNENTEST zu öffnen. |
| 2 | Ein Balken für das beste SWR. Länger ist besser. |
| 3 | Das beste SWR. Grün bis 1.5, gelb bis 2.0, darüber rot. |
| 4 | Wo es gefunden wurde |
| 5 | Wie viel des Bandes unter Ihrem Limit liegt |
| 6 | Der kleine senkrechte Strich in jedem Balken ist Ihr Limit |
| 7 | Die Tasten: GRUPPE (HF, VHF/UHF, DIENSTE, LORA), NEU SCANNEN und LIMIT |

Die Zeilen füllen sich von oben, und am Ende hören Sie einen Ton. Auf NEU SCANNEN steht währenddessen SCANNT. Es wird einmal gemessen und dann angehalten. Drücken Sie also NEU SCANNEN, nachdem Sie etwas geändert haben.

**Lesen Sie beide Zahlen.** Der Scan sieht etwas über die Bandgrenzen hinaus. Im Bild hat 60M sein bestes SWR bei 5.471 MHz, das liegt über dem Band. Die 0% daneben sagen Ihnen, dass das Band selbst nicht nutzbar ist.

**Die Anzeige oben.** Während des Scans zeigt sie die Kalibrierung des gerade gemessenen Bandes. Danach zeigt sie nur dann eine Kalibrierung, wenn ein gespeicherter Bereich die ganze Gruppe abdeckt, etwa KAL HF GESAMT. Die Gruppen VHF/UHF und DIENSTE sind für einen einzelnen normalen Bereich zu breit und enden deshalb mit OHNE KAL, auch wenn jedes Band kalibriert war. Für ein einzelnes Band drücken Sie auf seine Zeile und lesen die Anzeige im ANTENNENTEST.

## 9. Analyse

Der allgemeine Messbildschirm: beliebiger Start, beliebiger Stopp, drei Marker.

![Analyse](images/manual/callout-analyzer.png)

| Nr. | Was es ist |
|---|---|
| 1 | Was gemessen wird, das Format, der Bereich und die Zahl der Punkte |
| 2 | Bei SWR ist die gestrichelte Linie 2:1 |
| 3 | Ein Marker auf der Kurve |
| 4 | Die Markerwerte. Die Frequenz steht rechts. Der aktive ist heller. |
| 5 | **MESSUNG.** S11 oder S21 |
| 6 | **FORMAT.** LOG MAG, SWR, SMITH, PHASE oder R+JX |
| 7 | **START MHZ** und **STOPP MHZ.** Nach dem Start springt das Ziffernfeld gleich zum Stopp. |
| 8 | **MARKER** wählt M1, M2 oder M3. **BEWEGEN** bewegt ihn. |

### S11: was zurückkommt

| Format | Skala | So sieht eine gute aus |
|---|---|---|
| LOG MAG | 0 bis -40 dB | Eine tiefe Kerbe. 0 dB heißt, alles kam zurück. |
| SWR | 1 bis 10 | Ein Tal unter der gestrichelten Linie |
| SMITH | Das Diagramm, dazu Impedanz, SWR, Rückflussdämpfung, Reflexion und die Serien-L oder -C des Markers | Der Marker nahe der Mitte |
| PHASE | -180 bis 180 Grad | Sie dreht sich durch den Dip. Ein Sprung von -180 auf 180 ist nur der Skalenrand, kein Fehler. |
| R+JX | Wirk- und Blindwiderstand, -150 bis 300 Ohm. Die gepunktete Linie ist null. | Am Dip der Wirkwiderstand nahe 50 und der Blindwiderstand beim Nulldurchgang |

![S11: was zurückkommt](images/manual/na-smith.png)

*SMITH. Das Feld rechts gehört zum aktiven Marker. L SERIELL oder C SERIELL ist das, was Sie ausgleichen müssten, um den Blindwiderstand auf null zu bringen.*

### S21: was hindurchkommt

1. Drücken Sie MESSUNG. Sie sehen GERÄT ZWISCHEN PORT 1 UND PORT 2.
2. **Der Bereich springt auf 100 bis 200 MHz.** Stellen Sie START MHZ und STOPP MHZ neu für Ihren Prüfling ein.
3. Schließen Sie den Prüfling zwischen den Ports an.

![S21: was hindurchkommt](images/manual/na-s21.png)

*Ein Bandpass für 2 Meter. M1 findet den höchsten Punkt von selbst: 1.2 dB Dämpfung bei 146 MHz. Das Rauschen nahe -70 dB auf beiden Seiten ist das Tiefste, was dieses Beispiel erreicht.*

Der obere Rand, 0 dB, heißt, dass nichts verloren geht. Bevor Sie einer Zahl trauen, verbinden Sie die beiden Kabel direkt: Die Kurve sollte bei 0 dB liegen. Wenn nicht, kalibrieren Sie mit DURCHGANG auf JA.

Schließen Sie nie einen Verstärkerausgang ohne genügend Dämpfung an Port 2 an. Beim Zurückschalten auf S11 steht der Bereich auf 1 bis 60 MHz.

### Marker

- M1 beginnt auf AUTO und folgt dem besten SWR, bei S21 dem höchsten Punkt. M2 und M3 beginnen bei einem Viertel und drei Vierteln des Sweeps.
- Einen Marker bewegen: Wählen Sie ihn mit MARKER, drücken Sie BEWEGEN und drehen Sie. Der Wert steht in einem Streifen unter der Kurve, damit sie sichtbar bleibt. Beim Drehen steht die Kurve still. Drücken übernimmt, und der Sweep läuft weiter.
- Ein bewegter Marker bleibt auf dieser Frequenz. Um alle drei auf AUTO zurückzusetzen, drücken Sie MESSUNG zweimal. Das setzt auch den Bereich zurück.

![Marker](images/manual/na-marker.png)

### Über 810 MHz

Ein gelbes Feld nennt die 5. Harmonische. Das Gerät arbeitet hier mit einem viel schwächeren Signal, die Kurve ist also unruhiger. Der Form können Sie trauen, bei kleinen Unterschieden seien Sie vorsichtig.

START MHZ, STOPP MHZ und die Marker gehen beim Ausschalten auf ihre Anfangswerte zurück.

### Filtertest

Er beantwortet eine Frage: Was lässt dieses Filter durch, und was sperrt es? Öffnen Sie ihn mit der Kachel FILTERTEST auf dem Startbildschirm.

1. Kalibrieren Sie einen Bereich, der das Filter enthält, mit DURCHGANG auf JA (Abschnitt 5).
2. Schließen Sie das Filter zwischen Port 1 und Port 2 an.
3. Wählen Sie START MHZ und STOPP MHZ so weit, dass Durchlass- und Sperrbereich zu sehen sind. Voreingestellt sind 1 bis 60 MHz.
4. Lesen Sie den Namen des Filters und dann die Zahlen darunter.
5. Drücken Sie ZOOM, um das Diagramm an das Filter anzupassen. Noch einmal drücken geht zurück.

![Filtertest](images/manual/filter-check.png)

*Ein Bandpass für 2 Meter. Die helle Kurve ist S21, was durchkommt. Die dünne ist S11, was zurückkommt.*

| Anzeige | Bedeutung |
|---|---|
| dB KLEINSTER VERLUST | Der Verlust dort, wo es am besten durchlässt. Grün bis 1 dB, gelb bis 3 dB, darüber rot. |
| UNTEN MHz, OBEN MHz, GRENZE MHz | Dort verliert es 3 dB mehr als an der besten Stelle |
| BREITE MHz, MITTE MHz | Der Abstand zwischen beiden Grenzen und die Mitte |
| -20 dB BEI, BREITE 20 dB | Dort sperrt es 99 Prozent der Leistung |
| BEI 2X GRENZE, HALBE GRENZE | Wie weit es bei der doppelten Grenze (Tiefpass) oder der halben (Hochpass) abgefallen ist |
| TIEFSTER BEI, TIEFE | Beim Notch: wo es am stärksten sperrt und wie stark |
| SWR AM MARKER | Die Anpassung, die Ihr Funkgerät sieht. Mit MARKER lesen Sie jede Frequenz ab. |

Das Gerät erkennt selbst, ob das Filter TIEFPASS, HOCHPASS, BANDPASS oder NOTCH ist. Liegt es falsch, meist weil der Sweep nur einen Teil des Filters zeigt, stellen Sie FILTERTYP selbst ein.

SPEICHERN schreibt eine `.s2p`-Datei mit S11 und S21. Das Gerät misst nur in einer Richtung, daher stehen für S12 und S22 Nullen in der Datei.

## 10. Ergebnisse speichern und kopieren

ANTENNENTEST, KABELTEST und FILTERTEST haben die Taste SPEICHERN. Die ANALYSE nicht.

1. Drücken Sie SPEICHERN. Sie sehen GESPEICHERT und einen Namen, zum Beispiel GESPEICHERT ANT-20M-004. Auch Kabelergebnisse beginnen mit ANT, gefolgt vom Kabeltyp. Zeichen, die in Dateinamen nicht erlaubt sind, werden zu einem Bindestrich, 1/2 HELIAX wird also als ANT-1-2-HELI-005 gespeichert.
2. Öffnen Sie PROTOKOLL vom Startbildschirm, um die Namen der gespeicherten Dateien zu sehen. Die Liste zeigt die ersten neun. Es ist nur eine Liste. Ein Druck auf eine Zeile bewirkt nichts.

![Ergebnisse speichern und kopieren](images/manual/saved.png)

Um die Dateien auf einen Computer zu kopieren, gehen Sie wie beim Update vor: ausschalten, USB-C anschließen, Knopf halten, einschalten. Die `.s1p`-Dateien liegen auf dem Laufwerk. Es sind normale Touchstone-Dateien, die die meisten Analysator- und Antennenprogramme öffnen, und sie enthalten den ganzen Sweep: 101 oder 201 Punkte S11.

**Schreiben Sie auf, was Sie gemessen haben.** Das Gerät speichert kein Datum, keine Uhrzeit und keine Notiz in der Datei.

**Kopieren Sie sie oft.** Jede neue Datei bekommt die nächste Nummer nach der höchsten auf dem Laufwerk, und beim Speichern wird nie eine vorhandene Datei ersetzt. Sie können beliebige Dateien in beliebiger Reihenfolge löschen.

## 11. Einstellungen

![Einstellungen](images/manual/settings.png)

Drücken Sie auf eine Zeile, um sie zu ändern. Jede Änderung wird sofort gespeichert.

| Zeile | Auswahl | Hinweise |
|---|---|---|
| SPRACHE | English, Español, Deutsch, Français, 中文, 日本語, Italiano, Português | Alle außer Englisch brauchen `STATIO.LNG` auf dem Laufwerk |
| FARBEN | Field, Desert, Woodland, Navy, Urban, Daylight, Nebula, Signal | Ändert nur das Aussehen |
| LICHT | NORMAL, NACHT, SONNE | NACHT ist gedämpftes Rot und schont die Nachtsicht. SONNE ist Schwarz auf Weiß gegen Blendung. |
| EINHEITEN | METER, CM, MM, FUSS | Längen und Entfernungen. Bei MM zeigt der KABELTEST Zentimeter, weil er feiner nicht auflöst. |
| STANDARDKABEL | Sieben Typen | Dieselbe Auswahl wie KABEL im KABELTEST |
| KNOPFRICHTUNG | NORMAL, UMGEKEHRT | Wenn die Markierung in die falsche Richtung läuft |
| TASTENTON | EIN, AUS | |
| MESSPUNKTE | 101, 201 | 201 zeigt mehr Details, und jeder Sweep dauert doppelt so lang. Der BANDSCAN nutzt immer 101. Über USB sind bis zu 1001 möglich (Abschnitt 15). |
| SWR-LIMIT | 1.1 bis 5.0 | Die Grenze zwischen bestanden und durchgefallen. Dasselbe Limit gilt auf allen Bildschirmen. |

STANDARD setzt Farben, Licht, Einheiten, Kabel, Knopf, Ton, Messpunkte und Limit zurück. Sprache und Kalibrierungen bleiben erhalten.

| | |
|---|---|
| ![NACHT](images/manual/night.png) | ![SONNE](images/manual/sun.png) |
| *NACHT* | *SONNE* |

### Touch-Kalibrierung

Nötig, wenn ein Tippen neben der gewünschten Taste landet. Öffnen Sie die Einstellungen, drücken Sie TOUCH, KALIBRIEREN und tippen Sie mit einem Stift, oder ohne Stift mit der Fingerspitze, auf die Mitte der vier Kreuze. Ein Stift ist genauer. Tippen Sie dann zur Kontrolle auf ein fünftes Kreuz. Geht ein Tippen daneben, fragt das Gerät dieses Kreuz noch einmal ab. Erst wenn dieses letzte Tippen richtig sitzt, wird etwas geändert. Drücken Sie den Knopf, um ohne Speichern abzubrechen. Liegt die Berührung weit daneben, erreichen Sie TOUCH, KALIBRIEREN auch mit dem Knopf.

![Touch-Kalibrierung](images/manual/touch-calibration.png)

### Das Feld rechts

| Eintrag | Was es ist |
|---|---|
| **HARDWARE** | Das Gerät, für das diese Firmware gebaut ist: DeepVNA 101, HW 3.2. Es wird nicht aus Ihrem Gerät gelesen und beweist also nicht, welche Platine Sie haben. |
| **GERÄTE-ID** | 24 Buchstaben und Ziffern, die zum Prozessor im Gerät gehören. Keine zwei sind gleich. |

Die GERÄTE-ID unterscheidet ein Gerät vom anderen, wenn Sie um Hilfe bitten. Sie ist **nicht** die Seriennummer auf der Schachtel oder dem Etikett. Die im Bild ist erfunden.

### Die zwei Zeilen unten

**FIRMWARE** ist die Version, die läuft.

**HARDWARE-PRÜFUNG**, in der untersten Zeile, ist ein Selbsttest, der etwa jede Sekunde neu angezeigt wird. Sie sollten sehen:

| Eintrag | Gut |
|---|---|
| CODEC | Eine Zahl um 1000/S oder mehr, nicht NO DATA |
| REF, SIG | Beide deutlich über null |
| SI5351, AIC | OK |
| ADC | Zwei Zahlen, die nicht null sind |
| LCD | NT35510 oder RM68120. Beide sind normal. Es ist das Display, mit dem Ihr Gerät gebaut wurde. |

Stimmt etwas nicht, schreiben Sie die ganze Zeile ab und geben Sie sie an, wenn Sie das Problem melden.

## 12. Alle Meldungen und was zu tun ist

| Meldung | Bedeutung | Das tun Sie |
|---|---|---|
| MESSUNG | Wartet auf den ersten Sweep | Warten Sie. Bleibt es stehen, suchen Sie nach dem Feld HALT. |
| SWEEP ANGEHALTEN / SWEEP LÄUFT | Sie haben doppelt gedrückt | Noch einmal doppelt drücken schaltet um |
| OHNE KAL | Keine gespeicherte Kalibrierung deckt diesen Sweep ab | Kalibrieren Sie einen Bereich, der ihn enthält |
| DECKT IHREN LETZTEN SWEEP NICHT AB / NICHT IHR LETZTER SWEEP | Der gewählte Bereich enthält nicht, was Sie zuletzt gemessen haben | Wählen Sie einen passenden, oder machen Sie weiter, wenn Sie etwas anderes messen wollen (Abschnitt 5) |
| KEINE LAST | Port 1 sieht offen | Prüfen Sie die Verbindungen |
| KURZ | Port 1 sieht einen Kurzschluss | Suchen Sie eine lose Litze in den Steckern |
| FLACHER VERLAUF | Überall niedriges SWR | Normal bei einer Kunstlast |
| PRÜFEN, Kein brauchbarer Dip | Offen, Kurzschluss, flach, ein bestes SWR über 10 oder ein unmöglicher Messwert: Es gibt nichts zu empfehlen | Prüfen Sie Kabel, Speisepunkt und Band |
| KÜRZEN, LÄNGER, EINFAHREN oder AUSZIEHEN und eine Länge | Die Änderung, die den Dip auf Ihr Ziel bringt | Siehe "Die Antenne abgleichen" in Abschnitt 6 |
| OHNE DURCHGANG | FILTERTEST: Dieser Bereich wurde ohne Durchgang kalibriert, der Verlust ist also nicht genau | Den Bereich mit DURCHGANG auf JA kalibrieren (Abschnitt 5) |
| KEIN SIGNAL | FILTERTEST: Von Port 1 kommt nichts an Port 2 an | Das Filter anschließen oder den Sweep bis in den Durchlassbereich erweitern |
| KEINE FLANKE | FILTERTEST: Der ganze Sweep kommt etwa gleich gut durch | START MHZ und STOPP MHZ weiter setzen. Normal, wenn nur ein Kabel zwischen den Ports ist. |
| KAL FALSCH, Unmöglicher Wert | Ein Messwert, den keine Antenne liefern kann | Kalibrieren Sie neu (Abschnitt 5) |
| FALSCHER STANDARD, ERWARTET ... | Das Teil am Port sieht falsch aus | Tauschen oder festziehen, dann MESSUNG drücken |
| LAST PRÜFEN, NICHT ÜBERALL 50 OHM | Die Last weicht in einem Teil des Bereichs ab | Festziehen oder eine andere Last nehmen (Abschnitt 5) |
| KALIBRIERUNG ABGEBROCHEN | Sie haben vor dem Ende abgebrochen | Nichts wurde gespeichert. Fangen Sie neu an. |
| KALIBRIERUNG GESPEICHERT | Fertig | Mit der Last prüfen (Abschnitt 5) |
| ÄLTER, NEU | DIESER SWEEP wurde für einen Bereich gespeichert, der den der Analyse nicht mehr abdeckt | Normal, wenn Sie START MHZ oder STOPP MHZ geändert oder aus- und eingeschaltet haben. Die alte gilt weiter für Sweeps, die hineinpassen. |
| BEREICH und zwei Zahlen | Der eingegebene Wert liegt außerhalb | Geben Sie einen Wert dazwischen ein |
| GERÄT ZWISCHEN PORT 1 UND PORT 2 | Sie haben S21 gewählt | Anschließen und START MHZ und STOPP MHZ einstellen |
| NUR PORT 1 | Sie sind zurück auf S11 | Nichts |
| ÜBER 810 MHZ: 5. HARMONISCHE, WENIGER SIGNAL | Eine Erinnerung | Rechnen Sie mit einer unruhigeren Kurve |
| GESPEICHERT und ein Name | Die Datei ist im Gerät | Nichts |
| SPEICHERN FEHLGESCHLAGEN | Die Datei wurde nicht geschrieben | Siehe Abschnitt 13 |
| STATIO.LNG AUF DAS GERÄT KOPIEREN | Die Sprachdatei fehlt | Kopieren Sie sie wie in Abschnitt 2 |
| STANDARD WIEDERHERGESTELLT | Sie haben STANDARD gedrückt | Nichts |

## 13. Fehlersuche

| Problem | Versuchen Sie der Reihe nach |
|---|---|
| Der Messwert ändert sich nicht | Suchen Sie nach dem Feld HALT. Doppelt drücken. Ist ein Ziffernfeld oder eine Liste offen, schließen Sie es. |
| Tippen auf einen Bereich unter KALIBRIEREN startet ihn nicht | Tippen Sie noch einmal. Das erste Tippen markiert nur. |
| Das SWR sieht falsch aus | Suchen Sie nach OHNE KAL. Schrauben Sie dann die Last auf: Sie sollte nahe 1.00 zeigen. Wenn nicht, neu kalibrieren. |
| Das SWR ändert sich, wenn Sie das Kabel berühren oder bewegen | Ziehen Sie die Stecker fest. Ändert es sich weiter, ist die Außenseite des Koaxkabels Teil der Antenne. Setzen Sie eine Mantelwellensperre an den Speisepunkt und messen Sie neu. |
| Der Dip liegt weit außerhalb des Bandes | Suchen Sie mit BANDSCAN oder einem breiten Sweep in der ANALYSE, wo die Antenne wirklich liegt |
| Das SWR ist gut, aber die Antenne hört nichts | Die Dämpfung einer langen oder nassen Leitung lässt jedes SWR besser aussehen. Messen Sie die Dämpfung im KABELTEST, oder messen Sie am Speisepunkt. |
| Der Messwert springt | Ein starker Sender in der Nähe kann in Port 1 gelangen. Wechseln Sie den Ort oder warten Sie. |
| Die Kalibrierung lehnt ein Teil ab | Ziehen Sie das Teil fest. Prüfen Sie, ob das alte abgenommen ist. Messen Sie mit WIEDERHOLEN den Offen-Standard noch einmal. |
| SPEICHERN FEHLGESCHLAGEN | Das Laufwerk ist vielleicht voll. Kopieren Sie die Dateien, löschen Sie sie und speichern Sie noch einmal. |
| Die Sprache wechselt nicht | Kopieren Sie `STATIO.LNG` noch einmal, werfen Sie das Laufwerk aus und starten Sie neu |
| Die Berührung trifft daneben | Einstellungen, TOUCH, KALIBRIEREN (Abschnitt 11). Bis dahin den Knopf benutzen. Er kann alles. |
| Der Knopf läuft verkehrt herum | EINSTELLUNGEN, KNOPFRICHTUNG |
| Der Akku zeigt zwei Striche | Kein Messwert. Das Gerät arbeitet trotzdem. Starten Sie es neu. |
| Das Gerät startet nach einem Update nicht | Kopieren Sie die Datei noch einmal wie in Abschnitt 2, oder gehen Sie zurück zur Werksfirmware |

Kommen Sie nicht weiter? Öffnen Sie ein [Issue](https://github.com/STATIO-OS/STATIO-VNA/issues). Nennen Sie die Version, die Zeile HARDWARE-PRÜFUNG, was Sie angeschlossen haben, was Sie getan und was Sie gesehen haben. Am meisten hilft ein Foto des Bildschirms.

## 14. Bekannte Grenzen in 1.5.0

| Grenze | Was Sie tun können |
|---|---|
| Die normalen Bereiche decken den KABELTEST nicht ab, außer bei sehr großen Spannen | DIESER SWEEP kalibrieren (Abschnitt 7) |
| Am Ende eines Scans von VHF/UHF oder DIENSTE steht OHNE KAL | Öffnen Sie das Band im ANTENNENTEST und lesen Sie die Anzeige dort |
| NUR DIESES BAND speichert immer nur ein Band | Nehmen Sie HF GESAMT oder einen anderen vollen Bereich für mehrere Bänder |
| PROTOKOLL zeigt neun Namen und keine Einzelheiten | Lesen Sie die Dateien am Computer |
| EIGENER BEREICH und DIESER SWEEP teilen sich einen Speicherplatz | Erhalten bleibt, was Sie zuletzt gemacht haben |
| 101 oder 201 Punkte auf dem Bildschirm | Den Sweep für Details enger wählen oder bis zu 1001 Punkte über USB auslesen (Abschnitt 15) |
| Über 810 MHz ist das Signal schwächer, und die Werte werden noch mit der Werksfirmware verglichen | Nehmen Sie sie als Anhaltspunkt |
| Kalibrierungen und Dateien haben kein Datum | Machen Sie sich Notizen |

## 15. Nachschlagen

### SWR in einfachen Zahlen

| SWR | Rückflussdämpfung | Reflektierte Leistung | In der Praxis |
|---|---|---|---|
| 1.0 | Über 40 dB | 0% | Perfekte Anpassung. Das schafft nur eine Last. |
| 1.2 | 20.8 dB | 0.8% | Hervorragend |
| 1.5 | 14.0 dB | 4% | Gut. Kein Grund, weiter abzugleichen. |
| 2.0 | 9.5 dB | 11% | Brauchbar. Manche Funkgeräte regeln etwa hier die Leistung zurück. |
| 3.0 | 6.0 dB | 25% | Tuner verwenden oder die Antenne verbessern |
| 5.0 | 3.5 dB | 44% | Die Antenne in Ordnung bringen |
| 10 | 1.7 dB | 67% | Etwas ist defekt |

**Rückflussdämpfung: Eine größere Zahl ist eine bessere Anpassung.** Sie sagt, wie weit die Reflexion unter dem gesendeten Signal liegt. Bei 20 dB kommt sehr wenig zurück. Bei 2 dB kommt das meiste zurück.

### Bänder

| Gruppe | Bänder |
|---|---|
| HF | 160M 1.8 bis 2.0, 80M 3.5 bis 4.0, 60M 5.3305 bis 5.4065, 40M 7.0 bis 7.3, 30M 10.1 bis 10.15, 20M 14.0 bis 14.35, 17M 18.068 bis 18.168, 15M 21.0 bis 21.45, 12M 24.89 bis 24.99, 10M 28.0 bis 29.7, 6M 50 bis 54 |
| VHF/UHF | 2M 144 bis 148, 1.25M 222 bis 225, 70CM 420 bis 450, 33CM 902 bis 928, 23CM 1240 bis 1300 |
| DIENSTE | CB 26.965 bis 27.405, AIR 118 bis 137, MURS 151.82 bis 154.6, MARINE 156 bis 162.025, GMRS 462.55 bis 467.725 |
| LORA | 433.05 bis 434.79, 863 bis 870, 902 bis 928 |

*In MHz. Das sind Messbereiche, keine Sendeerlaubnis. Beachten Sie die Vorschriften Ihres Landes.*

### Kabeltypen

> **Nur zur Orientierung.** Das sind typische Werte. Den wahren Wert nennt der Hersteller des Kabels für die genaue Typennummer auf dem Mantel. Kabel mit demselben Handelsnamen können abweichen, vor allem RG-8X.

| Typ | Verkürzungsfaktor |
|---|---|
| RG-58, RG-213 | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

Das Gerät verwendet dieselben Werte für die Einstellung KABEL. Weicht der Wert des Herstellers ab, gilt: richtige Entfernung = Messwert x Wert des Herstellers / Wert in dieser Tabelle.

### Grenzen

| | |
|---|---|
| Frequenz | 50 kHz bis 1350 MHz |
| Punkte | 101 oder 201 auf dem Bildschirm, bis zu **1001** mit dem USB-Befehl `scan` |
| Spanne im KABELTEST | 5 bis 200 m |
| Elementlänge | 1 cm bis 200 m |
| Gespeicherte Kalibrierungen | Sechs: vier Bereiche, dieses Band und dieser Sweep oder ein eigener Bereich |

### USB-Konsole

Normal eingeschaltet und mit angeschlossenem USB meldet sich das Gerät als serielle Schnittstelle. Die nützlichsten Befehle:

| Befehl | Antwort |
|---|---|
| `version` | Die Firmwareversion |
| `info` | Das Gerät und sein Bereich |
| `vbat` | Der Akku in Millivolt |
| `scan {start Hz} {stop Hz} [points] [outmask]` | Ein Sweep. Addieren Sie die outmask-Zahlen: 1 Frequenz, 2 S11, 4 S21. Für alle drei 7. Ohne outmask wird gemessen, aber nichts gesendet. |

Zum Beispiel sendet `scan 14000000 14350000 101 3` 101 Zeilen mit Frequenz und S11 für 20 Meter.

Für die feinste Auflösung verlangen Sie 1001: `scan 14000000 14350000 1001 3`. Jede Zahl von 1 bis 1001 geht, egal was bei MESSPUNKTE eingestellt ist. Das Gerät misst jeweils 101 Punkte, 1001 Punkte dauern also etwa zehnmal so lange wie 101.

### Begriffe

| Begriff | Bedeutung |
|---|---|
| S11 | Der Teil des Signals, der aus Port 1 wieder herauskommt |
| S21 | Der Teil, der von Port 1 zu Port 2 gelangt |
| SWR | Wie gut die Anpassung ist. 1 ist perfekt. |
| Rückflussdämpfung (RL) | Dasselbe in dB. Größer ist besser. |
| R, X | Wirk- und Blindwiderstand. Zusammen sind sie die Impedanz. +j ist induktiv, -j ist kapazitiv. |
| Dip | Die Frequenz mit dem niedrigsten SWR |
| Standard | Offen, Kurzschluss oder Last zum Kalibrieren |
| Durchgang | Eine direkte Verbindung von Port 1 zu Port 2 |
| Verkürzungsfaktor | Wie schnell ein Signal im Kabel läuft, verglichen mit Licht |
| Harmonische | Ein Vielfaches des Signals, das das Gerät erzeugt. Damit erreicht es höhere Frequenzen. |

<div class="card">

## 16. Kurzkarte

**Knopf:** drehen = bewegen · drücken = wählen · 1 s halten = zurück · 2.5 s halten = Startbildschirm · doppelt drücken = anhalten

**Immer**

1. Funkgerät von der Leitung. Statische Ladung ableiten.
2. Am Kabelende kalibrieren: offen, Kurzschluss, Last.
3. Prüfen: Die Last zeigt nahe 1.00.
4. Anschließen und messen. Oben muss KAL stehen, ohne das Feld HALT.

| Aufgabe | Öffnen | So ist es gut |
|---|---|---|
| Ist diese Antenne gut? | ANTENNE, BAND wählen | Grünes Feld OK, Dip nahe am Ziel |
| Auf welchen Bändern ist sie gut? | BANDSCAN | Lange Balken, hohe Prozentzahl |
| Wo ist das Kabel defekt? | KABEL, Ansicht DTF, fernes Ende offen | Eine Spitze bei der Kabellänge |
| Wie viel verliert es? | KABEL, Ansicht DÄMPFUNG, fernes Ende offen | Eine glatte Kurve nahe am Datenblatt |
| Funktioniert der Filter? | FILTERTEST | Nahe 0 dB, wo er durchlassen soll |

| Sie sehen | Denken Sie an |
|---|---|
| OHNE KAL | Kalibrieren |
| KEINE LAST | Nicht angeschlossen oder unterbrochen |
| KURZ | Lose Litze oder Wasser |
| FLACHER VERLAUF | Kunstlast oder eine sehr verlustreiche Leitung |
| HALT | Angehalten. Doppelt drücken. |

</div>

---

STATIO VNA ist freie Software unter GPL-3.0 und baut auf NanoVNA-F von BH5HNU auf, mit Dank an Leon Huang bei DeepElec. Anthony "K4DIA" Pelfanio.
