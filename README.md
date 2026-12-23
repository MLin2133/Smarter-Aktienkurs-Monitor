# 📈 Smarter Aktien-Monitor Pro (ESP8266)

Ein autarker, smarter Börsen- und Depot-Monitor für den **ESP8266**, der aktuelle Aktienkurse über **Yahoo Finance** (komplett ohne API-Key) oder **Finnhub.io** abruft, auf einem **OLED-Display (1,3" SH1106)** darstellt, per **Drehencoder (KY-040)** bedient wird und ein umfangreiches **Web-Dashboard** inkl. Depot-Buchführung, 24h-Kursverlauf und Push-Benachrichtigungen (**ntfy**) sowie OTA-Updates bereitstellt.

---

## ✨ Features

* **Live-Kurse (Yahoo Finance & Finnhub) & Status-LED:** Überwacht bis zu 3 frei wählbare Aktien-Symbole (Standard: `SIE.DE`, `ENR.DE`, `SHL.DE`) inklusive Tagesveränderung in Prozent, Währungserkennung (`EUR` / `USD`) sowie optionaler `WS2812B`-Status-LED (*Grün* = Kurs im Plus, *Rot* = Kurs im Minus, *Blau* = wartet auf Daten, inkl. Regenbogen-Test).
* **7 OLED-Ansichten & Drehgeber-Steuerung:** Direktes Blättern und Ändern von Fokus-Aktie, Kurs-Alarm und Tönen am Gerät über den KY-040 Drehencoder (inkl. automatischem Display-Standby nach 5 Minuten und sicherem Aufwecken ohne Fehlklick).
* **Depot-Buchführung & Gewinn-/Verlustrechnung:** Protokolliert bis zu 50 Kauf- und Verkaufs-Transaktionen dauerhaft im EEPROM, berechnet automatisch Stückzahl, durchschnittlichen Einstandskurs (`buyPrice`), Gesamtwert sowie Gewinn/Verlust (`€` und `%`) und bietet einen CSV-Export (`depot_transaktionen.csv`).
* **24h-Kursverlauf (15-Minuten-Takt):** Zeichnet die Kursentwicklung der Fokus-Aktie im 15-Minuten-Intervall als interaktives Liniendiagramm im Web-Dashboard auf (inkl. Tagestief und Tageshoch).
* **Individuelle Kauf- & Verkaufs-Alarme via ntfy:** Konfigurierbare Kursziele pro Aktie (`<` Kauf-Alarm oder `>` Verkaufs-Alarm) mit automatischer Smartphone-Push-Nachricht, Signalton und LED-Blitz (inkl. konfigurierbarer Nachtruhe).
* **Zero-Hardcode Setup & JSON-Backup:** Alle Symbole, Namen, Kursziele, Passwörter und Push-Einstellungen werden bequem über einen Einrichtungs-Assistenten im Browser konfiguriert, im EEPROM gespeichert und lassen sich als JSON-Backup sichern/wiederherstellen.
* **Komfortable Verwaltung im Web-Dashboard:** Passwortgeschützte Einstellungen inkl. direkter **Admin-/OTA-Passwortänderung**, **WLAN-Reset**, **Werks-Reset**, **ESP-Neustart** und direktem **Browser-Firmware-Update (`.bin`-Upload)** per Mausklick.
* **OTA-Updates & mDNS:** Erreichbar unter `http://aktien.local` sowie kabellose Firmware-Updates per ArduinoOTA und direkt im Web-Dashboard.

---

## 🛠️ Benötigte Hardware & Bibliotheken

### Hardware
* **ESP8266 Board** (z. B. NodeMCU v2/v3 oder Wemos D1 Mini, 4 MB Flash)
* **1,3" OLED-Display (SH1106, I2C, 128×64 Pixel)**
* **KY-040 Drehencoder** (mit Taster)
* **Piezo-Buzzer** (passiv)
* **WS2812B RGB-LED (1 Pixel, optional)**

### Pin-Belegung (ESP8266 / NodeMCU / Wemos D1 Mini)

| Bauteil | Pin am Bauteil | ESP8266 Pin | GPIO |
| :--- | :--- | :--- | :--- |
| **1,3" OLED (SH1106)** | SCL | `D1` | GPIO 5 |
| **1,3" OLED (SH1106)** | SDA | `D2` | GPIO 4 |
| **KY-040 Encoder** | CLK | `D6` | GPIO 12 |
| **KY-040 Encoder** | DT | `D7` | GPIO 13 |
| **KY-040 Encoder** | SW (Button) | `D3` | GPIO 0 |
| **Piezo-Buzzer** | + (Signal) | `D8` | GPIO 15 |
| **WS2812B LED (optional)** | DIN | `D4` | GPIO 2 |

![Verkabelung](Anschlussplan.svg)

### Arduino-Bibliotheken
Bitte installiere folgende Bibliotheken über den Arduino Bibliotheksverwalter:
* `U8g2` (by oliver)
* `WiFiManager` (by tzapu)
* `ArduinoJson` (Version 7.x)
* `Adafruit NeoPixel` (by Adafruit)

*(Die Bibliotheken `ESP8266WiFi`, `ESP8266WebServer`, `ESP8266mDNS`, `ESP8266HTTPClient`, `WiFiClientSecure`, `Wire`, `EEPROM`, `time` und `ArduinoOTA` sind bereits im ESP8266-Core enthalten.)*

---

## 🚀 Installation & Ersteinrichtung

Du musst den Quellcode **nicht** bearbeiten oder neu kompilieren. Alle Einstellungen (WLAN, API-Keys, Passwörter, Grenzwerte und `ntfy`-Push-Kanäle) werden nach dem Flashen bequem im Browser eingerichtet.

### Option 1: 1-Klick-Installation im Browser (Empfohlen)
1. Öffne den **[Circuit Boards & Grain Web-Flasher](https://mlin2133.github.io/Smart-Pro-Flasher/)** mit **Google Chrome**, **Microsoft Edge** oder **Brave**.
2. Verbinde deinen **Wemos D1 Mini (ESP8266)** per Daten-USB-Kabel mit dem Computer *(bei der **Smarten Spardose Pro** vorher `RX`/`TX` kurz abziehen)*.
3. Wähle dieses Projekt aus dem Dropdown-Menü, klicke auf **„Firmware jetzt per USB flashen“** und wähle den USB-COM-Port (`CH340` / `CP2102`) aus.

### Option 2: Fertige `.bin`-Datei herunterladen (für manuelles Flashen oder Browser-Update)
Falls du die Firmware lieber manuell einspielen möchtest, kannst du die aktuellste `.bin`-Datei direkt aus dem zentralen Firmware-Ordner herunterladen:
* 📥 **Direkt-Download:** (https://github.com/MLin2133/Smart-Pro-Flasher/raw/main/firmware/aktien.bin)

### Ersteinrichtung nach dem Flashen
1. Verbinde dich nach dem Neustart mit dem offenen WLAN-Hotspot **`Aktien-Setup`** und hinterlege im Portal (`http://192.168.4.1`) dein 2,4-GHz-Heimnetz.
2. Öffne anschließend **`http://aktien.local`** im Browser und durchlaufe den **Ersteinrichtungs-Assistenten**.


### 2. Basis-Setup im Browser durchführen
1. Öffne anschließend im Browser **`http://aktien.local`** (oder die auf dem OLED-Display unter *WLAN-INFO* angezeigte IP-Adresse).
2. Es erscheint automatisch der **Ersteinrichtungs-Assistent**:
   * **Admin- & OTA-Passwort** festlegen (mindestens 4 Zeichen; schützt Einstellungen und Over-the-Air-Updates)
   * **Kurs-Datenquelle** wählen: **Yahoo Finance** (funktioniert sofort ohne API-Key) oder **Finnhub.io** (mit kostenlosem API-Token)
   * **3 Watchlist-Aktien** samt Börsensymbol (z. B. `SIE.DE`, `AAPL`, `SAP.DE`) und Anzeigename eintragen
   * *(Optional)* **ntfy-Kanalname (Topic)** für Push-Benachrichtigungen hinterlegen
3. Klicke auf **„Einrichtung abschließen & starten“** – alle Daten werden dauerhaft im EEPROM gespeichert und die aktuellen Kurse werden sofort abgerufen.

---

## 🎛️ Bedienung am Gerät & im Browser

### Am Gerät (OLED & Drehencoder)
* **Standby & Aufwecken:** Nach 5 Minuten Inaktivität schaltet sich das Display automatisch ab. Der erste Dreh oder Klick weckt es mit einer kurzen Startanimation auf, ohne versehentlich Einstellungen zu verändern.
* **Navigation:** Durch **Drehen** wechselst du durch die 7 Menü-Ansichten:

| Seite | Titel | Funktion & Taster-Aktion (`Klick`) |
| :--- | :--- | :--- |
| **1** | **SYMBOL / OFFLINE** | Zeigt den aktuellen Kurs der Fokus-Aktie samt Tagesveränderung (`%`) und Firmennamen. **Klick:** Kurse sofort aktualisieren. |
| **2** | **WATCHLIST** | Übersicht aller 3 gespeicherten Aktien mit aktuellem Kurs und Tagesrichtung (`+` / `-`). |
| **3** | **DEPOTWERT** | Zeigt den aktuellen Gesamtwert deines Depots in `EUR` sowie den gesamten Gewinn/Verlust (`G/V`). |
| **4** | **FOKUS** | **Klick & Drehen:** Wechselt dauerhaft die Haupt-Aktie für die Startseite, die Status-LED und das 24h-Chart. |
| **5** | **KURSALARM** | **Klick & Drehen:** Passt die Alarm-Schwelle der aktuellen Fokus-Aktie in `1,00 €`-Schritten dauerhaft an. |
| **6** | **TOENE** | **Klick:** Schaltet die akustischen Signale des Piezo-Buzzers dauerhaft `AN` oder `AUS`. |
| **7** | **WLAN-INFO** | Zeigt `http://aktien.local`, die IP-Adresse, den letzten API-Abruf, die WLAN-Signalstärke (`dBm`) und ein Smartphone-Symbol bei aktiver Browser-Verbindung. |

### Im Web-Dashboard (`http://aktien.local`)
* **Fokus-Aktie & Depot-Übersicht:** Farbcodierte Kursanzeige (*Grün* = im Plus, *Rot* = im Minus), prozentuale Tagesveränderung sowie Gesamtwert und Performance (`€` / `%`) deines Portfolios.
* **Watchlist & CSV-Export:** Übersicht aller 3 Aktien inklusive Stückzahl, Alarmziel und Preistrend (`+`/`-`/`=`) sowie CSV-Export (`aktien_kurse.csv`) über den Button **„Als CSV Datei speichern“**.
* **Depot-Buchführung & Transaktionen:** Schnelles Buchen von Käufen und Verkäufen (Stückzahl und Kurs) inklusive automatischer Bestands- und Einstandskurs-Berechnung, Einzel-Löschfunktion und CSV-Export (`depot_transaktionen.csv`).
* **24h-Kursverlauf:** Grafische Tageskurve der Fokus-Aktie im 15-Minuten-Takt mit Tagestief, Tageshoch und roter Markierung des aktuellen Messpunkts.
* **Einstellungen (passwortgeschützt):** Nach Eingabe deines Passworts lassen sich Fokus-Aktie, Datenquelle (Yahoo/Finnhub), API-Key, Symbole, Namen, Kauf-/Verkaufs-Alarme, ntfy- & NTP-Server, Ruhezeiten sowie Ton, Nachtruhe, Push und Status-LED (inkl. Test-Ton, LED-Test, Display aufwecken und Sofort-Abruf) anpassen.

---

## 🔄 Kabellose Firmware-Updates (OTA & Browser)

Künftige Updates lassen sich auf drei Wegen ohne USB-Kabel einspielen:
1. **Direkt im Web-Dashboard (`http://aktien.local`):** In der Arduino IDE über **Sketch → Kompilierte Binärdatei exportieren** eine `.bin`-Datei erzeugen, im entsperrten Einstellungsbereich unten auf den blauen Button **„Firmware-Update“** klicken und die `.ino.bin`-Datei auswählen – Upload und Neustart laufen vollautomatisch im Hintergrund.
2. **Über die Arduino IDE (ArduinoOTA):** Unter **Werkzeuge → Port → Netzwerk-Ports** (`aktien @ lokale IP`) auswählen und direkt flashen (Passwort = dein Admin-/OTA-Passwort).
3. **Über das WiFiManager-Portal (`http://192.168.4.1`):** Falls der Hotspot `Aktien-Setup` aktiv ist, lässt sich dort unter **„Update“** ebenfalls eine `.bin`-Datei hochladen.

---

## 🔒 Datenschutz, Sicherheit & Systemverwaltung

* Alle Zugangsdaten (WLAN, optionaler API-Key, Passwort, ntfy-Kanal) sowie deine Watchlist und Depot-Transaktionen werden ausschließlich lokal im **EEPROM** deines ESP8266 abgelegt.
* Über den Button **„Einstellungen sichern“** im entsperrten Einstellungsbereich kannst du deine gesamte Konfiguration jederzeit als `aktien_monitor_backup.json` sichern und über **„Wiederherstellen“** wieder einspielen.
* Im entsperrten Einstellungsbereich stehen dir zudem folgende Verwaltungsfunktionen zur Verfügung:
  * **Admin / OTA Passwort ändern:** Aktualisiert das Passwort sofort im EEPROM und für kabellose OTA-Updates.
  * **WLAN zurücksetzen:** Löscht die gespeicherten WLAN-Zugangsdaten und startet den Hotspot `Aktien-Setup` erneut (ideal für den Routerwechsel).
  * **Werkseinstellungen:** Setzt die Konfiguration auf Werkseinstellungen zurück und startet den Einrichtungs-Assistenten neu.
  * **ESP neu starten:** Führt einen sauberen Neustart des ESP8266 aus.
  * **Firmware-Update:** Spielt eine kompilierte `.bin`-Datei direkt aus dem Browser heraus ein.


## ☕ Unterstützung

Wenn dir dieses Projekt gefällt, du es erfolgreich nachgebaut hast und meine Arbeit freiwillig mit einem Kaffee unterstützen möchtest, freue ich mich sehr darüber:

[![GitHub Sponsors – Kaffee spendieren](https://img.shields.io/badge/GitHub%20Sponsors-Kaffee%20spendieren-EA4AAA?style=for-the-badge&logo=githubsponsors&logoColor=white)](https://github.com/sponsors/MLin2133)

---

## ⚠️ Haftungsausschluss & Sicherheitshinweis

Alle in diesem Repository bereitgestellten Schaltpläne, Quellcodes, 3D-Druckdateien und Anleitungen wurden nach bestem Wissen und Gewissen erstellt, dienen jedoch ausschließlich zu Informations- und Bastelzwecken.

* **Nachbau auf eigene Gefahr:** Der Nachbau, die Installation und der Betrieb der Hardware und Software erfolgen vollständig auf eigenes Risiko.
* **Elektrische Sicherheit:** Bei Projekten, die mit Kleinspannung (`bis 24V DC`), Wechselspannung (`8V–12V AC` Klingeltrafo) oder in der Nähe von Netzspannung (`230V AC`, z. B. im Sicherungskasten auf einer Hutschiene) betrieben werden, sind die geltenden VDE-Vorschriften und Sicherheitsregeln einzuhalten. Arbeiten an 230V-Anlagen dürfen ausschließlich von einer ausgebildeten Elektrofachkraft durchgeführt werden.
* **Keine Gewährleistung:** Es wird keinerlei Haftung oder Gewährleistung für die Richtigkeit, Vollständigkeit, Funktion sowie für eventuelle direkte oder indirekte Schäden an Personen, Geräten (z. B. ESP8266, FRITZ!Box, Uhrenmechanik) oder Gebäuden übernommen.
