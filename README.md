# Logger Doku

## Allgemeine Informationen

Die Datei [testprogramm.cpp](testprogramm.cpp) stellt das Testprogramm für den Logger dar.
Dem Testprogramm kann eine Anzahl an Threads als Startparameter übergeben werden.
Sollte kein Startparameter übergeben werden, so wird standardmäßig mit 2 Threads gearbeitet.

Der Inhalt des Logs kann durch die Nutzung von [logreader.cpp](output/logreader.cpp) im Testprogramm ausgegeben werden.
Alternativ kann der Output auch durch das Standalone
Programm [logreaderIndependent.cpp](output/logreaderIndependent.cpp) ausgegeben werden.
Um die Ausgabe übersichtlich zu gestalten, werden 20 Logeinträgen pro angezeigt. Diese können nach Unten und Oben mit Pfeiltasten gescrollt werden

* c++20 oder höher

Der Logger wird über die Header-Datei [logger.h](logger/Logger.h) eingebunden.
In der [CMakeLists.txt](CMakeLists.txt) werden 3 Executables deklariert:
1) loggerTestProgramm
   * Programmargument: Anzahl an Threads, erzeugt/erweitert eine log.txt
2) logreader
   * Programmargument: Pfad/zur/log.txt
3) benchmark
   * Zeitverhalten des Loggers

Die Nutzung der Loggers geschieht ist über Makros realisiert, die in der [logger.h](logger/Logger.h) Datei definiert
sind.
Dadurch wird die Nutzung des Loggers vereinfacht und weniger verbose.

## Erklärung der Komponenten und Abläufe

1) Nutzer:
    * Nutzt die bereitgestellten Makros (LOG(), vLOG(), REGISTER()).
    * REGISTER meldet einen Thread beim Logger an und returnt eine ID.
    * LOG oder vLOG rufen den Logger auf, um eine Nachricht zu protokollieren.
2) Logger:
    * Das zentrale Steuerungselement.
    * Nimmt Log-Anfragen von Client-Threads entgegen.
    * Verwendet den StringPool, um doppelte Nachrichten zu vermeiden und stattdessen nur deren Hash zu speichern.
    * Legt die formatierte Nachricht in eine thread-sichere Warteschlange (m_queue).
    * Weckt seinen Logger-Thread auf, damit dieser die Nachricht verarbeiten kann.
3) Logger-Thread (processEntries()):
    * Läuft im Hintergrund und wartet auf neue Einträge in der m_queue.
    * Wird vom Logger via condition_variable aufgeweckt.
    * Nimmt alle anstehenden Nachrichten aus der Queue und schreibt sie in die Datei log.txt.
4) StringPool:
    * Speichert jede einzigartige Log-Nachricht nur einmal in einem unordered_set.
    * Kann entwerder die Nachricht selbst oder einen Hash-Wert zurückgeben. Dies reduziert den Speicherbedarf im
      Logfile, da bei wiederholten Nachrichten nur der kurze Hash statt des gesamten Textes geschrieben wird.
5) Log-Datei (log.txt):
    * Beim Start liest der Logger (mittels openFileAndCollect()) die Datei aus, um den StringPool mit bereits bekannten
      Nachrichten zu füllen und die Datei für neue Einträge vorzubereiten.
    * Beim Beenden des Programms schreibt der Logger den gesamten Inhalt des StringPools (Hash -> Klartext) ans Ende der
      Datei, damit die Hashes später wieder zugeordnet werden können.

## Den Logger verwenden

1) Binde `Logger.h` in das jeweilige Programm ein:
    ```c++ 
    #include "Path/TO/Logger.h"
    ```
2) Registriere den derzeitigen Thread/Task, um das Loggen zu ermöglichen. Auch nötig, wenn von main aus geloggt werden
   will.
   Der Aufruf `REGISTER()` selbst loggt ebenfalls, dass sich die eine Task angemeldet hat (siehe Punkt 4. ). Wenn sich
   nicht Angemeldet wurde, werden Mitteilungen nach `cerr` umgeleitet:
     ```c++ 
   int id {REGISTER()};
    ```
