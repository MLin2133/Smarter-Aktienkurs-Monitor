#pragma once
#include <Arduino.h>

const char anleitung_text[] PROGMEM = R"rawliteral(
Smarter Aktien-Monitor Pro – Projektbeschreibung & Bedienungsanleitung

1. Funktionsbeschreibung
Der Smarter Aktien-Monitor Pro ist ein intelligentes, vollständig lokal im Heimnetz arbeitendes Börsenkurs-Display auf Basis eines Wemos D1 Mini (ESP8266) und eines 1,3-Zoll-OLED-Displays. Der Monitor ruft alle 5 Minuten die aktuellen Live-Kurse sowie die Tagesveränderung (%) für deine 3 hinterlegten Aktien (Standard: Siemens AG, Siemens Energy und Siemens Healthineers) wahlweise komplett ohne API-Key über Yahoo Finance oder über die kostenlose Finnhub-API ab, berechnet automatisch deinen aktuellen Depotwert samt Gewinn/Verlust, überwacht deine persönlichen Kauf- und Verkaufslimits und speichert alle Einstellungen, Ticker-Symbole, letzten Offline-Kurse sowie deine Depot-Buchführung dauerhaft im EEPROM.

1.0 Highlights & Ausstattung
- Zero-Code-Inbetriebnahme (Web-Setup-Assistent): Nach dem Flashen sind keinerlei Änderungen am Quellcode nötig – nach der WLAN-Verbindung startet automatisch ein geführter Einrichtungs-Assistent im Browser (http://aktien.local) zur Festlegung von Passwort, Kurs-Datenquelle (Yahoo Finance ohne Key oder Finnhub mit kostenlosem Key), deinen 3 Aktien-Symbolen und dem optionalen Push-Kanal.
- Lokale Bedienung (7 Menüseiten): Kontrastreiches 1,3-Zoll-OLED-Display (SH1106, um 180° gedreht) mit Drehgeber (Rotary Encoder), individueller Startgrafik (bootscreen.h) inklusive Euro-Symbol und Autoren-Monogramm, großer Kursanzeige, Watchlist aller 3 Aktien, Depotwert-Ansicht, Fokus-Aktienwahl, Kurs-Alarm, akustischem Feedback über einen Piezo-Buzzer sowie einer WS2812B-Status-LED (Grün = Kurs im Plus, Rot = Kurs im Minus, Blau = Warte auf Daten).
- Smartes Web-Dashboard (http://aktien.local): Live-Datum & Uhrzeit, farbcodierter Hauptkurs (Grün = Tagesgewinn, Rot = Tagesverlust), Gesamt-Depotwert inklusive Gewinn/Verlust in Euro und Prozent, Watchlist aller 3 Aktien mit Trend-Anzeige (+ / - / =), Depot-Buchführung für Käufe und Verkäufe mit automatischer Bestands- und Einstandskurs-Berechnung, 24h-SVG-Kursverlauf mit Tagestief und Tageshoch, CSV-/Excel-Export, JSON-Backup & Restore sowie passwortgeschützte Einstellungen für Fokus-Aktie, Datenquelle, Ticker-Symbole, Kauf-/Verkaufs-Alarme, ntfy-Kanal, ntfy-Server, Nachtruhe-Zeiten, NTP-Zeitserver, Passwort-Änderung, WLAN-/Werks-Reset, ESP-Neustart und direktem Browser-Firmware-Update (.bin).
- Flexible Push-Mitteilungen (ntfy.sh oder eigener ntfy-Server): Sofortige Benachrichtigung inklusive Signalton und LED-Blitz, sobald eine deiner 3 Aktien deinen eingestellten Kauf- (<) oder Verkaufskurs (>) erreicht.
- WLAN & kabellose Updates (OTA & Web-Updater): Integrierter WiFiManager (WLAN: Aktien-Setup / IP: 192.168.4.1), automatische Uhrzeit-Synchronisation (NTP) inklusive Nachtruhe (Standard: 22:00–07:00 Uhr) sowie kabellose Firmware-Updates sowohl direkt aus der Arduino IDE (ArduinoOTA) als auch per .bin-Upload direkt im Web-Dashboard.

1.1 Warum ein eigener Aktien-Monitor statt einer Smartphone-App? (Pro & Kontra)
Da sowohl dieses Projekt als auch Börsen-Apps auf dieselben Marktdaten zugreifen, sind die Kurse identisch – der Unterschied liegt im Alltagsnutzen:

Vorteile des eigenen Aktien-Monitors (Pros)
- Sofort im Blick (Zero-Click / Ambient Display): Ein kurzer Blick auf den Schreibtisch genügt – kein Smartphone entsperren, keine App öffnen und keine Werbung wegklicken.
- 100 % werbefrei & voller Datenschutz: Kostenlose Börsen-Apps blenden oft Werbung ein oder erstellen Nutzerprofile; dein Depot und deine Watchlist bleiben ausschließlich lokal im EEPROM deines ESP8266.
- Private Kurs-Alarme ohne Abo: Benachrichtigungen laufen wahlweise über einen eigenen lokalen ntfy-Server im Heimnetz oder über ntfy.sh (inklusive konfigurierbarer Nachtruhe, akustischem Signalton und LED-Signal direkt am Gerät).
- Volle Datenhoheit & Anpassbarkeit: Exportiere Watchlist und Transaktionen jederzeit offen als CSV- oder JSON-Datei und passe Ticker-Symbole, Farben oder Schwellenwerte jederzeit selbst an.

Nachteile gegenüber einer Broker-App (Kontras)
- Kein direkter Wertpapierhandel: Das Kaufen oder Verkaufen an der Börse erfolgt weiterhin über deinen Broker – der Monitor dient zur Überwachung und Buchführung.
- WLAN-Bindung: Der Monitor läuft im 2,4-GHz-WLAN (bzw. unterwegs über einen Smartphone-Hotspot) und benötigt ein 5V-USB-Netzteil (Stromkosten ca. 1–1,50 € pro Jahr).

2. Inbetriebnahme & Erste Einrichtung

Schritt 1: Firmware flashen & WLAN verbinden (WiFiManager)
1. Flashe die Datei Aktienkurs_Final.ino.bin auf deinen ESP8266.
2. Nach dem Start öffnet das Gerät automatisch für 3 Minuten (180 Sekunden) den WLAN-Hotspot „Aktien-Setup“ (erfolgt in dieser Zeit keine Eingabe, schließt sich das Portal automatisch).
3. Verbinde dich mit deinem Smartphone oder PC mit „Aktien-Setup“ (ohne Passwort), öffne im Browser http://192.168.4.1, tippe auf „Configure WiFi“, wähle dein 2,4-GHz-Heimnetz aus, gib das WLAN-Passwort ein und bestätige mit „Save“.

Schritt 2: Ersteinrichtung im Browser (Setup-Assistent)
1. Sobald der Monitor mit deinem WLAN verbunden ist, zeigt das OLED-Display den Hinweis „Ersteinrichtung: http://aktien.local“.
2. Öffne http://aktien.local (oder die auf Menüseite 7 angezeigte IP-Adresse) im Browser – es erscheint automatisch der Einrichtungs-Assistent:
   - Lege dein persönliches Admin- & OTA-Passwort fest (mindestens 4 Zeichen).
   - Wähle deine Datenquelle: „Yahoo Finance (Kostenlos, OHNE API-Key)“ oder „Finnhub.io (Kostenloser API-Key nötig)“.
   - Passe bei Bedarf die 3 Ticker-Symbole und Anzeigenamen an (voreingestellt: SIE.DE = Siemens AG, ENR.DE = Siemens Energy, SHL.DE = Siemens Health.). Hinweise zu 	Symbolen: Deutsche Xetra-Aktien enden auf .DE (z. B. ALV.DE, SAP.DE, BMW.DE), US-Aktien stehen ohne Zusatz (z. B. AAPL, MSFT, NVDA).
   - Optional: Trage deinen persönlichen ntfy-Kanalnamen (Topic) ein.
3. Klicke auf „Einrichtung abschließen & starten“ – alle Daten werden dauerhaft im EEPROM gespeichert, die aktuellen Kurse werden sofort geladen und das Web-Dashboard öffnet sich.

Schritt 3: Verhalten bei Stromausfall & Neustart
- Alle Einstellungen, Passwörter, Ticker-Symbole, Alarm-Schwellen, Bestände, Kaufkurse, die letzten abgerufenen Offline-Kurse sowie deine Transaktions-Historie bleiben dauerhaft im EEPROM erhalten.
- Bei kurzem Internet-Ausfall zeigt der Monitor automatisch die zuletzt gespeicherten Offline-Kurse an und blendet im Dashboard einen Warnhinweis ein. Der 24h-Kursverlauf füllt sich nach einem Neustart im 15-Minuten-Takt neu im Arbeitsspeicher (RAM).

Schritt 4: Smartphone-Benachrichtigungen (ntfy)
1. Öffne die kostenlose App ntfy (Android / iOS) auf deinem Smartphone.
2. Tippe auf + (Thema abonnieren) und wähle deinen Server (Standard: https://ntfy.sh oder deinen eigenen lokalen ntfy-Server).
3. Trage deinen im Setup gewählten Kanalnamen (Topic) ein und bestätige mit „Abonnieren“.

Schritt 5: Mobiler Betrieb über Smartphone-Hotspot (unterwegs)
1. Aktiviere am Smartphone im mobilen Hotspot die Option „2,4 GHz“ (bzw. beim iPhone „Kompatibilität maximieren“).
2. Wird das Gerät außerhalb deines Heimnetzes gestartet, öffnet es automatisch „Aktien-Setup“ (http://192.168.4.1). Wähle dort deinen Smartphone-Hotspot aus und speichere die Zugangsdaten (bei Rückkehr ins Heimnetz kannst du im Web-Dashboard auf „WLAN zurücksetzen“ klicken).

3. Bedienungsanleitung am Gerät (OLED & Drehgeber)
Beim Einschalten zeigt das Display für 3,5 Sekunden den Startbildschirm („SMARTER AKTIEN – MONITOR PRO“) mit Euro-Symbol und dem Autoren-Logo unten rechts. Nach 5 Minuten Inaktivität schaltet sich das Display automatisch ab – der erste Dreh oder Klick weckt es auf, zeigt für 1,5 Sekunden erneut den Startbildschirm und wechselt anschließend wieder auf die aktive Kursanzeige (ohne dabei versehentlich etwas zu verstellen).
Durch Drehen wechselst du zwischen den 7 Menü-Ansichten (oben links wird die aktuelle Uhrzeit und oben rechts das Datum eingeblendet):

1. TICKER-SYMBOL (z. B. SIE.DE – Hauptansicht):
   - Zeigt den aktuellen Kurs der gewählten Fokus-Aktie in großer Schrift sowie darunter die Tagesveränderung in Prozent und den Namen der Aktie. Ein Klick lädt sofort aktuelle Kurse nach.
2. WATCHLIST:
   - Zeigt alle 3 konfigurierten Aktien untereinander mit ihrem aktuellen Kurs und der Tagesrichtung (+ / -).
3. DEPOT-WERT:
   - Zeigt den aktuellen Gesamtwert deiner eingetragenen Aktienbestände in Euro sowie deinen gesamten Gewinn oder Verlust (G/V) gegenüber den Kaufkursen.
4. FOKUS-AKTIE:
   - Klick aktiviert den Bearbeitungsmodus, Drehen wechselt direkt zwischen deinen 3 Aktien, erneuter Klick speichert im EEPROM (bestimmt auch die Aktie für Startseite, 24h-Chart und Status-LED).
5. KURSALARM:
   - Klick aktiviert den Bearbeitungsmodus, Drehen verändert die Alarm-Schwelle der Fokus-Aktie in 1-Euro-Schritten, erneuter Klick speichert im EEPROM.
6. TÖNE:
   - Klick schaltet die akustischen Signale des Piezo-Buzzers dauerhaft AN oder AUS.
7. WLAN-INFO:
   - Zeigt die lokale Webadresse (http://aktien.local), die IP-Adresse, den Zeitpunkt der letzten API-Aktualisierung, die WLAN-Signalstärke in dBm inklusive 4-Ring-Fächersymbol sowie rechts ein Smartphone-Symbol mit Häkchen bei aktiver Browser-Verbindung.

4. Bedienung über das Web-Dashboard & OTA-Updates
Öffne im Browser http://aktien.local (oder die auf Seite 7 angezeigte IP-Adresse):
- Hauptkurs & Depotwert-Karte: Zeigt oben Live-Datum und Uhrzeit, den aktuellen Kurs der Fokus-Aktie (Grün bei Tagesplus, Rot bei Tagesminus) samt Euro-Icon, die Tagesveränderung in Prozent, den Zeitpunkt der letzten Aktualisierung sowie deinen Gesamt-Depotwert inklusive Gewinn/Verlust in Euro und Prozent.
- Meine 3 Watchlist-Aktien & CSV-Export: Listet deine 3 hinterlegten Aktien (die Fokus-Aktie ist mit ★ markiert) mit Symbol, aktuellem Bestand, eingestelltem Kauf-/Verkaufs-Alarm, aktuellem Kurs, Tagesveränderung in % und Kurzzeit-Trend (+ / - / =) auf. Über „Als CSV Datei speichern“ lädst du die aktuelle Watchlist als Excel-Tabelle (aktien_kurse.csv) herunter.
- Depot-Buchführung & Transaktionen: Erfasse Käufe und Verkäufe direkt über Aktie, Typ (Kauf/Verkauf), Stückzahl und Kurs (€) per Klick auf „Buchen!“ (ohne Passwortabfrage). Die letzten 50 Transaktionen werden dauerhaft im EEPROM gespeichert und aktualisieren automatisch deinen Bestand und durchschnittlichen Einstandskurs; einzelne Einträge lassen sich über ✕ oder die gesamte Liste über „Alle löschen“ (passwortgeschützt) entfernen, und über „CSV speichern“ lädst du alle Buchungen als depot_transaktionen.csv herunter.
- 24h-Kursverlauf (SVG-Chart): Ein Ringpuffer im Arbeitsspeicher (96 Werte im 15-Minuten-Takt) zeichnet ab mindestens 3 gültigen Messwerten den Tagesverlauf deiner Fokus-Aktie als SVG-Linie mit gelben Messpunkten, einem rot hervorgehobenen Punkt für den aktuellen Zeitpunkt sowie Tagestief und Tageshoch auf der Y-Achse.
- Passwortgeschützte Einstellungen:
  - Einstellungen entsperren: Alle Konfigurationsfelder sind durch dein im Setup festgelegtes Admin- / OTA-Passwort geschützt und werden erst nach Eingabe und Klick auf „Entsperren“ freigeschaltet.
  - Fokus-Aktie, Datenquelle, Ticker-Symbole & Alarme: Wechsle zwischen Yahoo Finance (ohne API-Key) und Finnhub.io (mit API-Key) und lege für jede der 3 Aktien das Ticker-Symbol, den Anzeigenamen, den Alarmpreis (€) sowie die Alarm-Richtung („Alarm < (Kauf)“ oder „Alarm > (Verkauf)“) fest.
  - ntfy-Kanal, ntfy-Server, Nachtruhe-Zeiten & NTP-Zeitserver: Passe Kanalname (Topic), ntfy-Server (z. B. http://ntfy.sh), Nachtruhe-Zeitraum (Standard: 22–7 Uhr) und NTP-Zeitserver (Standard: pool.ntp.org) jederzeit an.
  - Bedienung & Tests: Schalte Ton, Nachtruhe, ntfy-Push und Status-LED dauerhaft AN oder AUS, teste die Alarm-Melodie über „Test-Ton“, starte den Regenbogen-Durchlauf der WS2812B-LED über „LED-Test“, wecke das OLED-Display aus dem Standby auf oder lade über „Jetzt abrufen“ sofort frische Kurse.
  - Backup & Wiederherstellung (JSON): Mit „Einstellungen sichern“ lädst du alle EEPROM-Einstellungen, Aktien-Symbole, Alarme und Depot-Bestände als Datei (aktien_monitor_backup.json) herunter und spielst sie bei Bedarf über „Wiederherstellen“ wieder ein.
  - Passwort ändern, Reset & Browser-Firmware-Update: Ändere dein Admin-/OTA-Passwort, setze WLAN oder Werkseinstellungen zurück, starte den ESP8266 neu oder spiele eine kompilierte .bin-Firmwaredatei direkt über „Firmware-Update“ im Browser ein.
- Fußzeile (WLAN-Status, Easter-Egg & System-Diagnose): Zeigt links die aktuelle WLAN-Empfangsstärke in Prozent und dBm inklusive 4-Balken-Symbol, rechts „Aktien-Monitor Pro“ samt ML-Logo sowie darunter das π-Easter-Egg und die System-Diagnose (Uptime, freier RAM und letzter Reset-Grund).

5. Technischer Anschlussplan (Wemos D1 Mini / ESP8266)
A. Pin-Belegung am Wemos D1 Mini
- 1,3" OLED Display (SH1106): VCC / GND -> Wemos 3V3 / G (Stromversorgung 3,3V)
- 1,3" OLED Display (SH1106): SCL / SDA -> Wemos D1 / D2 (I2C Takt- und Datenleitung, im Code um 180 Grad gedreht: U8G2_R2)
- Drehgeber (KY-040): + / GND -> Wemos 3V3 / G (Stromversorgung 3,3V)
- Drehgeber (KY-040): CLK / DT / SW -> Wemos D6 / D7 / D3 (Drehrichtung A/B und Tastendruck)
- Piezo-Buzzer (passiv): + / - -> Wemos D8 / GND (PWM-Signal für Klick-Töne & Kurs-Alarm-Melodie)
- WS2812B LED (1 Pixel, optional): DIN / 5V / GND -> Wemos D4 / 5V / G (Grün = Tagesplus, Rot = Tagesminus, Blau = Warte auf Daten)

B. Stromversorgung & Hinweise zum Aufbau
- Spannungsversorgung: Der Wemos D1 Mini wird über ein handelsübliches 5V-USB-Netzteil versorgt. Alle GND-Leitungen der Bauteile müssen miteinander verbunden sein.
- Display-Ausrichtung: Falls das Display auf dem Kopf steht, in der Hauptdatei bei der Initialisierung von u8g2 zwischen U8G2_R0 (0 Grad) und U8G2_R2 (180 Grad) wechseln.
- Hardware-Kompatibilität: Die Pin-Belegung von OLED, Drehgeber, Buzzer und WS2812B-LED ist zu 100 % identisch mit dem Tankpreis-Monitor – Gehäuse und Platine können direkt weiterverwendet werden.
)rawliteral";