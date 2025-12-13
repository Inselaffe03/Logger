# Logger Doku

## Allgemeine Informationen
Die [main.cpp](main.cpp) Datei stellt das Testprogramm für den Logger dar.
Dem Testprogramm kann eine Anzahl an Threads als Startparameter übergeben werden.
Sollte kein Startparameter übergeben werden, so wird standardmäßig mit 2 Threads gearbeitet.

Der Inhalt des Logs kann durch die Nutzung von [logreader.cpp](output/logreader.cpp) im Testprogramm ausgegeben werden.
Alternativ kann der Output auch durch das Standalone Programm [logreaderIndependent.cpp](output/logreaderIndependent.cpp) ausgegeben werden.
Um die Ausgabe übersichtlich zu gestalten, besteht eine Paginierung von 20 Logeinträgen pro Seite.
Mehr Einträge können durch Drücken der Enter-Taste angezeigt werden.

## Nutzung des Loggers
 
* c++20 oder höher
 
Der Logger wird über die Header-Datei [logger.h](logger/Logger.h) eingebunden.
In der [CMakeLists.txt](CMakeLists.txt) Datei des Haupt- / Testprogramms ist der Logger als statische Bibliothek hinterlegt.

Die Nutzung der Loggers geschieht ist über Makros realisiert, die in der [logger.h](logger/Logger.h) Datei definiert sind.
Dadurch wird die Nutzung des Loggers vereinfacht und weniger verbose.


## Den Logger verwenden

1) Binde `Logger.h` in das jeweilige Programm ein:
    ```c++ 
    #include "Path/TO/Logger.h"
    ```
2) Registriere den derzeitigen Thread/Task, um das Loggen zu ermöglichen. Auch nötig, wenn von main aus geloggt werden will. Der Aufruf `REGISTER()` selbst loggt ebenfalls, dass sich die eine Task angemeldet hat (siehe Punkt 4. ) :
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
4) Es wird eine `log.txt` erstellt bzw. erweitert, um die Logs dort zu persistieren. Der Inhalt richtitet sich nach den Logs,
wobei die Nachricht als Hash vorliegt:
   ```text
   New Task registred [ID:0]
   [time: 12-12-2025 23:49:51] | [Main is logging] | [intern ID 0] | [message: 2662189062228717851]
   [time: 12-12-2025 23:49:51] | [Main is logging] | [intern ID 0] | [message: 2662189062228717851] | [file: /home/pat/CLionProjects/logger/main.cpp] | [line: 96] | [func: main]
   ```
5) Es ist möglich das Pausieren von Logs global für alle Threads/Task zu setzen oder für eine bestimmte ID, die durch REGISTER() returnd wurde.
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

alles nach den `#########################` ist bei der Ausgabe nicht sichtbar. Das sind die Key-Value Paare des Stringpools. Diese werden am Ende in der Datei gespeichert, damit die Ausgabe
an den richtigen Stellen die richtigen Strings platziert. 

Um die Ausgabe des log.txt zu ermöglichen, muss unter Clion für die jeweilige Configuration eine weitere Einstellung vorgenommen werden.
![img.png](terminalEmu.png)
Das ist nötig, damit Farben korrekt dargestellt werden und mit den Pfeiltasten der log.txt gescrollt werden kann. Mit `c` kann das Lesen gestoppt werden.

```puml
@startuml
!theme plain

' Komponenten definieren
package "Applikation" {
  actor "Client-Thread" as Client
  [Logger Makros\n(LOG, vLOG, ...)] as Macros
}

package "Logger-Bibliothek" {
  component "Logger (Singleton)" as Logger {
    queue "m_queue" as Queue
    [Logger-Thread\n(processEntries)] as LoggerThread
  }
  database "StringPool" as StringPool
}

database "log.txt" as LogFile

' Beziehungen zwischen den Komponenten
Client -> Macros : nutzt
Macros -> Logger : ruft auf

Logger -> StringPool : addString()
StringPool --> Logger : gibt Hash zurück

Logger -> Queue : pusht Nachricht
LoggerThread -> Queue : popt Nachricht
LoggerThread -> LogFile : schreibt

' Initialisierung und Beendigung
LoggerThread -> LogFile : openFileAndCollect()\n(liest beim Start)
Logger -> StringPool : getAllKeyValuePairs()
Logger -> LogFile : schreibt Pool-Inhalt\n(beim Beenden)


' Ablauf eines Log-Aufrufs (vereinfacht)

@enduml

```