3) Starte das Loggen
     ```c++ 
   //normales Loggen mit Zeitpunkt, TAG, Urheber und der Nachricht
   LOG("Wichtige Nachricht", "DEBUG"); 
   
   // verboses Loggen mit Zeitpunkt, Urheber, Nachricht 
   // sowie die File, die Line und die Funktion aus der vLOG aufgerufen wurde
   vLOG("Wichtig Nachricht", "DEBUG"); 
   ```
4) Es wird eine `log.txt` erstellt bzw. erweitert, um die Logs dort zu persistieren. Der Inhalt richtitet sich nach den
   Logs,
   wobei die Nachricht als Hash vorliegt:
   ```text
   New Task registred [ID:0]
   [time: 12-12-2025 23:49:51] | [Main is logging] | [intern ID 0] | [message: 2662189062228717851]
   [time: 12-12-2025 23:49:51] | [Main is logging] | [intern ID 0] | [message: 2662189062228717851] | [file: /home/pat/CLionProjects/logger/main.cpp] | [line: 96] | [func: main]
   ```
5) Es ist möglich das Pausieren von Logs global für alle Threads/Task zu setzen oder für eine bestimmte ID, die durch
   REGISTER() returnd wurde.
      ```c++ 
   //pausiere alle angemeldeten Tasks
   PAUSE() 
   
   //pausiere einen angemeldeten Task
   PAUSE(0)
    ```
   Dadurch werden standardmäßig `LOG` und `vLOG` Aufrufe, die danach stattfinden nach `cerr` umgeleitet.

## log.txt und die Ausgabe

log.txt kann so aussehen:

```text 
Logger resumed [ID:1]
[time: 13-12-2025 13:27:18] | [POST-RESUME] | [intern ID 1] | [message: 15949331902821779767] | [file: /home/pat/CLionProjects/logger/main.cpp] | [line: 35] | [func: logSomeMessages]
....
[time: 13-12-2025 13:27:19] | [POST-RESUME] | [intern ID 1] | [message: 15949331902821779767] | [file: /home/pat/CLionProjects/logger/main.cpp] | [line: 35] | [func: logSomeMessages]
#########################
Key: 15122728379159057183
Value: Message from task from ID 2
```

alles nach den `#########################` ist bei der Ausgabe nicht sichtbar. Das sind die Key-Value Paare des
Stringpools. Diese werden am Ende in der Datei gespeichert, damit die Ausgabe
an den richtigen Stellen die richtigen Strings platziert.

Um die Ausgabe des log.txt zu ermöglichen, muss unter Clion für die jeweilige Configuration eine weitere Einstellung
vorgenommen werden.

![img.png](terminalEmu.png)

Das ist nötig, damit Farben korrekt dargestellt werden und mit den Pfeiltasten der log.txt gescrollt werden kann. Mit
`c` kann das Lesen gestoppt werden.
Der `logreader` muss **nach** dem zu loggenden Programm aufgerufen werden, damit die Key-Value-Paare niedergeschrieben sind,
denn sie werden erst beim Destruktor des `Loggers` und somit zum Ende des Programms geloggt. 
Der `logreader` nimmt als Argument den Pfad zur `log.txt`.

### Begründung der gewählten Implementierung (Vor- und Nachteile ggf. möglicher Alternativen)

1. **Asynchrones Logging mit dediziertem Thread**

* **Implementierung:** Log-Aufrufe (`LOG`, `vLOG`) legen Nachrichten nur in eine thread-sichere Warteschlange (
  `m_queue`) und kehren sofort zurück.
  Ein Thread (`processEntries`) kümmert sich um das Schreiben der Nachrichten in die Datei.

| **Aspekt**  | **Vorteile**                                     | **Nachteile**                               |
|-------------|--------------------------------------------------|---------------------------------------------|
| Performance | Keine Blockierung der Tasks durch I/O            | —                                           |
| Architektur | Klare Trennung von Log-Erzeugung und Log-Ausgabe | Komplexität                                 |
| Robustheit  | —                                                | Log-Nachrichten gehen beim Absturz verloren |

2. **Singleton-Pattern für die `Logger`-Klasse**

* **Implementierung:** `Logger::getInstance()` liefert eine global verfügbare, statische Instanz des Loggers.

