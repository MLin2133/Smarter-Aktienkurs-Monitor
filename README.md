
# 📈 Smarter Aktien-Monitor Pro (ESP8266)

Ein autarker, smarter Börsenkurs-Monitor für den **ESP8266**, der aktuelle Aktienkurse wahlweise **ohne API-Key** über **Yahoo Finance** oder über die kostenlose **Finnhub-API** abruft, auf einem **1,3" SH1106 OLED-Display** darstellt, per **Drehencoder (KY-040)** bedient wird und ein umfangreiches **Web-Dashboard** inkl. Depot-Buchführung, 24h-Kursverlauf und Push-Benachrichtigungen (**ntfy**) bereitstellt.

---

## ✨ Features

* **Live-Kursvergleich für 3 Aktien (Standard: Siemens AG, Siemens Energy & Siemens Healthineers):** Abruf alle 5 Minuten wahlweise komplett ohne API-Key (Yahoo Finance) oder mit kostenlosem Finnhub-API-Key.
* **7 OLED-Ansichten & Drehgeber-Steuerung:** Direktes Blättern und Ändern von Fokus-Aktie, Kurs-Alarm und Tönen am Gerät über den KY-040 Drehencoder (inkl. automatischem Display-Standby).
* **Depot-Buchführung & Gewinn/Verlust-Rechner:** Protokolliert bis zu 50 Käufe und Verkäufe dauerhaft im EEPROM, berechnet automatisch den aktuellen Bestand, durchschnittlichen Einstandskurs sowie den Gesamtgewinn/-verlust in Euro und Prozent.
* **24h-SVG-Kursverlauf & CSV-Export:** Zeichnet den Tagesverlauf im 15-Minuten-Takt inklusive Tagestief und Tageshoch und exportiert Watchlist sowie Transaktionen per Mausklick als Excel-kompatible `.csv`-Datei.
* **Push-Alarme via ntfy & WS2812B-Status-LED:** Benachrichtigt automatisch auf das Smartphone (inkl. akustischer Alarm-Melodie und konfigurierbarer Nachtruhe), sobald ein Kauf- (`<`) oder Verkaufs-Limit (`>`) erreicht wird. Die Status-LED zeigt live den Tagestrend (Grün = Plus, Rot = Minus, Blau = Warte auf Daten).
* **Zero-Hardcode Setup & JSON-Backup:** Alle Zugangsdaten, Passwörter, Ticker-Symbole und Alarme werden bequem über eine Einrichtungsseite im Browser konfiguriert, im EEPROM gespeichert und lassen sich als JSON-Backup sichern/wiederherstellen.
* **OTA-Updates & mDNS:** Erreichbar unter `http://aktien.local` sowie kabellose Firmware-Updates per ArduinoOTA und direkt im Web-Dashboard (`.bin`-Upload).

---

## 🛠️ Benötigte Hardware & Bibliotheken

### Hardware (100 % kompatibel zum Tankpreis-Monitor)
* **ESP8266 Board** (z. B. Wemos D1 Mini oder NodeMCU v2/v3, 4 MB Flash)
* **1,3" OLED-Display (SH1106, I2C, 128×64 Pixel)**
* **KY-040 Drehencoder** (mit Taster)
* **Piezo-Buzzer (passiv)**
* **WS2812B RGB-LED (1 Pixel, optional)**

### Pin-Belegung (Wemos D1 Mini / ESP8266)

| Bauteil | Pin am Bauteil | ESP8266 Pin | GPIO |
| :--- | :--- | :--- | :--- |
| **1,3" OLED (SH1106)** | SCL | `D1` | GPIO 5 |
| **1,3" OLED (SH1106)** | SDA | `D2` | GPIO 4 |
| **KY-040 Encoder** | CLK | `D6` | GPIO 12 |
| **KY-040 Encoder** | DT | `D7` | GPIO 13 |
| **KY-040 Encoder** | SW (Button) | `D3` | GPIO 0 |
| **Piezo-Buzzer** | + (Signal) | `D8` | GPIO 15 |
| **WS2812B LED (optional)** | DIN | `D4` | GPIO 2 |

### Arduino-Bibliotheken
* `U8g2` (by oliver)
* `WiFiManager` (by tzapu)
* `ArduinoJson` (Version 7.x)
* `Adafruit NeoPixel` (by Adafruit)

---

## 🚀 Installation & Ersteinrichtung

1. Lege die Dateien `Smarter_Aktien_Monitor.ino` und **`bootscreen.h`** in denselben Sketch-Ordner und flashe den Sketch auf deinen ESP8266.
2. Verbinde dich nach dem Start mit dem WLAN-Hotspot **`Aktien-Setup`** (ohne Passwort) und hinterlege unter `http://192.168.4.1` deine Heimnetz-Zugangsdaten.
3. Öffne anschließend im Browser **`http://aktien.local`** (oder die auf dem OLED-Display unter *WLAN-INFO* angezeigte IP-Adresse).
4. Lege im Einrichtungs-Assistenten dein **Admin-/OTA-Passwort**, die **Datenquelle** (Yahoo Finance ohne Key oder Finnhub mit Key), deine **3 Aktien-Symbole** (z. B. `SIE.DE`, `ENR.DE`, `SHL.DE`) sowie optional deinen **ntfy-Kanal** fest und klicke auf **„Einrichtung abschließen & starten“**.

---

## 🎛️ Bedienung am Gerät (7 OLED-Ansichten)

| Seite | Titel | Funktion & Taster-Aktion (`Klick`) |
| :--- | :--- | :--- |
| **1** | **TICKER (z. B. SIE.DE)** | Zeigt den aktuellen Kurs der Fokus-Aktie und die Tagesveränderung in %. **Klick:** Kurse sofort aktualisieren. |
| **2** | **WATCHLIST** | Übersicht aller 3 konfigurierten Aktien mit aktuellem Kurs und Tagesrichtung (`+` / `-`). |
| **3** | **DEPOT-WERT** | Zeigt den aktuellen Gesamtwert deines eingetragenen Depots sowie deinen Gewinn/Verlust (`G/V`). |
| **4** | **FOKUS-AKTIE** | **Klick & Drehen:** Wechselt dauerhaft die Haupt-Aktie für Startseite, Chart und Status-LED. |
| **5** | **KURSALARM** | **Klick & Drehen:** Passt die Alarm-Schwelle der Fokus-Aktie in 1-Euro-Schritten an. |
| **6** | **TOENE** | **Klick:** Schaltet die akustischen Signale des Piezo-Buzzers dauerhaft `AN` oder `AUS`. |
| **7** | **WLAN-INFO** | Zeigt `http://aktien.local`, IP-Adresse, letzten Kurs-Abruf, WLAN-Signalstärke und aktive Browser-Verbindung. |
