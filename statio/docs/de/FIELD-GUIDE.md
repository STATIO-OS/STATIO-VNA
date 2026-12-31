# DeepVNA 101 Praxisleitfaden

Was Sie sehen sollten, wann Sie es sehen sollten und was es bedeutet, wenn nicht.

Dieser Leitfaden ist für alle, die ein DeepVNA 101 besitzen, mit der **Werksfirmware** oder mit **STATIO VNA**. Die Messungen sind dieselben. Nur die Tasten sind anders, deshalb zeigt jede Aufgabe beide Wege.

**Zu den Schritten mit der Werksfirmware.** Die Menünamen stammen aus dem Handbuch von DeepElec und aus dem veröffentlichten Quellcode von NanoVNA-F, aus dem das DeepVNA 101 entstand. Sie stehen hier auf Englisch. Werksversionen unterscheiden sich, bei Ihnen kann ein Punkt also anders heißen oder in einem anderen Menü stehen. Stimmt etwas nicht mit Ihrem Bildschirm überein, folgen Sie für die Taste dem Handbuch von DeepElec und für das Ergebnis diesem Leitfaden.

STATIO VNA hat ein eigenes vollständiges [Benutzerhandbuch](USER-MANUAL.md).

*Übersetzung des englischen Leitfadens. Bei Abweichungen gilt die englische Fassung. Wenn Sie einen Fehler finden, melden Sie ihn bitte unter [Issues](https://github.com/STATIO-OS/STATIO-VNA/issues).*

## Inhalt

1. [Welche Firmware habe ich?](#1-welche-firmware-habe-ich)
2. [Die vier Bilder, die Sie kennen sollten](#2-die-vier-bilder-die-sie-kennen-sollten)
3. [Zurechtfinden in der Werksfirmware](#3-zurechtfinden-in-der-werksfirmware)
4. [Vor jeder Messung](#4-vor-jeder-messung)
5. [Kalibrieren und prüfen](#5-kalibrieren-und-prüfen)
6. [Aufgabe: eine Antenne prüfen](#6-aufgabe-eine-antenne-prüfen)
7. [Aufgabe: eine Antenne abgleichen](#7-aufgabe-eine-antenne-abgleichen)
8. [Aufgabe: ein Koaxkabel prüfen](#8-aufgabe-ein-koaxkabel-prüfen)
9. [Aufgabe: eine Kunstlast prüfen](#9-aufgabe-eine-kunstlast-prüfen)
10. [Aufgabe: einen Filter prüfen](#10-aufgabe-einen-filter-prüfen)
11. [Wenn etwas falsch aussieht](#11-wenn-etwas-falsch-aussieht)
12. [Antennenprotokoll](#12-antennenprotokoll)
13. [Taschenkarte](#13-taschenkarte)

---

## 1. Welche Firmware habe ich?

Schalten Sie ein und sehen Sie sich den ersten Bildschirm nach dem Startbild an.

| Sie sehen | Sie haben |
|---|---|
| Sofort ein Diagramm mit mehreren Kurven | Werksfirmware |
| Sechs große Kacheln: ANTENNE, KABEL, BANDSCAN, ANALYSE, KALIBRIEREN, FILTERTEST | STATIO VNA |

Beide werden auf dieselbe Weise installiert, und Sie können hin und her wechseln. Für diesen Leitfaden geht jede von beiden.

## 2. Die vier Bilder, die Sie kennen sollten

Lernen Sie diese vier, und Sie erkennen auf einen Blick, ob ein Messwert Sinn ergibt. Sie gelten für jeden Analysator.

![Die vier Bilder, die Sie kennen sollten](images/manual/known-pictures.png)

| An Port 1 | SWR | Rückflussdämpfung (LOGMAG) | Smith-Diagramm |
|---|---|---|---|
| **Nichts oder offen** | Über den oberen Rand hinaus | Flach bei 0 dB | Ein Punkt ganz **rechts** |
| **Ein Kurzschluss** | Über den oberen Rand hinaus | Flach bei 0 dB | Ein Punkt ganz **links** |
| **Eine 50-Ohm-Last** | Flach, sehr nahe an 1 | Flach, weit unten, oft -35 dB oder tiefer | Ein Punkt in der **Mitte** |
| **Eine Antenne** | Ein Tal | Eine Kerbe | Eine Kurve, die nahe an der Mitte vorbeiläuft |

Daraus folgt zweierlei:

- **Offen und Kurzschluss sehen im SWR-Diagramm gleich aus.** Nur das Smith-Diagramm oder die Worte auf dem STATIO-Bildschirm unterscheiden sie.
- **Mit einem Stück Kabel dazwischen werden die Punkte für offen und Kurzschluss zu einem Bogen** am äußeren Rand. Das ist das Kabel und ganz normal.

## 3. Zurechtfinden in der Werksfirmware

### Das Menü öffnen

Drücken Sie den Drehknopf oder tippen Sie auf die rechte Seite des Diagramms. Drehen Sie, um durch das Menü zu gehen, und drücken Sie, um zu wählen, oder tippen Sie auf den Eintrag. BACK geht eine Ebene höher.

### Wo was zu finden ist

| Dafür | Suchen Sie unter | Einträge |
|---|---|---|
| Frequenzen einstellen | STIMULUS | START, STOP, CENTER, SPAN |
| Sweep anhalten | STIMULUS | PAUSE SWEEP |
| Wählen, was eine Kurve zeigt | DISPLAY, FORMAT | LOGMAG, PHASE, DELAY, SMITH, SWR und mehr |
| S11 oder S21 für eine Kurve wählen | DISPLAY, CHANNEL | S11 REFLECT, S21 THROUGH |
| Kurven ein- oder ausblenden | DISPLAY, TRACE | TRACE 0 bis TRACE 3 |
| Senkrechte Skala ändern | DISPLAY, SCALE | SCALE/DIV, REFERENCE POSITION |
| Marker ein- oder ausblenden | MARKER | SELECT MARKER, 1 bis 4 |
| Auf einen Marker zoomen | MARKER | START, STOP, CENTER, SPAN, jeweils mit einem Pfeil |
| Kalibrieren | CAL | CALIBRATE, RESET, CORRECTION |
| Kalibrierung speichern und laden | RECALL/SAVE oder in CAL | SAVE 0 bis 4, RECALL 0 bis 4 |
| Touchscreen einstellen, Sprache ändern | DISPLAY oder CONFIG | TOUCH CAL, LANGSET |

FORMAT, SCALE und CHANNEL ändern nur die **aktive Kurve**. Nach dem Handbuch von DeepElec ist das die Kurve, deren Name farbig hinterlegt ist. Ändert sich die falsche Linie, wählen Sie zuerst die Kurve.

### Die Buchstaben am linken Rand

Diese kleinen Buchstaben sind das einzige Zeichen, dass eine Kalibrierung aktiv ist.

| Buchstaben | Bedeutung |
|---|---|
| **C0** bis **C4** | Die Kalibrierung aus diesem Speicherplatz ist aktiv, im Bereich, für den sie gemacht wurde |
| **c0** bis **c4**, kleines c | Der Speicherplatz ist aktiv, aber der Bereich wurde geändert. Werte zwischen den Punkten sind geschätzt. |
| **C\*** | Eine Kalibrierung ist aktiv, aber geändert oder nicht gespeichert |
| **D R S T X** | Die angewendeten Korrekturen. D, R und S kommen von offen, Kurzschluss und Last. T kommt vom Durchgang, X von der Isolation. |
| **Nichts** | Keine Kalibrierung. Trauen Sie den Zahlen nicht. |

STATIO VNA sagt es oben in Worten: KAL und der Name des Bereichs, oder OHNE KAL.

### Ein aufgeräumter Bildschirm für Antennen

Der Startbildschirm des Werks zeigt mehr, als Sie für eine Antenne brauchen. So räumen Sie ihn auf:

1. DISPLAY, TRACE: Schalten Sie alle Kurven bis auf eine aus.
2. DISPLAY, CHANNEL: S11 REFLECT.
3. DISPLAY, FORMAT: SWR.

**Sie sollten** genau eine Linie sehen. Ist nichts angeschlossen, liegt sie am oberen Rand.

## 4. Vor jeder Messung

| Prüfen | Warum |
|---|---|
| Das Funkgerät ist von der Leitung getrennt | Senden in den Analysator zerstört ihn |
| Innenleiter und Schirm der Leitung wurden kurz verbunden | Statische Ladung kann Port 1 beschädigen |
| Kein Gewitter in der Nähe | Dann niemals eine Außenantenne anschließen |
| Die Stecker sind handfest. Die Mutter drehen, nicht das Teil. | Lockere Stecker sind die häufigste Ursache für seltsame Messwerte |
| Der Akku ist geladen | |
| Sie wissen, welchen Frequenzbereich Sie brauchen | Sie kalibrieren für diesen Bereich |

## 5. Kalibrieren und prüfen

**Stellen Sie zuerst den Frequenzbereich ein, dann kalibrieren Sie.** Kalibrieren Sie an der Stelle, an der Antenne oder Kabel angeschlossen wird: am Ende Ihres kurzen Kabels, falls Sie eines nutzen.

| Schritt | Werksfirmware | STATIO VNA | Das sollten Sie sehen |
|---|---|---|---|
| Bereich wählen | STIMULUS, START und STOP | KALIBRIEREN, einen Bereich wählen | |
| Alte löschen | CAL, RESET | Nicht nötig | Werk: Die Buchstaben links verschwinden |
| Beginnen | CAL, CALIBRATE | Auf den Bereich drücken oder zweimal tippen | STATIO warnt, wenn der Bereich Ihren letzten Sweep nicht abdeckt |
| Offen an Port 1 | 3 Sekunden warten. OPEN. | Drücken | Werk: Die Markierung springt zum nächsten Eintrag. STATIO: fragt nach dem nächsten Teil. |
| Kurzschluss an Port 1 | 3 Sekunden warten. SHORT. | Drücken | Dasselbe |
| Last an Port 1 | 3 Sekunden warten. LOAD. | Drücken | Dasselbe. STATIO ist hier mit einem grünen Haken fertig. |
| Isolation, nur für S21 | Last an Port 1 und Port 2, oder Port 2 frei. ISOLN. | MIT ISOLATION vor dem Start auf JA | |
| Durchgang, nur für S21 | Kabel von Port 1 zu Port 2. THRU. | DURCHGANG auf JA, bevor Sie beginnen | |
| Speichern | DONE, dann SAVE 0 bis 4 | Automatisch | Werk: Links erscheinen Buchstaben wie C0 D R S |

Die Werksfirmware nimmt an, was am Port sitzt, auch das falsche Teil, und warnt nicht. STATIO VNA prüft Kurzschluss und Last. **Keine von beiden kann den Offen-Standard für Sie prüfen.**

### Jedes Mal prüfen

| Das tun Sie | Das sollten Sie sehen | Wenn nicht |
|---|---|---|
| Last aufgeschraubt lassen | SWR sehr nahe 1.00. Der Smith-Punkt liegt in der Mitte. | Neu kalibrieren |
| Last abnehmen | Das SWR geht über den oberen Rand. Der Punkt springt nach rechts. | Neu kalibrieren |
| Kurzschluss aufschrauben | Das SWR geht über den oberen Rand. Der Punkt springt nach links. | Neu kalibrieren |

Stimmen alle drei, glauben Sie dem Gerät. Ist eines falsch, messen Sie noch nichts.

## 6. Aufgabe: eine Antenne prüfen

| Schritt | Werksfirmware | STATIO VNA |
|---|---|---|
| 1 | START und STOP etwas breiter als das Band einstellen. Für 20 Meter 13.8 bis 14.6 MHz. | ANTENNE, dann BAND |
| 2 | Links auf die C-Buchstaben achten | Oben auf KAL achten |
| 3 | Antenne an Port 1 anschließen | Dasselbe |
| 4 | Einen Marker einschalten. Mit dem Knopf auf den tiefsten Punkt drehen. | Der Dip ist schon markiert |
| 5 | SWR und Frequenz am Marker ablesen | Die große Zahl und das Feld OK oder FEHLER <= ablesen |

![Aufgabe: eine Antenne prüfen](images/manual/callout-antenna.png)

*STATIO VNA. In der Werksfirmware sehen Sie dasselbe Tal, ohne getöntes Band und ohne Urteil.*

### Was die Form sagt

| Sie sehen | Es bedeutet |
|---|---|
| Ein Tal im Band, der Boden unter 1.5 | Eine gute Antenne, abgestimmt, wo Sie sie haben wollen |
| Ein Tal, aber bei zu niedriger Frequenz | Die Antenne ist zu lang |
| Ein Tal, aber bei zu hoher Frequenz | Die Antenne ist zu kurz |
| Ein Tal an der richtigen Stelle, der Boden über 2 | Länge richtig, Impedanz falsch. Prüfen Sie Speisepunkt, Balun, Radiale und Höhe. |
| Ein sehr schmales Tal | Normal bei einer kurzen oder verlängerten Antenne, etwa einem Mobilstrahler |
| Mehrere Täler | Normal bei einer Mehrbandantenne |
| Kein Tal, überall hohes SWR | Nichts angeschlossen, Unterbrechung, Kurzschluss oder das falsche Band |
| Kein Tal, überall niedriges SWR | Eine Kunstlast, oder eine Leitung mit so viel Dämpfung, dass sie die Antenne verdeckt |
| Regelmäßige Wellen in der Kurve | Eine lange Leitung mit Fehlanpassung am Ende, oder ein schlechter Stecker in der Leitung |

### Ist dieses SWR gut genug?

| SWR | Rückflussdämpfung | Reflektierte Leistung | Was tun |
|---|---|---|---|
| 1.5 oder weniger | 14 dB oder mehr | 4% oder weniger | Aufhören. Sie sind fertig. |
| 2.0 | 9.5 dB | 11% | Für die meisten Funkgeräte in Ordnung |
| 3.0 | 6.0 dB | 25% | Tuner verwenden oder an der Antenne arbeiten |
| Über 5 | Unter 3.5 dB | Über 44% | Zuerst den Fehler finden |

**Rückflussdämpfung: Eine größere Zahl ist eine bessere Anpassung.** Sie sagt, wie weit die Reflexion unter dem gesendeten Signal liegt.

**Die Leitung kann Sie täuschen.** Durch die Dämpfung im Koaxkabel sieht das SWR am Funkgerät besser aus als an der Antenne. Sieht eine Antenne gut aus, funktioniert aber schlecht, prüfen Sie das Kabel (Abschnitt 8) oder messen Sie am Speisepunkt.

## 7. Aufgabe: eine Antenne abgleichen

1. Messen Sie die Antenne wie in Abschnitt 6. Schreiben Sie den Dip auf.
2. Berechnen Sie die Änderung für einen einfachen Draht oder Stab:

   **neue Länge = alte Länge x Frequenz am Dip / gewünschte Frequenz**

3. Ändern Sie etwa die Hälfte davon. Bringen Sie die Antenne wieder an ihren Platz, treten Sie zurück und messen Sie neu.
4. Wiederholen Sie das, bis der Dip dort ist, wo Sie ihn haben wollen.

**Beispiel.** Jeder Schenkel eines Dipols ist 5.00 m lang. Der Dip liegt bei 14.000 MHz, Sie wollen ihn bei 14.250. Die neue Länge ist 5.00 x 14.000 / 14.250 = 4.91 m, also muss jeder Schenkel etwa 9 cm kürzer werden. Kürzen Sie zuerst jeden Schenkel um 4 bis 5 cm und messen Sie.

In STATIO VNA rechnet das die Ansicht KÜRZEN im ANTENNENTEST für Sie aus.

| Das sollten Sie sehen | Wenn nicht |
|---|---|
| Der Dip wandert nach **oben**, wenn Sie kürzen | Sie haben gemessen, bevor die Antenne wieder an ihrem Platz war, oder dieser Teil bestimmt dieses Band nicht |
| Der Dip wandert nach **unten**, wenn Sie verlängern | Dasselbe |
| Der Dip wandert etwa so weit wie berechnet | Verlängerungsspulen und Metall in der Nähe verfälschen die Rechnung. Machen Sie kleinere Schritte. |

Legen Sie den Draht erst auf sich selbst zurück, bevor Sie ihn abschneiden. Umlegen können Sie jederzeit rückgängig machen.

## 8. Aufgabe: ein Koaxkabel prüfen

### Schnelltest

Kalibrieren Sie und schließen Sie das nahe Kabelende an Port 1 an. Machen Sie dann am fernen Ende nacheinander Folgendes.

| Am fernen Ende | Das sollten Sie sehen | Wenn nicht |
|---|---|---|
| Eine 50-Ohm-Last | SWR im ganzen Bereich nahe 1 | Schlechter Stecker, beschädigtes Kabel oder kein 50-Ohm-Kabel |
| Nichts | Hohes SWR. Im Smith-Diagramm ein Bogen oder Kreise nahe am äußeren Rand. | Läuft die Kurve spiralförmig zur Mitte, hat das Kabel hohe Verluste |
| Jeden Stecker bewegen | Die Kurve bewegt sich nicht | Ein schlechter Stecker. Neu montieren. |

### Länge oder Unterbrechung finden, mit jeder Firmware

Das geht, weil ein offenes Kabel bei einer genau bestimmten Frequenz wie ein Kurzschluss aussieht.

1. Kalibrieren Sie an Port 1. Beginnen Sie bei der tiefsten Frequenz des Geräts oder bei 1 MHz.
2. Schließen Sie das Kabel an, das ferne Ende **offen**.
3. Stellen Sie FORMAT auf SMITH. In STATIO VNA ist das ANALYSE, FORMAT.
4. Suchen Sie von der tiefsten Frequenz aus die **erste** Stelle, an der die Kurve das **linke** Ende des Diagramms erreicht. Dort sind Wirk- und Blindwiderstand beide nahe null.
5. Lesen Sie diese Frequenz mit einem Marker ab.

**Länge in Metern = 75 x Verkürzungsfaktor / Frequenz in MHz**

**Länge in Fuß = 246 x Verkürzungsfaktor / Frequenz in MHz**

**Beispiel.** Ein RG-58-Kabel, Verkürzungsfaktor 0.66, erreicht die linke Seite zuerst bei 2.70 MHz. 75 x 0.66 / 2.70 = 18.3 Meter. Wissen Sie, dass das Kabel 30 Meter lang ist, ist es bei etwa 18 unterbrochen.

> **Nur zur Orientierung.** Das sind typische Werte. Den wahren Wert nennt der Hersteller des Kabels für die genaue Typennummer auf dem Mantel. Kabel mit demselben Handelsnamen können abweichen, vor allem RG-8X.

| Kabel | Verkürzungsfaktor |
|---|---|
| RG-58, RG-213, Volldielektrikum | 0.66 |
| RG-316 | 0.695 |
| RG-8X | 0.78 |
| LMR-240 | 0.84 |
| LMR-400 | 0.85 |
| 1/2 Heliax | 0.88 |

### Den Fehler mit STATIO VNA finden

KABEL zeigt unten die Entfernung und zeichnet an jedem Fehler eine Spitze.

![Den Fehler mit STATIO VNA finden](images/manual/callout-cable.png)

*Nummer 6 ist eine schlechte Verbindung bei 7.4 Metern. Nummer 7 ist das offene ferne Ende. Ein gutes Kabel zeigt nur das ferne Ende.*

### Die Dämpfung messen

1. Lassen Sie das ferne Ende offen oder kurzgeschlossen.
2. **Werk:** FORMAT, LOGMAG bei S11. Lesen Sie die dB bei Ihrer Frequenz ab und **teilen Sie durch zwei**. Das Signal lief durch das Kabel hin und zurück und hat zweimal verloren.
3. **STATIO VNA:** KABEL, ANSICHT, DÄMPFUNG. Hier ist schon geteilt.

**Beispiel.** S11 zeigt -2.2 dB bei 14 MHz. Die Dämpfung ist 1.1 dB.

Typische Dämpfung für ein Kabel in gutem Zustand, 30 Meter (100 Fuß) bei 14 MHz:

| Kabel | Etwa |
|---|---|
| RG-316 | 3 dB |
| RG-58 | 1.7 dB |
| RG-8X | 1.2 dB |
| LMR-240 | 0.9 dB |
| RG-213 | 0.8 dB |
| LMR-400 | 0.5 dB |

*Runde Zahlen zur Orientierung. Für ein sicheres Urteil über ein Kabel nehmen Sie das Datenblatt des Herstellers. Bei höheren Frequenzen ist die Dämpfung größer.*

Messen Sie viel mehr als das, ist das Kabel nass, alt oder nicht das, was auf dem Etikett steht.

## 9. Aufgabe: eine Kunstlast prüfen

1. Kalibrieren Sie über den Bereich, in dem Sie sie nutzen wollen.
2. Schließen Sie die Kunstlast an Port 1 an.

| Das sollten Sie sehen | Wenn nicht |
|---|---|
| Eine flache Linie, SWR auf HF unter 1.2 | Ein Tal oder ein Anstieg heißt, dass die Last bei dieser Frequenz nicht gut ist |
| Auf VHF und UHF steigt es oft langsam | Normal. Nutzen Sie die Last nur dort, wo das SWR niedrig bleibt. |
| STATIO zeigt FLACHER VERLAUF, wenn das SWR nahe 1 liegt | Richtig für eine Kunstlast |

Lassen Sie eine Kunstlast abkühlen, bevor Sie sie anschließen.

## 10. Aufgabe: einen Filter prüfen

1. Stellen Sie einen Bereich ein, der den Filter abdeckt, mit Platz auf beiden Seiten.
2. Kalibrieren Sie mit dem Durchgangsschritt.
3. Verbinden Sie die beiden Kabel direkt.
4. Setzen Sie den Filter dazwischen.

| Schritt | Werksfirmware | STATIO VNA |
|---|---|---|
| S21 anzeigen | CHANNEL, S21 THROUGH. FORMAT, LOGMAG. | FILTERTEST auf dem Startbildschirm, dann START MHZ und STOPP MHZ. Er nennt den Filtertyp und die Grenzen. Oder ANALYSE, MESSUNG. |

| Wann | Das sollten Sie sehen |
|---|---|
| Kabel direkt verbunden | Eine flache Linie bei 0 dB |
| Filter eingesetzt | Nahe 0 dB, wo er durchlassen soll, und weit unten, wo er sperren soll |

![Aufgabe: einen Filter prüfen](images/manual/na-s21.png)

*Ein Bandpass für 2 Meter auf STATIO VNA. Oben ist die Kurve flach und nahe 0 dB, an den Seiten fällt sie ab.*

Der tiefste Wert, den Sie ohne etwas zwischen den Ports bekommen, ist das Tiefste, was das Gerät sehen kann. Sperrt ein Filter besser als das, wird es nicht angezeigt.

**Schließen Sie nie einen Sender oder einen Verstärkerausgang direkt an Port 2 an.**

## 11. Wenn etwas falsch aussieht

Fangen Sie oben an. Hören Sie beim ersten Punkt auf, der es behebt.

1. **Ist er angehalten?** Werk: PAUSE SWEEP prüfen. STATIO: nach HALT suchen.
2. **Ist für diesen Bereich kalibriert?** Werk: ein großes C und eine Zahl links. STATIO: KAL oben.
3. **Zeigt die Last nahe 1?** Aufschrauben und ansehen. Wenn nicht, neu kalibrieren.
4. **Sind alle Stecker fest?** Beobachten Sie die Kurve, während Sie jeden bewegen.
5. **Ist es der richtige Bereich?** Der Dip liegt vielleicht außerhalb. Messen Sie breiter.
6. **Ist es das Kabel?** Schließen Sie die Antenne mit einem anderen an.
7. **Ist ein Sender in der Nähe?** Rundfunksender und andere Funkgeräte gelangen in eine große Antenne und lassen die Kurve springen.

| Sie sehen | Wahrscheinliche Ursache |
|---|---|
| Die Kurve bewegt sich, wenn Sie das Koaxkabel berühren | Strom auf der Außenseite des Kabels. Setzen Sie eine Mantelwellensperre an den Speisepunkt. |
| Die Kurve hat Zacken oder springt | Ein starkes Signal in der Nähe oder ein lockerer Stecker |
| Die Kurve wird auf UHF unruhig | Normal. Je höher, desto weniger Signal hat das Gerät. |
| Die beiden Firmwares weichen zwischen 810 und 900 MHz etwas ab | Das ist zu erwarten. Sie wechseln an verschiedenen Stellen auf ein schwächeres Signal. |
| Rückflussdämpfung über 0 dB oder ein unsinniges SWR | Die Kalibrierung ist falsch oder gilt für einen anderen Bereich |
| Auf dem Werksbildschirm ändert sich die falsche Linie | Eine andere Kurve ist aktiv |

## 12. Antennenprotokoll

Messen Sie, wenn die Antenne neu ist und funktioniert. Verhält sie sich später anders, sehen Sie, was sich geändert hat. Drucken Sie diese Seite aus.

| | |
|---|---|
| Station oder Ort | |
| Antenne | |
| Höhe und Richtung | |
| Leitung: Typ und Länge | |
| Datum und Wetter | |
| Gemessen an (Funkgerät oder Speisepunkt) | |

| Band | Dip, MHz | SWR am Dip | SWR, unteres Ende | SWR, oberes Ende | Datei |
|---|---|---|---|---|---|
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |
| | | | | | |

| Leitung | Messwert |
|---|---|
| Gemessene Länge | |
| Dämpfung, und bei welcher Frequenz | |
| Fehler, und in welcher Entfernung | |

<div class="card">

## 13. Taschenkarte

**1. Sicher.** Funkgerät ab. Statische Ladung ab. Kein Gewitter.

**2. Kalibrieren.** Bereich einstellen. Offen, Kurzschluss, Last, am Ende des kurzen Kabels.

**3. Prüfen.**

| Am Port | SWR | Smith-Punkt |
|---|---|---|
| Last | Nahe 1 | Mitte |
| Offen | Über den Rand | Rechts |
| Kurzschluss | Über den Rand | Links |

**4. Messen.**

| Sie sehen | Es bedeutet |
|---|---|
| Dip bei zu niedriger Frequenz | Zu lang |
| Dip bei zu hoher Frequenz | Zu kurz |
| Richtige Stelle, nicht tief | Speisepunkt, Balun oder Radiale |
| Überall hoch | Unterbrechung, Kurzschluss oder falsches Band |
| Überall niedrig | Kunstlast oder verlustreiche Leitung |

**5. Zahlen.** SWR 1.5 ist gut. 2.0 ist brauchbar. 3.0 braucht einen Tuner.

**Kabel, fernes Ende offen:** Länge in Metern = 75 x Verkürzungsfaktor / erste MHz am linken Rand des Smith-Diagramms. Dämpfung = die Hälfte von S11 in dB.

**Kalibriert?** Werk: C und eine Zahl links. STATIO: KAL oben.

</div>

---

Geschrieben für Besitzer des DeepVNA 101 von Anthony "K4DIA" Pelfanio. Das DeepVNA 101 wird von DeepElec hergestellt. Dies ist kein Dokument von DeepElec.