| **Aspekt**  | **Vorteile**                               | **Nachteile**                              |
|-------------|--------------------------------------------|--------------------------------------------|
| Zugriff     | Global verfügbar, kein Weiterreichen nötig | Globaler Zustand                           |
| Archtiektur | Genau eine Instanz des Loggers             |                                            |
| Kopplung    | —                                          | Starke Bindung an konkrete Implementierung |

3. **`StringPool`**

* **Implementierung:**
  Jede Log-Nachricht wird nur einmal in einem `unordered_set` gespeichert. Im Logfile wird stattdessen nur ein Hash
  dieser Nachricht vermerkt.

| **Aspekt**     | **Vorteile**                            | **Nachteile**                                         |
|----------------|-----------------------------------------|-------------------------------------------------------|
| Speicherbedarf | kleinere Log-Dateien bei Wiederholungen | Log-Datei nicht direkt lesbar, separater Reader nötig |
| Effizienz      | Vermeidung redundanter Strings          |                                                       |

4. **Nutzung von Makros**
    * **Implementierung:**  
      Die primäre Schnittstelle zum Logger wird über Präprozessor-Makros (`LOG`, `vLOG`, `REGISTER`, ...)
      bereitgestellt.
      Diese kapseln die Aufrufe an das Logger-Singleton und fügen bei Bedarf automatisch Kontextinformationen hinzu.

| **Aspekt**                 | **Vorteile**                                                                  | **Nachteile**                                     |
|----------------------------|-------------------------------------------------------------------------------|---------------------------------------------------|
| Benutzerfreundlichkeit     | Kurze, gut lesbare Syntax                                                     | Versteckte Komplexität                            |
| Kontextinformationen       | Automatisches Einfügen von Datei, Zeile und Funktion (`__FILE__`, `__LINE__`) | Möglicherweise nicht mit jedem Kompiler umsetzbar |
| Performance / Flexibilität |                                                                               | ggf. Namenskonflikten                             |

5. **Task-Benachrichtigung über Callbacks**
    * **Implementierung:**  
      Bei der Registrierung eines Tasks (`REGISTER()`) wird ein Callback an den Logger übergeben. Dieser Callback wird
      aufgerufen, sobald `PAUSE(id)`, `RESUME(id)`  für die jeweilige Task-ID ausgeführt wird. Oder  `PAUSE()` oder
      `RESUME()` für alle Registrierten Tasks.
      Der Callback aktualisiert eine `thread_local` Variable (`s_thread_local_pause`), die bei jedem `LOG`-Aufruf
      geprüft wird, um das Loggen für diesen Task gezielt zu unterbrechen oder fortzusetzen.

| **Aspekt**       | **Vorteile**                             | **Nachteile**                                         |
|------------------|------------------------------------------|-------------------------------------------------------|
| Kontrolle        | Pausieren und Fortsetzen einzelner Tasks | Komplexität                                           |
| Thread-Isolation | Andere Threads bleiben unbeeinflusst     | Verwaltung von Callbacks und `thread_local` Zuständen |
| Architektur      | Entkopplung von Logger und Task-Logik    | Laufzeit-Overhead durch Callback-Aufrufe              |

**Alternative:**  
**Globale Pause-Funktion ohne Task-Bezug**  
Ein einfacherer Ansatz wäre eine globale `PAUSE()`-Funktion, die ein zentrales Flag setzt und das Logging vollständig
anhält.
Diese Lösung ist leichter zu implementieren, bietet jedoch keine Möglichkeit, das Logging gezielt für einzelne Threads
oder Tasks zu steuern.


### Performance Änderungen:
1) die Zeit zu einen String zu überführen wurde vom `LOG` Aufruf zum seperatem Logger Thread übertragen.
2) die Message in einem Hash zu überführen wurde vom `LOG` Aufruf zum seperatem Logger Thread übertragen.
3) normaler `LOG` Aufruf nutzt kein std::format, sondern Konkatiniert Strings.

Das brachte in Debug  folgende Fortschritte:

![img.png](debugBenchmark1.png)

![img.png](debugBenchmark2.png)

Das brachte in Release mit O3 kompiliert folgende Fortschritte:

![img.png](releaseBenchmark1.png)

![img.png](releaseBenchmakr2.png)